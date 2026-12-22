// re2c $INPUT -o $OUTPUT -i --syntax arch_bad_template.inc
/*!re2c
    re2c:yyfill:enable = 0;
    "a" { return 1; }
    * { return 0; }
*/
