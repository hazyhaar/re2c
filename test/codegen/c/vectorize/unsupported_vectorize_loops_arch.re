// re2c $INPUT -o $OUTPUT -i --vectorize-loops
/*!re2c
    re2c:yyfill:enable = 1;
    [a]+ { return 1; }
    *    { return 0; }
*/
