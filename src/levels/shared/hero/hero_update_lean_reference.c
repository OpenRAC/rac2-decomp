#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

#ifndef RAC2_T_TI_F41EB487E
#define RAC2_T_TI_F41EB487E
typedef int Quadword __attribute__((mode(TI)));
#endif

extern void func_002830C0_2(void *a, void *b, void *c);

extern void func_00282D30_4(void *a, void *b, float value);

extern void hero_apply_reference_tilt_rotation(void *a, void *b, int c, float p, float q, float r);

extern void func_00282CF0_3(void *a, void *b, void *c);

extern void func_00282CC0_3(void *a, void *b, void *c);

#ifndef RAC2_T_VEC4_F41EB487E
#define RAC2_T_VEC4_F41EB487E
typedef struct {
    int a;
    int b;
    float c;
    float d;
} Vec4;
#endif

#ifndef RAC2_T_RESIDENTSTATE_F41EB487E
#define RAC2_T_RESIDENTSTATE_F41EB487E
typedef struct {
    u8 pad000[0x80];
    u8 area080[0x218 - 0x80];
    short h218;
    u8 pad21a[0x2a0 - 0x21a];
    Quadword q2A0;
    u8 pad2b0[0x2c0 - 0x2b0];
    u8 area2C0[0x31c - 0x2c0];
    float f31C;
    u8 pad320[0x34e - 0x320];
    short h34E;
    u8 pad350[0x22c3 - 0x350];
    u8 b22C3;
} ResidentState;
#endif



extern float func_L00_002D3A58_1(void *p);

extern void func_L00_002D3B58_1(void *a, void *b, float f);

extern void func_L00_002D3BD8_2(void *a, void *b, float f);

extern void func_00282CC0_28(void *a, void *b, void *c);

extern void func_00282C88_5(void *a);

extern void  func_002AF000_1(char *p, float a, float b, float c);

extern void  func_00282CC0_18(char *p, char *q, char *r);

extern int   func_002761F8_1(void *a, void *b, int c, int d, int e);

extern void  func_L00_002D36E0_1(void *p, int n, float a, float b, float c);

extern void  func_00282CF0_8(void *dst, void *src, void *arg);

extern float func_00283248_5(float a, float b);

extern float func_00282E20_3(void *p);

extern char  D_L00_001B8C80_2[];

extern char  g_hero_l00_position[];


typedef struct {
    u8 pad0[0x88];
    float f88;
    u8 pad8c[0xc];
    float f98;
    u8 pad9c[0x54];
    float vf0[4];
    u8 pad100[0x40];
    float v140[4];
    u8 pad150[0x20];
    float f170;
    u8 pad174[0x2c];
    float f1a0;
    u8 pad1a4[0xc];
    float f1b0;
    u8 pad1b4[0x4];
    int f1b8;
    u8 pad1bc[0xe4];
    float v2a0[4];
    u8 pad2b0[0x68];
    float f318;
    u8 pad31c[0x4];
    float f320;
    float f324;
    u8 pad328[0xd8];
    float f400;
    float f404;
    u8 pad408[0x658];
    float va60[4];
    float fa70;
    u8 pada74[0x1820];
    int f2294;
    u8 pad2298[0x220];
    float f24b8;
} State9598;
extern void hero_resolve_stick_direction(int, float);
extern void hero_steer_heading(int, float, float, float);
extern void hero_build_move_impulse(float, float);
extern void ref_L00_002B9598_0(int);
extern float FastCos(float);
extern float FastSin(float);
extern float FastVecDot(void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern float math_fabs(float);
extern int g_hero_state_flags;

/* Tilts the hero toward a reference up vector (the one at 0x2A0, or world up adjusted in mode
   2). In mode 1 with the halfword at 0x34E set, it also moves the position so that the point 0.8
   units up the hero's body stays where it was. */
void hero_update_lean_reference(void)
{
    u8 tilted_matrix[64];
    Vec4 target_up, old_center_offset, new_center_offset;
    float hi = 0.035f;
    float lo = 0.3f;

    *(Quadword *)&target_up = 0;
    *(Quadword *)&old_center_offset = 0;
    *(Quadword *)&new_center_offset = 0;

    target_up.c = 1.0f;
    old_center_offset.c = 0.8f;
    new_center_offset.c = 0.8f;

    func_002830C0_2(&old_center_offset, &old_center_offset, ((ResidentState *)&g_hero));

    *(Quadword *)&target_up = *(Quadword *)(Quadword *)g_hero.ground_normal;
    if (g_hero.gravity_mode == HERO_GRAVITY_TOWARD_REFERENCE_POINT) {
        func_00282D30_4(&target_up, g_hero.gravity_dir, -1.0f);
    }

    if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL && (g_hero.air_frames < 10 || g_hero.ground_distance < 1.0f))
        *(Quadword *)&target_up = *(Quadword *)(Quadword *)g_hero.ground_normal;

    if (g_hero.air_frames != 0 && g_hero.ground_tilt_timer != 0) {
        lo = 0.001f;
        hi = lo;
    }

    hero_apply_reference_tilt_rotation(&target_up, tilted_matrix, 0, hi, lo, 0.0f);

    if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL && g_hero.air_frames != 0) {
        func_002830C0_2(&new_center_offset, &new_center_offset, tilted_matrix);
        func_00282CF0_3(&g_hero.motion, &g_hero.motion, &new_center_offset);
        func_00282CC0_3(&g_hero.motion, &g_hero.motion, &old_center_offset);
    }
}


