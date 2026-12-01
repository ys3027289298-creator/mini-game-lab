/* gamesave */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* gamesave: atomic write via a temp file and rename */
static int needs_temp(int wrote, int expected) {
    return wrote == expected ? 0 : 1;
}
/* a corrupt slot should fall back to the previous one */
static int fallback(int corrupt, int slots) {
    if (slots <= 0) return -1;
    if (!corrupt) return 0;
    return slots - 1;
}
int main(void) {
    check("ok", needs_temp(100, 100) == 0);
    check("short", needs_temp(99, 100) == 1);
    check("fb", fallback(1, 3) == 2);
    check("no_fb", fallback(0, 3) == 0);
    check("bad", fallback(1, 0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
