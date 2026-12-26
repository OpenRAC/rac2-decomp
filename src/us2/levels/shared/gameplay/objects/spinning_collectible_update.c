#include "names.h"
/* func_US2_L05_0042DB38, the USA v2.00 copy of func_L05_0042BDB0: the same C, where rename func_002B0A18 becomes func_US2_002B1880. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpinningCollectibleVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
} SpinningCollectibleVars;

extern int g_current_map_index MACRO_ADDR;
extern int D_001A79F0_gp SDATA(D_001A79F0);
extern u8 g_level_progress_flags[];
extern float g_collectible_speed_scale __attribute__((sda));
extern float g_collectible_bob_base __attribute__((sda));
extern float g_collectible_bob_amplitude __attribute__((sda));
extern float g_collectible_spin_x __attribute__((sda));
extern float g_collectible_spin_y __attribute__((sda));
extern float g_collectible_spin_z __attribute__((sda));
extern float g_collectible_spin_phase __attribute__((sda));
extern int g_collectible_sparkle_chance __attribute__((sda));
extern int g_collectible_update_count __attribute__((sda));
extern u8 *g_pickup_first_moby __attribute__((sda));
extern int g_collectible_spin_timer __attribute__((sda));
extern int g_collectible_state_word __attribute__((sda));
extern int g_collectible_flags[] __attribute__((sda));
extern float math_random_angle(void);
extern void moby_init_randomized_vars(void *);
extern float FastSin(float);
extern float FastAddRotations(float, float);
extern void part_draw_bolt_glow_rings(void *);
extern int math_random_int_below(int);
extern void part_spawn_sparkle_drift(void *);
extern float fast_vec_dist(void *, void *);
extern void value_set_entry_by_index_us2(int, int);
extern int MemcardSave(int, int);
extern int PlayMobySound(int, int, void *);
extern void DeleteMoby(void *);
extern void cam_blend_moby_update(void *);
extern void bobbing_l01_moby_update(void *);
extern void anim_start_blended(void *, int, int, int);
extern void set_hero_animation(int, int, float);
extern int fast_dec_word_timer(void *);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern void cam_set_mode_state(int);

typedef union { float f[0x40]; int i[0x40]; s16 h[0x80]; u16 uh[0x80]; } Fields;

/* Spinning collectible: sets up the spin, bobs and sparkles, and is collected when the hero gets near (v2.00 copy). */
void spinning_collectible_update_us2(Moby *actor)
{
    SpinningCollectibleVars *state = actor->pvars;
    int i;
    Hero *hero;
    switch (actor->state) {
    case 0:
        if (state->unk_00 == -1 || g_level_progress_flags[state->unk_00 + (D_001A79F0_gp << 2)] != 0) {
            DeleteMoby(actor);
            return;
        }
        qcopy(state->unk_10, actor->position);
        state->unk_10[3] = ((Fields *)actor)->f[0xF8 / 4];
        ((Fields *)actor)->f[0xF0 / 4] = math_random_angle();
        ((Fields *)actor)->f[0xF4 / 4] = math_random_angle();
        ((Fields *)actor)->f[0xF8 / 4] = math_random_angle();
        ((Fields *)actor)->f[0xFC / 4] = math_random_angle();
        ((Fields *)state)->f[0x68 / 4] = g_collectible_spin_x * 0.00029088825f;
        ((Fields *)state)->f[0x64 / 4] = g_collectible_spin_y * 0.00029088825f;
        state->unk_60 = g_collectible_spin_z * 0.00029088825f;
        if (((Fields *)actor)->h[0x32 / 2] < 64)
            ((Fields *)actor)->h[0x32 / 2] = 64;
        actor->state = 1;
        moby_init_randomized_vars(actor);
        return;
    case 1:
        ((Fields *)actor)->f[0x2C / 4] = actor->pclass->scale * g_collectible_speed_scale;
        ((Fields *)actor)->f[0x18 / 4] = state->unk_10[2] + g_collectible_bob_base +
                                  g_collectible_bob_amplitude * FastSin(((Fields *)actor)->f[0xFC / 4]);
        ((Fields *)actor)->f[0xF0 / 4] = FastAddRotations(((Fields *)actor)->f[0xF0 / 4], g_collectible_spin_x * 0.00029088825f);
        ((Fields *)actor)->f[0xF4 / 4] = FastAddRotations(((Fields *)actor)->f[0xF4 / 4], g_collectible_spin_y * 0.00029088825f);
        ((Fields *)actor)->f[0xF8 / 4] = FastAddRotations(((Fields *)actor)->f[0xF8 / 4], g_collectible_spin_z * 0.00029088825f);
        ((Fields *)actor)->f[0xFC / 4] = FastAddRotations(((Fields *)actor)->f[0xFC / 4], g_collectible_spin_phase * 0.00029088825f);
        part_draw_bolt_glow_rings(actor);
        if (math_random_int_below(g_collectible_sparkle_chance) == 0)
            part_spawn_sparkle_drift(actor);
        if (fast_vec_dist(g_pickup_first_moby + 0x10, actor->position) < 1.5f) {
            g_collectible_spin_timer = 180;
            value_set_entry_by_index_us2(0x124B, -1);
            g_level_progress_flags[state->unk_00 + (g_current_map_index << 2)] = 1;
            g_collectible_update_count++;
            MemcardSave(0, -1);
            PlayMobySound(1, 0, actor);
            DeleteMoby(actor);
        }
        return;
    case 2:
        g_collectible_flags[1] = 1;
        cam_blend_moby_update(actor);
        qcopy(actor->position, g_hero.motion.pos);
        qcopy(actor->rot, ((char *)&g_hero + 0x80) + 0x10);
        if (actor->seq == 1) {
            bobbing_l01_moby_update(actor);
            if (math_random_int_below(10) == 0)
                part_spawn_sparkle_drift(actor);
            if (actor->anim_flags & MOBY_ANIM_ENDED) {
                if (actor->next_seq != 0)
                    anim_start_blended(actor, 0, 0, 0);
                actor->in_view = 0;
                ((Fields *)actor)->uh[0x34 / 2] |= 1;
                for (i = 3; i >= 0; i--)
                    part_spawn_sparkle_drift(actor);
            }
        }
        hero = &g_hero;
        if (hero->anim_flags & 2)
            set_hero_animation(0, 0, 30.0f);
        if (actor->seq == 0 && fast_dec_word_timer((u8 *)state + 0x6C) != 0) {
            g_collectible_spin_timer = 180;
            value_set_entry_by_index_us2(0x1234, -1);
            g_level_progress_flags[state->unk_00 + (g_current_map_index << 2)] = 1;
            g_collectible_update_count++;
            g_collectible_state_word = 0;
            hero_reset_position_and_direction(&hero->motion, hero->motion.rot, 0, 0);
            cam_set_mode_state(0);
            MemcardSave(0, -1);
            DeleteMoby(actor);
        }
        break;
    }
}
