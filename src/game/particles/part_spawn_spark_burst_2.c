/* Two bursts of particles, some moby and camera helpers, and the widgets that menus are made of. */
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 quad; float v[4]; } Vector;

/* ---- Bursts ---- */

extern f32 g_default_effect_vector[] __attribute__((sda));
extern u8 *g_particle_texture_table[];
extern Particle *part_spawn_gravity_fade(void *position, void *velocity, int life, u32 color, int spin_speed,
                                         int start_alpha, int end_alpha, float start_size, float end_size,
                                         float gravity, int position_w);

/* Spawns nine pairs of short sparks, an orange one and a duller one, around a point half of direction away. */
void part_spawn_spark_burst_2(TI128 *position, void *direction)
{
    Vector center;
    float offset[4];
    float place[3];
    float size = 84000.0f;
    int i;
    int spin_speed;
    Particle *particle;

    qcopy(&center, position);
    FastVecScale(offset, direction, 0.5f);
    FastVecAdd(&center, &center, offset);
    i = 8;
    do {
        i--;
        place[0] = center.v[0] + math_random_signed_float_range(0.0f, 0.1f);
        place[1] = center.v[1] + math_random_signed_float_range(0.0f, 0.1f);
        place[2] = center.v[2] + math_random_signed_float_range(0.0f, 0.1f);
        spin_speed = math_random_int_below(255);
        particle = part_spawn_gravity_fade(place, g_default_effect_vector, 10, 0x407FFF, spin_speed, 127, 0, size, size, 0.0f, 1);
        if (particle != 0) {
            particle->texture = g_particle_texture_table[92][5];
        }
        particle = part_spawn_gravity_fade(place, g_default_effect_vector, 10, 0x406080, spin_speed, 127, 0, size, size, 0.0f, 1);
        if (particle != 0) {
            particle->texture = g_particle_texture_table[53][0];
        }
    } while (i >= 0);
}

extern Particle *part_spawn_burst(f32 *position, f32 *velocity, s32 timer, s32 alpha, u32 color, s32 spin_speed, f32 size, f32 unk_b, f32 unk_c, f32 unk_d, f32 position_w);
extern u8 *g_part_tex_flash_puffs_table;

/* Spawns two grey puffs near a place and an orange flash where the second one is. */
void part_spawn_flash_puffs(f32 *position, f32 scale)
{
    f32 place[3];
    f32 size = scale * 6300.0f;
    Particle *flash;
    s32 i;

    for (i = 1; i >= 0; i--) {
        place[0] = position[0] + math_random_signed_float_range(0.0f, 0.04f);
        place[1] = position[1] + math_random_signed_float_range(0.0f, 0.04f);
        place[2] = position[2] + math_random_signed_float_range(0.0f, 0.04f);
        part_spawn_burst(place, g_default_effect_vector, 15, 95, 0x7F7F7F, FloatToInt(math_random_signed_float_range(1.0f, 3.0f)), size, 500.0f, 1.0f, 0.0f, 0.0f);
    }
    flash = part_spawn_burst(place, g_default_effect_vector, 15, 127, 0x407FFF, FloatToInt(math_random_signed_float_range(1.0f, -1.0f)), size * 0.8f, 500.0f, 1.0f, 0.0f, 0.0f);
    if (flash != 0) {
        flash->texture = g_part_tex_flash_puffs_table[5];
    }
}

/* ---- Mobys ---- */

#define SLOT_ID_COUNT 16

extern int g_moby_slot_ids[] __attribute__((sda));
extern char g_str_moby_release_debug[];
extern void STUB_printf(void *format);

/* Removes an id from the 16 slots; when it is not there it prints a message (which does nothing in the retail game). */
void moby_release_slot_by_id(int slot_id) {
    int i;

    for (i = 0; i < SLOT_ID_COUNT; i++) {
        if (g_moby_slot_ids[i] == slot_id) {
            g_moby_slot_ids[i] = 0;
            return;
        }
    }
    STUB_printf(g_str_moby_release_debug);
}

