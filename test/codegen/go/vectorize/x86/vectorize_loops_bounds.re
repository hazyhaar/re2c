//go:generate re2go --arch x86 --vectorize-loops $INPUT -o $OUTPUT
package main

import (
	"fmt"
	"math/bits"
	"math/rand"
	"simd/archsimd"
	"strings"
	"unsafe"
)

/*!max:re2c*/

/*!rules:re2c:lex
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2, yycursor";
	re2c:YYFILL:naked = 1;

	[0-9]+                 { return 1, yycursor }
	[a-zA-Z_][a-zA-Z0-9_]* { return 2, yycursor }
	[ \t]+                 { return 3, yycursor }
	"\x00"                 { return 0, yycursor }
	*                      { return -1, yycursor }
*/

func lexVector32(yyinput []byte, yycursor int) (int, int) {
	yylimit := len(yyinput)
	/*!use:re2c:lex
		re2c:vectorize:loops = 1;
		re2c:vectorize:size = 32;
	*/
}

func lexVector16(yyinput []byte, yycursor int) (int, int) {
	yylimit := len(yyinput)
	/*!use:re2c:lex
		re2c:vectorize:loops = 1;
		re2c:vectorize:size = 16;
	*/
}

func lexScalar(yyinput []byte, yycursor int) (int, int) {
	yylimit := len(yyinput)
	/*!use:re2c:lex
		re2c:vectorize:loops = 0;
	*/
}

func lexStringVector32(text string) (int, int) {
	yyinput := unsafe.Slice(unsafe.StringData(text), len(text))
	return lexVector32(yyinput, 0)
}

func runAll(lex func([]byte, int) (int, int), data []byte) ([]int, []int) {
	buf := make([]byte, len(data)+YYMAXFILL)
	copy(buf, data)
	var tokens, spans []int
	cur := 0
	for {
		tok, next := lex(buf, cur)
		tokens = append(tokens, tok)
		spans = append(spans, next-cur)
		cur = next
		if tok <= 0 {
			return tokens, spans
		}
	}
}

func checkParity(b []byte) {
	t0, s0 := runAll(lexScalar, b)
	for _, fn := range []func([]byte, int) (int, int){lexVector16, lexVector32} {
		t1, s1 := runAll(fn, b)
		if len(t0) != len(t1) {
			panic(fmt.Sprintf("token count mismatch on %q", string(b)))
		}
		for i := range t0 {
			if t0[i] != t1[i] || s0[i] != s1[i] {
				panic(fmt.Sprintf("mismatch on %q at token %d", string(b), i))
			}
		}
	}
}

func main() {
	if !archsimd.X86.AVX2() {
		return
	}

	// Lex a string without copying it (via a byte slice view).
	tok, span := lexStringVector32(strings.Repeat("a", 80) + strings.Repeat("\x00", YYMAXFILL))
	if tok != 2 || span != 80 {
		panic(fmt.Sprintf("expected (2, 80) on a string of 80 letters, got (%d, %d)", tok, span))
	}

	// If there is no terminator, all lexers must reach the end of input and stop in YYFILL.
	unpadded := make([]byte, 40) // one 32-byte vector and a tail
	for i := range unpadded {
		unpadded[i] = 'a'
	}
	for _, fn := range []func([]byte, int) (int, int){lexScalar, lexVector16, lexVector32} {
		ft, _ := fn(unpadded, 0)
		if ft != -2 {
			panic(fmt.Sprintf("expected YYFILL (-2) on unpadded run, got %d", ft))
		}
	}

	// Sweep lengths around 16/32-byte vector boundaries on single-class and alternating runs.
	for _, cls := range []byte{'0', 'a', ' ', '\t', '_'} {
		for n := 0; n <= 160; n++ {
			b := make([]byte, n)
			for i := range b {
				b[i] = cls
			}
			checkParity(b)
		}
	}
	for n := 1; n <= 128; n++ {
		b := make([]byte, n)
		for i := range b {
			if i%2 == 0 {
				b[i] = '7'
			} else {
				b[i] = 'x'
			}
		}
		checkParity(b)
	}

	// Fixed-seed random inputs shorter than 200 bytes that mix digits, letters and whitespace.
	const alphabet = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_ \t"
	rng := rand.New(rand.NewSource(411))
	for i := 0; i < 1000; i++ {
		n := rng.Intn(200)
		b := make([]byte, n)
		for j := range b {
			b[j] = alphabet[rng.Intn(len(alphabet))]
		}
		checkParity(b)
	}
}