/* Slows a movement vector of the hero: drops its vertical part, shortens it to its former length
   less amount (never below zero) and adds it to the position. A vector of length 0.001 or less
   is cleared instead. */
void hero_shrink_vector_by_amount(float amount)
{
    char *vector = g_hero.motion.momentum;
    float reduction = amount;
    float length = func_L00_002D3A58_1(vector);
    float new_length;

    if (0.001f < length) {
        func_L00_002D3B58_1(vector, vector, 0.0f);
        new_length = length - reduction;
        if (new_length < 0.0f)
            new_length = 0.0f;
        func_L00_002D3BD8_2(vector, vector, new_length);
        func_00282CC0_28(vector - 112, vector - 112, vector);
    } else {
        func_00282C88_5(vector);
    }
}

/* Moves the hero's reference point toward where the stick points, correcting it so it stays on the ground and not in walls. */
void hero_steer_reference_point(void)
{
    float desired[4] __attribute__((aligned(16)));
    float original[4] __attribute__((aligned(16)));
    float previous[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float correction[4] __attribute__((aligned(16)));
    float opposition, limit, desired_length, angle, scale, step, length, adjustment;
    hero_resolve_stick_direction(0, 1.0f);
    hero_steer_heading(0, 0.02f, 0.2f, 0.061086535f);
    if (g_hero.state.current == HERO_STATE_WRENCH_COMBO) {
        if (g_hero.stick_magnitude < 0.2f) g_hero.motion.move_yaw = g_hero.motion.rot[2];
        g_hero.target_speed = 0.4f;
    } else if (g_hero.state.current == HERO_STATE_WRENCH_THROW) g_hero.target_speed = 0.0f;
    desired[0] = FastCos(g_hero.motion.move_yaw) * g_hero.target_speed * 0.09833333641290665f;
    desired[1] = FastSin(g_hero.motion.move_yaw) * g_hero.target_speed * 0.09833333641290665f;
    desired[2] = 0.0f;
    qcopy_nc(original, desired);
    if (g_hero.impulse_speed > 0.0f) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy_nc(previous, (g_hero.move_impulse));
        func_00282CC0_3(desired, desired, (g_hero.move_impulse));
        func_00282C88_5((g_hero.move_impulse));
    }
    opposition = -(g_hero.motion.velocity[0] * desired[0] + g_hero.motion.velocity[1] * desired[1]);
    if (opposition > 0.0f) {
        opposition /= func_00282E20_3(desired);
        opposition /= func_00282E20_3((g_hero.motion.velocity));
    }
    if (opposition > 1.0f) opposition = 1.0f;
    if (opposition < 0.0f) opposition = 0.0f;
    limit = g_hero.target_speed * 0.00068055559f;
    limit += opposition * 0.00055555557f;
    if (g_hero_state_flags) limit = 0.00030555556f;
    if (g_hero.state.current == HERO_STATE_WRENCH_COMBO && g_hero.state_timer < 15 && g_hero.motion.full_speed < 0.050000004f)
        limit = 0.0030555557f;
    if (g_hero.motion.full_speed > 0.09833333641290665f) limit = 0.0036111111f;
    if (g_hero.impulse_speed > 0.0f) {
        opposition = -FastVecDot(original, previous);
        length = FastVecLength(original);
        if (length > 0.0f) opposition /= length;
        length = func_00282E20_3(previous);
        adjustment = (length - opposition) / length * 0.00083333335f;
        if (g_hero.stick_magnitude < 0.3f && adjustment < 0.00083333335f) adjustment = 0.00083333335f;
        if (limit < adjustment) limit = adjustment;
    }
    func_00282CF0_3(delta, desired, (g_hero.motion.resolved_velocity_xy));
    delta[2] = 0.0f;
    if (FastVecLength(delta) > limit) vec_scale_to_length(delta, delta, limit);
    func_00282CC0_3((g_hero.motion.velocity), (g_hero.motion.resolved_velocity_xy), delta);
    if (g_hero.ground_slope > 0.087266475f) {
        angle = func_00283248_5(g_hero.ground_normal[0], g_hero.ground_normal[1]);
        scale = g_hero.ground_slope * 0.16976526f;
        step = g_hero.ground_slope * 0.0030062596779316664f;
        delta[0] = FastCos(angle) * scale;
        delta[1] = FastSin(angle) * scale;
        delta[2] = 0.0f;
        func_00282CF0_3(correction, delta, (g_hero.motion.velocity));
        correction[2] = 0.0f;
        if (FastVecLength(correction) > step) vec_scale_to_length(correction, correction, step);
        func_00282CC0_3((g_hero.motion.velocity), (g_hero.motion.velocity), correction);
    }
    qcopy_nc(delta, (g_hero.motion.velocity));
    delta[2] = 0.0f;
    ((State9598 *)&g_hero)->f400 = FastVecDot(delta, desired);
    desired_length = FastVecLength(desired);
    if (desired_length > 0.0f) *(float *)((char *)&g_hero + 0x400) /= desired_length * 0.09833333641290665f;
    ref_L00_002B9598_0(0);
    if (g_hero.ice_ground_pitch < 0.017453294f && g_hero.ground_pitch > 0.087266475f)
        func_00282D30_4((g_hero.motion.velocity), (g_hero.motion.velocity), FastCos(g_hero.ground_pitch));
    g_hero.ice_ground_pitch = g_hero.ground_pitch;
    if (math_fabs(g_hero.motion.pos[2] - g_hero.ground_z) < 0.15f) g_hero.motion.pos[2] = g_hero.ground_z;
}


