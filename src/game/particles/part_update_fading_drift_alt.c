/*
 * More particles, the sampling of a path, and the pause menu: its state, its frame and the input
 * of its screens. The functions stay together because they are one compiled object.
 */
#include "structs/particle.h"
#include "vector_math.h"

/* ---- Particles ---- */

/*
 * KEPT: these are the shared helpers by other linker names, which are part of the object. The
 * comment gives the name in the headers.
 */
extern int F250fbfa4_FUN_00282978(void *timer); /* FastDecTimer */
extern int Ff4dd22f3_FUN_00282978(void *timer); /* FastDecTimer */
extern int Fc40b1162_FUN_00282978(void *timer); /* FastDecTimer */
extern void F250fbfa4_FUN_002B9180(void *particle); /* part_kill */
extern void Ff4dd22f3_FUN_002B9180(void *particle); /* part_kill */
extern void Fc40b1162_FUN_002B9180(void *particle); /* part_kill */
extern void Fbdd4a4aa_FUN_002B9180(void *particle); /* part_kill */
extern void F250fbfa4_FUN_00282CC0(void *out, void *a, void *b); /* FastVecAdd */
extern void Ff4dd22f3_FUN_00282CC0(void *out, void *a, void *b); /* FastVecAdd */
extern void Fbdd4a4aa_FUN_00282CC0(void *out, void *a, void *b); /* FastVecAdd */
extern void Fbdd4a4aa_FUN_00282D30(void *out, void *vector, float scale); /* FastVecScale */
extern void Fbdd4a4aa_FUN_00282F20(void *out, void *vector, float length); /* vec_scale_to_length */
extern float Fbdd4a4aa_FUN_00283CE0(int value); /* IntToFloat */
extern int Fbdd4a4aa_FUN_00283CF0(float value); /* FloatToInt */
extern float Fbdd4a4aa_FUN_00283B98(float a, float b); /* FastAddRotations */
extern float Fbdd4a4aa_FUN_00283198(float angle); /* math_fast_sin_or_cos_b */
extern int Fbdd4a4aa_FUN_00283D38(u32 from, int to, float amount); /* FastTweenColor */
extern float Fbdd4a4aa_FUN_002A89A8(void *position, int arg, float height); /* coll_probe_ground_height_below */
extern void Fbdd4a4aa_FUN_002FE8D8(void *position, void *out); /* moby_get_facing_direction */
extern void Fbdd4a4aa_FUN_00300190(void *out, void *position); /* vec_transform_or_copy */

extern float FastDiffRots(float a, float b);
extern float math_square(float value);
extern float math_fabs(float value);
extern float math_fast_sin_or_cos_a(float angle);
extern float math_fast_sin_or_cos_b(float angle);
extern void vec_transform_or_copy(void *out, void *position);
extern void shop_trigger_current_state_effect(void *out, void *vector);

extern int g_game_time __attribute__((sda));
extern char g_active_camera[];

/* The own data of the next types with these fields, at Particle.data. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    f32 size_rate; /* added to the size each frame */
    u8 alpha_rate; /* added to the alpha each frame; it wraps, so it can also take away */
    u8 spin_speed;
} FadingFall;

/* Updates a particle that fades in or out while it drifts and falls. It is removed when its life runs out. */
void part_update_fading_drift_alt(Particle *particle)
{
    f32 velocity[4];
    FadingFall *fall;
    int color;
    int alpha;

    if (F250fbfa4_FUN_00282978(&particle->timer)) {
        F250fbfa4_FUN_002B9180(particle);
        return;
    }
    fall = (FadingFall *)particle->data;
    color = particle->color;
    alpha = (color >> 24) + fall->alpha_rate;
    particle->color = (color & PARTICLE_RGB) | (alpha << 24);
    velocity[0] = fall->velocity[0];
    velocity[1] = fall->velocity[1];
    velocity[2] = fall->velocity[2];
    velocity[3] = 0.0f;
    F250fbfa4_FUN_00282CC0(particle->position, particle->position, velocity);
    fall->velocity[2] -= fall->gravity;
    particle->spin += fall->spin_speed;
    particle->size += fall->size_rate;
}

/* Updates a particle that fades while it drifts, falls and changes size. It is removed when its life runs out. */
void part_update_size_changing(Particle *particle)
{
    FadingFall *fall = (FadingFall *)particle->data;
    f32 velocity[4];
    int color;

    if (Ff4dd22f3_FUN_00282978(&particle->timer)) {
        Ff4dd22f3_FUN_002B9180(particle);
        return;
    }

    color = particle->color;
    particle->color = (color & PARTICLE_RGB) | (((color >> 24) + fall->alpha_rate) << 24);
    velocity[0] = fall->velocity[0];
    velocity[1] = fall->velocity[1];
    velocity[2] = fall->velocity[2];
    velocity[3] = 0.0f;
    Ff4dd22f3_FUN_00282CC0(particle->position, particle->position, velocity);
    particle->spin += fall->spin_speed;
    particle->size += fall->size_rate;
    fall->velocity[2] -= fall->gravity;
}

typedef struct {
    f32 position[4];
    f32 end_angle; /* a particle that comes to this angle is gone */
} OrbitCenter;

/* The type's own data, at Particle.data. */
typedef struct {
    OrbitCenter *center;
    f32 radius;
    f32 angle;
    f32 angle_speed;
    f32 size_rate; /* added to the size each frame */
    u8 spin_speed;
} Orbiting;

