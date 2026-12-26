#include "common.h"
#include "structs/hit_info.h"
#include "pvars/sheep_shot.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/audio.h"

extern void QueueMobyImpact(struct Moby *moby, struct HitInfo *request);


typedef struct Globals {
    char pad[0x18];
    char *hero;
} Globals;

extern Globals g_collision_result;
extern char *g_collision_hero_owner;
extern u8 g_selected_weapon_index;

extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void sheep_shot_spawn_hit_sparks(void *, int, int);

/* Checks if a sheep shot hit something on its way. If it did, it hurts the target, makes sparks and starts to blow up. */
void sheep_shot_resolve_hit(Moby *arg, void *p) {
    SheepShotVars *st = arg->pvars;
    float vec[4];
    HitInfo fx;
    WeaponRow *e;
    float scale;
    int is2;
    int is3;
    char *pos = arg->position;

    if (CollLine(p, pos, 0, arg, 0) == 0) {
        return;
    }
    if (g_collision_result.hero != 0 && g_collision_result.hero != g_collision_hero_owner &&
        (*(short *)(*(char **)(g_collision_result.hero + 0x24) + 0x46) == 5 ||
         (*(u16 *)(g_collision_result.hero + 0x34) & 0x4000) != 0)) {
        vec_scale_to_length(vec, st, 1.0f);
        e = (WeaponRow *)&g_weapon_l00_table[g_selected_weapon_index].is_weapon;
        scale = 1.0f;
        is2 = e->is_weapon != 0 && e->level == 2;
        if (is2) {
            scale = 10.0f;
        }
        is3 = e->is_weapon != 0 && e->level == 3;
        if (is3) {
            scale = 15.0f;
        }
        make_hit_descriptor(&fx, arg, 0x210000, vec, scale);
        fx.strength = 3;
        fx.kind = 5;
        fx.source_class = (u16)arg->oclass;
        QueueMobyImpact(g_collision_result.hero, &fx);
        StartAttachedEffect(g_collision_result.hero, 0x4E, *(int *)(((char *)st->owner) + 0xB8));
        sheep_shot_spawn_hit_sparks(pos, 0xA, 1);
    }
    if (g_collision_result.hero == 0) {
        sheep_shot_spawn_hit_sparks(arg->position, 0xF, 0);
    }
    snd_play_from_class_bank(7, 0, arg, 0xE79);
    arg->state = 2;
}
