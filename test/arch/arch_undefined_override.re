//go:generate re2go $INPUT -o $OUTPUT -i --api simple --syntax arch_undefined_override.inc --arch x86
package main

func f_blocked_restore(yyinput []byte) int {
	yycursor, yymarker := 0, 0
	/*!re2c
		re2c:YYCTYPE = byte;
		re2c:yyfill:enable = 0;
		"abc" { return 1 }
		*     { return 0 }
	*/
}
