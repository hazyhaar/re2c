// re2c $INPUT -o $OUTPUT -i -g --arch x86 --vectorize-loops
// Computed gotos dispatch falls back to switch on vectorized reflexive states.
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>

/*!max:re2c*/

__attribute__((target("avx2")))
static int lex_cgoto(const uint8_t *str, size_t len) {
    const uint8_t *YYCURSOR = str;
    const uint8_t *YYLIMIT = str + len;
    /*!re2c
        re2c:YYCTYPE = uint8_t;
        re2c:YYFILL = "return -2;";
        re2c:YYFILL:naked = 1;

        [acegikmo]+ { return (int)(YYCURSOR - str); }
        "b"         { return 100; }
        "d"         { return 101; }
        "f"         { return 102; }
        "h"         { return 103; }
        "j"         { return 104; }
        "l"         { return 105; }
        "n"         { return 106; }
        "p"         { return 107; }
        "q"         { return 108; }
        "r"         { return 109; }
        *         { return -1; }
    */
}

int main(void) {
    if (!__builtin_cpu_supports("avx2")) return 0;

    static const size_t run_len = 80; // two 32-byte vectors and a tail
    uint8_t *buf = (uint8_t *)malloc(run_len + 1 + YYMAXFILL);
    if (!buf) return 1;
    memset(buf, 'a', run_len);
    buf[run_len] = '!';
    memset(buf + run_len + 1, 0, YYMAXFILL);

    assert(lex_cgoto(buf, run_len + 1 + YYMAXFILL) == (int)run_len);
    free(buf);
    return 0;
}
#else
int main(void) { return 0; }
#endif
