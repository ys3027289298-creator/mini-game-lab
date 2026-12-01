
/* combat: staged damage pipeline with flat/percent/multiplier modifiers,
   fixed stage order and saturation at the end. */
#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX_MODS 64
#define MAX_INSTANCES 8

typedef enum { MOD_FLAT = 0, MOD_PERCENT, MOD_MULTIPLY } ModKind;

typedef struct {
    int target;       /* instance index */
    ModKind kind;
    float value;
    int active;
    char source[16];
} Modifier;

typedef struct {
    float base;
    float flat;
    float percent;
    float mult;
    float min_value;
    float max_value;
    int hits;
} Instance;

typedef struct {
    Instance inst[MAX_INSTANCES];
    Modifier mods[MAX_MODS];
    int mod_count;
} Combat;

static void combat_init(Combat* c, int n) {
    memset(c, 0, sizeof(*c));
    for (int i = 0; i < MAX_INSTANCES; i++) {
        c->inst[i].base = 100.0f;
        c->inst[i].mult = 1.0f;
        c->inst[i].min_value = 0.0f;
        c->inst[i].max_value = 1e9f;
    }
}

static int combat_add_mod(Combat* c, int target, ModKind kind, float v, const char* src) {
    if (c->mod_count >= MAX_MODS) return -1;
    if (target < 0 || target >= MAX_INSTANCES) return -1;
    Modifier* m = &c->mods[c->mod_count++];
    m->target = target; m->kind = kind; m->value = v; m->active = 1;
    strncpy(m->source, src ? src : "", sizeof(m->source) - 1);
    return c->mod_count - 1;
}

/* stage 1: sum flat, stage 2: sum percent, stage 3: product of multipliers */
static void combat_recompute(Combat* c) {
    for (int i = 0; i < MAX_INSTANCES; i++) {
        c->inst[i].flat = 0.0f;
        c->inst[i].percent = 0.0f;
        c->inst[i].mult = 1.0f;
    }
    for (int i = 0; i < c->mod_count; i++) {
        Modifier* m = &c->mods[i];
        if (!m->active) continue;
        Instance* in = &c->inst[m->target];
        if (m->kind == MOD_FLAT) in->flat += m->value;
        else if (m->kind == MOD_PERCENT) in->percent += m->value;
        else in->mult *= m->value;
    }
}

static float combat_value(const Combat* c, int i) {
    const Instance* in = &c->inst[i];
    float v = (in->base + in->flat) * (1.0f + in->percent) * in->mult;
    if (v < in->min_value) v = in->min_value;
    if (v > in->max_value) v = in->max_value;
    return v;
}

static float combat_hit(Combat* c, int target, float incoming) {
    float v = incoming - combat_value(c, target);
    if (v < 0.0f) v = 0.0f;
    c->inst[target].hits++;
    return v;
}

static int failures = 0;
static void check(const char* name, int ok) {
    printf("%s=%d\n", name, ok ? 1 : 0);
    if (!ok) failures++;
}

int main(void) {
    Combat c;
    combat_init(&c, 2);
    check("base", fabsf(combat_value(&c, 0) - 100.0f) < 1e-4f);

    combat_add_mod(&c, 0, MOD_FLAT, 20.0f, "armor");
    combat_add_mod(&c, 0, MOD_PERCENT, 0.5f, "buff");
    combat_recompute(&c);
    check("flat_then_percent", fabsf(combat_value(&c, 0) - 180.0f) < 1e-4f);

    combat_add_mod(&c, 0, MOD_MULTIPLY, 2.0f, "crit");
    combat_recompute(&c);
    check("mult_last", fabsf(combat_value(&c, 0) - 360.0f) < 1e-4f);

    c.mods[2].active = 0;
    combat_recompute(&c);
    check("disable_restores", fabsf(combat_value(&c, 0) - 180.0f) < 1e-4f);

    c.mods[0].active = 0;
    c.mods[1].active = 0;
    combat_recompute(&c);
    check("all_off_base", fabsf(combat_value(&c, 0) - 100.0f) < 1e-4f);

    c.inst[0].max_value = 90.0f;
    check("clamp_max", fabsf(combat_value(&c, 0) - 90.0f) < 1e-4f);
    c.inst[0].max_value = 1e9f;

    check("hit_nonneg", combat_hit(&c, 1, 50.0f) == 0.0f);
    check("hit_reduces", fabsf(combat_hit(&c, 1, 250.0f) - 150.0f) < 1e-4f);
    check("hits_counted", c.inst[1].hits == 2);

    check("bad_target", combat_add_mod(&c, 99, MOD_FLAT, 1.0f, "x") == -1);

    printf("all_ok=%d\n", failures == 0);
    return failures == 0 ? 0 : 1;
}
