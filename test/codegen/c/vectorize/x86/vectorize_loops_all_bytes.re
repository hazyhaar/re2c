// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops -Wno-unreachable-rules
// Reflexive loop covers all 256 byte values, so the vector loop skips full
// 32-byte blocks until YYLESSTHAN fails and the tail falls back to scalar.
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>

/*!max:re2c*/

/*!rules:re2c:common
    re2c:api:style = free-form;
    re2c:YYCTYPE = uint8_t;
    re2c:YYCURSOR = cur;
    re2c:YYLIMIT = lim;
    re2c:YYFILL = "{ ret = 1; goto done; }";
    re2c:YYFILL:naked = 1;

    "a" [\x00-\xff]* { ret = 2; goto done; }
    *                { ret = -1; goto done; }
*/

__attribute__((target("avx2")))
static int lex_vector(const uint8_t *str, size_t len, size_t *pos) {
    const uint8_t *cur = str, *lim = str + len;
    int ret;
    /*!use:re2c:common
        re2c:vectorize:loops = 1;
    */
done:
    *pos = (size_t)(cur - str);
    return ret;
}

static int lex_scalar(const uint8_t *str, size_t len, size_t *pos) {
    const uint8_t *cur = str, *lim = str + len;
    int ret;
    /*!use:re2c:common
        re2c:vectorize:loops = 0;
    */
done:
    *pos = (size_t)(cur - str);
    return ret;
}

int main(void) {
    if (!__builtin_cpu_supports("avx2")) return 0;

    static const size_t max_len = 200; // sweeps multiple 32-byte vector widths plus all tails
    static const uint8_t step = 37;    // coprime to 256, so byte values do not repeat early
    int failures = 0;

    for (size_t n = 0; n <= max_len; ++n) {
        const size_t len = n + YYMAXFILL; // the loop has no exit bytes, so it covers padding
        uint8_t *str = (uint8_t *)malloc(len);
        if (!str) return 1;
        for (size_t i = 0; i < len; ++i) str[i] = (uint8_t)(i * step);
        str[0] = 'a'; // enter reflexive [\x00-\xff]* loop
        size_t pos_v, pos_s;
        const int ret_v = lex_vector(str, len, &pos_v);
        const int ret_s = lex_scalar(str, len, &pos_s);
        if (ret_v != 1 || ret_s != 1 || pos_v != len || pos_s != len) {
            fprintf(stderr, "mismatch on input of length %u\n", (unsigned)len);
            ++failures;
        }
        free(str);
    }
    return failures == 0 ? 0 : 1;
}
#else
int main(void) { return 0; }
#endif
