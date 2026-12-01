/* debug */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* debug: counters that must not overflow and their reset */
static void tick(unsigned* c) { if (c) (*c)++; }
static int reset(unsigned* c) { if (!c) return -1; *c = 0; return 0; }
static double rate(unsigned a, unsigned b) {
    if (b == 0) return -1.0;
    return (double)a / b;
}
int main(void) {
    unsigned c = 0;
    tick(&c); tick(&c);
    check("count", c == 2);
    check("reset", reset(&c) == 0);
    check("zero", c == 0);
    check("bad", reset(NULL) == -1);
    check("rate", rate(1, 4) == 0.25);
    check("rate_bad", rate(1, 0) < 0.0);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