/* Moves a particle around a centre point, in an upright circle, and removes it when it has gone round far enough. */
void part_update_orbiting(Particle *particle)
{
    Orbiting *orbit = (Orbiting *)particle->data;
    float angle_left;

    particle->spin += orbit->spin_speed;
    orbit->angle = FastAddRotations(orbit->angle, orbit->angle_speed);
    particle->size += orbit->size_rate;
    particle->position[0] = orbit->center->position[0] + orbit->radius * math_fast_sin_or_cos_a(orbit->angle);
    particle->position[2] = orbit->center->position[2] + orbit->radius * math_fast_sin_or_cos_b(orbit->angle);
    angle_left = FastDiffRots(orbit->angle, orbit->center->end_angle);
    if (angle_left < math_fabs(orbit->angle_speed + orbit->angle_speed)) {
        part_kill(particle);
    }
}

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    u8 unk_10[4];
    s16 fade_frames; /* it fades out in the last ones of its life */
    u8 spin_speed;
    u8 unk_17[5];
    f32 sway_angle;
} FallingSmoke;

/* Updates a smoke-like particle that falls, drifts sideways and fades, and is removed when its life ends. Near the
   ground it does not fall or turn any more. */
void part_update_falling_smoke(Particle *particle)
{
    FallingSmoke *smoke = (FallingSmoke *)particle->data;
    f32 *position;
    f32 sway[4];
    float stop_height;
    float life_left;
    float total;

    Fbdd4a4aa_FUN_00282D30(smoke->velocity, smoke->velocity, 0.9f);
    position = particle->position;
    stop_height = Fbdd4a4aa_FUN_002A89A8(position, 0, 0.5f) + 0.25f;
    if (stop_height < particle->position[2]) {
        smoke->velocity[2] -= smoke->gravity;
        particle->spin += smoke->spin_speed;
    }
    Fbdd4a4aa_FUN_00282CC0(position, position, smoke->velocity);
    if (g_game_time % 10 == 0) {
        if (stop_height < particle->position[2]) {
            smoke->sway_angle = Fbdd4a4aa_FUN_00283B98(smoke->sway_angle, 1.0f);
            total = Fbdd4a4aa_FUN_00283198(smoke->sway_angle);
            Fbdd4a4aa_FUN_00282F20(sway, g_active_camera, total * 0.0075f);
            Fbdd4a4aa_FUN_00282CC0(smoke->velocity, smoke->velocity, sway);
        }
    }
    if (particle->timer < smoke->fade_frames) {
        life_left = Fbdd4a4aa_FUN_00283CE0(particle->timer);
        total = Fbdd4a4aa_FUN_00283CE0(smoke->fade_frames);
        particle->color = (Fbdd4a4aa_FUN_00283CF0(life_left / total * 128.0f) << 24) | 0x050505;
    } else {
        particle->color = 0x9F050505;
    }
    if (F250fbfa4_FUN_00282978(&particle->timer)) {
        Fbdd4a4aa_FUN_002B9180(particle);
    }
}

/* Removes a particle once its life runs out. */
void part_remove_expired(Particle *particle)
{
    if (Fc40b1162_FUN_00282978(&particle->timer)) {
        Fc40b1162_FUN_002B9180(particle);
    }
}

/* Updates a particle that fades while it drifts and falls. It is removed when its life runs out. */
void part_update_fading_falling(Particle *particle)
{
    f32 velocity[4];
    FadingFall *fall;
    int color;
    int alpha;

    if (F250fbfa4_FUN_00282978(&particle->timer)) {
        F250fbfa4_FUN_002B9180(particle);
        return;
    }
    fall = (FadingFall *)particle->data;
    color = particle->color;
    alpha = (color >> 24) + fall->alpha_rate;
    particle->color = (color & PARTICLE_RGB) | (alpha << 24);
    velocity[0] = fall->velocity[0];
    velocity[1] = fall->velocity[1];
    velocity[2] = fall->velocity[2];
    velocity[3] = 0.0f;
    F250fbfa4_FUN_00282CC0(particle->position, particle->position, velocity);
    fall->velocity[2] -= fall->gravity;
    particle->spin += fall->spin_speed;
    particle->size += fall->size_rate;
}

/* The type's own data, at Particle.data. Speeds and scales are in 1/128, sizes in 1/128 of 210000. */
typedef struct {
    f32 velocity[3]; /* only its direction is used */
    u8 gray_alpha; /* low 4 bits: the gray it ends in; high 4 bits: of its alpha */
    u8 fading_spin; /* low 4 bits: not 0 in its short second life; high 4 bits: turn each frame */
    u8 life;
    u8 drift_scale;
    f32 drift[3]; /* a second velocity */
    u8 speed_start;
    u8 speed_end;
    u8 size_start;
    u8 size_end;
} ColorChanging;

#define SECOND_LIFE 20

/* Updates a particle that goes from orange to gray while its size and speed change. At the end of its life it gets a
   short second one, in which it fades out. */
void part_update_color_changing(Particle *particle)
{
    ColorChanging *data = (ColorChanging *)particle->data;
    /* KEPT: an integer: retail loads the last two words of this vector only after it has stored the first vector. */
    int drift_address = (int)particle + 48;
    float drift_step[4], direction[4], drift[4], step[4];
    int color, alpha, fading, spin;
    float size_start, size_end, speed, speed_end, drift_scale, left, done, full_alpha, lost_alpha;

    direction[3] = 0;
    direction[0] = data->velocity[0];
    direction[1] = data->velocity[1];
    direction[2] = data->velocity[2];
    drift[0] = *(float *)(drift_address + 0);
    drift[1] = *(float *)(drift_address + 4);
    drift[2] = *(float *)(drift_address + 8);
    drift[3] = 0;
    color = data->gray_alpha & 15;
    alpha = (data->gray_alpha >> 4) | 0x70;
    color |= (color << 16) | (color << 8);
    spin = data->fading_spin >> 4;
    fading = data->fading_spin & 15;
    size_start = IntToFloat(data->size_start) * 1640.625f;
    size_end = IntToFloat(data->size_end) * 1640.625f;
    speed = IntToFloat(data->speed_start) * (1.0f / 128);
    speed_end = IntToFloat(data->speed_end) * (1.0f / 128);
    drift_scale = IntToFloat(data->drift_scale) * (1.0f / 128);
    vec_transform_or_copy(particle->position, particle->position);
    left = IntToFloat(particle->timer);
    left /= IntToFloat(data->life);
    done = 1.0f - left;
    if (!fading) {
        particle->color = FastTweenColor(0x103080, color, done) | (alpha << 24);
        particle->size = size_start + (size_end - size_start) * done;
        speed += (speed_end - speed) * done;
        FastVecScale(drift_step, drift, drift_scale * math_square(done));
    } else {
        speed = speed_end;
        full_alpha = IntToFloat(alpha);
        lost_alpha = IntToFloat(alpha);
        lost_alpha *= math_square(done);
        particle->color = color | (FloatToInt(full_alpha - lost_alpha) << 24);
        FastVecScale(drift_step, drift, drift_scale);
    }
    vec_scale_to_length(step, direction, speed);
    FastVecAdd(particle->position, particle->position, step);
    FastVecAdd(particle->position, drift_step, particle->position);
    particle->spin += spin;
    if (FastDecTimer(&particle->timer)) {
        if (!fading) {
            data->life = SECOND_LIFE;
            data->fading_spin |= 1;
            particle->timer = SECOND_LIFE;
        } else {
            part_kill(particle);
        }
    }
}

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    s32 alpha; /* one less each frame */
} Swirling;

