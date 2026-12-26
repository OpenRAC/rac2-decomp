#include "common.h"
#include "structs/hero.h"

typedef int TI128 __attribute__((mode(TI)));


typedef int Quadword __attribute__((mode(TI)));
typedef struct { float x,y,z,w; } Vec4;
typedef struct {
    unsigned char pad0[0x270]; int contact;
    unsigned char pad274[0x2290-0x274]; void *object;
    unsigned char pad2294[8]; int activity;
    unsigned char pad22a0[0x14]; unsigned char state;
} MotionView;
typedef struct {
    unsigned char pad0[0x18]; int contact; int count;
    unsigned char pad20[0x20]; Vec4 normal;
} ContactView;
extern unsigned char g_collision_contact[];
#define CONTACT ((ContactView *)D_L20_001C0400)
extern float cam_get_view_space_vector_length(char *);
/* EE integer and FP argument banks retain their original order. */
extern void hero_build_relative_point(float *, float, float, int, float);
extern float vec_length_xy(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void cam_set_view_space_height(Quadword *, Quadword *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, void *, void *);
extern int GetCollHitMaterial(void);
extern float cam_get_view_space_angle(char *);
extern float FastVecDot(void *, void *);


extern u8 g_item_slot_to_record[];

extern char g_item_l20_record_table[];

extern s32 hero_slot_item_id(s32 index);

extern void weapon_wheel_init(void);
extern void UpdateRadialMenuSelection(void);
extern int DrawRadialSelectorPanel(void);
extern s32 hud_set_slot_contents(s32, s32, void *, void *, void *, s32, s32);
extern void cancel_hero_item_animation(void);
extern void UpdateHeroSlotCallbacks(void);
extern void level_release_slot_list(char *);
extern void hero_set_objects_flag_bit(void);
extern void hero_clear_tracked_slots(void);
extern void attachment_reset_all(void);
extern int level_run_slot_callback(s32);
extern void hero_clear_queued_anim(void);
extern void func_002A677C(s32);
extern s32 hero_l20_set_move_state(s32, s32);
extern void set_hero_animation(f32, s32, s32);
extern s32 g_pad_pressed_flags[];
extern void UpdateYeedilHeroCollisionCapsule(void);

typedef struct {
    unsigned char pad0[440];
    int state_timer;
    unsigned char pad1bc[148];
    float capsule_top;
    float capsule_bottom;
    float top_target;
    float bottom_target;
    float radius_target;
    float radius;
    float radius_velocity;
    unsigned char pad26c[27];
    unsigned char wall_hit;
    unsigned char pad288[184];
    int field340;
    unsigned char pad344[346];
    unsigned char past_jump_apex;
    unsigned char pad49f[13];
    short takeoff_frame;
    unsigned char pad4ae[10];
    float field4b8;
    unsigned char pad4bc[4054];
    unsigned char field1492;
    unsigned char pad1493[1];
    unsigned char base_condition;
    unsigned char pad1495[3583];
    int move_state;
    unsigned char pad2298[4];
    int control_mode;
    unsigned char pad22a0[4];
    int previous_control_mode;
    unsigned char pad22a8[8];
    int field22b0;
    unsigned char vehicle_mode;
} HeroCapsuleState;
extern float ApproachValue(float *, float, float);
extern float vec_distance_xy(char *, char *);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);


/* func_L20_002B7A48 is defined in L20_002B7A48-selector.c. */

/*W23E*/

/* func_L20_002B93E0 is defined in L20_002B7A48-g8.c (it reaches data through $gp). */

