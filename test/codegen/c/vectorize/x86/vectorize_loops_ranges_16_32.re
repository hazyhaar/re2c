// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops
// Exhaustive 256-byte check across all signed-bias range shapes in widths 16 and 32.
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>

/*!max:re2c*/

/*!re2c
    re2c:YYCTYPE = uint8_t;
    re2c:YYFILL = "return -2;";
    re2c:YYFILL:naked = 1;
*/

// 1. singleton ['x', 'x']
static int lex_singleton_sc(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 0;
        [^x]+ { return (int)(YYCURSOR - s); }
        *     { return -1; }
    */
}
__attribute__((target("sse2")))
static int lex_singleton_v16(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 16;
        [^x]+ { return (int)(YYCURSOR - s); }
        *     { return -1; }
    */
}
__attribute__((target("avx2")))
static int lex_singleton_v32(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 32;
        [^x]+ { return (int)(YYCURSOR - s); }
        *     { return -1; }
    */
}

// 2. [0, 127]
static int lex_0_127_sc(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 0;
        [\x80-\xff]+ { return (int)(YYCURSOR - s); }
        *            { return -1; }
    */
}
__attribute__((target("sse2")))
static int lex_0_127_v16(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 16;
        [\x80-\xff]+ { return (int)(YYCURSOR - s); }
        *            { return -1; }
    */
}
__attribute__((target("avx2")))
static int lex_0_127_v32(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 32;
        [\x80-\xff]+ { return (int)(YYCURSOR - s); }
        *            { return -1; }
    */
}

// 3. [lo, 127] with lo > 0
static int lex_lo_127_sc(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 0;
        [\x00-\x1f\x80-\xff]+ { return (int)(YYCURSOR - s); }
        *                     { return -1; }
    */
}
__attribute__((target("sse2")))
static int lex_lo_127_v16(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 16;
        [\x00-\x1f\x80-\xff]+ { return (int)(YYCURSOR - s); }
        *                     { return -1; }
    */
}
__attribute__((target("avx2")))
static int lex_lo_127_v32(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 32;
        [\x00-\x1f\x80-\xff]+ { return (int)(YYCURSOR - s); }
        *                     { return -1; }
    */
}

// 4. [128, 255]
static int lex_128_255_sc(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 0;
        [\x00-\x7f]+ { return (int)(YYCURSOR - s); }
        *            { return -1; }
    */
}
__attribute__((target("sse2")))
static int lex_128_255_v16(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 16;
        [\x00-\x7f]+ { return (int)(YYCURSOR - s); }
        *            { return -1; }
    */
}
__attribute__((target("avx2")))
static int lex_128_255_v32(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 32;
        [\x00-\x7f]+ { return (int)(YYCURSOR - s); }
        *            { return -1; }
    */
}

// 5. [128, hi] with hi < 255
static int lex_128_hi_sc(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 0;
        [\x00-\x7f\xc0-\xff]+ { return (int)(YYCURSOR - s); }
        *                     { return -1; }
    */
}
__attribute__((target("sse2")))
static int lex_128_hi_v16(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 16;
        [\x00-\x7f\xc0-\xff]+ { return (int)(YYCURSOR - s); }
        *                     { return -1; }
    */
}
__attribute__((target("avx2")))
static int lex_128_hi_v32(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 32;
        [\x00-\x7f\xc0-\xff]+ { return (int)(YYCURSOR - s); }
        *                     { return -1; }
    */
}

// 6. interior [lo, hi] < 128
static int lex_interior_sc(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 0;
        [^a-z]+ { return (int)(YYCURSOR - s); }
        *       { return -1; }
    */
}
__attribute__((target("sse2")))
static int lex_interior_v16(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 16;
        [^a-z]+ { return (int)(YYCURSOR - s); }
        *       { return -1; }
    */
}
__attribute__((target("avx2")))
static int lex_interior_v32(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 32;
        [^a-z]+ { return (int)(YYCURSOR - s); }
        *       { return -1; }
    */
}

// 7. cross-0x80 [lo, hi]
static int lex_cross80_sc(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 0;
        [^\x60-\x9f]+ { return (int)(YYCURSOR - s); }
        *             { return -1; }
    */
}
__attribute__((target("sse2")))
static int lex_cross80_v16(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 16;
        [^\x60-\x9f]+ { return (int)(YYCURSOR - s); }
        *             { return -1; }
    */
}
__attribute__((target("avx2")))
static int lex_cross80_v32(const uint8_t *s, size_t n) {
    const uint8_t *YYCURSOR = s, *YYLIMIT = s + n;
    /*!local:re2c
        re2c:vectorize:loops = 1;
        re2c:vectorize:size = 32;
        [^\x60-\x9f]+ { return (int)(YYCURSOR - s); }
        *             { return -1; }
    */
}

typedef int (*range_fn_t)(const uint8_t *, size_t);

int main(void) {
    if (!__builtin_cpu_supports("avx2")) return 0;

    static const size_t max_pos = 70; // > 2 * 32-byte vectors to cover every lane offset
    struct {
        uint8_t fill_in;              // byte inside the reflexive class
        uint8_t pad_exit;             // padding byte in the exit class
        range_fn_t sc, v16, v32;      // scalar, 16-byte SSE2, and 32-byte AVX2 lexers
    } cases[7] = {
        {'a', 'x',  lex_singleton_sc, lex_singleton_v16, lex_singleton_v32},
        {0x80, 'A', lex_0_127_sc,     lex_0_127_v16,     lex_0_127_v32},
        {0x10, 'A', lex_lo_127_sc,    lex_lo_127_v16,    lex_lo_127_v32},
        {'A', 0x80, lex_128_255_sc,   lex_128_255_v16,   lex_128_255_v32},
        {'A', 0x90, lex_128_hi_sc,    lex_128_hi_v16,    lex_128_hi_v32},
        {'A', 'm',  lex_interior_sc,  lex_interior_v16,  lex_interior_v32},
        {'A', 0x80, lex_cross80_sc,   lex_cross80_v16,   lex_cross80_v32},
    };

    static const size_t vec_size = 32; // bytes after the tested one, so that vector loop reaches it
    uint8_t *buf = (uint8_t *)malloc(max_pos + 1 + vec_size + YYMAXFILL);
    if (!buf) return 1;

    for (int c = 0; c < 7; ++c) {
        for (size_t pos = 0; pos <= max_pos; ++pos) {
            for (int b = 0; b < 256; ++b) {
                memset(buf, cases[c].fill_in, pos);
                buf[pos] = (uint8_t)b;
                memset(buf + pos + 1, cases[c].pad_exit, vec_size + YYMAXFILL);
                size_t total = pos + 1 + vec_size + YYMAXFILL;
                int want = cases[c].sc(buf, total);
                int g16 = cases[c].v16(buf, total);
                int g32 = cases[c].v32(buf, total);
                assert(g16 == want);
                assert(g32 == want);
            }
        }
    }
    free(buf);
    return 0;
}
#else
int main(void) { return 0; }
#endif
