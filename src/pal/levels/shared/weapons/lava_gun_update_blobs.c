/* lava_gun_update_blobs_pal, the PAL copy of lava_gun_update_blobs: the same C, where rename part_spawn_white_flash becomes part_spawn_white_flash_pal; rename StartAttachedEffect becomes StartAttachedEffect_pal. */
#include "common.h"
#include "units.h"
#include "structs/collision.h"
#include "pvars/damosel_lava_gun.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/collision.h"

/* lava_gun_update_blobs_pal reads its entry table through $gp, hence -G8. */

typedef struct { Vec4 pos, vel, accel; int next, active, handle, pad; } LavaGunBlobsEntry;

extern LavaGunBlobsEntry *g_lava_gun_ring_entries __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern char g_nearby_mobys_l00[];
extern WeaponRow g_weapon_table_l00[] NOT_SDA;

extern void part_spawn_white_flash_pal(void *, void *, int, float);
extern int StartAttachedEffect_pal(void *, int, void *);
extern void SpawnRandomTaperedQuadPair(void *, void *, void *, void *);
extern void part_spawn_debris_piece(void *, void *, void *);
extern int coll_process_hit(void *, int, void *, int, float);

/* Moves the Lava Gun blobs one step. A blob that lands sticks to the surface and splashes, and it hurts any enemy nearby. */
void lava_gun_update_blobs_pal(Moby *object)
{
    Vec4 next, temp, small, angles, rot[4], direction;
    struct {
        Vec4 direction;
        char pad[8];
        unsigned char type, flag;
        unsigned short id;
        int pad2, enabled;
        char tail[12];
    } hit;
    DamoselLavaGunVars *state = object->pvars;
    int i, index = state->ring_head;
    Hero *hero;
    LavaGunBlobsEntry *entry;
    Moby *target;
    int hit_count, hit_index, nextIndex;
    WeaponRow *class_entry;

    for (i = 0; i < state->ring_count; i++) {
        hero = &g_hero;
        entry = g_lava_gun_ring_entries + index;
        if (i)
            vec_transform_or_copy(entry, entry);
        if (entry->handle >= 0)
            part_steer_effect_direction(entry->handle, &entry->vel, entry);
        FastVecAdd(&next, entry, &entry->vel);
        if (!entry->active) {
            if (CollLine(entry, &next, 0x10, object, 0)) {
                qcopy(entry, &g_collision_hit_l00.point);
                vec_clear_128(&entry->vel);
                vec_scale_to_length(&temp, &g_collision_hit_l00.normal, 0.1f);
                FastVecAdd(entry, entry, &temp);
                entry->active = 1;
                effect_slot_free(entry->handle);
                entry->handle = -1;
                qcopy_nc(&entry->accel, &temp);
                vec_scale_to_length(&small, &temp, 0.01f);
                angles.f[0] = math_random_float_range(-(PI / 4), (PI / 4));
                angles.f[1] = math_random_float_range(-(PI / 4), (PI / 4));
                angles.f[2] = math_random_float_range(-(PI / 4), (PI / 4));
                euler_to_matrix(rot, &angles);
                rot[3].f[0] = 0;
                rot[3].f[1] = 0;
                rot[3].f[2] = 0;
                transform_vector(&small, &small, rot);
                part_spawn_white_flash_pal(entry, &small, 0, -1);
                vec_clear_128(&angles);
                target = g_collision_hit_l00.moby;
                if (target && target != hero->moby
                    && ((target->flags & MOBY_IS_TARGET)
                        || target->pclass->type == 5)) {
                    nextIndex = index - 1;
                    FastVecSub(&direction, target->position, object->position);
                    vec_scale_to_length(&direction, &direction, 1);
                    vec_scale_to_length(&hit, &hit, 1);
                    class_entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_LAVA_GUN]].is_weapon;
                    make_hit_descriptor(&hit, object, 0x910000, &direction, class_entry->damage);
                    hit.direction.q = direction.q;
                    hit.direction.f[3] = HIT_PUSH_MARK;
                    hit.type = 9;
                    hit.enabled = 1;
                    hit.flag = 1;
                    hit.id = g_collision_hit_l00.moby->oclass;
                    QueueMobyImpact(g_collision_hit_l00.moby, &hit);
                    StartAttachedEffect_pal(g_collision_hit_l00.moby, 0x1d, object);
                    PlayMobySound(1, 0, object);
                    hit_count = coll_process_hit(g_collision_hit_l00.moby->position, 0x10, object, 0, 1.5f);
                    for (hit_index = 0; hit_index < hit_count; hit_index++) {
                        target = ((char **)g_nearby_mobys_l00)[hit_index];
                        if (target == hero->moby)
                            continue;
                        FastVecSub(&direction, target->position, object->position);
                        vec_scale_to_length(&direction, &direction, 1);
                        vec_scale_to_length(&hit, &hit, 1);
                        class_entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[ITEM_LAVA_GUN]].is_weapon;
                        make_hit_descriptor(&hit, object, 0x910000, &direction, class_entry->damage_more[0]);
                        hit.direction.q = direction.q;
                        hit.direction.f[3] = HIT_PUSH_MARK;
                        hit.type = 9;
                        hit.enabled = 1;
                        hit.flag = 1;
                        hit.id = *(unsigned short *)(((char **)g_nearby_mobys_l00)[hit_index] + 0xaa);
                        QueueMobyImpact(((char **)g_nearby_mobys_l00)[hit_index], &hit);
                        StartAttachedEffect_pal(((char **)g_nearby_mobys_l00)[hit_index], 0x1d, object);
                        PlayMobySound(1, 0, object);
                        /* The block must not end in the call: flow would pad it with a
                         * (use 0) insn, which lengthens the inner pointers' live ranges
                         * and hands `object` the wrong saved register. */
                        target = 0;
                    }
                } else {
                    nextIndex = index - 1;
                    if (rand() % 11 == 0)
                        SpawnRandomTaperedQuadPair(object, &g_collision_hit_l00.point, &temp, &angles);
                }
            } else {
                vec_add_object_direction_scaled(entry, &entry->vel, 0.006f);
                nextIndex = index - 1;
            }
        } else {
            nextIndex = index - 1;
        }
        FastVecAdd(entry, entry, &entry->vel);
        index = nextIndex;
        if (nextIndex < 0)
            index = 0x22;
        if (rand() % 7 == 0) {
            vec_scale_to_length(&temp, &entry->vel, 0.05f);
            part_spawn_debris_piece(object, entry, &entry->vel);
        }
        if (rand() % 22 == 0) {
            vec_scale_to_length(&temp, &entry->vel, 0.05f);
            part_spawn_white_flash_pal(entry, &temp, 0, -1);
        }
    }
}
