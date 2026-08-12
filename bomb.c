#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef BOMB_CAP_BYTES
#define CAP BOMB_CAP_BYTES
#else
#define CAP UINT64_C(0xFFFFFFFFFFFFFFFF)
#endif

int main(void) {
    size_t chunk = 1024 * 1024;
    unsigned char *buf = (unsigned char *)malloc(chunk);
    uint64_t size = 1024, total = 0;
    uint64_t n = 0;
    char name[64];

    if (!buf) {
        fprintf(stderr, "no memory\n");
        return 1;
    }
    memset(buf, 0, chunk);

    while (size <= CAP) {
        snprintf(name, sizeof name, "bomb_%llu.dat", (unsigned long long)n++);
        FILE *f = fopen(name, "wb");
        if (!f) {
            fprintf(stderr, "disk full: %s\n", name);
            break;
        }
        {
            uint64_t left = size;
            while (left > 0) {
                size_t w = (left > chunk) ? chunk : (size_t)left;
                if (fwrite(buf, 1, w, f) != w) {
                    fprintf(stderr, "write error\n");
                    break;
                }
                left -= w;
            }
        }
        fclose(f);
        total += size;
        size *= 2;
    }

    printf("total data written: %llu bytes\n", (unsigned long long)total);
    free(buf);
    return 0;
}