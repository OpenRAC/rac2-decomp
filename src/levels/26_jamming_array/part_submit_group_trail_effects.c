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

extern u8 *g_entity_base __attribute__((sda));

extern u16 *g_trail_group_id_lists[];

/* The walk below reads the group count and one word through $gp; the group table of id lists is
   absolute, and the entity base (D_L26_001B1C1C above, through $gp) is the bare `lui`/`lw` pair
   here, a second name sized over 8 bytes with `sda` in this -G8 unit. */
extern int g_trail_group_count __attribute__((sda));

extern u8 *D_L26_001B1C1C_1[3] __attribute__((sda));

extern char g_trail_ribbon_template[];

extern int g_trail_effect_word_a __attribute__((sda));

extern int g_trail_effect_word_b;

extern void part_draw_trail_ribbon(void *, int, void *, void *, int, int, int, int, float);

/* For every entity of the object's group, hands six slots of its private state (+0x80 and +0x100,
   the words at +0x190 and +0x194 and the float at +0x198) to the resident effect scheduler,
   together with the level's float template D_L26_002967A0 and the two words D_L26_001B0478 and
   D_L26_001B047C. */
void part_submit_group_trail_effects(Moby *object) {
    u16 *groupIds;
    Moby *entity;
    u8 *state;

    for (groupIds = g_trail_group_id_lists[(object->group)];
         (object->group) != 0xFF && (object->group) <= g_trail_group_count && groupIds != 0 &&
         ((groupIds != 0 && (short)groupIds[-1] >= 0) || groupIds == g_trail_group_id_lists[(object->group)]);
         groupIds++) {
        entity = D_L26_001B1C1C_1[0] + ((*groupIds & 0x7FFF) << 8);
        if (entity == 0)
            break;
        state = entity->pvars;
        part_draw_trail_ribbon(g_trail_ribbon_template, 6, state + 0x80, state + 0x100, *(int *)(state + 0x194),
                      *(int *)(state + 0x190), g_trail_effect_word_a, g_trail_effect_word_b, *(float *)(state + 0x198));
    }
}

/* Walks the record's live list and flags every entry whose id matches. */
/* func_L26_003DC128 is defined in L02_003CE9A8-g8.c. */

/* func_L26_003DBE18: while object[0x20] is 0 it seeds the private state (constants, the
   func_002B0360 sample of the position minus 1.5, and D_L26_001B05D8 degrees as radians with a
   random sign); then, when func_00282E48(position, D_L26_001B8B80) is below 24, it calls
   func_002A93B0 and sets object[0x6F] to 0x16, runs its per-frame helpers and returns 1 once the
   private byte +0x2E is 2. */
extern float g_flying_creature_turn_degrees __attribute__((sda));
extern unsigned short g_flying_creature_value_a __attribute__((sda));
extern unsigned short g_flying_creature_value_b;
extern float g_hero_l26_origin[4];
extern float gravity_get_center_distance(char *);
extern int math_random_int_below(int);
extern void enemy_spawn_child_parts(char *, char **, int, int);
extern void moby_set_state(unsigned char *, unsigned char, int);
extern void anim_start_blended(void *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern void moby_l26_set_group_alert_flag(void *);
extern int weapon_select_aim_target(void *, int, void *, int, float, float);
extern void matrix_from_basis_rows(void *, void *);
extern void gravity_get_up_direction(char *, char *, int);
extern void group_destroy_attached_parts(char *, char *);

/* Sets up a flying creature on its first frame. Each frame after that it reacts to the hero being
   close, updates its movement and returns 1 once it is finished and should be removed. */
int flying_creature_update_state(Moby *object) {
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
        *(unsigned short *)((char *)private + 0x1E2) = g_flying_creature_value_a;
        private->unk_1E4 = g_flying_creature_value_b;
        ((char *)private)[0x2E] = 1;
        object->flags |= 0x100;
        if (private->unk_20 == 0.0f) {
            private->unk_24 = 3;
            private->unk_20 = 3.0f;
        }
        enemy_spawn_child_parts((char *)object, (char **)((char *)private + 0x270), 0, 2);
        moby_set_state(object, 1, 0);
        if (object->next_seq) anim_start_blended(object, 0, 0, 0);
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
