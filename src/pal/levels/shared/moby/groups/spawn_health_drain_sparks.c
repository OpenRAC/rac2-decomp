#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "globals/health_drain_slots.h"

#include "structs/vector.h"

typedef struct { u32 color[2]; } EffectPalette;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x14];
    /* 0x1C */ f32 unk_1C;
} SpawnHealthDrainSparksProperties;

extern HealthDrainSlots g_health_l00_drain_slots[30];
extern EffectPalette g_effect_palette_table[];
extern char *SpawnSpinningSparkParticle_pal(float, float, float, float, char *, int, char *, unsigned int, int);

/* Scheduled by UpdateHealthDrainSlots. Emits two randomized spark particles around the object of each
   occupied slot, tinted with one of the palette's two colours. */
void SpawnHealthDrainSparks_pal(char *object)
{
    float reference[4];
    float position[4];
    float direction[4];
    EffectPalette palette;
    Particle *particle;
    Moby *owner;
    float magnitude;
    float angle;
    float elevation;
    int kind;
    int i;
    int j;
    int index;

    for (i = 0; i < 30; i++) {
        if (g_health_l00_drain_slots[i].object != 0) {
            HealthDrainSlots *slot = &g_health_l00_drain_slots[i];

            gravity_get_up_direction(slot->object->position, reference, 1);
            FastVecScale(reference, reference, slot->object->bsphere[3] * 0.0007812f);
            owner = slot->object;
            reference[0] += owner->bsphere[0] * 0.0009765f;
            reference[1] += owner->bsphere[1] * 0.0009765f;
            reference[2] += owner->bsphere[2] * 0.0009765f;
            for (j = 0; j < 2; j++) {
                vec_clear_128(direction);
                direction[2] = math_random_float_range(PAL_SPEED(PER_SEC(1)), 0.030000001f);
                magnitude = math_random_float_range(0.5f, 0.75f);
                magnitude = slot->object->bsphere[3] * (magnitude * 0.0009765f);
                angle = math_random_angle();
                elevation = math_random_angle();
                vec_build_spherical_offset(position, magnitude, angle, elevation);
                owner = slot->object;
                position[0] += owner->bsphere[0] * 0.0009765f;
                position[1] += owner->bsphere[1] * 0.0009765f;
                position[2] += owner->bsphere[2] * 0.0009765f;
                kind = math_random_int_range(1, 5);
                particle = SpawnSpinningSparkParticle_pal(0.0f, 1.0f, 1.01f,
                                         math_random_float_range(0.25f, 1.0f) * 210000.0f,
                                         (char *)position, kind, (char *)direction, 0x5A182, 1);
                palette = g_effect_palette_table[0];
                if (particle != 0) {
                    SpawnHealthDrainSparksProperties *properties = particle->data;

                    index = rand() % 2;
                    particle->blend = palette.color[index];
                    particle->timer = 29;
                    particle->draw_range = FloatToInt(4.0f) + 64;
                    properties->unk_1C = IntToFloat(4);
                    properties->unk_04 = 3;
                    ((u8 *)properties)[0xA] = math_random_int_range(64, 128);
                    ((u8 *)properties)[0xB] = (*(char *)(&particle->timer));
                }
            }
        }
    }
}