/* Updates a swirling particle that grows, slows down and slowly fades out, and is removed when it is fully faded.
   It is pushed one way while it is bright and the other way after that. */
void part_update_swirling(Particle *particle)
{
    f32 *position = particle->position;
    Swirling *swirl = (Swirling *)particle->data;
    f32 push[4];

    Fbdd4a4aa_FUN_00300190(position, position);
    swirl->alpha--;
    if (swirl->alpha < 0) {
        swirl->alpha = 0;
    }
    particle->spin++;
    Fbdd4a4aa_FUN_00282CC0(position, swirl->velocity, position);
    particle->size += 1575.0f;
    Fbdd4a4aa_FUN_00282D30(swirl->velocity, swirl->velocity, 0.99f);
    Fbdd4a4aa_FUN_002FE8D8(position, push);
    if ((particle->color & 0xFF) < 32) {
        Fbdd4a4aa_FUN_00282D30(push, push, 0.0015f);
        Fbdd4a4aa_FUN_00282CC0(swirl->velocity, swirl->velocity, push);
    } else {
        Fbdd4a4aa_FUN_00282D30(push, push, -0.00075f);
        Fbdd4a4aa_FUN_00282CC0(swirl->velocity, swirl->velocity, push);
    }
    particle->color = Fbdd4a4aa_FUN_00283D38(particle->color & PARTICLE_RGB, 0, 0.025f) | (swirl->alpha << 24);
    if (swirl->alpha == 0) {
        Fbdd4a4aa_FUN_002B9180(particle);
    }
}

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    s32 alpha;
    s32 color;
    s32 life; /* what the timer started with */
} GrowingFading;

/* Updates a particle that grows, drifts and slows down while it fades out, and is removed when its life ends. */
void part_update_growing_fading(Particle *particle)
{
    GrowingFading *data = (GrowingFading *)particle->data;
    f32 *position = particle->position;
    float left, life, full_alpha, growth;
    int alpha, color;

    left = IntToFloat(particle->timer);
    life = IntToFloat(data->life);
    left = left / life;
    full_alpha = IntToFloat(data->alpha);
    alpha = FloatToInt(full_alpha * left);
    color = FastTweenColor(0, data->color, left * 0.5f);
    particle->spin++;
    growth = math_random_float_range(0.004f, 0.012f);
    particle->size += growth * 210000.0f;
    FastVecAdd(position, position, data->velocity);
    FastVecScale(data->velocity, data->velocity, 0.99f);
    vec_transform_or_copy(position, position);
    shop_trigger_current_state_effect(data->velocity, data->velocity);
    particle->color = color | (alpha << 24);
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}

/* ---- Path ---- */

/* A path of the level: points joined by straight pieces. */
typedef struct {
    s32 count;
    s32 unk_04[3];
    f32 points[1][4]; /* count of them; what [3] means depends on the path */
} LevelPath;

#define PATH_ONLY_POSITION 1

extern void lerp_vector(void *out, void *from, void *to, float amount);
extern float vec_length_xy(void *vector);
extern float mat_fast_helper_a(float y, float x); /* the angle of a direction, as atan2 */

/* Finds the point at place t of a path: the whole part is the number of a point, the rest is how far it is to the
   next one. Unless flags has PATH_ONLY_POSITION it also gives the direction there as angles (pitch in 1, yaw in 2)
   and, in 3, the blended [3] of the points. With loop 0 the path ends at its last point. */
