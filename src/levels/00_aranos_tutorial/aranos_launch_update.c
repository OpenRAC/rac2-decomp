#include "common.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "units.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/save.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/particles.h"

/* A path: point count, then the points. */

/* One entry of the pose table: position at 0x30, rotation at 0x70. */
typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x30];
    Vec4 rotation;
} AranosLaunchPose;

/* The object's context block (obj->ctx). */
typedef struct LaunchMoby LaunchMoby;
typedef struct {
    int flag;
    int pose;
    int cue;
    char pad0C[4];
    int target;
    int pathIndex;
    LaunchMoby *child;
    float speed;
    int pointIndex;
} AranosLaunchCtx;

/* The launch object and the child it drives. */
struct LaunchMoby {
    char pad00[0x10];
    Vec4 position;
    unsigned char state;
    char pad21[0xF];
    unsigned char f30;
    char pad31;
    short f32;
    unsigned short flags;
    char pad36[0x32];
    AranosLaunchCtx *ctx;
    char pad6C[0x29];
    unsigned char f95;
    unsigned short timer;
    int f98;
    char pad9C[0x24];
    char matrix[0x30];
    Vec4 rotation;
};

extern AranosLaunchPose *g_cuboids_l00 __attribute__((sda));
extern LevelPath *g_paths_l00[];
extern LaunchMoby *g_equipment_pieces_l00[];
extern int g_occlusion_mode_l00 __attribute__((sda));
extern int g_level_frame_count_l00 __attribute__((sda));
extern int g_current_game_mode_l00 __attribute__((sda));
extern int g_effect_table_base;
/* Declared as arrays (a flags word and a 3-float vector) so struct-field accesses are not reordered around them. */
extern unsigned int g_progress_flags_c[];
extern unsigned int g_save_menu_flags __attribute__((sda));
extern float g_black_fade_l00 __attribute__((sda));
extern float g_engine_flame_velocity_l00[4] __attribute__((sda));
extern RequestQueue g_request_queue_l00;
extern char g_str_aranos_launch_message[];

extern void STUB_printf(const char *, ...);
extern void gfx_draw_object_multi_pass(void *);
extern void SnapMobyListToParent(void *);

