// re2c $INPUT -o $OUTPUT -i --arch x86 --vectorize-loops
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>

/*!max:re2c*/
static const size_t SIZE = 4096;

typedef struct {
    const uint8_t *data;
    size_t len, pos;
    uint8_t *buf, *lim, *cur, *mar, *tok;
    /*!stags:re2c format = "uint8_t *@@;\n"; */
    int eof;
} input_t;

static void init_input_mem(input_t *in, const char *data, size_t len) {
    in->data = (const uint8_t *)data;
    in->len = len;
    in->pos = 0;
    in->buf = (uint8_t *)malloc(SIZE + YYMAXFILL);
    in->lim = in->buf + SIZE;
    in->cur = in->lim;
    in->mar = in->lim;
    in->tok = in->lim;
    /*!stags:re2c format = "in->@@ = 0;\n"; */
    in->eof = 0;
}

static void free_input(input_t *in) {
    free(in->buf);
}

static int fill(input_t *in, size_t need) {
    if (in->eof) return 1;

    const size_t free = (size_t)(in->tok - in->buf);
    if (free < need) return 2;

    memmove(in->buf, in->tok, (size_t)(in->lim - in->tok));
    in->lim -= free;
    in->cur -= free;
    in->mar -= free;
    in->tok -= free;
    /*!stags:re2c format = "if (in->@@) in->@@ -= free;\n"; */

    size_t n = free;
    if (n > in->len - in->pos) n = in->len - in->pos;
    memcpy(in->lim, in->data + in->pos, n);
    in->pos += n;
    in->lim += n;
    if (in->lim < in->buf + SIZE) {
        in->eof = 1;
        memset(in->lim, 0, YYMAXFILL);
        in->lim += YYMAXFILL;
    }
    return 0;
}

__attribute__((target("avx2")))
static int lex(input_t *in, long *count, long *total) {
    const uint8_t
        *s1, *u1, *h1, *h3, *h5, *r1, *p1, *p3, *q1, *f1,
        *s2, *u2, *h2, *h4, *h6, *r2, *p2, *p4, *q2, *f2;
    long c = 0, t = 0;
loop:
    in->tok = in->cur;
/*!re2c
    re2c:define:YYCTYPE = uint8_t;
    re2c:define:YYCURSOR = in->cur;
    re2c:define:YYMARKER = in->mar;
    re2c:define:YYLIMIT = in->lim;
    re2c:define:YYFILL = "if (fill(in, @@) != 0) return 2;";
    re2c:define:YYFILL:naked = 1;
    re2c:flags:tags = 1;
    re2c:tags:expression = "in->@@";

    end = "\x00";
    eol = "\n";

    alpha       = [a-zA-Z];
    digit       = [0-9];
    hexdigit    = [0-9a-fA-F];
    unreserved  = alpha | digit | [-._~];
    pct_encoded = "%" hexdigit{2};
    sub_delims  = [!$&'()*+,;=];
    pchar       = unreserved | pct_encoded | sub_delims | [:@];

    scheme = @s1 alpha (alpha | digit | [-+.])* @s2;
    userinfo = @u1 (unreserved | pct_encoded | sub_delims | ":")* @u2;
    dec_octet
        = digit
        | [\x31-\x39] digit
        | "1" digit{2}
        | "2" [\x30-\x34] digit
        | "25" [\x30-\x35];
    ipv4address = dec_octet "." dec_octet "." dec_octet "." dec_octet;
    h16         = hexdigit{1,4};
    ls32        = h16 ":" h16 | ipv4address;
    ipv6address
        =                            (h16 ":"){6} ls32
        |                       "::" (h16 ":"){5} ls32
        | (               h16)? "::" (h16 ":"){4} ls32
        | ((h16 ":"){0,1} h16)? "::" (h16 ":"){3} ls32
        | ((h16 ":"){0,2} h16)? "::" (h16 ":"){2} ls32
        | ((h16 ":"){0,3} h16)? "::"  h16 ":"     ls32
        | ((h16 ":"){0,4} h16)? "::"              ls32
        | ((h16 ":"){0,5} h16)? "::"              h16
        | ((h16 ":"){0,6} h16)? "::";
    ipvfuture   = "v" hexdigit+ "." (unreserved | sub_delims | ":" )+;
    ip_literal  = "[" ( ipv6address | ipvfuture ) "]";
    reg_name    = (unreserved | pct_encoded | sub_delims)*;
    host
        = @h1 ip_literal  @h2
        | @h3 ipv4address @h4
        | @h5 reg_name    @h6;
    port      = @r1 digit* @r2;
    authority = (userinfo "@")? host (":" port)?;
    path_abempty  = ("/" pchar*)*;
    path_absolute = "/" (pchar+ ("/" pchar*)*)?;
    path_rootless = pchar+ ("/" pchar*)*;
    path_empty    = "";
    hier_part
        = "//" authority @p1 path_abempty @p2
        | @p3 (path_absolute | path_rootless | path_empty) @p4;
    query    = @q1 (pchar | [/?])* @q2;
    fragment = @f1 (pchar | [/?])* @f2;
    uri = scheme ":" hier_part ("?" query)? ("#" fragment)?;

    *   { return 1; }
    end { *count = c; *total = t; return 0; }
    eol { goto loop; }
    uri {
        c += 1;
        t += (s2 - s1) + (u2 - u1) + (h2 - h1) + (h4 - h3)
            + (h6 - h5) + (r2 - r1) + (p2 - p1) + (p4 - p3)
            + (q2 - q1) + (f2 - f1);
        goto loop;
    }
*/
}

int main(void) {
    if (!__builtin_cpu_supports("avx2")) return 0;

    static const char sample[] =
        "https://user:pass@example.com:8080/aaaaaaaaaabbbbbbbbbbccccccccccdddddddddd"
        "?key=valueeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee#fraggggggggggggggggggggggggg\n"
        "http://[2001:db8::1]/path/to/resourceeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee\n";
    long count = 0, total = 0;
    input_t in;
    init_input_mem(&in, sample, sizeof(sample) - 1);
    assert(lex(&in, &count, &total) == 0);
    assert(count == 2);
    assert(total == 217); // total length of all submatches
    free_input(&in);
    return 0;
}
#else
int main(void) { return 0; }
#endif