/* The own data of the moby that moby_spawn_directed makes. */
typedef struct {
    /* 0x00 */ TI128 velocity;
    /* 0x10 */ s32 timer; /* frames left (assumed) */
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 effect_slot;
    /* 0x20 */ s32 owner;
} DirectedMoby;

/* KEPT: the vector comes last here and not second as in part_alloc_effect_slot: retail sets up the floats first. They go
   to the same registers either way. */
extern int part_alloc_effect_slot(void *owner, f32 ground_weight, f32 hero_weight, f32 attached_weight, void *position);
extern void FastVecCross(void *out, void *a, void *b);
/* Which way is up at a position (assumed: it also gives the direction of gravity). */
extern void cam_compute_view_direction(void *position, void *out, int mode);

/* Makes a shot (assumed) that flies with a velocity and is turned to where it goes. Returns the moby, or 0. */
Moby *moby_spawn_directed(void *owner, void *position, void *velocity)
{
    TI128 up;
    TI128 forward;
    Moby *moby;
    DirectedMoby *vars;
    int effect_slot;

    cam_compute_view_direction(position, &up, 1);
    moby = CreateMoby(0xEAA /* moby class 3754 */);
    if (moby != 0) {
        vars = moby->pvars;
        vars->timer = 80;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->state = 0;
        qcopy(moby->position, position);
        qcopy(vars, velocity);
        vars->unk_18 = 0;
        vars->unk_14 = 0;
        vec_scale_to_length(&forward, velocity, 1.0f);
        qcopy(moby->rot_rows[0], &forward);
        FastVecCross(moby->rot_rows[1], moby->rot_rows[0], &up);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows[0]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        effect_slot = part_alloc_effect_slot(moby, 1.0f, 1.0f, 1.0f, 0);
        vars->effect_slot = effect_slot;
        vars->owner = (int)owner;
    }
    return moby;
}

extern unsigned short *g_moby_group_lists[]; /* each entry: the number of a moby, the last one with the top bit set */
extern char *g_moby_pool_start __attribute__((sda));

/* The part of the own data of a group's mobys that this file sets. */
typedef struct {
    u8 unk_00[0x15];
    /* 0x15 */ u8 flag;
} GroupMobyVars;

/* Sets byte 0x15 of the own data of every moby of a group. */
void moby_set_entry_list_flag_byte(int group, int value)
{
    unsigned short *list = g_moby_group_lists[group];

    if (list != 0) {
        unsigned short *entry = list;
        int key;

        do {
            Moby *moby = (Moby *)(((*entry & 0x7FFF) << 8) + (unsigned int)g_moby_pool_start);

            ((GroupMobyVars *)moby->pvars)->flag = value;
            key = *(short *)entry++;
        } while (key >= 0);
    }
}

/* The part of a moby's own data that its spinning squares need. */
typedef struct {
    u8 unk_00[0x10];
    /* 0x10 */ f32 origin[4];
    /* 0x20 */ f32 direction[4];
    u8 unk_30[0x10];
    /* 0x40 */ s32 is_active; /* (assumed) */
} BillboardVars;

extern void part_draw_spinning_billboard_pair(void *origin, void *direction, int colors, float scale);

/* Draws the spinning squares of a moby in state 2 or 3, when it has them. */
void moby_update_attached_effect_by_state(Moby *moby)
{
    BillboardVars *vars = moby->pvars;
    unsigned int state = moby->state;

    if ((state - 2 < 2) && (vars->is_active != 0)) {
        part_draw_spinning_billboard_pair(vars->origin, vars->direction, 0, 1.0f);
    }
}

typedef struct {
    u8 unk_00[0x18];
    /* 0x18 */ s32 id;
    u8 unk_1C[0x14];
} HealthDrainSlot;

#define HEALTH_DRAIN_SLOT_COUNT 30

