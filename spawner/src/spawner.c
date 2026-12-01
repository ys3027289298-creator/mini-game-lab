
/* spawner: wave spawner with per-wave budget, deterministic RNG and
   per-kind quotas. */
#include <stdio.h>
#include <string.h>

#define MAX_WAVES 8
#define MAX_KINDS 4
#define MAX_ALIVE 256

typedef struct {
    unsigned long long state;
} Rng;

static unsigned int rng_next(Rng* r) {
    r->state = r->state * 6364136223846793005ULL + 1442695040888963407ULL;
    return (unsigned int)(r->state >> 33);
}

typedef struct {
    int kinds;
    int quota[MAX_KINDS];
    int count[MAX_KINDS];
    int budget;
    int spent;
    int alive;
    int refused;
} Spawner;

static void spawner_init(Spawner* s, unsigned long long seed) {
    memset(s, 0, sizeof(*s));
    s->kinds = 3;
    (void)seed;
}

static int spawn_kind(Spawner* s, int kind, Rng* r) {
    if (kind < 0 || kind >= s->kinds) return -1;
    if (s->count[kind] >= s->quota[kind]) { s->refused++; return -1; }
    if (s->alive >= MAX_ALIVE) { s->refused++; return -1; }
    if (s->spent + 1 > s->budget) { s->refused++; return -1; }
    s->count[kind]++;
    s->spent++;
    s->alive++;
    (void)rng_next(r);
    return 0;
}

static int spawn_wave(Spawner* s, int wave, Rng* r) {
    int total = 0;
    for (int i = 0; i < s->kinds; i++) {
        int want = s->quota[i] - s->count[i];
        if (want < 0) want = 0;
        for (int k = 0; k < want; k++) {
            if (spawn_kind(s, i, r) == 0) total++;
        }
    }
    (void)wave;
    return total;
}

static int failures = 0;
static void check(const char* name, int ok) {
    printf("%s=%d\n", name, ok ? 1 : 0);
    if (!ok) failures++;
}

int main(void) {
    Rng a = { 12345ULL }, b = { 12345ULL };
    check("rng_deterministic", rng_next(&a) == rng_next(&b));

    Spawner s;
    spawner_init(&s, 7);
    s.budget = 5;
    s.quota[0] = 3; s.quota[1] = 3; s.quota[2] = 3;
    int n = spawn_wave(&s, 0, &a);
    check("budget_respected", s.spent == 5 && n == 5);
    check("refused_recorded", s.refused == 4);
    check("alive_matches", s.alive == 5);

    Spawner t;
    spawner_init(&t, 7);
    t.budget = 100;
    t.quota[0] = 2; t.quota[1] = 2; t.quota[2] = 2;
    check("wave_full", spawn_wave(&t, 0, &b) == 6);
    check("second_wave_empty", spawn_wave(&t, 1, &b) == 0);

    check("bad_kind", spawn_kind(&t, 9, &b) == -1);

    Spawner u;
    spawner_init(&u, 1);
    u.budget = 1000;
    u.quota[0] = MAX_ALIVE;
    u.quota[1] = 0; u.quota[2] = 0;
    spawn_wave(&u, 0, &b);
    check("alive_cap", u.alive == MAX_ALIVE);

    printf("all_ok=%d\n", failures == 0);
    return failures == 0 ? 0 : 1;
}
