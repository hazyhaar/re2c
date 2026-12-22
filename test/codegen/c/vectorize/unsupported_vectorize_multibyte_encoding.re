// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops --utf32
/*!re2c
    [a]+ { return 1; }
    *    { return 0; }
*/