extern HealthDrainSlot g_health_drain_slot_table[HEALTH_DRAIN_SLOT_COUNT];

/* Finds the health drain slot with an id. Returns its index, or -1. */
s32 moby_find_entry_index_by_id(s32 id)
{
    s32 i;
    s32 found;

    found = -1;
    for (i = 0; i < HEALTH_DRAIN_SLOT_COUNT; i++) {
        if (g_health_drain_slot_table[i].id == id) {
            found = i;
            break;
        }
    }
    return found;
}

/* ---- Camera ---- */

/* The parts of the hero that this file reads. */
typedef struct {
    u8 unk_0000[0x31C];
    /* 0x031C */ f32 aim_distance; /* below 30 the point he aims at is this far away (assumed) */
    u8 unk_0320[0x2C];
    /* 0x034C */ s16 is_aiming; /* (assumed) */
    u8 unk_034E[0x1F42];
    /* 0x2290 */ Moby *moby;
} HeroState;

typedef struct {
    u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 backwards[4]; /* the point aimed at is along minus this */
} CameraFollow;

/* The word 16 bytes before the record: what hero_copy_vector_to_out takes. */
#define FOLLOW_TARGET(camera) (((int *)(camera))[-4])

#define AIM_RANGE 30.0f

extern HeroState g_hero_state;
extern TI128 hero_copy_vector_to_out(int target, TI128 *out);
extern int CollLine(void *from, void *to, int flags, void *skip, void *hit);
extern char g_camera_follow_state[];
extern float g_coll_hit_position[];

/* Works out the point that the hero aims at with the camera (assumed), up to 30 units away. Returns 1 when it is known,
   0 when a line had to be tested and hit something, and -1 when it hit nothing; then out is where the line starts. */
