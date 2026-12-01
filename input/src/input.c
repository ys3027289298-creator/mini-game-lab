/* input */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* input: buffer presses between frames so nothing is lost */
static int consume(int* buf, int* n) {
    if (!buf || !n || *n < 0) return -1;
    int c = *n; *n = 0;
    return c;
}
/* an action fires once per press, not while held */
static int edge(int prev, int now) { return (!prev && now) ? 1 : 0; }
int main(void) {
    int buf = 5, n = 3;
    check("take", consume(&buf, &n) == 3);
    check("cleared", n == 0);
    check("empty", consume(&buf, &n) == 0);
    check("bad", consume(NULL, &n) == -1);
    check("rising", edge(0, 1) == 1);
    check("held", edge(1, 1) == 0);
    check("falling", edge(1, 0) == 0);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