/* Puts the hero into a new mode (on foot or riding) and attaches it to the given object. */
void SetYeedilHeroVehicleMode(s32 new_mode, s32 move_state, char *attach_object)
{
    Hero *hero = &g_hero;
    s32 mode = new_mode;
    char *vehicle = attach_object;
    s32 state_id = move_state;
    Hero *block;

    cancel_hero_item_animation();
    hero->force_wrench = 1;
    UpdateHeroSlotCallbacks();
    *(s32 *)&hero->moby = (s32)hero->own_moby;
    level_release_slot_list((char *)(u8 *)hero + 0x18E0);
    level_release_slot_list((char *)(u8 *)hero + 0x1A30);
    *(s32 *)((s32)hero->moby + 0x9C) = -1;
    if (mode != 4 || hero->vehicle_mode != mode)
        hero_set_objects_flag_bit();
    hero_clear_tracked_slots();
    attachment_reset_all();
    block = &g_hero;
    block->vehicle_mode = mode;
    *(s32 *)&block->vehicle_moby = (s32)vehicle;
    *(s32 *)&block->moby = (s32)vehicle;
    if ((mode & 0xFF) == 1) {
        if (g_pad_pressed_flags[0] & 0x10) {
            hud_set_slot_contents(0x23, 0, (void *)weapon_wheel_init, (void *)UpdateRadialMenuSelection,
                          (void *)DrawRadialSelectorPanel, 0, 0);
            level_run_slot_callback(3);
        }
    }
    UpdateYeedilHeroCollisionCapsule();
    hero = &g_hero;
    hero->capsule_top = hero->capsule_top_target;
    hero->capsule_bottom = hero->capsule_bottom_target;
    *(u16 *)((s32)hero->moby + 0x34) |= 6;
    hero->anim_speed = 1.0f;
    hero->anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    func_002A677C((s32)hero->moby);
    hero->condition_anim = state_id;
    switch (mode) {
    case 1:
        hero->health.saved_hp = *(u16 *)&hero->health.hp;
        hero->health.hp = hero->health.vehicle_mode_hp;
        if (hero->health.hp >= 5)
            hero->health.hp = 4;
        break;
    case 4:
        qcopy(hero->motion.pos, vehicle + 0x10);
        qcopy(hero->motion.rot, vehicle + 0xF0);
        hero->health.saved_hp = *(u16 *)&hero->health.hp;
        hero->health.hp = 3;
    }
    hero_l20_set_move_state(state_id, 2);
    if (mode == 4)
        set_hero_animation(5.0f, 0xF, 0);
}


/* func_L20_002C5A48 is defined in L20_002C5A48-qcopy.c (its copies need the grouped-copy profile). */

/* func_L20_002C5D00 is defined in L20_002B7A48-g8.c (it reaches data through $gp). */

/* Grows or shrinks the hero collision capsule toward the size its current pose needs. */
void UpdateYeedilHeroCollisionCapsule(void)
{
    Hero *initial = &g_hero;
    switch (initial->vehicle_mode) {
    case HERO_AS_CLANK:
        initial->capsule_top_target = 0.5999999642372131f;
        initial->capsule_bottom_target = 0.45000001788139343f;
        initial->capsule_radius_target = 0.3f;
        break;
    case HERO_AS_RATCHET:
    case 4:
        initial->capsule_top_target = 0.8f;
        initial->capsule_bottom_target = 0.7f;
        initial->capsule_radius_target = 0.44999998807907104f;
        break;
    }
    if (g_hero.state.control_mode == HERO_MODE_JUMP) {
        if (g_hero.takeoff_frame < g_hero.state_timer && !g_hero.past_jump_apex)
            g_hero.capsule_bottom_target = g_hero.jump_capsule_bottom;
    } else if (g_hero.state.current == HERO_STATE_FALL) {
        g_hero.capsule_bottom_target = 0.5f;
    } else if (g_hero.state.current == HERO_STATE_CROUCH) {
        g_hero.capsule_top_target = 0.3500000238418579f;
    } else if ((unsigned)(g_hero.state.control_mode - 17) < 2) {
        g_hero.capsule_top_target = 0.0f;
        g_hero.capsule_bottom_target = 0.0f;
    } else if (g_hero.on_ice_ground && g_hero.grounded_frames) {
        g_hero.capsule_top_target = 0.8f;
        g_hero.capsule_bottom_target = 0.9f;
    } else if (g_hero.state.current == HERO_STATE_FREEZE_IN_WATER) {
        g_hero.capsule_radius_target = 0.8f;
    }
    if (!g_hero.wall_hit || g_hero.state.prev_control_mode == HERO_MODE_WATER_SURFACE ||
        g_hero.state.prev2_control_mode == HERO_MODE_WATER_SURFACE ||
        (g_hero.vehicle_mode == HERO_AS_RATCHET && g_hero.capsule_bottom < 0.53f) ||
        g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.in_water ||
        vec_distance_xy((char *)&(*(HeroCapsuleState *)((u8 *)&g_hero)) + 0x240, (char *)&(*(HeroCapsuleState *)((u8 *)&g_hero)) + 0x80) >
            g_hero.capsule_radius * 0.5f) {
        ApproachValue(&g_hero.capsule_top, g_hero.capsule_top_target, 0.02f);
        ApproachValue(&g_hero.capsule_bottom, g_hero.capsule_bottom_target, 0.02f);
        math_spring_float_to_goal(&g_hero.capsule_radius, &g_hero.capsule_radius_velocity,
                     g_hero.capsule_radius_target, 0.02f, 0.3f, 0.0666666701f);
    }
}