int cam_resolve_position(float *out, int test_line)
{
    float base[4] __attribute__((aligned(16)));
    float near[4] __attribute__((aligned(16)));
    float far[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    HeroState *hero = &g_hero_state;
    float distance;
    CameraFollow *camera = (CameraFollow *)g_camera_follow_state;

    if (hero->is_aiming == 0) {
        hero_copy_vector_to_out(FOLLOW_TARGET(camera), (TI128 *)out);
        return 1;
    }
    hero_copy_vector_to_out(FOLLOW_TARGET(camera), (TI128 *)base);
    distance = hero->aim_distance;
    if ((distance >= AIM_RANGE) || (test_line == 0)) {
        FastVecScale(offset, camera->backwards, 0.2f);
        FastVecAdd(near, base, offset);
        FastVecScale(offset, camera->backwards, -AIM_RANGE);
        FastVecAdd(far, base, offset);
        if (CollLine(near, far, 0x12, hero->moby, 0) != 0) {
            qcopy(out, g_coll_hit_position);
            return 0;
        }
        qcopy(out, base);
        return -1;
    }
    FastVecScale(near, camera->backwards, -distance);
    FastVecAdd(out, base, near);
    return 1;
}

/* KEPT: these are linker names: FastVecScale, cam_resolve_position, hero_copy_vector_to_out, FastVecAdd, FastVecDot and
   g_camera_follow_state. */
extern void F7242f0a4_FUN_00282D30(char *out, void *source, float value);
extern int F7242f0a4_FUN_00334730(char *buffer, int mode);
extern void F7242f0a4_FUN_00334710(int value, char *buffer);
extern void F7242f0a4_FUN_00282CC0(char *first, char *second, char *third);
extern float F7242f0a4_FUN_00282DB0(void *owner, char *buffer);
extern int F7242f0a4_D_001B53A0[];

/* Gives the part of a place that lies along the camera's backwards vector. The place is scale times the camera's vector
   0x20, from the aimed point or from the camera's target. */
void cam_compute_offset(void *out, int uses_aimed_point, float scale)
{
    char vectors[32]; /* two of them */
    int *camera = F7242f0a4_D_001B53A0;

    F7242f0a4_FUN_00282D30(vectors, camera + 8, scale);
    if (uses_aimed_point) {
        F7242f0a4_FUN_00334730(vectors + 16, 1);
    } else {
        F7242f0a4_FUN_00334710(FOLLOW_TARGET(camera), vectors + 16);
    }
    F7242f0a4_FUN_00282CC0(vectors, vectors, vectors + 16);
    F7242f0a4_FUN_00282D30(out, camera + 12, F7242f0a4_FUN_00282DB0(camera + 12, vectors));
}

extern void *g_cam_offset_mode_targets[7];

/* The parts of a camera and of what it follows that cam_add_offset_by_mode reads. */
typedef struct {
    u8 unk_00[0x60];
    /* 0x60 */ f32 offset[4];
} CameraTarget;

typedef struct {
    u8 unk_00[0x70];
    /* 0x70 */ CameraTarget *target;
} CameraWithTarget;

/* Adds an offset to a point: in mode 1 the one that hero_copy_vector_to_out gives, else that of the camera's target.
   Returns 0 in modes 3 to 7, else 1. */
int cam_add_offset_by_mode(CameraWithTarget *self, void *point, void *out, int mode)
{
    /* KEPT: a switch with its table written out. Retail's table is g_cam_offset_mode_targets; this one keeps the
       labels. */
    static void *arms[7] = {&&transformed, &&direct, &&zero, &&zero, &&zero, &&zero, &&zero};
    TI128 local;
    int result = 1;
    f32 *offset = self->target->offset;

    if ((unsigned int)(mode - 1) >= 7) {
        goto direct;
    }
    goto *g_cam_offset_mode_targets[mode - 1];
zero:
    FastVecAdd(out, point, offset);
    result = 0;
    goto done;
transformed:
    hero_copy_vector_to_out((int)self, &local);
    FastVecAdd(out, point, &local);
    goto done;
direct:
    FastVecAdd(out, point, offset);
done:
    return result;
}

/* The parts of a camera and of the active camera that cam_set_mode_state uses. */
typedef struct {
    /* 0x00 */ f32 rows[3][4];
    /* 0x30 */ f32 position[4];
    u8 unk_40[0x3E];
    /* 0x7E */ s16 mode;
    u8 unk_80[0xA];
    /* 0x8A */ s16 unk_8A;
} Camera;

typedef struct {
    u8 unk_000[0x190];
    /* 0x190 */ Camera *camera;
    u8 unk_194[0xFF];
    /* 0x293 */ s8 unk_293;
    u8 unk_294[0x14];
    /* 0x2A8 */ f32 unk_2A8; /* a rate for each frame (assumed), as unk_2B4 */
    u8 unk_2AC[8];
    /* 0x2B4 */ f32 unk_2B4;
} ActiveCamera;

/* What cam_set_mode_state is asked for. */
enum {
    CAMERA_RESETS = 0, /* it goes behind the hero at once */
    CAMERA_MODE_3 = 1,
    CAMERA_MODE_2 = 2,
    CAMERA_MODE_5 = 4
};

extern ActiveCamera g_active_camera;
extern float g_hero_position[]; /* his rotation comes right after it */
extern void moby_clear_visible_flags(void);
extern void euler_to_matrix(void *out, void *angles);
extern void copy_matrix3x4(void *out, void *matrix);

/* Puts the camera 1 unit behind and 1.2 units above the hero, or gives it another mode. */
void cam_set_mode_state(int request)
{
    struct {
        float up[4];
        float back[4];
        float matrix[16];
    } work;
    ActiveCamera *active = &g_active_camera;
    Camera *camera = active->camera;

    moby_clear_visible_flags();
    if (request == CAMERA_RESETS) {
        f32 *position = camera->position;

        euler_to_matrix(work.matrix, g_hero_position + 4);
        copy_matrix3x4(camera, work.matrix);
        vec_scale_to_length(work.back, work.matrix, -1.0f);
        vec_scale_to_length(work.up, work.matrix + 8, 1.2f);
        FastVecAdd(position, g_hero_position, work.up);
        FastVecAdd(position, position, work.back);
        active->camera->unk_8A = 1;
    } else if (request == CAMERA_MODE_2) {
        active->unk_293 = 0;
        camera->mode = 2;
        active->unk_2B4 = 0.018f;
        active->unk_2A8 = 0.018f;
    } else if (request == CAMERA_MODE_3) {
        camera->mode = 3;
    } else if (request == CAMERA_MODE_5) {
        active->unk_293 = 0;
        camera->mode = 5;
        active->unk_2B4 = 0.018f;
        active->unk_2A8 = 0.018f;
    }
}

/* Marks no moby as in view (assumed), as the last step of a camera that needs nothing else. */
void cam_call_helper(void) {
    moby_clear_visible_flags();
}

/* ---- Widgets ---- */

/*
 * What a widget of a menu has in common: five small arrays, which two widgets can share. The words of 0x34 and on are
 * different for each kind.
 */
typedef struct {
    /* 0x00 */ f32 *position;
    /* 0x04 */ f32 *size;
    /* 0x08 */ f32 *unk_08;
    /* 0x0C */ u32 *colors; /* of its four corners */
    /* 0x10 */ f32 *visible; /* the first value: 1 or 0 (assumed) */
    /* 0x14 */ s32 position_is_shared; /* then it is not freed with the widget */
    /* 0x18 */ s32 size_is_shared;
    /* 0x1C */ s32 unk_08_is_shared;
    /* 0x20 */ s32 colors_are_shared;
    /* 0x24 */ s32 visible_is_shared;
    /* 0x28 */ s32 id; /* (assumed) */
    /* 0x2C */ s32 pool; /* the arrays come from here; 0: it has none */
    /* 0x30 */ void *vtable;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
} Widget;

#define DESTROY_FREES 1 /* a flag of the destroy functions: free the memory too, as a C++ compiler passes it */

extern char g_object_free_type_table[] __attribute__((sda));
extern char g_object_type_table[] __attribute__((sda));
extern char g_object_base_table[] __attribute__((sda));
extern char g_object_derived_table_a[] __attribute__((sda));
extern char g_object_derived_table_b[] __attribute__((sda));
extern char g_object_derived_table_c[] __attribute__((sda));
extern char g_str_assert_file[];
extern char g_str_assert_expr[];
extern int g_hud_mode __attribute__((sda));

extern void ui_nop_a(void *object); /* frees an object; empty in the retail game (assumed) */
extern void assert_fail_abort(char *file, int line, char *expression);
extern void *object_init_base(void *widget);
extern void *table_find_by_id(int table, int id);
extern void pool_free_cell(int pool, int cell);

/* An object with its vtable after one word. */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *vtable;
} PlainObject;

