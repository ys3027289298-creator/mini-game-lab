/* saveload */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#include <stdio.h>
#include <math.h>
static int failures=0;
static void check(const char*n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

/* saveload: version tag and field migration */
static int compatible(int save_ver, int game_ver) {
    return save_ver <= game_ver ? 1 : 0;
}
/* a field that no longer exists must be dropped, not kept as garbage */
static int migrate(int old_id, int known) {
    if (old_id < 0 || known < 0) return -1;
    return old_id < known ? old_id : -1;
}
int main(void) {
    check("same", compatible(3, 3) == 1);
    check("older", compatible(2, 3) == 1);
    check("future", compatible(4, 3) == 0);
    check("keep", migrate(2, 5) == 2);
    check("drop", migrate(9, 5) == -1);
    check("bad", migrate(-1, 5) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}