void path_sample_position(LevelPath *path, int loop, float *out, float *angles, int flags, float t)
{
    float point0[4] __attribute__((aligned(16)));
    float point1[4] __attribute__((aligned(16)));
    float point2[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float dir01[4] __attribute__((aligned(16)));
    float dir12[4] __attribute__((aligned(16)));
    int segment = FloatToInt(t);
    int at_end = 0;
    int index0;
    int index1;
    int index2;
    int count;

    if (loop == 0) {
        if (segment >= path->count - 2) {
            segment = path->count - 2;
            at_end = 1;
        }
    }
    t -= segment;
    if (at_end) {
        if (t > 1.0f) {
            t = 1.0f;
        }
    }
    count = path->count;
    index0 = segment;
    index1 = segment + 1;
    index2 = segment + 2;
    if (index2 >= count) {
        index0 = index0 % count;
        index1 = index1 % count;
        index2 = index2 % count;
    }
    qcopy(point0, path->points[index0]);
    qcopy(point1, path->points[index1]);
    lerp_vector(out, point0, point1, t);
    if (flags & PATH_ONLY_POSITION) {
        return;
    }
    if (at_end) {
        FastVecSub(direction, point1, point0);
    } else {
        /* The direction turns slowly into that of the next piece. */
        qcopy(point2, path->points[index2]);
        FastVecSub(dir01, point1, point0);
        FastVecSub(dir12, point2, point1);
        lerp_vector(direction, dir01, dir12, t);
    }
    angles[1] = -mat_fast_helper_a(vec_length_xy(direction), direction[2]);
    angles[2] = mat_fast_helper_a(direction[0], direction[1]);
    angles[3] = point0[3] * (1.0f - t) + point1[3] * t;
}

/* ---- Pause menu: its data ---- */

/* An entry of a list on a screen of the menu. */
typedef struct {
    s16 text;
    s16 action; /* what Cross does */
    s32 value;
    s32 unk_08;
} MenuTextItem;

#define LIST_OPENS_PAGE 3 /* MenuTextItem.action */

/* A screen of the menu, with the fields of a list of texts from 0x30 on. */
typedef struct MenuScreen {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 x;
    /* 0x1C */ s32 y;
    /* 0x20 */ s32 width;
    /* 0x24 */ s32 height;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ MenuTextItem *items;
    /* 0x38 */ struct MenuScreen *up; /* gets the focus above the first entry */
    /* 0x3C */ struct MenuScreen *down; /* and below the last one */
    /* 0x40 */ s32 selected;
    /* 0x44 */ s32 unk_44;
} MenuScreen;

typedef struct MenuPage {
    /* 0x00 */ u8 unk_00[0xE0];
    /* 0xE0 */ struct MenuPage *back; /* the page for the back button, 0: none */
    /* 0xE4 */ s32 unk_E4;
    /* 0xE8 */ MenuScreen *focus; /* the screen that gets the input */
} MenuPage;

typedef struct {
    /* 0x000 */ s32 state; /* PAUSE_* */
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 opened_as; /* the mode it was opened with */
    /* 0x00C */ u8 unk_0C[8];
    /* 0x014 */ MenuPage *current;
    /* 0x018 */ MenuPage *next; /* the page asked for */
    /* 0x01C */ s32 close_request; /* enum MenuClose */
    /* 0x020 */ char *background; /* copy of the screen */
    /* 0x024 */ s32 timer; /* counts down while the menu closes */
    /* 0x028 */ u8 unk_28[8];
    /* 0x030 */ s32 unk_30[4]; /* compared with equipped */
    /* 0x040 */ s32 equipped[4]; /* the first one is the item in the hand */
    /* 0x050 */ u8 unk_50[0x80];
    /* 0x0D0 */ s32 restored_from; /* set by menu_restore_saved_screen_image: 1 or 2 */
    /* 0x0D4 */ u8 unk_D4[7];
    /* 0x0DB */ s8 unk_DB;
    /* 0x0DC */ u8 unk_DC[0xC];
    /* 0x0E8 */ s32 has_goodies; /* the third list is there */
    /* 0x0EC */ u8 unk_EC[4];
    /* 0x0F0 */ void *unk_F0;
    /* 0x0F4 */ s32 action_value; /* movie or scene of close_request */
    /* 0x0F8 */ u8 unk_F8[0xC];
    /* 0x104 */ u32 return_mode; /* open with this mode the next time, 0: none */
    /* 0x108 */ s32 goodies_always;
    /* 0x10C */ u8 unk_10C[0x14];
    /* 0x120 */ s32 update_count;
    /* 0x124 */ u8 unk_124[0x10];
    /* 0x134 */ s32 close_locked; /* not 0: the buttons do not close the menu */
    /* 0x138 */ u8 unk_138[0xC];
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ s32 unk_14C;
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ u8 unk_154[4];
    /* 0x158 */ s32 select_cooldown;
    /* 0x15C */ u8 unk_15C[8];
    /* 0x164 */ s32 card_idle_frames; /* updates since the memory card went idle */
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 unk_16C[4];
    /* 0x170 */ s32 slots[20]; /* -1: empty */
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ s32 unk_1C4;
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[0x24];
    /* 0x1F0 */ s32 unk_1F0; /* menu_get_saved_value gives this one */
    /* 0x1F4 */ u8 unk_1F4[0xC];
    /* 0x200 */ u8 unk_200[0x30];
} PauseMenu;

/* PauseMenu.state: the first three set the menu up, one in each frame. */
#define PAUSE_SETS_UP 1
#define PAUSE_SETS_UP_2 2
#define PAUSE_SETS_UP_3 3
#define PAUSE_OPEN 4
#define PAUSE_CLOSING 5

/* PauseMenu.close_request: what comes after the menu */
enum MenuClose {
    MENU_STAYS_OPEN = 0,
    MENU_CLOSE = 1,
    MENU_CLOSE_TRAVEL = 2, /* to the planet that was chosen */
    MENU_CLOSE_MOVIE = 3, /* the number is in action_value, also for the next three */
    MENU_CLOSE_MOVIE_2 = 4,
    MENU_CLOSE_SCENE = 5,
    MENU_CLOSE_MOVIE_3 = 6
};

typedef struct {
    u8 unk_00[0x1C4];
    /* 0x1C4 */ s32 pressed;
} PadState;

#define PAD_TRIANGLE 0x0010
#define PAD_CROSS 0x0040
#define PAD_SELECT 0x0100
#define PAD_START 0x0800

extern PauseMenu g_pause_menu_state;
/* The pause menu state again: each name comes from its address in another level (assumed). */
extern PauseMenu g_menu_block_fields;
extern PauseMenu g_menu_block_fields_a;
extern u8 g_menu_block_fields_b[]; /* its unk_200 */
extern PauseMenu g_pause_menu_batch;
extern PauseMenu g_pause_input_state;
extern int g_saved_menu_value; /* its unk_1F0 */

extern PadState g_pad_state;
extern int g_menu_input_flags; /* the pressed buttons */

/* ---- Pause menu: lists, slots and small helpers ---- */

/* A list of places that can be empty, with one of them chosen. */
typedef struct {
    s32 last;
    s32 index;
    s32 unk_08;
    s32 filled[1]; /* 0: empty */
} RingList;

extern char *g_resident_data_base[] __attribute__((sda));
extern void popup_set_box_value(void *popup, int value);
extern char *func_00288FB8_1(int text); /* GetLocalizedString. KEPT: another linker name for it. */
extern void text_draw_medium(int x, int y, long color, char *text, int length);
extern void text_draw_right_aligned_medium(int x, int y, long color, char *text, int length);

/* Returns a saved value that other menu code reads. */
int menu_get_saved_value(void)
{
    return g_saved_menu_value;
}

/* Clears two fields of the pause menu state. */
void menu_clear_block_fields(void)
{
    PauseMenu *menu = &g_menu_block_fields;

    menu->unk_F0 = 0;
    menu->unk_1F0 = 0;
}

/* Sets two fields of the pause menu state. */
void menu_init_block_fields(void)
{
    PauseMenu *menu = &g_menu_block_fields_a;

    menu->unk_F0 = g_menu_block_fields_b;
    menu->unk_1F0 = 1;
}

/* KEPT in the next two: the address as an integer, because retail adds the start of the list to the index. */

/* Steps a ring-shaped list back to the previous filled entry. */
void menu_ring_list_step_backward(RingList *ring)
{
    s32 *filled = ring->filled;
    s32 index;

    do {
        index = --ring->index;
        if (index <= 0) {
            index = ring->last;
        }
        ring->index = index;
    } while (*(s32 *)((u32)filled + (index << 2)) == 0);
}

/* Steps a ring-shaped list forward to the next filled entry. */
void menu_ring_list_step_forward(RingList *ring)
{
    s32 last = ring->last;
    s32 *filled = ring->filled;
    s32 index;

    do {
        index = ring->index + 1;
        if (last < index) {
            index = 0;
        }
        ring->index = index;
    } while (*(s32 *)((u32)filled + (index << 2)) == 0);
}

#define POPUP_OFFSET 0x3CAA8 /* of the popup box in the resident data */

/* Sets the value of the popup box to 0. Returns 0. */
int menu_disable_subsystem(void)
{
    if (g_resident_data_base[0] != 0) {
        popup_set_box_value(g_resident_data_base[0] + POPUP_OFFSET, 0);
    }
    return 0;
}

/* Sets the value of the popup box to 1. Returns 0. */
int menu_enable_subsystem(void)
{
    if (g_resident_data_base[0] != 0) {
        popup_set_box_value(g_resident_data_base[0] + POPUP_OFFSET, 1);
    }
    return 0;
}

#define SIDE_ICON_COLOR 0x80F0F0F0
#define TEXT_LEFT_ICON 4412
#define TEXT_RIGHT_ICON 4408

/* Draws two small icons on either side of a menu item. Returns 0. */
int menu_draw_item_side_icons(MenuScreen *screen)
{
    int center = screen->x;
    int half_width = screen->width >> 1;
    int left_x = center - half_width;
    int right_x = center + half_width;
    char *icon;

    icon = func_00288FB8_1(TEXT_LEFT_ICON);
    text_draw_medium(left_x, screen->y, (long)SIDE_ICON_COLOR, icon, -1);
    icon = func_00288FB8_1(TEXT_RIGHT_ICON);
    text_draw_right_aligned_medium(right_x, screen->y, (long)SIDE_ICON_COLOR, icon, -1);
    return 0;
}

/* Resets the 20 saved menu slots to -1. */
void menu_reset_slots(void)
{
    PauseMenu *menu = &g_pause_menu_state;
    int empty = -1;
    s32 *slot = &menu->slots[19];
    int i;

    for (i = 19; i >= 0; i--) {
        *slot-- = empty;
    }
}

/* ---- Pause menu: opening ---- */

extern MenuScreen g_pause_link_first;
extern MenuScreen g_pause_link_second;
extern MenuScreen g_pause_link_third;
extern int g_current_game_mode __attribute__((sda));
extern int g_challenge_score_words __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern int g_pause_state_word;
extern void snd_send_cmd22(int group);
extern void music_Pause(int arg);
extern int snd_Pump(void);
extern void ConfigureMenuChoiceList(void);
extern void map_set_current_and_refresh(int map);
extern int menu_update_entry_states(void);
extern void menu_update_unlock_entries(void);

/* Opens the pause menu in the given mode: stops the sound and sets its starting values. The third list of the first
   page is only there when there is something to see in it. */
void menu_init_pause_state(int mode)
{
    snd_send_cmd22(93);
    music_Pause(0);
    g_pause_menu_state.unk_DB = 0;
    snd_Pump();
    g_pause_menu_state.state = PAUSE_SETS_UP;
    if (!g_current_game_mode) {
        ConfigureMenuChoiceList();
    }
    g_pause_menu_state.unk_144 = 0;
    g_pause_menu_state.unk_148 = 0;
    g_pause_menu_state.has_goodies =
        ((g_challenge_score_words & 0xFFFF0000) || g_pause_menu_state.goodies_always) ? 1 : 0;
    g_pause_link_first.up = g_pause_menu_state.has_goodies ? &g_pause_link_third : &g_pause_link_second;
    g_pause_link_second.down = g_pause_menu_state.has_goodies ? &g_pause_link_third : &g_pause_link_first;
    g_pause_menu_state.opened_as = g_pause_menu_state.return_mode ? (int)g_pause_menu_state.return_mode : mode;
    g_pause_menu_state.close_request = MENU_STAYS_OPEN;
    g_pause_menu_state.background = 0;
    g_pause_menu_state.update_count = 0;
    g_pause_menu_state.unk_1C0 = 0;
    g_pause_menu_state.unk_1C4 = 0;
    g_pause_menu_state.unk_1C8 = 0;
    if (mode != 6) {
        map_set_current_and_refresh(g_current_map_index);
        menu_update_entry_states();
        g_pause_state_word = 0;
        menu_update_unlock_entries();
    }
    g_pause_menu_state.unk_150 = 0;
    g_pause_menu_state.unk_14C = 1;
}

/* A packet that sends a picture to video memory. */
typedef struct {
    long q[12];
} GsLoadImage __attribute__((aligned(16)));

extern int g_frame_counter_3 MACRO_ADDR __attribute__((sda));
extern int g_screen_height MACRO_ADDR __attribute__((sda));
extern int g_vram_frame_base __attribute__((sda));
extern void gfx_wait_for_dma_status_bits(int bits);
extern void FlushCache(int operation);
extern int sceGsSyncV(int mode);
extern int func_00126288(GsLoadImage *image, short address, short width, short format, short x, short y, short w,
                         short h); /* makes the packet */
extern int sceGsExecLoadImage(GsLoadImage *image, void *data);
extern int gfx_wait_paths_idle(int mode, int timeout);

#define STRIP_SIZE 0x4000 /* 64 * 64 points of 32 bits */
#define SCREEN_LINE_SIZE 1536 /* bytes */
#define VRAM_IMAGE_END 0x3FB000

/* Puts the saved screen picture back into video memory in strips: where the screen is, or with from_end so that it
   ends at VRAM_IMAGE_END. */
void menu_restore_saved_screen_image(int from_end)
{
    GsLoadImage image;
    int remaining;
    int address;
    char *source;
    PauseMenu *menu = &g_pause_menu_state;

    menu->restored_from = (from_end != 0) ? 2 : 1;
    gfx_wait_for_dma_status_bits(1);
    sceGsSyncV(0);
    g_frame_counter_3++;
    remaining = g_screen_height * SCREEN_LINE_SIZE;
    source = menu->background;
    address = g_vram_frame_base;
    if (from_end != 0) {
        address = VRAM_IMAGE_END - remaining;
    }
    for (; remaining >= 0; remaining -= STRIP_SIZE) {
        func_00126288(&image, address >> 8, 1, 0, 0, 0, 64, 64);
        address += STRIP_SIZE;
        FlushCache(0);
        sceGsExecLoadImage(&image, source);
        source += STRIP_SIZE;
        gfx_wait_paths_idle(0, 0);
    }
}

/* ---- Pause menu: one frame ---- */

typedef struct {
    u8 unk_00[0x15C];
    /* 0x15C */ s32 state; /* below 3: idle */
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ s32 job; /* below 0: none */
} MemcardState;

#define COUNT_MAX 32000 /* where update_count stops */

extern MemcardState g_memcard_state;
extern int g_save_menu_flags __attribute__((sda));
extern int g_load_progress_counter __attribute__((sda));
extern s32 g_weapon_wheel_slot_seven[] __attribute__((sda));
extern s16 g_menu_command_flag[];
extern int request_begin_slot(int index, int mode, int arg_a, int arg_b, void *flag);
extern int request_end_slot(int value, int index);
extern void process_unlock_code_input(void);
extern void menu_enter_pause_mode_two(void);
extern void menu_enter_pause_mode_three(void);
extern void menu_enter_pause_mode_four(void);
extern void menu_update_pause_widgets(void);
extern void menu_handle_pause_fade_timer(void);
extern int UpdateSoundVoices(void);
extern void moby_update_visible_objects(void);
extern void menu_close_and_save_choices(void);

/* Runs one frame of the pause menu and calls the handler for the state it is in. */
void menu_update_pause(void)
{
    g_pause_menu_state.update_count =
        (g_pause_menu_state.update_count > COUNT_MAX - 1) ? COUNT_MAX : g_pause_menu_state.update_count + 1;
    g_pause_menu_state.unk_168 = 0;
    if (g_pause_menu_state.select_cooldown) {
        --g_pause_menu_state.select_cooldown;
    }
    if ((g_memcard_state.state < 3) && (g_memcard_state.job < 0)) {
        ++g_pause_menu_state.card_idle_frames;
    } else {
        g_pause_menu_state.card_idle_frames = 0;
    }
    process_unlock_code_input();
    if ((g_save_menu_flags & 1) && (g_pause_menu_state.state == PAUSE_OPEN) && (g_load_progress_counter >= 8)) {
        if (!request_begin_slot(4, 1, 1, (int)g_pause_menu_state.current, 0)) {
            return;
        }
    }
    switch (g_pause_menu_state.state) {
    case PAUSE_SETS_UP:
        menu_enter_pause_mode_two();
        break;
    case PAUSE_SETS_UP_2:
        menu_enter_pause_mode_three();
        break;
    case PAUSE_SETS_UP_3:
        menu_enter_pause_mode_four();
        break;
    case PAUSE_OPEN:
        menu_update_pause_widgets();
        break;
    case PAUSE_CLOSING:
        menu_handle_pause_fade_timer();
        UpdateSoundVoices();
        g_menu_command_flag[0] = 10;
        g_weapon_wheel_slot_seven[1] = 0;
        return;
    }
    moby_update_visible_objects();
    UpdateSoundVoices();
    if (g_pause_menu_state.close_request) {
        menu_close_and_save_choices();
    }
}

extern void menu_enter_pause_state(void);
extern void gfx_set_clear_color_packet(int red, int green, int blue, int alpha);

/* The first step of the opening: sets up the page, the camera and the memory. */
void menu_enter_pause_mode_two(void)
{
    menu_enter_pause_state();
    g_pause_input_state.state = PAUSE_SETS_UP_2;
    g_pause_input_state.unk_04 = 0;
}

/* The second step of the opening only goes on to the third. */
void menu_enter_pause_mode_three(void)
{
    PauseMenu *menu = &g_pause_menu_batch;

    menu->state = PAUSE_SETS_UP_3;
    menu->unk_04 = 0;
}

/* The last step of the opening: the page asked for becomes the current one, and the menu is open. */
void menu_enter_pause_mode_four(void)
{
    PauseMenu *menu;

    gfx_set_clear_color_packet(0, 0, 0, 0x38);
    menu = &g_pause_menu_state;
    if (menu->unk_04 == 0) {
        menu->unk_04 = 1;
    }
    menu->state = PAUSE_OPEN;
    menu->current = menu->next;
    menu->next = 0;
    menu->unk_04 = 0;
}

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 moby_class;
    /* 0x18 */ u8 unk_18[0xC8];
} WeaponRecord;

