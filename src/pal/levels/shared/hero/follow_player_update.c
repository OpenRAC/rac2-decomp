#include "common.h"
#include "structs/moby.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "pvars/spinning_object.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/text.h"
#include "game/camera.h"
#include "game/hero.h"
#include "structs/usage_stat.h"
#include "pal_units.h"

extern UsageStat g_subtitle_history[];

extern int g_current_map_index __attribute__((sda));
extern u8 g_subtitle_state_l16[];
extern int g_spherical_world_l16;
extern Moby *g_moby_pool_start_l16;
extern float g_follow_speed __attribute__((sda));
extern float g_follow_speed_alt __attribute__((sda));
extern float g_follow_ground_height __attribute__((sda));
/* Updates the moby of class 280: waits for the player to use it, follows the player while
 * active, and bounces to rest when released (PAL). */
void follow_player_update_pal(Moby *object)
{
    struct { float position[4],direction[4],forward[4]; } vectors;
#define position vectors.position
#define direction vectors.direction
#define forward vectors.forward
    SpinningObjectVars *state=object->pvars;
    Moby *target;
    float value,velocity,zero,ground;
    u8 mode;
    switch (((u8 *)object)[0x20]) {
    case 0:
        if (!g_spherical_world_l16) return;
        object->scale=object->pclass->scale;
        gravity_get_up_direction((char *)object+0x10,position,0);
        object->flags|=MOBY_OWN_MATRIX;
        vec_negate_and_forward(object->rot_rows[0],position,0);
        vec_negate_and_forward(object->rot_rows[0],position,0);
        qcopy(state->last_position,((u8 *)object)+0x10);
        mat_get_euler_angles((float *)(object->rot_rows[0]),(float *)state->rotation);
        target=&g_moby_pool_start_l16[state->linked_moby];
        state->line_kind=0;
        if (!target || target->state==254 || target->state==253) { state->roll=1.0f; moby_set_state(object,4,-1); }
        else { state->roll=0.0f; goto mode1; }
        return;
    case 1:
        vec_scale_to_length(position,object->rot_rows[2],g_follow_speed);
        FastVecAdd(((u8 *)object)+0x10,position,state->last_position);
        if (fast_dec_word_timer((int *)&state->hop_delay) && fast_vec_dist(((u8 *)object)+0x10,g_hero.motion.pos)<1.75f) {
            if (!g_hero.items[0].thrown && !g_hero.vehicle_mode) {
                if (g_subtitle_history[30].count<65535 && *(int *)(g_subtitle_state_l16)==0 && *(int *)((u8 *)g_subtitle_state_l16 + 0x24)==-1) {
                    subtitle_request_voice_line(0x9C7,30);
                    g_subtitle_history[30].count=-1;
                }
                if (g_hero.items[0].item_id == ITEM_WRENCH) {
                    if ((int)g_hero.items[0].moby) {
                        if (PadPressedWithin(PAD_SQUARE,6,0) && g_hero.ground_distance<0.2f && moby_is_spot_free_of_blockers(object)) {
                            if (state->roll<1.0f) {
                                vec_transform_by_object_or_given(object,forward,(&g_hero),0);
                                FastVecSub(direction,g_hero.motion.pos,((u8 *)object)+0x10);
                                vec_transform_by_object_or_given(object,direction,direction,0);
                                zero=0.0f;
                                forward[2]=zero;
                                direction[2]=zero;
                                vec_scale_to_length(direction,direction,1.0f);
                                vec_scale_to_length(forward,forward,1.0f);
                                if (FastVecDot(direction,forward)<0.2f) { hero_set_move_state_l16(HERO_STATE_CRANK,1); cam_start_blend_to_target(object); }
                                moby_set_state(object,2,-1);
                            }
                        }
                    }
                }
            }
        }
    if (state->roll==0.0f) return;
    state->swing_speed-=PAL_ACCEL(PER_SEC_SQ(10));
    state->roll+=state->swing_speed;
    value=state->roll;
    if (!(value<=0.0f)) return;
    state->roll=0.0f;
    if (math_fabs(state->swing_speed)>0.002f) { state->swing_speed*=-0.333f; state->roll=state->swing_speed; }
    else state->swing_speed=0.0f;
        return;
    case 2:
        if (PadPressedWithin(PAD_SQUARE,6,0) && g_hero.state_timer>=18) goto leaveActive;
        if (!(state->roll>=1.0f)) {
            if (g_hero.state.current==HERO_STATE_CRANK) goto active;
        }
leaveActive:
        if (g_hero.state.current==HERO_STATE_CRANK) hero_set_move_state_l16(HERO_STATE_IDLE,1);
        cam_set_mode_state(1);
        state->hop_delay=20;
        state->line_kind++;
        if (state->line_kind==3 || state->line_kind==6) subtitle_request_voice_line(0x9C7,30);
        if (state->roll>=1.0f) {
            if (g_current_map_index==LEVEL_JAMMING_ARRAY) g_subtitle_history[30].count=-1;
            state->roll=1.0f;
            moby_set_state(object,4,-1);
        } else {
mode1:
            moby_set_state(object,1,-1);
        }
        return;
active:
            vec_scale_to_length(position,object->rot_rows[2],g_follow_speed_alt);
            FastVecAdd(((u8 *)object)+0x10,position,state->last_position);
            hero_switch_push_anim_state(object);
            spinning_object_move_along_ground(object);
            moby_tilt_to_ground_slope(object);
            BlendCameraPose(object);
        return;
    case 4:
        if (moby_enters_state(object)) state->ground=g_follow_speed;
        velocity=state->bounce_speed-PAL_ACCEL(PER_SEC_SQ(10));
        value=state->ground+velocity;
        ground=g_follow_ground_height;
        state->bounce_speed=velocity;
        state->ground=value;
        if (value<=ground) {
            state->ground=ground;
            if (math_fabs(state->bounce_speed)>0.002f) state->bounce_speed*=-0.333f;
            else object->flags|=MOBY_NO_UPDATE;
        }
        vec_scale_to_length(position,object->rot_rows[2],state->ground);
        FastVecAdd(((u8 *)object)+0x10,position,state->last_position);
        return;
    default:
        return;
    }
}