/* The destructor of a PlainObject. */
void object_reset_type_and_free(void *object, int flags) {
    ((PlainObject *)object)->vtable = g_object_free_type_table;
    if (flags & DESTROY_FREES) {
        ui_nop_a(object);
    }
}

/* Gives the weights of a blend: factor and its half, then the rest and its half. */
void math_fill_blend_weights(void *unused, float *out, float factor) {
    if (out == 0) {
        assert_fail_abort(g_str_assert_file, 61, g_str_assert_expr);
    }
    out[0] = factor;
    out[1] = factor * 0.5f;
    out[2] = 1.0f - factor;
    out[3] = (1.0f - factor) * 0.5f;
}

/* The constructor of an object that starts with its vtable. */
void *object_init_type_pointer(void *object) {
    *(void **)object = g_object_type_table;
    return object;
}

/* The destructor of an object that starts with its vtable. */
void object_destroy_with_type(void *object, int flags) {
    *(void **)object = g_object_type_table;
    if (flags & DESTROY_FREES) {
        ui_nop_a(object);
    }
}

/* Mixes two groups of four floats: factor 0 gives first, 1 gives second. */
void math_lerp_float4(float factor, void *unused, float *out, const float *first, const float *second)
{
    float rest = 1.0f - factor;

    out[0] = rest * first[0] + factor * second[0];
    out[1] = rest * first[1] + factor * second[1];
    out[2] = rest * first[2] + factor * second[2];
    out[3] = rest * first[3] + factor * second[3];
}