extern s16 g_sequence_active_flag;
extern int g_selected_map_index;
extern WeaponRecord g_weapon_table[];
extern u8 g_item_slot_to_record[];
extern s16 snd_pump_music_and_disc_read(int arg);
extern void LoadClassIntoFreeCacheSlot(int moby_class);

/* While the menu closes, counts its timer down and then starts what comes after it: the game, a journey, a movie or a
   scene. If the hero took another item in the hand, that item is loaded. */
void menu_handle_pause_fade_timer(void)
{
    int frames_left = g_pause_menu_state.timer;

    if (frames_left != 0) {
        g_pause_menu_state.timer = frames_left - 1;
    }
    if (g_pause_menu_state.timer != 0) {
        return;
    }
    if (g_sequence_active_flag != 0) {
        return;
    }
    if (g_pause_menu_state.close_request == MENU_CLOSE_TRAVEL) {
        request_end_slot(0, g_selected_map_index);
    } else if (g_pause_menu_state.close_request == MENU_CLOSE_MOVIE) {
        request_begin_slot(1, 1, 0, g_pause_menu_state.action_value, 0);
    } else if (g_pause_menu_state.close_request == MENU_CLOSE_MOVIE_2) {
        request_begin_slot(1, 1, 0, g_pause_menu_state.action_value, 0);
    } else if (g_pause_menu_state.close_request == MENU_CLOSE_MOVIE_3) {
        request_begin_slot(1, 1, 0, g_pause_menu_state.action_value, 0);
    } else if (g_pause_menu_state.close_request == MENU_CLOSE_SCENE) {
        request_begin_slot(2, 1, g_pause_menu_state.action_value, 0, 0);
    } else {
        request_end_slot(0, 0);
    }
    if ((g_pause_menu_state.equipped[0] != 0) && (g_pause_menu_state.unk_30[0] != g_pause_menu_state.equipped[0])) {
        int item;
        WeaponRecord *record;

        snd_pump_music_and_disc_read(1);
        item = g_pause_menu_state.equipped[0];
        record = &g_weapon_table[g_item_slot_to_record[item]];
        LoadClassIntoFreeCacheSlot(record->moby_class);
        snd_pump_music_and_disc_read(1);
    }
    snd_pump_music_and_disc_read(1);
}

