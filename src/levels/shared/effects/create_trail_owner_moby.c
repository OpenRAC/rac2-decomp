#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "structs/moby.h"

/* Kept in its own -G8 unit: CreateTrailOwnerMoby reads and writes small data through $gp. */

extern char *g_trail_owner __attribute__((sda));
extern unsigned char g_voice_bank_index[];
extern char *g_moby_classes_l00[];
extern int g_trail_point_counts[] MACRO_ADDR;
extern int g_tesla_barrier_effects[] MACRO_ADDR;
extern short g_tesla_ribbon_ids[] MACRO_ADDR;
extern VecQuad g_trail_up_vectors MACRO_ADDR, g_trail_forward_vectors MACRO_ADDR, g_trail_side_vectors MACRO_ADDR,
    g_trail_cross_vector MACRO_ADDR;
extern float g_trail_effect_length __attribute__((sda));
extern float g_electric_ribbon_alpha_scale __attribute__((sda));
extern char g_effect_trail_histories[];
extern void fade_set_level(int);

/* State block of the created object; only the fields used here. */
typedef struct {
    float f00;
    char pad04[0xC - 0x4];
    int f0C;
    int f10;
    int countdown;
    short entries[4];
    int words[4];
} OwnerState;

/* Creates the single object of this kind (0x1192 when mode is set, 0xA5C otherwise) unless one
   exists or the gate refuses, builds its basis from its angles, stores the scaled basis
   vectors and their combinations in the shared tables, clears the per-slot tables and resets
   the object's state block. Returns the object, or 0 when nothing was created. */
unsigned char *CreateTrailOwnerMoby(int mode)
{
    Moby *owner;
    OwnerState *state;
    float *up;
    float *side;
    VecQuad *position;
    short *entries;
    int *words;

    if (g_trail_owner != 0) {
        AllocateSoundVoice(*(char **)(g_moby_classes_l00[g_voice_bank_index[0]] + 0x28) + 0x80,
                      0, 0, ((VecQuad *)g_hero.motion.pos), 0x400);
        return 0;
    }
    if (weapon_spend_ammo(45, 1) == 0) {
        AllocateSoundVoice(*(char **)(g_moby_classes_l00[g_voice_bank_index[0]] + 0x28),
                      0, 0, ((VecQuad *)g_hero.motion.pos), 0x400);
        return 0;
    }

    owner = (Moby *)CreateMoby(mode ? MOBY_CLASS_TESLA_BARRIER : MOBY_CLASS_SHIELD_CHARGER);
    if (owner != 0) {
        state = owner->pvars;
        g_trail_owner = (char *)owner;
        owner->flags |= 0x41;
        owner->update_dist = 0xFF;
        owner->state = 1;
        euler_rotation_basis(owner->rot_rows[0], owner->rot);
        up = owner->rot_rows[2];
        position = owner->position;
        side = owner->rot_rows[1];

        {
            int n;

            for (n = 3; n >= 0; n--)
                g_trail_point_counts[n] = 0;
        }
        vec_scale_to_length(g_effect_trail_histories, owner->rot_rows[0], g_trail_effect_length);
        qcopy(&g_trail_up_vectors, up);
        vec_scale_to_length(g_effect_trail_histories + 0x140, side, g_trail_effect_length);
        qcopy(&g_trail_forward_vectors, owner->rot_rows[0]);
        vec_scale_to_length(g_effect_trail_histories + 0x280, up, g_trail_effect_length);
        qcopy(&g_trail_side_vectors, side);
        FastVecAdd(g_effect_trail_histories + 0x3C0, owner->rot_rows[0], up);
        entries = state->entries;
        vec_scale_to_length(g_effect_trail_histories + 0x3C0, g_effect_trail_histories + 0x3C0, g_trail_effect_length);
        words = state->words;
        FastVecCross(&g_trail_cross_vector, g_effect_trail_histories + 0x3C0, side);

        {
            int n;

            for (n = 7; n >= 0; n--)
                g_tesla_barrier_effects[n] = 0;
        }
        {
            int n;

            for (n = 4; n >= 0; n--)
                g_tesla_ribbon_ids[n] = 0;
        }
        g_electric_ribbon_alpha_scale = 1.0f;

        fade_set_level(mode);
        state->f00 = fade_get_value();
        qcopy(position, ((VecQuad *)g_hero.motion.pos));
        state->f0C = -1;
        state->f10 = 0;
        state->countdown = 30;
        {
            int n;

            for (n = 3; n >= 0; n--)
                entries[n] = 0;
        }
        {
            int n;

            for (n = 3; n >= 0; n--)
                words[n] = 0;
        }
        PlayMobySound(1, 0, owner);
    }
    return (unsigned char *)owner;
}