/* Mixes two groups of four colours: amount 0 gives from, 1 gives to. */
void math_blend_four(s32 *unused, s32 *out, s32 *from, s32 *to, f32 amount) {
    out[0] = FastTweenColor(from[0], to[0], amount);
    out[1] = FastTweenColor(from[1], to[1], amount);
    out[2] = FastTweenColor(from[2], to[2], amount);
    out[3] = FastTweenColor(from[3], to[3], amount);
}

/* Four values, each with its start and its end. */
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 values[4][2];
} InterleavedPairs;

/* Mixes the pairs of an object: factor 0 gives the first of each, 1 the second. */
void math_lerp_interleaved_float4(float factor, const InterleavedPairs *pairs, float *out)
{
    float rest = 1.0f - factor;

    out[0] = rest * pairs->values[0][0] + factor * pairs->values[0][1];
    out[1] = rest * pairs->values[1][0] + factor * pairs->values[1][1];
    out[2] = rest * pairs->values[2][0] + factor * pairs->values[2][1];
    out[3] = rest * pairs->values[3][0] + factor * pairs->values[3][1];
}

/* The destructor of a class that adds nothing to PlainObject. */
void object_destroy_wrapper(void *object, int flags) {
    object_reset_type_and_free(object, flags);
}

int object_get_stored_counter(void) {
    return g_hud_mode;
}

f32 *object_get_first_field(Widget *widget) {
    return widget->position;
}

f32 *object_get_second_field(Widget *widget) {
    return widget->size;
}

u32 *object_get_fourth_field(Widget *widget) {
    return widget->colors;
}

/* Sets the position. */
void object_set_first_float4(Widget *widget, f32 x, f32 y, f32 z, f32 w) {
    widget->position[0] = x;
    widget->position[1] = y;
    widget->position[2] = z;
    widget->position[3] = w;
}

/* Shows or hides the widget. */
void object_set_flag_value(Widget *widget, s32 is_visible) {
    f32 *visible = widget->visible;

    *visible = (is_visible != 0) ? 1.0f : 0.0f;
}

s32 object_is_flag_positive(Widget *widget) {
    return 0.0f < *widget->visible;
}

/* Lets the widget use the size of another one; its own array is freed. */
void object_change_first_value(Widget *widget, int size)
{
    if (size != (int)widget->size) {
        if ((widget->pool != 0) && (widget->size_is_shared == 0)) {
            pool_free_cell(widget->pool, (int)widget->size);
            widget->size_is_shared = 1;
        }
        widget->size = (f32 *)size;
    }
}

/* Lets the widget be shown and hidden with another one; its own array is freed. */
void object_change_second_value(Widget *widget, int visible) {
    if (visible != (int)widget->visible) {
        if ((widget->pool != 0) && (widget->visible_is_shared == 0)) {
            pool_free_cell(widget->pool, (int)widget->visible);
            widget->visible_is_shared = 1;
        }
        widget->visible = (f32 *)visible;
    }
}

/* Sets the size. */
void object_set_second_float4(Widget *widget, f32 x, f32 y, f32 z, f32 w) {
    widget->size[0] = x;
    widget->size[1] = y;
    widget->size[2] = z;
    widget->size[3] = w;
}

/* The constructor of a widget. */
void *object_init_base(void *widget) {
    ((Widget *)widget)->vtable = g_object_base_table;
    return widget;
}

/* KEPT: these are linker names: ui_return_second_arg (placement new, assumed), pool_alloc_cell and
   object_set_flag_value. */