/* ---- Pause menu: input ---- */

extern char g_menu_request_screen_data[];
extern int menu_send_request(int request, char *screen);
extern void level_set_dependent_value(void);

/* Says whether a menu item number is in the allowed range. Returns 1 if so, else 0. */
s32 menu_is_index_allowed(s32 index)
{
    s32 result = 0;

    if ((index < 21) || (index == 24)) {
        result = 1;
    }
    return result;
}

/* Handles one menu step: step 0 accepts, step 1 asks another menu function. */
int menu_handle_step_simple(int step)
{
    int result = 0;

    switch (step) {
    case 0:
        result = 1;
        break;
    case 1:
        result = menu_send_request(3, g_menu_request_screen_data);
        break;
    }
    return result;
}

/* Handles one menu step with three cases: accept, ask another function, or run a reset. */
int menu_handle_step_with_reset(int step)
{
    int result = 0;

    switch (step) {
    case 0:
        g_menu_command_flag[0] = 10;
        result = 1;
        break;
    case 1:
        result = menu_send_request(3, g_menu_request_screen_data);
        break;
    case 2:
        level_set_dependent_value();
        result = 1;
        break;
    }
    return result;
}

/* For the screen that has the focus: returns 1 when Start or Select closes the menu, and -1 when Triangle does.
   Triangle goes to the page before this one if there is one. Else returns 0. */
