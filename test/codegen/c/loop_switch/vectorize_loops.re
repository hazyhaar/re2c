// re2c $INPUT -o $OUTPUT -i --loop-switch -f --arch x86 --vectorize-loops
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>

/*!max:re2c*/

typedef struct {
    const uint8_t *yycursor;
    const uint8_t *yylimit;
    const uint8_t *yymarker;
    uint8_t yych;
    int yystate;
} LexState;

__attribute__((target("avx2")))
static int lex_storable(LexState *st) {
    /*!re2c
        re2c:api = record;
        re2c:yyrecord = st;
        re2c:YYCTYPE = uint8_t;
        re2c:yych = "st->yych";
        re2c:YYFILL = "return -2;";
        re2c:YYFILL:naked = 1;

        [a-zA-Z_][a-zA-Z0-9_]* ";" { return 1; }
        *                          { return -1; }
    */
}

int main(void) {
    if (!__builtin_cpu_supports("avx2")) return 0;

    static const size_t run_len = 80; // two 32-byte vectors and a tail
    uint8_t *buf = (uint8_t *)malloc(run_len + 1 + YYMAXFILL);
    if (!buf) return 1;
    memset(buf, 'x', run_len);
    buf[run_len] = ';';
    memset(buf + run_len + 1, 0, YYMAXFILL);

    LexState st = {buf, buf + run_len / 2, buf, 0, -1}; // forces YYFILL in the middle of the run
    assert(lex_storable(&st) == -2);
    st.yylimit = buf + run_len + 1 + YYMAXFILL;
    assert(lex_storable(&st) == 1);
    assert((size_t)(st.yycursor - buf) == run_len + 1);
    free(buf);
    return 0;
}
#else
int main(void) { return 0; }
#endif
