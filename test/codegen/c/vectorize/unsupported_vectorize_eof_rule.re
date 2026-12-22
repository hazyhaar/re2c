// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops
/*!re2c
    re2c:yyfill:enable = 1;
    re2c:eof = 0;
    [a]+ { return 1; }
    $    { return 0; }
    *    { return -1; }
*/
