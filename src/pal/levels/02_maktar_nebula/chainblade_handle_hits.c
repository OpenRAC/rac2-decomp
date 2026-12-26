#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ChainbladePalVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 pad_2A[0x4];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x8];
    /* 0x37 */ u8 unk_37;
    /* 0x38 */ void *unk_38;
    /* 0x3C */ u8 pad_3C[0xC];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x41];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x18];
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ f32 unk_BC;
    /* 0xC0 */ u8 pad_C0[0x17];
    /* 0xD7 */ u8 unk_D7;
    /* 0xD8 */ u8 pad_D8[0x38];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 pad_124[0x18];
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ u8 pad_148[0x9C];
    /* 0x1E4 */ f32 unk_1E4;
    /* 0x1E8 */ u8 pad_1E8[0x11];
    /* 0x1F9 */ u8 unk_1F9;
    /* 0x1FA */ u8 pad_1FA[0x16];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ u8 pad_214[0xEC];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ u8 pad_304[0x8];
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ void *boss;
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ s16 unk_318;
    /* 0x31A */ s16 unk_31A;
    /* 0x31C */ u8 pad_31C[0x6];
    /* 0x322 */ s16 unk_322;
    /* 0x324 */ s16 unk_324;
    /* 0x326 */ u8 pad_326[0x8];
    /* 0x32E */ s16 unk_32E;
    /* 0x330 */ s16 hit_cooldown;
} ChainbladePalVars;

extern int g_chainblade_story_active __attribute__((sda));
extern int g_boss_damage_totals[];
extern float g_camera_l02_position[4];
extern int FloatToInt(float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
extern void *moby_get_hit(char *, int, int);
extern int moby_apply_damage_to_object_pal(char *, void *, int);
extern void anim_start_blended_pal(char *, int, int, int);
extern void brawler_advance_damage_stage(char *);
extern void arena_set_current_boss(void *, void *);
extern void chainblade_reset_to_idle(char *);
extern int weapon_select_aim_target(char *, int, int, int, float, float);

/* Sets up the Chainblade's starting values on its first frame, then handles the hits it takes and the hurt animations. */
void chainblade_handle_hits_pal(Moby *self) {
    ChainbladePalVars *state = self->pvars;
    char *damage;

    if (self->state == 0) {
        g_chainblade_story_active = 1;
        state->unk_48 = FloatToInt(15.0f);
        state->unk_4A = FloatToInt(24.0f);
        state->unk_D7 = 1;
        state->unk_29 = 1;
        state->unk_1F9 = 1;
        state->unk_32E = 0;
        *(int *)&state->boss = 0;
        state->unk_318 = 0;
        state->unk_31A = 0;
        state->unk_300 = 0;
        state->unk_8C = 0.006f;
        state->unk_94 = 5.0f;
        state->unk_9C = 0.15f;
        state->unk_BC = 0.25f;
        state->unk_B8 = 0.1f;
        state->unk_28 = 3;
        state->unk_110 = state->unk_90 = 3.0f;
        state->unk_114 = 2.0f;
        state->unk_11C = state->unk_118 = state->unk_1E4 = 0.5f;
        state->unk_120 = 1.1344641f;
        state->unk_140 = 0.52359885f;
        state->unk_144 = 0.01f;
        state->unk_13C = 0.008f;
        chainblade_reset_to_idle(self);
    }
    if (self->in_view) {
        if (fast_vec_dist(self->position, g_camera_l02_position) < 60.0f) {
            moby_update_ground_check(self);
            self->shadow_range = 0x38;
        }
    }
    if (state->hit_cooldown == 0) {
        damage = moby_get_hit(self, 0x10000, 0);
        if (damage) {
            if (self->state < 5 ||
                (self->state == 10 && state->unk_324 < 5))
                *(int *)(damage + 0x2C) = 0;
            {
                char *source = *(char **)(damage + 0x20);
                if (source) {
                    if (*(short *)(source + 0xAA) == 0xC89 || *(short *)(source + 0xAA) == 0xBFE)
                        *(float *)(damage + 0x2C) *= 0.3f;
                }
            }
            g_boss_damage_totals[state->unk_37] += (int)(*(float *)(damage + 0x2C) * 32.0f);
        }
        if (moby_apply_damage_to_object_pal(self, (char *)state + 0x60, 0)) {
            if (self->collision == 0)
                self->collision = self->pclass->collision;
            {
                char *source = state->unk_38;
                if (source && *(short *)(source + 0xAA) != 0x47 && *(short *)(source + 0xAA) != 0)
                    g_chainblade_story_active = 0;
            }
            if (self->behavior == 4) {
                if (self->next_seq != 16)
                    anim_start_blended_pal(self, 16, 0, 2);
            }
            if (self->behavior == 3 && state->unk_20 <= 0.0f) {
                if (self->next_seq != 4)
                    anim_start_blended_pal(self, 4, 0, 2);
            }
        }
        if (self->state != 0 && state->unk_2E == 2) {
            char *source = state->boss;
            if (source && *(unsigned char *)(source + 0x20) != 0xFE &&
                *(unsigned char *)(source + 0x20) != 0xFD && *(unsigned char *)(source + 0x20) >= 3) {
                brawler_advance_damage_stage(source);
                arena_set_current_boss(self->parent, state->boss);
            }
            chainblade_reset_to_idle(self);
        }
    }
    state->unk_322 = weapon_select_aim_target(self, state->unk_314, 0, 0, 100.0f, 100.0f);
    state->unk_30C = state->unk_210;
}
