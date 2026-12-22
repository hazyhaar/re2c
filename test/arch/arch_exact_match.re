// re2c $INPUT -o $OUTPUT -i --arch x86 --syntax arch_exact_match.inc
#include <stdint.h>

int f_exact_match(const uint8_t *YYCURSOR) {
    /*!re2c
        re2c:yyfill:enable = 0;
        "ab" { return 1; }
        * { return 0; }
    */
}
