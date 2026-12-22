// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops --bit-vectors
// Each reflexive loop emits one vector block when bitmap dispatch is enabled.
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>

/*!max:re2c*/

__attribute__((target("avx2")))
static int lex(const uint8_t *input, size_t len) {
    const uint8_t *yycursor = input;
    const uint8_t *yylimit = input + len;
    const uint8_t *yymarker = input;
/*!re2c
    re2c:YYCTYPE = uint8_t;
    re2c:YYCURSOR = yycursor;
    re2c:YYLIMIT = yylimit;
    re2c:YYMARKER = yymarker;
    re2c:YYFILL = "return -2;";
    re2c:YYFILL:naked = 1;
    [a-zA-Z]+[0-9]+ { return *yycursor == ';' ? 0 : 1; }
    *               { return 2; }
*/
}

int main(void) {
    if (!__builtin_cpu_supports("avx2")) return 0;

    static const size_t run_len = 40; // one 32-byte vector and a tail
    const size_t len = 2 * run_len + 1;
    uint8_t *buf = (uint8_t *)malloc(len + YYMAXFILL);
    if (!buf) return 1;
    memset(buf, 'A', run_len);
    memset(buf + run_len, '1', run_len);
    buf[2 * run_len] = ';';
    memset(buf + len, 0, YYMAXFILL);

    const int ret = lex(buf, len + YYMAXFILL);
    free(buf);
    return ret;
}
#else
int main(void) { return 0; }
#endif
