#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
/* hero_l06_lift_update_pal, the PAL copy of hero_lift_update: the same C at 50 Hz, with its frame
   counts, turn rates and speeds rescaled and the two waits passed through the PAL scale, one
   written out in each arm. */
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern LevelPath *g_paths_l06[];
extern s32 g_current_map_index;
extern float g_lift_path_offset __attribute__((sda));
extern CameraSystem g_camera_l06 NOT_SDA;
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern float math_approach_target_with_direction_mode(float *, float, float, float, float, float *, s32);
extern void part_spawn_splash_burst_pal(void *,void *);
extern void hero_reset_position_and_direction_pal(void *,void *,s32,s32);
extern void hero_record_play_counters_pal(void);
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

void hero_l06_lift_update_pal(Moby *obj)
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
                data->wait = 25;
            }
        } else {
            if (data->path == -1) {
                DeleteMoby(obj);
                return;
            }
            data->point = math_random_int_below(g_paths_l06[data->path]->count);
            data->timeout = 500;
            if (obj->next_seq != 1) anim_start_blended_pal(obj,1,0,8);
            obj->position[2] = g_paths_l06[data->path]->points[0].z - g_lift_path_offset;
            data->pathZ = obj->position[2];
            obj->state = 1;
        }
        break;
    case 1:
        qcopy(pos,(char *)&g_paths_l06[data->path]->points[data->point].x);
        math_approach_target_with_direction_mode(&obj->rot[2],fast_arc_tan(pos[0]-obj->position[0],pos[1]-obj->position[1]),0.0012566373f,0.0012566373f,0.062831864f,&data->turn,0);
        vec_scale_to_length(step,obj->rot_rows,0.060000002f);
        FastVecAdd(obj->position,obj->position,step);
        if (fast_vec_dist(obj->position,pos)<3.0f || fast_dec_word_timer(&data->timeout)) {
            data->point = (data->point+math_random_int_below(g_paths_l06[data->path]->count)) % g_paths_l06[data->path]->count;
            data->timeout = 500;
        }
        break;
    case 2:
        fast_dec_word_timer(&data->wait);
        if (math_fabs(g_hero.water_surface_z-data->homeZ)<0.8f && g_hero.state.control_mode==HERO_MODE_WATER_SURFACE && !IsPointInCuboid(g_hero.motion.pos,data->range)) {
            if (data->wait == 0) {
                *(float *)((u8 *)obj + 0xF4) = -1.5533432f;
                obj->rot[2] = FastAddRotations(g_camera_l06.rot[2],1.5707965f);
                euler_rotation_basis(obj->rot_rows,obj->rot);
                qcopy(obj->position,g_hero.motion.pos);
                vec_scale_to_length(pos,obj->rot_rows[2],g_lift_path_offset);
                FastVecSub(obj->position,obj->position,pos);
                data->speed = 0.16000001f;
                obj->flags &= 0xFFFE;
                PlayMobySound(1,0,obj);
                if (obj->next_seq != 2) anim_start_blended_pal(obj,2,10,4);
                obj->state = 3;
                qcopy(step,g_hero.motion.pos);
                step[2] = g_hero.water_surface_z;
                part_spawn_splash_burst_pal(obj,step);
                hero_reset_position_and_direction_pal(g_hero.motion.pos,g_hero.motion.rot,111,0);
                g_hero.hide_hero = 1;
            }
        } else if (g_hero.state.current!=HERO_STATE_WATER_JUMP) {
            if (point_in_path_xy(g_hero.motion.pos,(char *)g_paths_l06[data->path]->points,g_paths_l06[data->path]->count)) data->wait=PAL_FRAMES(data->insideWait);
            else data->wait=PAL_FRAMES(data->outsideWait);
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
                data->speed -= 0.004f;
            else
                data->speed -= 0.008f;
        }
        if (data->speed<0.040000003f) {
            vec_scale_to_length(pos,obj->rot_rows[2],g_lift_path_offset);
            math_approach_target_with_direction_mode(&obj->rot[1],1.5533432f,0.005026549f,0.005026549f,0.5026549f,&data->turn,0);
            euler_rotation_basis(obj->rot_rows,obj->rot);
            vec_scale_to_length(step,obj->rot_rows[2],g_lift_path_offset);
            FastVecSub(delta,step,pos);
            FastVecSub(obj->position,obj->position,delta);
        }
        if (data->speed<0.0f && obj->position[2]<g_hero.water_surface_z) {
            qcopy_nc(pos,g_hero.motion.pos);
            pos[2]=g_hero.water_surface_z;
            part_spawn_splash_burst_pal(obj,pos);
        }
        if (data->speed<0.0f && obj->position[2]<data->homeZ) hero_record_play_counters_pal();
        if ((obj->anim_flags&2) && obj->next_seq!=1) anim_start_blended_pal(obj,1,0,8);
        break;
    }
}