/* State machine for the launch object: drives its child along a path, then hands off to the next state. */
void aranos_launch_update(LaunchMoby *obj) {
    Vec4 offset;
    AranosLaunchCtx *ctx = obj->ctx;
    LevelPath *path;
    int i;
    float angle;

    switch (obj->state) {
    case 0: {
        LaunchMoby *child;
        LevelPath *initialPath;

        if (flag_is_byte_set())
            moby_mark_flag_and_append_to_list(0x18);
        state_set_flag_one();
        if (ctx->pose != -1)
            hero_reset_position_and_direction(&g_cuboids_l00[ctx->pose].position, &g_cuboids_l00[ctx->pose].rotation, 0, 1);
        moby_init_child_from_parent(ctx->child = CreateMoby(0xD54 /* moby class 3412 */), obj);
        initialPath = g_paths_l00[ctx->pathIndex];
        /* The copies write only the child position, so the no-clobber form is enough. */
        qcopy_nc(&ctx->child->position, initialPath->points);
        SpawnEquipmentPieces(ctx->child);
        child = ctx->child;
        qcopy_nc(&child->position, initialPath->points);
        child->f32 = 0x28F;
        ctx->child->rotation.f[2] = fast_arc_tan(initialPath->points[1].x - obj->position.f[0],
                                                  initialPath->points[1].y - obj->position.f[1]);
        euler_rotation_basis(ctx->child->matrix, &ctx->child->rotation);
        ctx->pointIndex = 0;
        obj->f30 = 0xFF;
        if (!(g_progress_flags_c[0] & 2) && g_hero.state.current != HERO_STATE_VISIBOMB && g_hero.health.hp > 0 && !g_current_game_mode_l00 &&
            (ctx->flag == -1 || IsPointInCuboid(g_hero.motion.pos, ctx->flag))) {
            req_push_queue(&g_request_queue_l00, 0x21);
            req_launch_queued(&g_request_queue_l00);
            if (g_level_frame_count_l00 < 5)
                game_set_slowdown_factor();
            moby_set_state(obj, 1, -1);
        } else {
            moby_set_state(obj, 4, -1);
        }
        break;
    }
    case 1:
        if (!game_is_either_mode_two()) {
            if (ctx->pose != -1)
                hero_reset_position_and_direction(&g_cuboids_l00[ctx->pose].position, &g_cuboids_l00[ctx->pose].rotation, 0, 1);
            SpawnEquipmentPieces(ctx->child);
            cam_lock_entry(ctx->cue);
            g_occlusion_mode_l00 = 0;
            g_black_fade_l00 = 1.5f;
            moby_set_state(obj, 2, -1);
            part_init_effect_table(g_effect_table_base + 0xF0000);
        }
        break;
    case 2:
        if (flag_set_first_pending(obj)) {
            snd_start_in_slot(0x17, 0, 0);
            g_occlusion_mode_l00 = 0;
        }
        angle = FastAddRotations(ctx->child->rotation.f[2], PI);
        g_engine_flame_velocity_l00[0] = FastCos(angle) * 0.6f;
        g_engine_flame_velocity_l00[1] = FastSin(angle) * 0.6f;
        g_engine_flame_velocity_l00[2] = 0.0f;
        ctx->child->f95 = 0xFF;
        gfx_add_draw_callback_first(gfx_draw_object_multi_pass, ctx->child);
        ++obj->timer;
        if (obj->timer > 10 && cam_is_trigger_ready(ctx->cue)) {
            AranosLaunchPose *poses;

            STUB_printf(g_str_aranos_launch_message);
            poses = g_cuboids_l00;
            ctx->child->flags |= 0x41;
            ctx->child->flags &= 0xEFFF;
            ctx->child->f98 = 0;
            offset.f[0] = FastCos(poses[ctx->pose].rotation.f[2]);
            offset.f[0] += offset.f[0];
            offset.f[1] = FastSin(g_cuboids_l00[ctx->pose].rotation.f[2]);
            offset.f[1] += offset.f[1];
            offset.f[2] = 0;
            FastVecAdd(&offset, &offset, &g_cuboids_l00[ctx->pose].position);
            hero_start_target_state(&offset, 1, g_cuboids_l00[ctx->pose].rotation.f[2]);
            cam_reset_entry(ctx->target);
            g_occlusion_mode_l00 = 2;
            moby_set_state(obj, 4, -1);
        }
        path = g_paths_l00[ctx->pathIndex];
        if (vec_distance_xy(&ctx->child->position, &path->points[ctx->pointIndex]) < 0.75f)
            ++ctx->pointIndex;
        if (path->count - 1 < ctx->pointIndex)
            ctx->pointIndex = path->count - 1;
        FastVecSub(&offset, &path->points[ctx->pointIndex], &ctx->child->position);
        vec_scale_to_length(&offset, &offset, ctx->speed * PER_SEC(1));
        FastVecAdd(&ctx->child->position, &ctx->child->position, &offset);
        break;
    case 4:
        if (flag_set_first_pending(obj)) {
            int target = ctx->target;

            g_occlusion_mode_l00 = 2;
            cam_reset_entry(target);
        }
        if (!hero_get_target_state_kind()) {
            if (MemcardSave(1, -1))
                g_save_menu_flags |= 0x200;
            moby_set_state(obj, 5, -1);
        }
        break;
    }

    if (obj->state != 4 && obj->state != 5) {
        path = g_paths_l00[ctx->pathIndex];
        SnapMobyListToParent(ctx->child);
        ctx->child->rotation.f[2] = fast_arc_tan(path->points[1].x - ctx->child->position.f[0],
                                                  path->points[1].y - ctx->child->position.f[1]);
        euler_rotation_basis(ctx->child->matrix, &ctx->child->rotation);
    } else {
        i = 0;
        while (g_equipment_pieces_l00[i]) {
            g_equipment_pieces_l00[i]->flags |= 0x41;
            g_equipment_pieces_l00[i]->flags &= 0xEFFF;
            g_equipment_pieces_l00[i]->f98 = 0;
            ++i;
        }
    }
}
