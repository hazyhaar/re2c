// re2c $INPUT -o $OUTPUT -i --recursive-functions --arch x86 --vectorize-loops
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>

/*!max:re2c*/

typedef struct {
    const uint8_t *str;
    const uint8_t *cur;
    const uint8_t *lim;
    const uint8_t *mar;
} Input;

#if defined(__clang__)
#pragma clang attribute push (__attribute__((target("avx2"))), apply_to=function)
#elif defined(__GNUC__)
#pragma GCC push_options
#pragma GCC target("avx2")
#endif
/*!re2c
    re2c:api:style = free-form;
    re2c:define:YYFN     = ["lex_rec;static int", "in;Input*"];
    re2c:define:YYCTYPE  = "uint8_t";
    re2c:define:YYCURSOR = "in->cur";
    re2c:define:YYLIMIT  = "in->lim";
    re2c:define:YYMARKER = "in->mar";
    re2c:define:YYFILL   = "return -2;";

    [a-zA-Z_][a-zA-Z0-9_]* { return (int)(in->cur - in->str); }
    *                      { return -1; }
*/
#if defined(__clang__)
#pragma clang attribute pop
#elif defined(__GNUC__)
#pragma GCC pop_options
#endif

int main(void) {
    if (!__builtin_cpu_supports("avx2")) return 0;

    static const size_t run_len = 110; // three 32-byte vectors and a tail
    uint8_t *buf = (uint8_t *)malloc(run_len + 1 + YYMAXFILL);
    if (!buf) return 1;
    memset(buf, 'z', run_len);
    buf[run_len] = '!';
    memset(buf + run_len + 1, 0, YYMAXFILL);

    Input in = {buf, buf, buf + run_len + 1 + YYMAXFILL, buf};
    assert(lex_rec(&in) == (int)run_len);
    free(buf);
    return 0;
}
#else
int main(void) { return 0; }
#endif