/* The resident block the slot table lives in, and the two vector helpers. */


extern void transform_vector(void *a0, void *a1, void *a2);

extern float fast_arc_tan(float a, float b);

extern float math_shortest_angle_delta(float from, int selector, float to);

/* Transform the direction into resident space and return its selected angle delta. */
float hero_get_direction_angle_delta(void *direction, int selector)
{
    float local_direction[4];

    transform_vector(local_direction, direction, g_hero.inv_rot_matrix);
    return math_shortest_angle_delta(fast_arc_tan(local_direction[0], local_direction[1]), selector, 0.0f);
}

/* The resident id this forwards, and the helper it calls. */

extern int PlayMobySound(int index, int flags, char *object);

/* Forward the sound index, flags and resident object pointer; return the result. */
int hero_play_sound(int index, int flags)
{
    return PlayMobySound(index, flags, (char *)(int)g_hero.moby);
}


/* Stores the event ID, delay and argument in the first free slot of the hero's eight-entry
   queue. Drops the event if all slots are busy. */
void hero_queue_delayed_event(int event_id, int delay, int event_arg)
{
    Hero *hero = &g_hero;
    short *entry = (short *)((char *)(u8 *)hero + 0x23EC);
    int i;

    for (i = 0; i < 8; i++, entry += 4) {
        if (entry[0] != 0)
            continue;
        entry[0] = 1;
        entry[3] = event_arg;
        entry[2] = delay;
        entry[1] = event_id;
        return;
    }
}

/* The eight 8-byte entries func_L00_002B9C58 claims at resident +0x23EC. */
typedef struct {
    short pending;
    short id;
    short timer;
    short arg;
} DelayedSlot_9CA8;

extern struct {
    u8 pad0[0x149D];
    u8 b149D;
    u8 pad149e[0x23EC - 0x149E];
    DelayedSlot_9CA8 slots[8];
} D_00189E20_9CA8;

extern int FastDecTimer(void *);
extern void hero_play_footstep_sound_dust(int, int, int, int);

