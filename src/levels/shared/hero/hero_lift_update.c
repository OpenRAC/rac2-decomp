#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/gameplay.h"

extern LevelPath *g_paths_l06[];
extern s32 g_current_map_index;
extern float g_lift_path_offset __attribute__((sda));
extern CameraSystem g_camera_l06 NOT_SDA;
extern float math_approach_target_with_direction_mode(float *, float, float *, float, float, float, s32);
extern void part_spawn_splash_burst(void *,void *);
typedef struct {
    char p0[0x48];
    u8 timerA;
    u8 p49;
    u8 timerB;
    char p4B[5];
    s32 path;
    s32 active;
    s32 point;
    s32 timeout;
    float turn;
    float homeZ;
    float speed;
    s32 wait;
    float pathZ;
    s32 p74;
    s32 range;
    s32 outsideWait;
    s32 insideWait;
} LaunchData;

/* Updates a moby (class 2375) that patrols a path, grabs the hero when he is in range, lifts him up and lets him go. */
void hero_lift_update(Moby *obj)
{
    float pos[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    LaunchData *data = obj->pvars;
    s32 state = obj->state;
    switch (state) {
    case 0:
        if (data->active) {
            data->timerA = FloatToInt(15.0f);
            data->timerB = FloatToInt(12.0f);
            obj->state = 2;
            {
                float height = obj->position[2];
                obj->update_dist = 255;
                obj->flags |= 1;
                data->homeZ = height;
                data->wait = 30;
            }
        } else {
            if (data->path == -1) {
                DeleteMoby(obj);
                return;
            }
            data->point = math_random_int_below(g_paths_l06[data->path]->count);
            data->timeout = 600;
            if (obj->next_seq != 1) anim_start_blended(obj,1,0,10);
            obj->position[2] = g_paths_l06[data->path]->points[0].z - g_lift_path_offset;
            data->pathZ = obj->position[2];
            obj->state = 1;
        }
        break;
    case 1:
        qcopy(pos,(char *)&g_paths_l06[data->path]->points[data->point].x);
        math_approach_target_with_direction_mode(&obj->rot[2], fast_arc_tan(pos[0]-obj->position[0],pos[1]-obj->position[1]), &data->turn, DEG_PER_SEC(3), DEG_PER_SEC(3), PER_SEC(DEG(180)), 0);
        vec_scale_to_length(step,obj->rot_rows,PER_SEC(3));
        FastVecAdd(obj->position,obj->position,step);
        if (fast_vec_dist(obj->position,pos)<3.0f || fast_dec_word_timer(&data->timeout)) {
            data->point = (data->point+math_random_int_below(g_paths_l06[data->path]->count)) % g_paths_l06[data->path]->count;
            data->timeout = 600;
        }
        break;
    case 2:
        fast_dec_word_timer(&data->wait);
        if (math_fabs(g_hero.water_surface_z-data->homeZ)<0.8f && g_hero.state.control_mode==HERO_MODE_WATER_SURFACE && !IsPointInCuboid(g_hero.motion.pos,data->range)) {
            if (data->wait == 0) {
                *(float *)((u8 *)obj + 0xF4) = -1.5533432f;
                obj->rot[2] = FastAddRotations(g_camera_l06.rot[2],DEG(90));
                euler_rotation_basis(obj->rot_rows,obj->rot);
                qcopy(obj->position,g_hero.motion.pos);
                vec_scale_to_length(pos,obj->rot_rows[2],g_lift_path_offset);
                FastVecSub(obj->position,obj->position,pos);
                data->speed = PER_SEC(8);
                obj->flags &= 0xFFFE;
                PlayMobySound(1,0,obj);
                if (obj->next_seq != 2) anim_start_blended(obj,2,10,5);
                obj->state = 3;
                qcopy(step,g_hero.motion.pos);
                step[2] = g_hero.water_surface_z;
                part_spawn_splash_burst(obj,step);
                hero_reset_position_and_direction(g_hero.motion.pos,g_hero.motion.rot,111,0);
                g_hero.hide_hero = 1;
            }
        } else if (g_hero.state.current!=HERO_STATE_WATER_JUMP) {
            if (point_in_path_xy(g_hero.motion.pos,(char *)g_paths_l06[data->path]->points,g_paths_l06[data->path]->count)) data->wait=data->insideWait;
            else data->wait=data->outsideWait;
        }
        break;
    case 3:
        if (flag_set_first_pending(obj)) PlayMobySound(1,0,obj);
        qzero_nc(g_hero.motion.velocity);
        qzero_nc(g_hero.motion.displacement);
        qzero_nc(g_hero.motion.resolved_velocity);
        qzero_nc(g_hero.motion.resolved_velocity_z);
        g_hero.collision_off_frames = 3;
        g_hero.hide_hero = 1;
        {
            s32 level = g_current_map_index;
            obj->position[2] += data->speed;
            if (level != LEVEL_DOBBO)
                data->speed -= PER_SEC_SQ(10);
            else
                data->speed -= PER_SEC_SQ(20);
        }
        if (data->speed<PER_SEC(2)) {
            vec_scale_to_length(pos,obj->rot_rows[2],g_lift_path_offset);
            math_approach_target_with_direction_mode(&obj->rot[1], DEG(89), &data->turn, DEG(0.2f), DEG(0.2f), PER_SEC(DEG(1440)), 0);
            euler_rotation_basis(obj->rot_rows,obj->rot);
            vec_scale_to_length(step,obj->rot_rows[2],g_lift_path_offset);
            FastVecSub(delta,step,pos);
            FastVecSub(obj->position,obj->position,delta);
        }
        if (data->speed<0.0f && obj->position[2]<g_hero.water_surface_z) {
            qcopy_nc(pos,g_hero.motion.pos);
            pos[2]=g_hero.water_surface_z;
            part_spawn_splash_burst(obj,pos);
        }
        if (data->speed<0.0f && obj->position[2]<data->homeZ) hero_record_play_counters();
        if ((obj->anim_flags&2) && obj->next_seq!=1) anim_start_blended(obj,1,0,10);
        break;
    }
}
