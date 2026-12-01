/* camerarig */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* camerarig: follow with damping and a dead zone */
static double follow(double cur, double target, double rate, double dt) {
    if (rate <= 0.0 || dt < 0.0) return -1.0;
    return cur + (target - cur) * (1.0 - exp(-rate*dt));
}
/* no movement while the target stays inside the dead zone */
static int in_deadzone(double delta, double zone) {
    if (zone < 0.0) return -1;
    return fabs(delta) <= zone ? 1 : 0;
}
int main(void) {
    check("moves", follow(0.0, 1.0, 1.0, 1.0) > 0.5);
    check("closer", follow(0.0, 1.0, 10.0, 1.0) > follow(0.0, 1.0, 1.0, 1.0));
    check("f_bad", follow(0.0, 1.0, 0.0, 1.0) < 0.0);
    check("inside", in_deadzone(0.05, 0.1) == 1);
    check("outside", in_deadzone(0.5, 0.1) == 0);
    check("d_bad", in_deadzone(0.0, -1.0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
