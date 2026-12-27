#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/collision.h"
/* held_platform_move_by_input_pal, the PAL copy of held_platform_move_by_input: the same C, where 1.0f / 60.0f becomes
   0.020000001f; 0.00027777778f becomes 0.00040000002f. */
#include "pvars/spring_holder.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern float g_held_platform_turn_degrees __attribute__((sda)),g_held_platform_move_scale __attribute__((sda)),g_held_platform_other_move_scale __attribute__((sda)),g_held_platform_special_move_scale __attribute__((sda));
extern float g_held_platform_clamp_scale __attribute__((sda)),g_held_platform_other_clamp_scale __attribute__((sda)),g_held_platform_special_clamp_scale __attribute__((sda));
extern u8 g_held_platform_state_byte __attribute__((sda));
extern float g_camera_yaw_l03 NOT_SDA, g_coll_ground_height_l03 NOT_SDA;
/* Moves the held platform from the stick input, with braking, and keeps its sound and ground check up to date. (PAL: 50 Hz timings) */
void held_platform_move_by_input_pal(Moby *moby)
{
    float target_velocity[4],b[4],c[4];
    union { float m[12]; struct { float pad[4], d[4]; } v; } scratch;
    SpringHolderVars *vars=moby->pvars;
    Moby *held_moby;
    int id;
    if(moby->state==2) {
        *(VecQuad *)c=0;
        c[2]=FastAddRotations(g_camera_yaw_l03,g_held_platform_turn_degrees*DEG(1));
        vec_copy((b), (c));
        euler_rotation_basis(scratch.m,b);
        qcopy(target_velocity,(&g_hero.stick_x));
        if(FastVecLength(target_velocity)>0.0f && g_hero.state.current==HERO_STATE_RIDE) {
            VoicePoolRow *control_entry = VOICE_ROW(vars->slot);
            if((char *)control_entry->voice.moby!=moby || !control_entry->voice.state)
                vars->slot=PlayMobySound(0,4,moby);
        } else {
            id=vars->slot;
            if(id!=-1) {
                VoicePoolRow *control_entry = VOICE_ROW(id);
                if((char *)control_entry->voice.moby==moby && control_entry->voice.state) snd_stop_voice(id);
            }
            vars->slot=-1;
        }
        target_velocity[0]=-target_velocity[0];
        matrix_mul_vec3(target_velocity,target_velocity,scratch.m);
        held_moby=vars->contact;
        if(held_moby) {
            if(held_moby->oclass==MOBY_CLASS_EXPLOSIVE_CRATE_3) FastVecScale(target_velocity,target_velocity,g_held_platform_special_move_scale*(0.020000001f));
            else FastVecScale(target_velocity,target_velocity,g_held_platform_other_move_scale*(0.020000001f));
        } else FastVecScale(target_velocity,target_velocity,g_held_platform_move_scale*(0.020000001f));
    } else {
        id=vars->slot;
        if(id!=-1) {
            VoicePoolRow *control_entry = VOICE_ROW(id);
            if((char *)control_entry->voice.moby==moby && control_entry->voice.state) snd_stop_voice(id);
        }
        vars->slot=-1;
        vec_clear_128(target_velocity);
    }
    FastVecSub(b,target_velocity,((u8 *)vars + 0xE0));
    b[2]=0;
    held_moby=vars->contact;
    if(held_moby) {
        if(held_moby->oclass==MOBY_CLASS_EXPLOSIVE_CRATE_3) vec_clamp_length(b,g_held_platform_special_clamp_scale*PAL_ACCEL(0.00027777778f));
        else vec_clamp_length(b,g_held_platform_other_clamp_scale*PAL_ACCEL(PER_SEC_SQ(1)));
    } else {
        vec_clamp_length(b,g_held_platform_clamp_scale*PAL_ACCEL(PER_SEC_SQ(1)));
    }
    FastVecAdd(((u8 *)vars + 0xE0),((u8 *)vars + 0xE0),b);
    FastVecAdd(moby->position,moby->position,((u8 *)vars + 0xE0));
    path_push_point_away(vars->wall_path,moby->position,moby->position,1.25f);
    moby_transform_joint_to_world(moby,2,c);
    qcopy(scratch.m,c);
    scratch.m[2]+=20.0f;
    qcopy(scratch.v.d,c);
    scratch.v.d[2]+=0.5f;
    if(CollLine(scratch.v.d,scratch.m,2,moby,0)) vars->hang_z=g_coll_ground_height_l03;
    moby_update_ground_check(moby);
    moby->shadow_light=g_held_platform_state_byte;
}
