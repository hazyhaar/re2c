//go:generate re2go --arch x86 --vectorize-loops -Wno-unreachable-rules $INPUT -o $OUTPUT
package main

import (
	"fmt"
	"simd/archsimd"
)

/*!max:re2c*/

// The loop class contains all code units, so the vector loop skips full blocks
// while the length guard holds and falls back to scalar for the remaining tail.
/*!rules:re2c:allbytes
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return 1, yycursor";
	re2c:YYFILL:naked = 1;

	"a" [\x00-\xff]* { return 2, yycursor }
	*                { return -1, yycursor }
*/

func lexVector(yyinput []byte) (int, int) {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:allbytes re2c:vectorize:loops = 1; */
}

func lexScalar(yyinput []byte) (int, int) {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:allbytes re2c:vectorize:loops = 0; */
}

func main() {
	if !archsimd.X86.AVX2() {
		return
	}

	const maxLen = 200 // sweeps multiple 32-byte vector blocks plus every tail length
	const step = 37    // coprime to 256, so byte values do not repeat early
	for n := 0; n <= maxLen; n++ {
		buf := make([]byte, n+YYMAXFILL) // the loop has no exit bytes, so it covers padding
		for j := range buf {
			buf[j] = byte(j * step)
		}
		buf[0] = 'a'
		t1, c1 := lexVector(buf)
		t2, c2 := lexScalar(buf)
		if t1 != t2 || c1 != c2 {
			panic(fmt.Sprintf("mismatch on length %d: simd=(%d,%d) scalar=(%d,%d)", n, t1, c1, t2, c2))
		}
	}
}