/* Ticks the timer of each of the eight entries; one whose timer reports 2 is cleared and
   fires: id 0x16 calls func_L00_002A61C8 with the resident byte at +0x149D, any other id
   goes to func_L00_002B9B88 with the entry's argument. */
void UpdateDelayedSounds(void)
{
    int i;
    short id;

    for (i = 0; i < 8; i++) {
        if (FastDecTimer(&D_00189E20_9CA8.slots[i].timer) == 2) {
            id = D_00189E20_9CA8.slots[i].id;
            D_00189E20_9CA8.slots[i].pending = 0;
            if (id == 0x16)
                hero_play_footstep_sound_dust(D_00189E20_9CA8.b149D, 1, 1, 0x32);
            else
                hero_play_sound(id, D_00189E20_9CA8.slots[i].arg);
        }
    }
}


extern int g_hero_ledge_move_flag;

extern void func_00283410_1(void *a, void *b);

extern void func_002833F0_1(void *a, void *b);

extern void hero_reset_speeds_and_vectors(void);

extern void level_release_slot_list(void *p);

extern void cancel_hero_item_animation(void);

extern void attachment_reset_all(void);

extern s32 hero_l00_set_move_state(int a0, int a1);

extern void anim_start_object_at_frame(int a0, int a1);

extern void hero_l00_update_ground_contact(void);

extern float func_00282E48_1(void *a, void *b);

extern void tracked_moby_set_state(int a0, int a1);

extern void global_object_start(void *a, int b);

extern void cam_reset_default(void);

extern void level_apply_nearest_env_preset(void *p);

/* The resident block, as far as func_L00_002B9D60 touches it. */
typedef struct {
    u8 pad000[0x34E];
    short h34E;
    u8 pad350[0x3A0 - 0x350];
    int i3A0;
    int flags3A4;
    u8 pad3a8[0x2290 - 0x3A8];
    char *object;
    u8 pad2294[0x229C - 0x2294];
    int i229C;
    u8 pad22a0[0x24EF - 0x22A0];
    u8 b24EF;
} ResidentState_9D60;

/* Reset the hero position and direction, the resident movement state and the related level objects. */
void hero_reset_position_and_direction(void *position, void *direction, int sound, int refresh)
{
    ResidentState_9D60 *res;
    char *hero = &g_hero.motion;

    qcopy(hero, position);
    res = (ResidentState_9D60 *)(hero - 0x80);
    qcopy(res->object + 0x10, position);
    qcopy(hero + 0x10, direction);

    func_00283410_1(res, hero + 0x10);
    func_002833F0_1(res->object + 0xC0, hero + 0x10);
    hero_reset_speeds_and_vectors();
    level_release_slot_list(hero + 0x1860);
    level_release_slot_list(hero + 0x19B0);

    res->flags3A4 &= ~1;
    res->flags3A4 &= ~2;
    res->h34E = 1;
    res->i3A0 = 0;
    res->b24EF = 0;

    cancel_hero_item_animation();
    attachment_reset_all();

    if (sound != -1)
        hero_l00_set_move_state(sound, 2);

    anim_start_object_at_frame(*(u8 *)(res->object + 0x43), *(u8 *)(res->object + 0x41));

    if (res->i229C == 0x11)
        g_hero_ledge_move_flag = 1;
    else
        g_hero_ledge_move_flag = 0;

    hero_l00_update_ground_contact();

    if (func_00282E48_1(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x250) < 1.0f)
        qcopy(g_hero.motion.pos, ((char *)&g_hero + 0x80) + 0x250);

    tracked_moby_set_state(0, 0);
    global_object_start(0, 0);

    if (refresh != 0)
        cam_reset_default();

    level_apply_nearest_env_preset(g_hero.moby);
}

/* Casts a 10 unit ray along what is probably the camera's view and, on a hit, stores the yaw and
   pitch from a point just ahead of and above the hero to the hit point. Returns 1 on a hit, 0
   otherwise. */
int hero_probe_ground_slope_ahead(void)
{
    char buf[48];
    char *view = D_L00_001B8C80_2;
    Hero *hero;
    float angle;

    func_002AF000_1(buf, 10.0f, *(float *)(view + 344), -*(float *)(view + 340));
    func_00282CC0_18(buf, buf, view + 320);
    hero = &g_hero;
    if (func_002761F8_1(view + 320, buf, 4, (int)hero->moby, 0)) {
        func_L00_002D36E0_1(buf + 16, 1, 0.5f, 0.0f, 0.5f);
        func_00282CF0_8(buf + 32, g_hero_l00_position, buf + 16);
        angle = func_00283248_5(*(float *)(buf + 32), *(float *)(buf + 36));
        hero->aim_yaw = angle;
        angle = func_00282E20_3(buf + 32);
        hero->aim_pitch = func_00283248_5(angle, *(float *)(buf + 40));
        return 1;
    }
    return 0;
}

