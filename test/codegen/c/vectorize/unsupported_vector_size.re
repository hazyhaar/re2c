// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops --vectorize-size 64
/*!re2c
    [a]+ { return 1; }
    *    { return 0; }
*/