int menu_check_item_input(MenuScreen *screen)
{
    if (g_pause_menu_state.current->focus != screen) {
        return 0;
    }
    if ((g_pad_state.pressed & (PAD_START | PAD_SELECT)) && (g_pause_menu_state.close_locked == 0)) {
        return 1;
    }
    if (g_pad_state.pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_menu_state.current->back;
        int result;

        /* KEPT: a goto to one return, because separate returns compile to other branches. */
        if (back != 0) {
            g_pause_menu_state.next = back;
        } else if (g_pause_menu_state.close_locked == 0) {
            result = -1;
            goto done;
        }
        result = 0;
done:
        return result;
    }
    return 0;
}

/* Does nothing and returns 0. */
int menu_return_zero_a(void)
{
    return 0;
}

/* Does nothing and returns 0. */
int menu_return_zero_b(void)
{
    return 0;
}

/* Sets a field in a screen to -1 and returns 0. */
s32 menu_clear_object_handle(MenuScreen *screen)
{
    screen->unk_44 = -1;
    return 0;
}

extern MenuScreen g_menu_widget_a;
extern MenuScreen g_menu_widget_b;
extern MenuScreen g_menu_widget_c;
extern MenuScreen g_menu_widget_d;
extern MenuScreen g_menu_widget_e;
extern MenuScreen g_menu_widget_f;
extern int g_frontend_done_flag __attribute__((sda)); /* the choice is made */
extern int g_small_data_value __attribute__((sda)); /* the number of the choice */
extern u8 g_unlock_flag_a __attribute__((sda));
extern u8 g_unlock_flag_b __attribute__((sda));
extern u8 g_unlock_flag_c __attribute__((sda));
extern u8 g_unlock_flag_d __attribute__((sda));
extern u8 g_unlock_flag_e __attribute__((sda));
extern int UpdateMenuListActions(MenuScreen *screen);

/* Handles a button press on a list of the menu. On an entry that opens a page, Cross makes the choice that belongs to
   the list, but only if that is unlocked. All else is left to the usual list code. */