/* The resident fields func_L00_002BA508 reads and writes. */


/* The level vector at +0x150 of the block func_L00_002BA410 queries. */
extern struct {
    u8 pad0[0x150];
    float x, y, z;
} D_L00_001B8C80_A508;

extern float FastAddRotations(float a, float b);
extern int moby_is_class_71(void *obj);
extern void vec_clear_128(void *m);
extern void cam_offset_point_by_side_direction(void *dst, void *src, float f);
extern void vec_build_spherical_offset(void *m, float a, float b, float c);
extern void euler_rotation_basis(void *dst, void *v);
extern void multiply_matrix3x3(void *dst, void *a, void *b);
extern void copy_matrix_rotation(void *dst, void *src);
extern void mat_get_euler_angles(void *src, void *dst);
extern void level_init_pending_slot(void *obj, void *area);
extern void level_append_record_to_table(void *area, int a, int b, float f);
extern void anim_start_blended(void *obj, int a, int b, int c);

/* Once per hero state, set up the object at resident +0x1220 (the special case uses a stored angle
   and the level vector at +0x150 of the block func_L00_002BA410 queries, otherwise the unit scale
   and the parent transform) and pass the composed transform to the object at +0xF0.
   Does nothing once the byte at +0x123A is set. */
void hero_setup_attached_object_transform(void)
{
    float scratch[4];
    u8 transform[48], level_transform[48], composed[64];
    Moby *object;
    char *record, *matrix;
    int special;

    if (g_hero.items[0].thrown)
        return;

    special = 0;
    if (g_hero.item_mode)
        special = 1;
    if (g_hero.state.current == HERO_STATE_LOOK || g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        special = 0;
        if (g_hero.state_timer > 20)
            special = 1;
    }

    if (special && !hero_probe_ground_slope_ahead()) {
        g_hero.aim_yaw = D_L00_001B8C80_A508.z;
        g_hero.aim_pitch = FastAddRotations(-D_L00_001B8C80_A508.y, 0.12217305600643158f);
    }

    object = g_hero.items[0].moby;
    if (!moby_is_class_71(object))
        return;
    g_hero.items[0].thrown = 1;
    if (special)
        hero_play_sound(17, 0);

    object->state = 10;
    record = object->pvars;
    if (g_hero.wall_probe_distance < 1.2f && g_hero.wall_normal_pitch > 0.6632251739501953f
        && !g_hero.wall_is_crate)
        *(short *)(record + 0x76) = 1;

    matrix = record + 0x40;
    vec_clear_128(matrix);
    if (!special)
        cam_offset_point_by_side_direction(matrix, matrix, 1.0f);
    else
        vec_build_spherical_offset(matrix, 1.0f, g_hero.aim_yaw, g_hero.aim_pitch);

    vec_clear_128(scratch);
    euler_rotation_basis(transform, scratch);
    if (special) {
        scratch[0] = D_L00_001B8C80_A508.x;
        scratch[1] = D_L00_001B8C80_A508.y;
        scratch[2] = D_L00_001B8C80_A508.z;
        euler_rotation_basis(level_transform, scratch);
        multiply_matrix3x3(transform, level_transform, transform);
    } else {
        multiply_matrix3x3(transform, g_hero.moby->rot_rows, transform);
    }
    copy_matrix_rotation(composed, transform);
    mat_get_euler_angles(composed, object->rot);

    *(int *)(record + 0x64) = 0;
    *(float *)(record + 0x60) = 0.38333335518836975f;
    if (g_hero.motion.platform_speed < 0.3333333432674408f) {
        level_init_pending_slot(object, ((u8 *)((char *)&g_hero + 0x1A30)));
        level_append_record_to_table(((u8 *)((char *)&g_hero + 0x1A30)), 48, 3, 0.0f);
        level_append_record_to_table(((u8 *)((char *)&g_hero + 0x1A30)), 23, 5, 0.0f);
    }
    anim_start_blended(object, 6, 0, 5);
}
