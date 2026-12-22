//go:generate re2go --arch x86 --vectorize-loops $INPUT -o $OUTPUT
package main

import (
	"fmt"
	"math/bits"
	"simd/archsimd"
)

/*!max:re2c*/

/*!rules:re2c:singleton
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;
	[^x]+ { return yycursor }
	*     { return -1 }
*/
func lexSingletonSc(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:singleton re2c:vectorize:loops = 0; */
}
func lexSingletonVec32(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:singleton re2c:vectorize:loops = 1; re2c:vectorize:size = 32; */
}

/*!rules:re2c:hi127
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;
	[\x80-\xff]+ { return yycursor }
	*            { return -1 }
*/
func lex0To127Sc(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:hi127 re2c:vectorize:loops = 0; */
}
func lex0To127Vec32(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:hi127 re2c:vectorize:loops = 1; re2c:vectorize:size = 32; */
}

/*!rules:re2c:cross80
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;
	[^\x60-\x9f]+ { return yycursor }
	*             { return -1 }
*/
func lexCross80Sc(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:cross80 re2c:vectorize:loops = 0; */
}
func lexCross80Vec32(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:cross80 re2c:vectorize:loops = 1; re2c:vectorize:size = 32; */
}

/*!rules:re2c:interior
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;
	[^a-z]+ { return yycursor }
	*       { return -1 }
*/
func lexInteriorSc(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:interior re2c:vectorize:loops = 0; */
}
func lexInteriorVec32(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:interior re2c:vectorize:loops = 1; re2c:vectorize:size = 32; */
}

/*!rules:re2c:lo128
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;
	[^\x80-\x9f]+ { return yycursor }
	*             { return -1 }
*/
func lexLo128Sc(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:lo128 re2c:vectorize:loops = 0; */
}
func lexLo128Vec32(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:lo128 re2c:vectorize:loops = 1; re2c:vectorize:size = 32; */
}

/*!rules:re2c:mid127
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;
	[^\x40-\x7f]+ { return yycursor }
	*             { return -1 }
*/
func lexMid127Sc(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:mid127 re2c:vectorize:loops = 0; */
}
func lexMid127Vec32(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:mid127 re2c:vectorize:loops = 1; re2c:vectorize:size = 32; */
}

/*!rules:re2c:hi255
	re2c:api = simple;
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;
	[\x00-\x7f]+ { return yycursor }
	*            { return -1 }
*/
func lexHi255Sc(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:hi255 re2c:vectorize:loops = 0; */
}
func lexHi255Vec32(yyinput []byte) int {
	var yycursor int
	yylimit := len(yyinput)
	/*!use:re2c:hi255 re2c:vectorize:loops = 1; re2c:vectorize:size = 32; */
}

func main() {
	if !archsimd.X86.AVX2() {
		return
	}

	const maxLen = 96  // three 32-byte vectors
	const vecSize = 32 // bytes after the tested one, so that vector loop reaches it
	buf := make([]byte, maxLen+1+vecSize+YYMAXFILL)
	type suite struct {
		fillIn, padExit byte
		sc, v32         func([]byte) int
	}
	suites := []suite{
		{'a', 'x', lexSingletonSc, lexSingletonVec32},
		{0x80, 'A', lex0To127Sc, lex0To127Vec32},
		{'A', 0x80, lexCross80Sc, lexCross80Vec32},
		{'A', 'm', lexInteriorSc, lexInteriorVec32},
		{'A', 0x90, lexLo128Sc, lexLo128Vec32},
		{0x10, 'A', lexMid127Sc, lexMid127Vec32},
		{'A', 0x80, lexHi255Sc, lexHi255Vec32},
	}
	for _, su := range suites {
		for pos := 0; pos <= 70; pos++ { // covers offsets 0..70 across two 32-byte blocks
			for b := 0; b < 256; b++ {
				slice := buf[:pos+1+vecSize+YYMAXFILL]
				for i := 0; i < pos; i++ {
					slice[i] = su.fillIn
				}
				slice[pos] = byte(b)
				for i := pos + 1; i < len(slice); i++ {
					slice[i] = su.padExit
				}
				if w, g := su.sc(slice), su.v32(slice); w != g {
					panic(fmt.Sprintf("range mismatch pos=%d b=%02x: want=%d got=%d", pos, b, w, g))
				}
			}
		}
	}
}
