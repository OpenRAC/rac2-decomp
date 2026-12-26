#include "names.h"
/* func_PAL_L26_003E0168, the PAL copy of func_L26_003DBE18: the same C, where the two tuning
   words are read as ints and scaled to 50 Hz before they go to the halfwords at 0x1E2 and 0x1E4. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingCreatureVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x5A];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 height;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x64];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ u8 pad_108[0xD4];
    /* 0x1DC */ f32 angle;
    /* 0x1E0 */ u8 pad_1E0[0x2];
    /* 0x1E2 */ u16 unk_1E2;
    /* 0x1E4 */ u16 unk_1E4;
    /* 0x1E6 */ u8 pad_1E6[0x2A];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ u8 pad_214[0x10];
    /* 0x224 */ s16 unk_224;
} FlyingCreatureVars;

extern float g_flying_creature_turn_degrees __attribute__((sda));
extern int g_flying_creature_value_a __attribute__((sda));
extern int g_flying_creature_value_b;
extern float g_hero_l26_origin[4];
extern float gravity_get_center_distance(char *);
extern int math_random_int_below(int);
extern void enemy_spawn_child_parts(char *, char **, int, int);
extern void moby_set_state(unsigned char *, unsigned char, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void moby_l26_set_group_alert_flag(void *);
extern int weapon_select_aim_target(void *, int, void *, int, float, float);
extern void matrix_from_basis_rows(void *, void *);
extern void gravity_get_up_direction(char *, char *, int);
extern void group_destroy_attached_parts(char *, char *);

int flying_creature_update_state_pal(Moby *object) {
    FlyingCreatureVars *private = object->pvars;
    float height;
    float turn;
    if (object->state == 0) {
        private->unk_98 = 3;
        private->unk_80 = 1.0f;
        ((char *)private)[0x60] = 7;
        private->unk_84 = 0.8f;
        private->unk_8C = 0.15f;
        height = gravity_get_center_distance(object->position) - 1.5f;
        turn = g_flying_creature_turn_degrees;
        private->unk_100 = 1.0f;
        turn *= 0.017453294f;
        private->height = height;
        private->unk_104 = 0.5f;
        {
            int flip = math_random_int_below(2);
            float angle = turn;
            if (flip) angle = -angle;
            *(float *)((char *)private + 0x1DC) = angle;
        }
        *(unsigned short *)((char *)private + 0x1E2) = ((s32)(g_flying_creature_value_a) * 5 + 2) / 6;
        private->unk_1E4 = ((s32)(g_flying_creature_value_b) * 5 + 2) / 6;
        ((char *)private)[0x2E] = 1;
        object->flags |= MOBY_OWN_MATRIX;
        if (private->unk_20 == 0.0f) {
            private->unk_24 = 3;
            private->unk_20 = 3.0f;
        }
        enemy_spawn_child_parts((char *)object, (char **)((char *)private + 0x270), 0, 2);
        moby_set_state(object, 1, 0);
        if (object->next_seq) anim_start_blended_pal(object, 0, 0, 0);
    }
    if (object->in_view && fast_vec_dist(object->position, g_hero_l26_origin) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 0x16;
    }
    if (moby_apply_damage_to_object(object, (char *)private + 0x50, 0)) moby_l26_set_group_alert_flag(object);
    private->unk_224 = weapon_select_aim_target(object, private->unk_210, 0, 0, 16.0f, 0.0f);
    matrix_from_basis_rows((char *)private + 0x230, object->rot_rows);
    gravity_get_up_direction(object->position, (char *)private + 0x260, 0);
    if ((unsigned char)((char *)private)[0x2E] == 2) {
        group_destroy_attached_parts((char *)object, (char *)private + 0x270);
        return 1;
    }
    return 0;
}
