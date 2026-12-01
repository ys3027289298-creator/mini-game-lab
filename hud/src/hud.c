
/* hud: anchored rect layout with offsets, size and dpi scaling. */
#include <stdio.h>
#include <string.h>
#include <math.h>

typedef struct {
    float ax, ay;      /* anchor in parent space, 0..1 */
    float ox, oy;      /* offset in pixels */
    float w, h;        /* size in pixels */
} Widget;

typedef struct {
    float x, y, w, h;
} Rect;

static Rect layout(const Widget* w, Rect parent, float scale) {
    Rect r;
    r.w = w->w * scale;
    r.h = w->h * scale;
    r.x = parent.x + (parent.w - r.w) * w->ax + w->ox * scale;
    r.y = parent.y + (parent.h - r.h) * w->ay + w->oy * scale;
    return r;
}

static int rect_valid(Rect r) {
    if (r.w <= 0.0f || r.h <= 0.0f) return 0;
    if (!(r.x == r.x)) return 0;
    return 1;
}

static Rect clamp_to(Rect r, Rect parent) {
    if (r.x < parent.x) r.x = parent.x;
    if (r.y < parent.y) r.y = parent.y;
    if (r.x + r.w > parent.x + parent.w) r.x = parent.x + parent.w - r.w;
    if (r.y + r.h > parent.y + parent.h) r.y = parent.y + parent.h - r.h;
    if (r.x < parent.x) r.x = parent.x;
    if (r.y < parent.y) r.y = parent.y;
    return r;
}

static int overlaps(Rect a, Rect b) {
    return !(a.x + a.w <= b.x || b.x + b.w <= a.x ||
             a.y + a.h <= b.y || b.y + b.h <= a.y);
}

static int failures = 0;
static void check(const char* name, int ok) {
    printf("%s=%d\n", name, ok ? 1 : 0);
    if (!ok) failures++;
}

int main(void) {
    Rect parent = { 0, 0, 800, 600 };
    Widget w = { 0.5f, 0.5f, 0, 0, 100, 40 };
    Rect r = layout(&w, parent, 1.0f);
    check("center", fabsf(r.x - 350.0f) < 1e-4f && fabsf(r.y - 280.0f) < 1e-4f);

    Widget tl = { 0.0f, 0.0f, 8, 8, 50, 20 };
    Rect r2 = layout(&tl, parent, 1.0f);
    check("top_left", r2.x == 8.0f && r2.y == 8.0f);

    Widget br = { 1.0f, 1.0f, -8, -8, 50, 20 };
    Rect r3 = layout(&br, parent, 1.0f);
    check("bottom_right", fabsf(r3.x - 742.0f) < 1e-4f && fabsf(r3.y - 572.0f) < 1e-4f);

    Rect r4 = layout(&tl, parent, 2.0f);
    check("dpi_scale", r4.w == 100.0f && r4.x == 16.0f);

    Widget off = { 0.5f, 0.5f, 400, 300, 100, 40 };
    Rect r5 = layout(&off, parent, 1.0f);
    Rect c5 = clamp_to(r5, parent);
    check("clamp_inside", c5.x + c5.w <= parent.x + parent.w + 1e-4f &&
                          c5.y + c5.h <= parent.y + parent.h + 1e-4f);
    check("clamp_moved", fabsf(c5.x - (parent.w - c5.w)) < 1e-4f);

    check("valid", rect_valid(r) == 1);
    Rect bad = { 0, 0, 0, 10 };
    check("invalid_w", rect_valid(bad) == 0);

    Widget z = { 0, 0, 0, 0, 0, 10 };
    check("zero_w_invalid", rect_valid(layout(&z, parent, 1.0f)) == 0);

    check("overlap_true", overlaps((Rect){0,0,10,10}, (Rect){5,5,10,10}) == 1);
    check("overlap_false", overlaps((Rect){0,0,10,10}, (Rect){10,0,10,10}) == 0);

    printf("all_ok=%d\n", failures == 0);
    return failures == 0 ? 0 : 1;
}