extern int *F7b2f1854_FUN_00336DA8(int size, int *cell);
extern int *F7b2f1854_FUN_00336E40(int pool);
extern void F7b2f1854_FUN_00335E68(Widget *widget, int is_visible);

/* Takes the five arrays of a widget from a pool, all zero, and shows the widget. Without a pool it has no arrays. */
void object_alloc_float4_arrays(Widget *widget, int id, int pool)
{
    int *cell;
    int pool_again;

    widget->pool = pool;
    if (pool != 0) {
        cell = F7b2f1854_FUN_00336DA8(16, F7b2f1854_FUN_00336E40(pool));
        pool_again = widget->pool;
        widget->position = (f32 *)cell;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;

        cell = F7b2f1854_FUN_00336DA8(16, F7b2f1854_FUN_00336E40(pool_again));
        pool_again = widget->pool;
        widget->unk_08 = (f32 *)cell;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;

        cell = F7b2f1854_FUN_00336DA8(16, F7b2f1854_FUN_00336E40(pool_again));
        pool_again = widget->pool;
        widget->size = (f32 *)cell;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;

        cell = F7b2f1854_FUN_00336DA8(16, F7b2f1854_FUN_00336E40(pool_again));
        pool_again = widget->pool;
        widget->colors = (u32 *)cell;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;

        cell = F7b2f1854_FUN_00336DA8(16, F7b2f1854_FUN_00336E40(pool_again));
        widget->visible = (f32 *)cell;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;
    }
    widget->id = id;
    widget->colors_are_shared = 0;
    widget->position_is_shared = 0;
    widget->unk_08_is_shared = 0;
    widget->size_is_shared = 0;
    widget->visible_is_shared = 0;
    /* BUG: without a pool the last call writes through visible, which nothing here has set. */
    F7b2f1854_FUN_00335E68(widget, 1);
}

/* The destructor of a widget: frees the arrays it does not share. */
void object_destroy_array(Widget *widget, int flags)
{
    widget->vtable = g_object_base_table;
    /* BUG: the array of visible is never freed. */
    if (widget->pool) {
        if (widget->position_is_shared == 0) {
            pool_free_cell(widget->pool, (int)widget->position);
        }
        if (widget->unk_08_is_shared == 0) {
            pool_free_cell(widget->pool, (int)widget->unk_08);
        }
        if (widget->size_is_shared == 0) {
            pool_free_cell(widget->pool, (int)widget->size);
        }
        if (widget->colors_are_shared == 0) {
            pool_free_cell(widget->pool, (int)widget->colors);
        }
    }
    if (flags & DESTROY_FREES) {
        ui_nop_a(widget);
    }
}

/* ---- Widget kind A: two more arrays, and something from a table ---- */

/* The constructor of kind A. */
Widget *object_construct_derived_a(Widget *widget) {
    object_init_base(widget);
    widget->vtable = g_object_derived_table_a;
    return widget;
}

/* KEPT: these are linker names: object_alloc_float4_arrays, pool_alloc_cell and ui_return_second_arg. */
extern void F36efd143_FUN_00335FC8(Widget *widget);
extern void *F36efd143_FUN_00336E40(int pool);
extern void *F36efd143_FUN_00336DA8(int size, void *cell);

/* Sets up a widget of kind A: two more arrays from the pool, and a size of 1. */
void object_init_derived_arrays(Widget *widget)
{
    int *cell;
    int pool;

    F36efd143_FUN_00335FC8(widget);
    if (widget->pool != 0) {
        cell = (int *)F36efd143_FUN_00336DA8(16, F36efd143_FUN_00336E40(widget->pool));
        widget->unk_34 = (int)cell;
        pool = widget->pool;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;
        cell = (int *)F36efd143_FUN_00336DA8(16, F36efd143_FUN_00336E40(pool));
        widget->unk_38 = (int)cell;
        {
            f32 *size = widget->size;

            cell[1] = 0;
            cell[2] = 0;
            cell[3] = 0;
            cell[0] = 0;
            size[0] = 1.0f;
            widget->size[1] = 1.0f;
            widget->size[2] = 1.0f;
        }
    }
    widget->unk_44 = 0;
    widget->unk_48 = 0;
}

