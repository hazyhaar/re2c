// re2c $INPUT -o $OUTPUT -i --arch x86 --api generic --vectorize-loops
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>

/*!max:re2c*/

typedef struct {
    const uint8_t *ptr;
    const uint8_t *end;
    const uint8_t *bak;
} OpaqueStream;

__attribute__((target("sse2")))
static int lex_fn_16(const uint8_t *str, size_t len) {
    OpaqueStream s = {str, str + len, str};

#define YYPEEK()       (*s.ptr)
#define YYPEEK16()     _mm_loadu_si128((const __m128i *)s.ptr)
#define YYSKIP()       (++s.ptr)
#define YYBACKUP()     (s.bak = s.ptr)
#define YYRESTORE()    (s.ptr = s.bak)
#define YYSHIFT(n)     (s.ptr += (n))
#define YYLESSTHAN(n)  ((size_t)(s.end - s.ptr) < (size_t)(n))
#define YYFILL(n)      return -2

    /*!re2c
        re2c:api = generic;
        re2c:api:style = functions;
        re2c:YYCTYPE = uint8_t;
        re2c:YYFILL:naked = 0;
        re2c:vectorize:size = 16;

        [a-zA-Z_][a-zA-Z0-9_]* { return (int)(s.ptr - str); }
        *                      { return -1; }
    */

#undef YYPEEK
#undef YYPEEK16
#undef YYSKIP
#undef YYBACKUP
#undef YYRESTORE
#undef YYSHIFT
#undef YYLESSTHAN
#undef YYFILL
}

__attribute__((target("avx2")))
static int lex_freeform_32(const uint8_t *str, size_t len) {
    OpaqueStream s = {str, str + len, str};

    /*!re2c
        re2c:api = generic;
        re2c:api:style = free-form;
        re2c:api:sigil = "@@";
        re2c:YYCTYPE = uint8_t;
        re2c:YYPEEK = "*s.ptr";
        re2c:YYPEEK32 = "_mm256_loadu_si256((const __m256i *)s.ptr)";
        re2c:YYSKIP = "++s.ptr;";
        re2c:YYBACKUP = "s.bak = s.ptr;";
        re2c:YYRESTORE = "s.ptr = s.bak;";
        re2c:YYSHIFT = "s.ptr += @@;";
        re2c:YYLESSTHAN = "(size_t)(s.end - s.ptr) < (size_t)(@@)";
        re2c:YYFILL = "return -2;";
        re2c:YYFILL:naked = 1;
        re2c:vectorize:size = 32;

        [a-zA-Z_][a-zA-Z0-9_]* { return (int)(s.ptr - str); }
        *                      { return -1; }
    */
}

int main(void) {
    if (!__builtin_cpu_supports("avx2")) return 0;

    static const size_t max_len = 160;
    const size_t cap = max_len + 1 + YYMAXFILL;
    uint8_t *buf = (uint8_t *)malloc(cap);
    if (!buf) return 1;

    for (size_t n = 0; n <= max_len; ++n) {
        memset(buf, 'a', n);
        buf[n] = '!';
        memset(buf + n + 1, 0, YYMAXFILL);
        int want = n == 0 ? -1 : (int)n;
        assert(lex_fn_16(buf, n + 1 + YYMAXFILL) == want);
        assert(lex_freeform_32(buf, n + 1 + YYMAXFILL) == want);
    }
    free(buf);
    return 0;
}
#else
int main(void) { return 0; }
#endif
