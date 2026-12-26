#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EnemyInitVars {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s8 unk_28;
    /* 0x29 */ u8 pad_29[0x7];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x14];
    /* 0x48 */ s8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ s8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x15];
    /* 0x60 */ s8 unk_60;
    /* 0x61 */ u8 pad_61[0x1F];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x64];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 pad_114[0x1C];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0x90];
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ u8 pad_1D8[0x4];
    /* 0x1DC */ f32 unk_1DC;
    /* 0x1E0 */ u8 pad_1E0[0x2];
    /* 0x1E2 */ s16 unk_1E2;
    /* 0x1E4 */ s16 unk_1E4;
    /* 0x1E6 */ u8 pad_1E6[0x2];
    /* 0x1E8 */ s8 unk_1E8;
    /* 0x1E9 */ s8 unk_1E9;
    /* 0x1EA */ u8 pad_1EA[0x26];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ u8 pad_21C[0xC4];
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ u8 pad_2F0[0x24];
    /* 0x314 */ s16 unk_314;
    /* 0x316 */ u8 pad_316[0xE];
    /* 0x324 */ f32 unk_324;
    /* 0x328 */ f32 unk_328;
    /* 0x32C */ u8 pad_32C[0xC];
    /* 0x338 */ s16 unk_338;
} EnemyInitVars;

extern void DeleteMoby(void *);
extern float math_random_angle(void);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int g_tether_lock_active __attribute__((sda));
extern char g_camera_l02_position[];
extern float func_002A7878_range(float, float) __asm__("func_002A7878");
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern float fast_vec_dist(void *, void *);
extern int g_current_map_index[] __attribute__((sda));
extern char *g_enemy_init_table __attribute__((sda));
extern char g_arena_anchor_pos[] __attribute__((sda));
extern float coll_get_ground_distance_below(void *, void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void chickenbot_alert_group(void *);
extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern void gravity_get_up_direction(void *, void *, int);

/* Sets up an enemy when it first appears, with its speed, size and turn limits. Then it checks
   hits and plays its starting animation. */
void enemy_init_pal(Moby *obj) {
    EnemyInitVars *vars = obj->pvars;
    char *entry;
    int hit;
    if (obj->state == 0) {
        if (g_current_map_index[0] == 26) {
            if (g_tether_lock_active == 0) return;
            coll_get_ground_distance_below(obj->position, obj, obj->position);
            vars->unk_338 = 1;
            obj->ray_collision = 3;
            obj->flags |= MOBY_OWN_MATRIX;
            vars->unk_90 = fast_vec_dist(obj->position, g_arena_anchor_pos) - 1.5f;
        } else {
            obj->ray_collision = 12;
            vars->unk_90 = obj->position[2] - 1.0f;
        }
        if (vars->unk_210 == -1) {
            DeleteMoby(obj);
            return;
        }
        entry = g_enemy_init_table + vars->unk_210 * 0x30;
        if (*(short *)(entry + 0x30)) {
            vars->unk_13C = vars->unk_218 = **(int **)(entry + 0x3c);
        } else vars->unk_218 = -1;
        vars->unk_324 = func_002A7878_range(1.0f, 1.332999945f);
        obj->scale = obj->pclass->scale * vars->unk_324;
        vars->unk_48 = FloatToInt(15.0f);
        vars->unk_4A = FloatToInt(6.4f);
        vars->unk_98 = 3;
        vars->unk_80 = 0.2f;
        vars->unk_84 = 0.2f;
        vars->unk_8C = 0.4f;
        vars->unk_108 = 0.4f;
        vars->unk_134 = 0.05f;
        vars->unk_60 = 11;
        vars->unk_28 = 3;
        vars->unk_30 = 0.3330000043f;
        vars->unk_104 = vars->unk_324 * 0.2f;
        vars->unk_100 = vars->unk_324 * 0.3f;
        vars->unk_10C = 0.4f;
        vars->unk_110 = 1.57079649f;
        vars->unk_130 = 0.52359885f;
        vars->unk_138 |= 0x280;
        vars->unk_1DC = math_random_signed_float_range(18.0f, 22.0f) * 0.01745329425f;
        vars->unk_1E2 = 100;
        vars->unk_1E4 = 150;
        vars->unk_1E8 = 7;
        vars->unk_1E9 = 6;
        vars->unk_1D4 = 3.0f;
        vars->unk_1D0 = 0.080000006f;
        vars->unk_328 = math_random_angle();
        if (vars->unk_214) {
            obj->collision = 0;
            obj->flags = (obj->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xefff;
            moby_set_state(obj, 13, 4);
            if (obj->next_seq != 10) anim_start_blended_pal(obj, 10, 0, 0);
        } else {
            moby_set_state(obj, 1, 0);
            if (obj->next_seq) anim_start_blended_pal(obj, 0, 0, 0);
        }
        qcopy(vars->unk_2E0, obj->position);
    }
    if (obj->in_view && fast_vec_dist(obj->position, g_camera_l02_position) < 24.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range = 22;
    }
    hit = moby_apply_damage_to_object_pal(obj, (char *)vars + 0x50, 0);
    if (hit) {
        chickenbot_alert_group(obj);
        if (hit >= 4) moby_set_state(obj, 12, -1);
    }
    if ((unsigned int)(obj->behavior - 3) >= 2)
        vars->unk_314 = weapon_select_aim_target(obj, vars->unk_210, 16.0f, 0.0f, 0, 0);
    if (vars->unk_338) gravity_get_up_direction(obj->position, (char *)vars + 0x300, 0);
}

extern int FastDecTimer(void *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern void value_set_and_smooth_pal(void *, void *, int, float, int);

/* Clears the two angle words at +0x310 and +0x312 and counts up the +0x96 word, then runs the
   two placement helpers on the sub-object at +0x260. */
void moby_reset_turn_place_pal(Moby *a0) {
    char *p = a0->pvars;
    char *q;
    unsigned short n;

    FastDecTimer(p + 0x310);
    FastDecTimer(p + 0x312);
    n = a0->state_time;
    if (n <= 0xFFFE)
        a0->state_time = n + 1;
    q = p + 0x260;
    moby_update_eased_node(a0, q, 0, 0.0432f, 0.43200004f);
    value_set_and_smooth_pal(a0, q, 0, 1.79999995231628417968750f, 1);
}
