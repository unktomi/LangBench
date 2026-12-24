#include <stddef.h>
#include <stdio.h>
#include <string.h>

static int nibble(unsigned char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}
static int unpack(const char *text, unsigned char *out) {
    if (strcmp(text, "_") == 0) return 0;
    const size_t n = strlen(text);
    if (n % 2) return -1;
    for (size_t i = 0; i < n / 2; ++i) {
        int a = nibble((unsigned char)text[2 * i]), b = nibble((unsigned char)text[2 * i + 1]);
        if (a < 0 || b < 0) return -1;
        out[i] = (unsigned char)((a << 4) | b);
    }
    return (int)(n / 2);
}
int main(void) {
    static char x[65537], y[65537];
    static unsigned char left[32768], right[32768];
    while (scanf("%65536s %65536s", x, y) == 2) {
        int m = unpack(x, left), n = unpack(y, right);
        if (m < 0 || n < 0) return 2;
        if (m != n) { puts("rejected"); continue; }
        unsigned score = 0;
        for (int i = 0; i < m; ++i) score += left[i] != right[i];
        printf("%u\n", score);
    }
    return ferror(stdin) ? 1 : 0;
}
