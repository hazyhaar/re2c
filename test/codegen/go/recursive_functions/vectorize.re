//go:generate re2go --arch x86 --vectorize-loops --recursive-functions $INPUT -o $OUTPUT
package main

import (
	"fmt"
	"math/bits"
	"simd/archsimd"
	"strings"
)

/*!max:re2c*/

/*!re2c
	re2c:api = simple;
	re2c:YYFN = ["lexRec;int", "yyinput;[]byte", "yycursor;uint", "yylimit;uint"];
	re2c:yyshift:conversion = 1; // vector loop shifts `uint` cursor by an `int` offset
	re2c:YYCTYPE = byte;
	re2c:YYFILL = "return -2";
	re2c:YYFILL:naked = 1;

	[a-zA-Z_][a-zA-Z0-9_]* { return int(yycursor) }
	*                      { return -1 }
*/

func main() {
	if !archsimd.X86.AVX2() {
		return
	}

	const runLen = 110 // three 32-byte vectors and a tail
	raw := []byte(strings.Repeat("z", runLen) + "!" + strings.Repeat("\x00", YYMAXFILL))
	if got := lexRec(raw, 0, uint(len(raw))); got != runLen {
		panic(fmt.Sprintf("expected %d, got %d", runLen, got))
	}
}