int menu_handle_entry_input(MenuScreen *screen)
{
    int old_choice;
    int action;
    MenuTextItem *item;

    if (g_pause_menu_state.current->focus != screen) {
        goto fallback;
    }
    if ((g_pad_state.pressed & ~PAD_CROSS) && (screen == &g_menu_widget_a)) {
        return 0;
    }
    old_choice = g_small_data_value;
    if (g_frontend_done_flag) {
        goto fallback;
    }
    /* KEPT: `&screen->items[selected]` loads the two fields the other way round. */
    item = (MenuTextItem *)(screen->selected * (int)sizeof(MenuTextItem) + (int)screen->items);
    action = item->action;
    if (action != LIST_OPENS_PAGE) {
        goto fallback;
    }
    if (screen == &g_menu_widget_a) {
        g_frontend_done_flag = 1;
        g_small_data_value = 1;
        return 0;
    }
    if (g_pad_state.pressed & PAD_CROSS) {
        if (screen == &g_menu_widget_b) {
            g_frontend_done_flag = g_unlock_flag_a != 0;
            g_small_data_value = 1;
        } else if (screen == &g_menu_widget_c) {
            g_frontend_done_flag = g_unlock_flag_b != 0;
            g_small_data_value = 2;
        } else if (screen == &g_menu_widget_d) {
            g_frontend_done_flag = g_unlock_flag_c != 0;
            g_small_data_value = 3;
        } else if (screen == &g_menu_widget_e) {
            g_frontend_done_flag = g_unlock_flag_d != 0;
            g_small_data_value = 4;
        } else if (screen == &g_menu_widget_f) {
            g_frontend_done_flag = g_unlock_flag_e != 0;
            g_small_data_value = 6;
        }
        if (!g_frontend_done_flag) {
            g_small_data_value = old_choice;
        }
        return 0;
    }
fallback:
    return UpdateMenuListActions(screen);
}

extern int resident_update_menu_choice_list_widgets(int pressed);
/* The stubs are empty in this build. */
extern unsigned int stub_empty_23(void);
extern unsigned int stub_empty_24(void);
extern unsigned int stub_empty_25(void);
extern unsigned int stub_empty_26(void);
extern unsigned int stub_empty_27(void);
extern unsigned int stub_empty_28(void);
extern int menu_handle_command(int choice);
extern int menu_handle_mode_action(int choice);
extern int menu_run_action_by_index(int choice);
extern int snd_play_from_global_bank(int sound, unsigned int flags, void *moby);

/* Handles menu button input and picks the right handler for the current screen. Plays a sound if input was used. */
int menu_handle_button_input(void)
{
    unsigned int pressed = g_menu_input_flags;
    int handled = 0;

    if (pressed & (PAD_START | PAD_SELECT | PAD_TRIANGLE)) {
        handled = 1;
    } else if (pressed & PAD_CROSS) {
        handled = resident_update_menu_choice_list_widgets(pressed);
        if (stub_empty_23() && stub_empty_24()) {
            handled = menu_handle_command(handled);
        } else if (stub_empty_26()) {
            handled = menu_handle_mode_action(handled);
        } else if (stub_empty_25()) {
            handled = menu_handle_step_with_reset(handled);
        } else if (stub_empty_28() == 49) {
            handled = menu_handle_step_simple(handled);
        } else if (stub_empty_27()) {
            handled = menu_handle_step_simple(handled);
        } else if (stub_empty_28() == 28) {
            handled = menu_handle_step_simple(handled);
        } else {
            handled = menu_run_action_by_index(handled);
        }
    } else {
        resident_update_menu_choice_list_widgets(pressed);
    }

    if (handled) {
        snd_play_from_global_bank(18, 0, 0);
    }
    return handled;
}

extern void SetupGifPaging(long arg);
extern void DoGifPaging(void);
extern void resident_list_menu_draw_centered_rows(void);

/* Draws the centred rows of the resident list menu. Returns 0. */
int menu_run_setup_calls(void)
{
    SetupGifPaging(0);
    resident_list_menu_draw_centered_rows();
    DoGifPaging();
    return 0;
}

typedef struct {
    u8 unk_00[0x44];
    /* 0x44 */ s32 state;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ s32 handle;
    /* 0x54 */ s32 last;
    /* 0x58 */ s32 current;
} MenuCursor;

typedef struct {
    u8 unk_00[0x10];
    /* 0x10 */ s32 flags;
} MenuFlagTarget;

#define TARGET_HIDDEN 4 /* MenuFlagTarget.flags (assumed) */

extern MenuCursor g_menu_cursor_object;
extern MenuFlagTarget *g_menu_flag_target;
extern int resident_selection_menu_update_layout(int pressed, void *out);
extern int menu_get_setting_value(void);

/* Handles menu input and keeps the menu flags in step with the current selection. Returns 1 when Start or Select
   closes the menu, and -1 when Triangle does. */
int menu_update_input_flags(void)
{
    int scratch[4];
    int before = menu_get_setting_value();
    int result = 0;
    int pressed = g_menu_input_flags;

    if (pressed & PAD_TRIANGLE) {
        /* KEPT: one variable for the page and the result, and a goto to one return, for the same branches. */
        int value = (int)g_pause_menu_state.current->back;

        if (value != 0) {
            g_pause_menu_state.next = (MenuPage *)value;
        } else if (g_pause_menu_state.close_locked == 0) {
            value = -1;
            goto return_value;
        }
        value = 0;
return_value:
        return value;
    }

    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        resident_selection_menu_update_layout(pressed, scratch);
    }

    if (g_resident_data_base[0] != 0) {
        int after = menu_get_setting_value();

        if ((before == after) && (g_sequence_active_flag == 0) &&
            (((g_menu_cursor_object.handle == after) && (g_menu_cursor_object.state == 2)) ||
             ((g_menu_cursor_object.last == after) && (g_menu_cursor_object.state == 4)))) {
            g_menu_flag_target->flags &= ~TARGET_HIDDEN;
        } else {
            g_menu_flag_target->flags |= TARGET_HIDDEN;
        }
        g_menu_cursor_object.current = after;
    }
    return result;
}
