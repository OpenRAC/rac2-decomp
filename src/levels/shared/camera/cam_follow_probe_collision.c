#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"

/* cam_follow_probe_collision needs -G8 for the $gp-relative bias constant. The bias is a read-only
 * tuning value: retail schedules its load across the preceding halfword store, which only an
 * unchanging (const) read allows. */

extern CameraSystem g_camera_l00;
extern char g_coll_hit_position_l00[];
extern CollisionHit g_collision_hit_l00;
extern const float g_cam_collision_base_radius __attribute__((sda));
extern int coll_find_nearby_shape_points(void *, float);
extern int coll_test_point(void *, float, void *, void *);

typedef struct {
    /* 0x000 */ u8 pad_000[0x22C];
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ f32 unk_234;
} CamFollowProbeCollisionHeroState;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ u8 pad_3A[0xE];
    /* 0x48 */ void *target;
} CamFollowProbeCollisionController;

/* Probes up to three positions from the owner block's blend point, records which probe
   succeeded, classifies the view direction into the +0x38 flag and hands the result on. */
void *cam_follow_probe_collision(char *object)
{
    char *camera_state = *(char **)(object + 0x70);
    CamFollowProbeCollisionController *controller = camera_state + 0x1F0;
    void *transform = camera_state + 0x60;
    char *movement = camera_state + 0x160;
    VecQuad probe_point, direction;
    CamFollowProbeCollisionHeroState *hero_state;
    void *target;
    void *result;
    float threshold;
    float dot;
    int found_first = 0;
    int found_second = 0;
    int i = 0;
    char *camera_object = (char *)g_camera_l00.follow.pos;

    FastVecAdd(&probe_point, camera_state + 0xB0, movement);
    controller->unk_38 = 2;
    hero_state = g_camera_l00.current->state_buf;
    target = controller->target;
    threshold = g_cam_collision_base_radius + hero_state->unk_234 * hero_state->unk_22C *
              (hero_state->unk_230 - 1.0f);
    while (i < 3) {
        if (coll_find_nearby_shape_points(&probe_point, threshold))
            found_first = 1;
        else if (!coll_test_point(&probe_point, threshold, target, *(void **)(camera_object + 0xC4)))
            break;
        else
            found_second = 1;
        if (controller->unk_38 != 0) {
            FastVecSub(&direction, g_coll_hit_position_l00, &probe_point);
            vec_scale_to_length(&direction, &direction, 1.0f);
            dot = FastVecDot(camera_object + 0x30, &direction);
            if (dot > 0.75f)
                controller->unk_38 = 1;
            else if (dot < -0.75f)
                controller->unk_38 = -1;
            else
                controller->unk_38 = 0;
        }
        qcopy(&probe_point, g_collision_hit_l00.pushed.i);
        i++;
    }
    result = cam_follow_constrain_distance(object, &probe_point, found_first, found_second);
    FastVecAdd((u8 *)controller + 0x20, (char *)transform + 0x50, movement);
    if (controller->unk_38 == 2)
        controller->unk_38 = 0;
    return result;
}
