/* trigger_area_effect_update_pal, the PAL copy of trigger_area_effect_update: the same C, where rename cam_alloc_override_slot becomes cam_alloc_override_slot_pal. */
#include "common.h"
#include "globals/cam_override_slots.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/vehicles.h"
#include "globals/ref_l01003d427000.h"

/* Own unit: retail's PRE leaves the `!active && d->state` arm's load in place,
 * which takes gcse on the unsplit flow graph (tools/compiler/README.md). */

typedef struct Pool {
    float f0, f4, f8, fc, f10, f14;
    unsigned char b18, b19;
    short s1a;
    unsigned char b1c, b1d, b1e, b1f;
    VecQuad pos;
    int pad30, f34;
} Pool;

typedef struct TriggerData {
    int conditions[4];
    int volume;
    struct Pool *pool;
    float f18, f1c, f20, f24, f28, f2c;
    unsigned char b30, b31, b32, b33;
    int anchor, target, state, f40;
    unsigned char b44, b45, b46, b47, b48, b49;
} TriggerData;

extern char g_hero_position[];
extern RefL01003d427000 *g_cuboids_l01[] __attribute__((sda));
extern RefL01003d427000 *g_cuboids __attribute__((sda));
extern LevelPath *g_paths_l01[];
extern CameraSystem g_camera_l01;

extern Pool *cam_alloc_override_slot_pal(int);
extern void SetCamera5Mode(int, int);

/* Camera trigger area: while the hero is inside it and its conditions are clear, it overrides the camera (or points it at a target), and gives the camera back when the hero leaves. */
void trigger_area_effect_update_pal(Moby *moby)
{
    float pos[4] __attribute__((aligned(16)));
    float rot[4];
    int clear = 1;
    TriggerData *trigger = moby->pvars;
    int active = IsPointInCuboid(g_hero_position, trigger->volume);
    Pool *slot;

    if (trigger->conditions[0] == -1 && trigger->conditions[1] == -1 &&
        trigger->conditions[2] == -1 && trigger->conditions[3] == -1)
        clear = 0;
    if (trigger->conditions[0] != -1 && moby_count_group_not_in_state(trigger->conditions[0], -1))
        clear = 0;
    if (trigger->conditions[1] != -1 && moby_count_group_not_in_state(trigger->conditions[1], -1))
        clear = 0;
    if (trigger->conditions[2] != -1 && moby_count_group_not_in_state(trigger->conditions[2], -1))
        clear = 0;
    if (trigger->conditions[3] != -1 && moby_count_group_not_in_state(trigger->conditions[3], -1))
        clear = 0;

    if (moby->state) {
        if (trigger->pool && (!active || clear)) {
            cam_end_override(trigger->pool);
            trigger->pool = 0;
        } else if (!trigger->pool && active && !clear && trigger->target == -1) {
            CamOverrideSlots *created;

            created = cam_alloc_override_slot_pal(trigger->b33);
            trigger->pool = created;
            if (!created)
                return;
            created->unk_000 = trigger->f18;
            created->unk_00C = trigger->f1c == -1.0f ? trigger->f1c : trigger->f1c * DEG(1);
            created->unk_004 = trigger->f20;
            created->unk_008 = trigger->f24;
            if (!trigger->b45)
                created->unk_014 = trigger->f28;
            else
                created->unk_014 = -1.0f;
            created->unk_010 = trigger->f2c == -1.0f ? trigger->f2c : trigger->f2c * DEG(1);
            created->unk_01A = trigger->b30;
            created->unk_01E = trigger->b31;
            created->unk_01F = trigger->b32;
            created->unk_018 = trigger->b46;
            if (trigger->f40 != -1)
                created->unk_034 = trigger->f40;
            if (trigger->anchor != -1) {
                if (trigger->b49)
                    *(VecQuad *)((u8 *)created + 0x20) = g_cuboids[trigger->anchor].pos;
                else {
                    FastVecSub(pos, &g_cuboids_l01[0][trigger->anchor].centre, g_hero_position);
                    *(VecQuad *)((u8 *)created + 0x20) = *(VecQuad *)pos;
                }
            }
        } else if (active && !trigger->state && trigger->target != -1) {
            LevelPath *camera = g_paths_l01[trigger->target];

            vec_copy((pos), (g_hero_position));
            pos[2] += 1.25f;
            rot[2] = fast_arc_tan(pos[0] - camera->points[0].x, pos[1] - camera->points[0].y);
            rot[1] = -fast_arc_tan(vec_distance_xy(camera->points, pos), pos[2] - camera->points[0].z);
            rot[0] = 0;
            SetCamera5Pose(g_camera_l01.pos, g_camera_l01.rot, 3, 100, 0);
            object_copy_vector_to_selected(camera->points);
            cam_set_state_rotation(rot);
            trigger->state = 1;
        } else if (active && trigger->state) {
            LevelPath *camera;

            if (trigger->state == 1 && (ship_get_docking_state() & 1)) {
                trigger->state = 2;
                SetCamera5Mode(1, 0);
            }
            camera = g_paths_l01[trigger->target];
            vec_copy((pos), (g_hero_position));
            pos[2] += 1.25f;
            rot[2] = fast_arc_tan(pos[0] - camera->points[0].x, pos[1] - camera->points[0].y);
            rot[1] = -fast_arc_tan(vec_distance_xy(camera->points, pos), pos[2] - camera->points[0].z);
            rot[0] = 0;
            object_copy_vector_to_selected(camera->points);
            cam_set_state_rotation(rot);
        } else if (!active && trigger->state) {
            cam_set_mode_state(1);
            trigger->state = 0;
        } else if (trigger->pool && trigger->anchor != -1) {
            slot = trigger->pool;
            if (trigger->b49)
                slot->pos = g_cuboids[trigger->anchor].pos;
            else {
                FastVecSub(pos, &g_cuboids_l01[0][trigger->anchor].centre, g_hero_position);
                slot->pos = *(VecQuad *)pos;
            }
        }

        if (trigger->pool) {
            slot = trigger->pool;
            if (!trigger->b47 && trigger->anchor != -1) {
                qcopy(pos, &g_cuboids[trigger->anchor].centre);
                pos[3] = 1;
                if (fast_bsphere_check(pos, 255.0f) != -1) {
                    trigger->b47 = 1;
                    if (trigger->b45)
                        trigger->pool->f14 = trigger->f28;
                    if (trigger->b44) {
                        trigger->pool->b1f = 0;
                        trigger->pool->b1e = 0;
                    }
                    if (trigger->b48)
                        trigger->pool->b18 = 1;
                }
            }
            slot->f10 = trigger->f2c * DEG(1);
        }
    } else {
        trigger->pool = 0;
        trigger->state = 0;
        trigger->b47 = 0;
        moby->state = 1;
        moby->update_dist = 255;
    }
}