/* Checks for a wall in front of the hero and slides the hero along it instead of into it. */
void hero_slide_along_wall(int force)
{
    Vec4 offset, start, lowerOffset, lowerStart;
    float height, radius, angle;
    float lowerHeight;
    int kind;
    if (cam_get_view_space_vector_length((g_hero.motion.velocity)) < 0.0016666668f) return;
    height = 0.37f;
    radius = 0.5f;
    if ((unsigned int)(g_hero.state.control_mode - 0x11) < 2) {
        height = 0.0f;
        radius = 0.7f;
    } else if (g_hero.vehicle_mode == HERO_AS_CLANK) {
        height = 0.35f;
        radius = 0.27f;
    } else if (g_hero.vehicle_mode == 4) height = 0.35f;
    hero_build_relative_point(&offset.x, 0.0f, 0.0f, 1, height);
    lowerHeight = height * 0.3f;
    hero_build_relative_point(&lowerOffset.x, 0.0f, 0.0f, 1, lowerHeight);
    if (force || vec_length_xy((g_hero.motion.velocity)) < 0.01f) {
        vec_scale_to_length(&start, &g_hero, radius);
        vec_scale_to_length(&lowerStart, &g_hero, radius * 1.4f);
    } else {
        cam_set_view_space_height((Quadword *)&start, (Quadword *)(g_hero.motion.velocity), 0.0f);
        vec_scale_to_length(&start, &start, radius);
        FastVecScale(&lowerStart, &start, 1.4f);
    }
    kind = -1;
    FastVecAdd(&start, &start, &offset);
    FastVecAdd(&lowerStart, &lowerStart, &lowerOffset);
    if (CollLine(&lowerOffset, &lowerStart, 2, g_hero.moby, 0) && CONTACT->count > 0)
        kind = GetCollHitMaterial();
    angle = 0.0f;
    if (CollLine(&offset, &start, 2, g_hero.moby, 0) && CONTACT->count > 0)
        angle = cam_get_view_space_angle((char *)&CONTACT->normal);
    if (angle >= 0.8726647f || kind == 8 || kind == 12) {
        float dot;
        ((MotionView *)&g_hero)->contact = CONTACT->contact;
        cam_set_view_space_height((Quadword *)&CONTACT->normal, (Quadword *)&CONTACT->normal, 0.0f);
        vec_scale_to_length(&CONTACT->normal, &CONTACT->normal, 1.0f);
        dot = FastVecDot(&CONTACT->normal, (g_hero.motion.velocity));
        if (dot < 0.0f) {
            FastVecScale(&CONTACT->normal, &CONTACT->normal, -dot);
            FastVecAdd((g_hero.motion.velocity), (g_hero.motion.velocity), &CONTACT->normal);
        }
    }
}
