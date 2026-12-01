/* progression */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* progression: xp curve and level thresholds */
static double xp_for(int level, double base, double growth) {
    if (level <= 0 || base <= 0.0 || growth < 1.0) return -1.0;
    return base * pow(growth, level - 1);
}
static int level_of(double xp, double base, double growth) {
    if (xp < 0.0 || base <= 0.0 || growth < 1.0) return -1;
    int l = 0; double need = base;
    while (xp >= need && l < 1000) { xp -= need; need *= growth; l++; }
    return l;
}
int main(void) {
    check("l1", xp_for(1, 100.0, 1.5) == 100.0);
    check("l2", xp_for(2, 100.0, 1.5) == 150.0);
    check("bad", xp_for(0, 100.0, 1.5) < 0.0);
    check("level", level_of(100.0, 100.0, 1.5) == 1);
    check("level2", level_of(250.0, 100.0, 1.5) == 2);
    check("l_bad", level_of(-1.0, 100.0, 1.5) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
