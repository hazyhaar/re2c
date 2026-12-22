// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops
/*!re2c
    re2c:yyfill:enable = 0;
    [a]+ { return 1; }
    *    { return 0; }
*/