f32 *object_get_field_a(Widget *widget) {
    return (f32 *)widget->unk_38;
}

/* Keeps the entry of a table that has an id. */
void object_set_helper_result(Widget *widget, int table, int id) {
    widget->unk_40 = (int)table_find_by_id(table, id);
}

/* Sets the first value of the second array of kind A. */
void object_set_value_float(Widget *widget, f32 value) {
    f32 *target = (f32 *)widget->unk_38;

    *target = value;
}

/* ---- Widget kind B ---- */

/* The constructor of kind B. */
Widget *object_construct_derived_b(Widget *widget) {
    object_init_base(widget);
    widget->vtable = g_object_derived_table_b;
    return widget;
}

/* Sets up a widget of kind B. What its own values mean is not known. */
void object_init_derived_b(Widget *widget, int value_3c, int value_34, int id, int pool) {
    object_alloc_float4_arrays(widget, id, pool);
    widget->unk_3C = value_3c;
    widget->unk_34 = value_34;
    widget->unk_40 = 100;
    widget->unk_44 = 0x80000000;
}

/* Sets the colours of the first two corners. */
void object_set_first_pair(Widget *widget, s32 first, s32 second) {
    widget->colors[0] = first;
    widget->colors[1] = second;
}

/* Sets the colours of the last two corners. */
void object_set_second_pair(Widget *widget, s32 third, s32 fourth) {
    widget->colors[2] = third;
    widget->colors[3] = fourth;
}

/* Sets the alpha of the first two corners. */
void object_set_first_pair_top_bytes(Widget *widget, s32 first_alpha, s32 second_alpha) {
    widget->colors[0] = (widget->colors[0] & 0x00FFFFFF) | (u32)(first_alpha << 24);
    widget->colors[1] = (widget->colors[1] & 0x00FFFFFF) | (u32)(second_alpha << 24);
}

/* Sets the alpha of the last two corners. */
void object_set_second_pair_top_bytes(Widget *widget, s32 third_alpha, s32 fourth_alpha) {
    widget->colors[2] = (widget->colors[2] & 0x00FFFFFF) | (u32)(third_alpha << 24);
    widget->colors[3] = (widget->colors[3] & 0x00FFFFFF) | (u32)(fourth_alpha << 24);
}

/* ---- Widget kind C: one more array ---- */

/* The constructor of kind C. */
Widget *object_construct_derived_c(Widget *widget) {
    object_init_base(widget);
    widget->vtable = g_object_derived_table_c;
    return widget;
}

/* KEPT: these are linker names: object_alloc_float4_arrays, pool_alloc_cell and ui_return_second_arg. */
extern void F081de6c9_FUN_00335FC8(Widget *widget, int id, char *pool);
extern void *F081de6c9_FUN_00336E40(int pool);
extern int *F081de6c9_FUN_00336DA8(int size, int cell);

/* Sets up a widget of kind C at 100, 100 with a size of 64 by 64. */
void object_init_derived_c(Widget *widget, int id, char *pool)
{
    F081de6c9_FUN_00335FC8(widget, id, pool);
    if (pool != 0) {
        int *cell = F081de6c9_FUN_00336DA8(16, (int)F081de6c9_FUN_00336E40(widget->pool));

        widget->unk_34 = (int)cell;
        cell[1] = 0;
        cell[2] = 0;
        cell[3] = 0;
        cell[0] = 0;
    }
    ((int *)widget->unk_34)[0] = 0;
    ((int *)widget->unk_34)[1] = 0;
    widget->position[0] = 100.0f;
    widget->position[1] = 100.0f;
    widget->size[0] = 64.0f;
    widget->size[1] = 64.0f;
    widget->unk_38 = 0;
}

void *object_get_field_b(Widget *widget) {
    return (void *)widget->unk_34;
}
