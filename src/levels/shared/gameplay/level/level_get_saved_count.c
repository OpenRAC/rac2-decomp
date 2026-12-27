#include "common.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "pvars/lock_on_target_tracker.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "globals/lock_on_targets.h"
#include "globals/lock_on_marker.h"

/* The one body of update_nearest_target.c whose retail bytes reach 8_tabora's data through $gp:
   a store in ordinary flow, which only the small-data profile (-G8, from this file's
   name) reaches, as a one-instruction form.  The `sda` declaration is what makes cc1
   emit the bare symbol operand and the `.extern` the assembler needs. */

extern s32 g_saved_entity_count __attribute__((sda));

extern s32 moby_count_of_class(s32);

/* Counts the mobys of three classes in the level (two are desert enemies), saves the total and
   returns it. */
s32 level_get_saved_count(void)
{
    s32 first = moby_count_of_class(MOBY_CLASS_DESERT_CRYSTAL_SHELL);
    s32 second = moby_count_of_class(MOBY_CLASS_DESERT_DUNE_MONSTER);
    s32 sum = first + second + moby_count_of_class(MOBY_CLASS_ORB);

    g_saved_entity_count = sum;
    return sum;
}

extern LockOnTargets g_lock_on_targets[3] MACRO_ADDR;

extern LockOnMarker *g_lock_on_marker __attribute__((sda));
extern s32 g_lock_on_hold_frames __attribute__((sda));
extern float g_lock_on_offset_radius __attribute__((sda));
extern float g_lock_on_marker_x_a __attribute__((sda));
extern float g_lock_on_marker_x_b __attribute__((sda));
extern float g_lock_on_marker_xc __attribute__((sda));
extern float g_lock_on_marker_x8 __attribute__((sda));
extern CameraSystem g_camera_l08;
extern s32 g_occl_fallback_mode_l08 MACRO_ADDR;

/* Copies a 0x30-byte lock-on target record as three quadwords. */
static __inline__ void CopyTarget(LockOnTargets *dst, LockOnTargets *src)
{
    VecQuad *dst_quads = (VecQuad *)dst;
    VecQuad *src_quads = (VecQuad *)src;

    dst_quads[0] = src_quads[0];
    dst_quads[1] = src_quads[1];
    dst_quads[2] = src_quads[2];
}

/* Keeps track of the current lock-on target (moby class 2416): picks a new one once it has been
   nearest long enough, and shows a marker on it or ahead of the hero's vehicle. */
/* Per-frame target tracker: a vehicle mode places a marker ahead of the vehicle; on foot
   record [1] replaces record [0] once it has been nearest for long enough, a marker
   follows record [0]'s owner, and [1] is shifted into [2] and cleared for the next frame. */
void lock_on_target_tracker_update(Moby *moby)
{
    float offset[4] __attribute__((aligned(16)));
    Moby *vehicle;
    LockOnTargetTrackerVars *vars = moby->pvars;
    int hold_frames;

    switch (moby->state) {
    case 0:
        memset(g_lock_on_targets, 0, 48);
        memset(&g_lock_on_targets[1], 0, 48);
        memset(&g_lock_on_targets[2], 0, 48);
        g_lock_on_targets[0].dist = 100000.0f;
        g_lock_on_targets[0].unk_018 = 65535;
        g_lock_on_targets[1].dist = 100000.0f;
        g_lock_on_targets[1].unk_018 = 65535;
        g_lock_on_targets[2].dist = 100000.0f;
        g_lock_on_targets[2].unk_018 = 65535;
        g_lock_on_marker = 0;
        moby->state = 1;
        return;
    case 1:
        break;
    default:
        return;
    }
    if (vars->cuboid_index != -1 && IsPointInCuboid((VecQuad *)g_camera_l08.pos, vars->cuboid_index))
        g_occl_fallback_mode_l08 = 2;
    if (g_hero.state.current == HERO_STATE_RIDE && (vehicle = g_hero.ship_moby) != 0) {
        vec_build_spherical_offset(offset, g_lock_on_offset_radius, vehicle->rot[2], -vehicle->rot[1] * 0.5f);
        FastVecAdd(&g_lock_on_targets[0].pos, offset, g_hero.ship_moby->position);
        if (g_lock_on_marker == 0) {
            g_lock_on_marker = cam_alloc_override_slot(5);
            if (g_lock_on_marker == 0)
                goto shift;
        }
        if (g_hero.ship_moby->oclass == MOBY_CLASS_GLIDER) {
            g_lock_on_marker->unk_000 = g_lock_on_marker_x_a;
            g_lock_on_marker->x_c = -1.0f;
            g_lock_on_marker->unk_008 = -1.0f;
        } else {
            g_lock_on_marker->unk_000 = g_lock_on_marker_x_b;
            g_lock_on_marker->x_c = g_lock_on_marker_xc;
            g_lock_on_marker->unk_008 = g_lock_on_marker_x8;
        }
        g_lock_on_marker->x1_f = 1;
        FastVecSub(g_lock_on_marker->pos, &g_lock_on_targets[0].pos, g_camera_l08.pos);
        goto shift;
    }
    if (g_lock_on_targets[2].owner == g_lock_on_targets[1].owner)
        g_lock_on_targets[1].unk1_C = g_lock_on_targets[2].unk1_C + 1;
    if (g_lock_on_targets[1].owner != g_lock_on_targets[0].owner && g_lock_on_targets[1].owner != 0) {
        hold_frames = g_lock_on_targets[1].unk1_C;
        if (hold_frames < g_lock_on_hold_frames)
            hold_frames = g_lock_on_hold_frames;
        g_lock_on_targets[0].unk_018++;
        if (g_lock_on_targets[0].unk_018 >= hold_frames) {
            CopyTarget(g_lock_on_targets, &g_lock_on_targets[1]);
            g_lock_on_targets[0].valid = 1;
        }
    } else if (g_lock_on_targets[0].valid == 0) {
        CopyTarget(g_lock_on_targets, &g_lock_on_targets[1]);
        g_lock_on_targets[0].valid = 1;
    }
    if (g_lock_on_targets[0].owner != 0) {
        if (g_lock_on_marker == 0) {
            g_lock_on_marker = cam_alloc_override_slot(5);
            if (g_lock_on_marker == 0)
                goto shift;
        }
        g_lock_on_marker->unk_000 = 7.0f;
        g_lock_on_marker->x1_f = 1;
        FastVecSub(g_lock_on_marker->pos, &g_lock_on_targets[0].pos, g_camera_l08.pos);
    } else if (g_lock_on_marker != 0) {
        cam_end_override(g_lock_on_marker);
        g_lock_on_marker = 0;
    }
shift:
    CopyTarget(&g_lock_on_targets[2], &g_lock_on_targets[1]);
    memset(&g_lock_on_targets[1], 0, 48);
    g_lock_on_targets[1].unk_018 = 65535;
    g_lock_on_targets[1].dist = 100000.0f;
    g_lock_on_targets[0].valid = 0;
}
