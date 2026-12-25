/* KEPT: built with -g (config/cflags.txt), whose line labels change the code. */
#include "structs/moby.h"

/* The start of the class data that Moby.pclass points to. */
typedef struct {
    u8 unk_00[0x46];
    /* 0x46 */ s16 kind;
} MobyClass;

/* The part of the hero that this file reads. */
typedef struct {
    u8 unk_000[0xBFE];
    /* 0xBFE */ s16 hit_sound_played; /* (assumed) */
} HeroState;

extern char g_hero_state[];
extern Moby *g_area_hit_targets[];
extern int PlayMobySound(int index, int mode, void *moby);
extern void hero_apply_mode_transform_reversed(void *out, void *position, float amount);
extern void part_l00_spawn_spark_pairs(void *position, int count);

/* Returns the kind of a moby's class, or 0 when it has none. */
static __inline__ int moby_kind(Moby *moby)
{
    MobyClass *pclass;
    return moby != 0 && (pclass = moby->pclass) != 0
        ? pclass->kind : 0;
}

/* Plays a sound once, then throws four pairs of sparks near each of the first count targets whose kind is 5 or 9. */
void part_emit_effects_at_nearby_mobys(void *source, int count)
{
    float position[4] __attribute__((aligned(16)));
    Moby **target;
    int kind;
    int targets_left;
    HeroState *hero;

    if (count != 0) {
        hero = (HeroState *)g_hero_state;
        if (hero->hit_sound_played == 0) {
            PlayMobySound(1, 0, source);
            hero->hit_sound_played = 1;
        }
        if (count > 0) {
            targets_left = count;
            target = g_area_hit_targets;
            do {
                kind = moby_kind(*target);
                if (kind == 5 || kind == 9) {
                    qcopy(position, (*target)->position);
                    hero_apply_mode_transform_reversed(position, position, 0.5f);
                    part_l00_spawn_spark_pairs(position, 4);
                }
                targets_left--;
                target++;
            } while (targets_left != 0);
        }
    }
}
