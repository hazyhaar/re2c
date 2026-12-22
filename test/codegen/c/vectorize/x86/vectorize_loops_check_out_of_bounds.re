// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops
// Check scalar/vector parity on heap buffers that have exactly YYMAXFILL bytes of
// padding, so that AddressSanitizer catches any vector load past the padding.
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>

/*!max:re2c*/

#define VECSIZE 32

// Lexer status: token kinds (T_END, T_RUN, T_OTHER) and a YYFILL error (E_FILL).
enum { T_END = 0, T_RUN = 1, T_OTHER = 2, E_FILL = -1 };

/*!rules:re2c:common
    re2c:api:style = free-form;
    re2c:YYCTYPE = uint8_t;
    re2c:YYCURSOR = cur;
    re2c:YYLIMIT = lim;
    re2c:YYFILL = "{ ret = E_FILL; goto done; }";
    re2c:YYFILL:naked = 1;

    [^\x00"\x7F-\x9F\xFF]+ { ret = T_RUN; goto done; }
    [\x00]                 { ret = T_END; goto done; }
    *                      { ret = T_OTHER; goto done; }
*/

__attribute__((target("avx2")))
static int lex_vector(const uint8_t *str, const uint8_t *lim, const uint8_t **pos) {
    const uint8_t *cur = str;
    int ret;
    /*!use:re2c:common
        re2c:vectorize:loops = 1;
    */
done:
    *pos = cur;
    return ret;
}

static int lex_scalar(const uint8_t *str, const uint8_t *lim, const uint8_t **pos) {
    const uint8_t *cur = str;
    int ret;
    /*!use:re2c:common
        re2c:vectorize:loops = 0;
    */
done:
    *pos = cur;
    return ret;
}

// Count state transitions visited in debug mode to verify that vector loops skip characters.
static unsigned steps;

#define YYDEBUG(state, c) ++steps

__attribute__((target("avx2")))
static int lex_vector_debug(const uint8_t *str, const uint8_t *lim, const uint8_t **pos) {
    const uint8_t *cur = str;
    int ret;
    /*!use:re2c:common
        re2c:vectorize:loops = 1;
        re2c:debug-output = 1;
    */
done:
    *pos = cur;
    return ret;
}

typedef int (*lexer_t)(const uint8_t *, const uint8_t *, const uint8_t **);

// Lex the whole input and compare the returned tokens with the expected ones.
static int test(const char *name, lexer_t lex, const uint8_t *str, size_t len,
        const int *kinds, const size_t *ends, int ntoks) {
    const uint8_t *lim = str + len, *cur = str;
    for (int i = 0;; ++i) {
        const uint8_t *pos;
        const int ret = lex(cur, lim, &pos);
        if (i == ntoks || ret != kinds[i] || (size_t)(pos - str) != ends[i]) {
            fprintf(stderr, "%s lexer: token %d mismatch at %u\n",
                name, i, (unsigned)(pos - str));
            return 1;
        }
        if (ret == T_END) return i + 1 == ntoks ? 0 : 1;
        cur = pos;
    }
}

int main(void) {
    if (!__builtin_cpu_supports("avx2")) return 0;

    static const uint8_t runs[] = {'a', 0x01, 0x7E, 0xA0, 0xFE};
    static const uint8_t exits[] = {0x00, '"', 0x7F, 0x80, 0x9F, 0xFF};
    int failures = 0;

    for (size_t r = 0; r < sizeof(runs); ++r) {
        for (size_t e = 0; e < sizeof(exits); ++e) {
            for (size_t n = 0; n <= 100; ++n) {
                const size_t len = n + 3 + YYMAXFILL;
                uint8_t *str = (uint8_t *)malloc(len);
                if (!str) return 1;
                memset(str, 0, len);              // zero YYMAXFILL padding
                memset(str, runs[r], n);          // T_RUN prefix of length n
                str[n] = exits[e];                // T_OTHER (or T_END if 0x00) exit byte
                str[n + 1] = runs[r];             // 1-byte T_RUN after exit
                str[n + 2] = exits[e];            // trailing exit byte

                int kinds[5], ntoks = 0;
                size_t ends[5];
                if (n > 0) { kinds[ntoks] = T_RUN; ends[ntoks++] = n; }
                if (exits[e] == 0x00) {
                    kinds[ntoks] = T_END; ends[ntoks++] = n + 1;
                } else {
                    kinds[ntoks] = T_OTHER; ends[ntoks++] = n + 1; // first exit byte
                    kinds[ntoks] = T_RUN;   ends[ntoks++] = n + 2; // 1-byte T_RUN
                    kinds[ntoks] = T_OTHER; ends[ntoks++] = n + 3; // second exit byte
                    kinds[ntoks] = T_END;   ends[ntoks++] = n + 4; // sentinel terminator
                }

                failures += test("vector", lex_vector, str, len, kinds, ends, ntoks);
                failures += test("scalar", lex_scalar, str, len, kinds, ends, ntoks);
                failures += test("debug vector", lex_vector_debug, str, len, kinds, ends, ntoks);

                if (n > 0) {
                    const uint8_t *pos;
                    steps = 0;
                    lex_vector_debug(str, str + len, &pos);
                    // Scalar code handles only the tail (at most two states per byte).
                    if (steps > 2 * (VECSIZE + YYMAXFILL)) {
                        fprintf(stderr, "visited %u states on length %u\n", steps, (unsigned)n);
                        ++failures;
                    }
                }
                free(str);
            }
        }
    }

    // Same buffer layout, but the exit byte can be at any position in a run of T_RUN bytes, so it
    // is found both by the vector loop and by the scalar code that handles the tail.
    static const lexer_t lexers[] = {lex_vector, lex_scalar, lex_vector_debug};
    for (size_t n = 0; n <= 200; ++n) { // enough for a few 32-byte vectors and all tail lengths
        const size_t len = n + YYMAXFILL;
        uint8_t *buf = (uint8_t *)malloc(len);
        if (!buf) return 1;
        for (size_t e = 0; e < sizeof(exits); ++e) {
            for (size_t p = 0; p <= n; ++p) {
                memset(buf, 'a', n);
                memset(buf + n, 0, YYMAXFILL);
                if (p < n) buf[p] = exits[e]; // otherwise T_RUN ends at the padding
                const int want = p > 0 ? T_RUN : buf[0] == 0 ? T_END : T_OTHER;
                const size_t end = p > 0 ? p : 1;
                for (size_t l = 0; l < sizeof(lexers) / sizeof(lexers[0]); ++l) {
                    const uint8_t *pos;
                    const int ret = lexers[l](buf, buf + len, &pos);
                    if (ret != want || (size_t)(pos - buf) != end) {
                        fprintf(stderr, "boundary mismatch: n=%u p=%u exit=%u\n",
                            (unsigned)n, (unsigned)p, exits[e]);
                        ++failures;
                    }
                }
            }
        }
        free(buf);
    }

    return failures == 0 ? 0 : 1;
}
#else
int main(void) { return 0; }
#endif
