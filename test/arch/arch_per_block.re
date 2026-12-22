// re2c $INPUT -o $OUTPUT -i --syntax arch_per_block.inc
#include <stdint.h>

int f_default(const uint8_t *YYCURSOR) {
    /*!re2c
        re2c:yyfill:enable = 0;
        "ab" { return 1; }
        * { return 0; }
    */
}

int f_x86(const uint8_t *YYCURSOR) {
    /*!re2c
        re2c:yyfill:enable = 0;
        re2c:arch = x86;
        "ab" { return 2; }
        * { return 0; }
    */
}

int f_reset(const uint8_t *YYCURSOR) {
    /*!re2c
        re2c:yyfill:enable = 0;
        re2c:arch = none;
        "ab" { return 3; }
        * { return 0; }
    */
}

/*!rules:re2c:r
    "ab" { return 4; }
    * { return 0; }
*/

int f_use_x86(const uint8_t *YYCURSOR) {
    /*!use:re2c:r
        re2c:yyfill:enable = 0;
        re2c:arch = x86;
    */
}

int f_use_default(const uint8_t *YYCURSOR) {
    /*!use:re2c:r
        re2c:yyfill:enable = 0;
    */
}
