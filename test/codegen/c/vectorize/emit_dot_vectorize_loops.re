// re2c $INPUT -o $OUTPUT -D --arch x86 --vectorize-loops
/*!re2c
    [a]+ { return 1; }
    *    { return 0; }
*/
