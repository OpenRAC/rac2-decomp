#include "common.h"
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

typedef struct { char pad[0x168]; u16 sentinel; } HudResident;
extern HudResident g_subtitle_history;


extern int g_current_map_index __attribute__((sda));
extern u8 g_follow_state_words[];
extern int g_hero_l16_block_flag;
extern u8 *g_moby_instance_table;
extern float g_follow_speed __attribute__((sda));
extern float g_follow_speed_alt __attribute__((sda));
extern float g_follow_ground_height __attribute__((sda));
extern int moby_is_spot_free_of_blockers(char *);
extern void vec_transform_by_object_or_given(char *,char *,char *,char *);
extern s32 hero_l16_set_move_state(int,int);
extern void cam_start_blend_to_target(char *);
extern void hero_switch_push_anim_state(char *);
extern void spinning_object_move_along_ground(char *);
extern void moby_tilt_to_ground_slope(char *);
extern void BlendCameraPose(char *);
/* Updates the moby of class 280: waits for the player to use it, follows the player while active, and bounces to rest when released. */
void follow_player_update(u8 *object)
{
    struct { float position[4],direction[4],forward[4]; } vectors;
#define position vectors.position
#define direction vectors.direction
#define forward vectors.forward
    SpinningObjectVars *state=*(u8 **)(object+0x68);
    u8 *target;
    float value,velocity,zero,ground;
    u8 mode;
    switch (object[0x20]) {
    case 0:
        if (!g_hero_l16_block_flag) return;
        *(float *)((u8 *)object + 0x2C)=*(float *)((u8 *)*(u8 **)(object+0x24) + 0x24);
        gravity_get_up_direction((char *)object+0x10,(char *)position,0);
        *(u16 *)(object+0x34)|=0x100;
        vec_negate_and_forward(object+0xC0,position,0);
        vec_negate_and_forward(object+0xC0,position,0);
        qcopy(state->last_position,object+0x10);
        mat_get_euler_angles((float *)(object+0xC0),(float *)state->rotation);
        target=g_moby_instance_table+(state->linked_moby<<8);
        state->line_kind=0;
        if (!target || target[0x20]==254 || target[0x20]==253) { state->roll=1.0f; moby_set_state(object,4,-1); }
        else { state->roll=0.0f; goto mode1; }
        return;
    case 1:
        vec_scale_to_length(position,object+0xE0,g_follow_speed);
        FastVecAdd(object+0x10,position,state->last_position);
        if (fast_dec_word_timer((int *)&state->hop_delay) && fast_vec_dist(object+0x10,g_hero.motion.pos)<1.75f) {
            if (!g_hero.items[0].thrown && !g_hero.vehicle_mode) {
                if (g_subtitle_history.sentinel<65535 && *(int *)((u8 *)g_follow_state_words + 0)==0 && *(int *)((u8 *)g_follow_state_words + 0x24)==-1) {
                    subtitle_request_voice_line(0x9C7,30);
                    g_subtitle_history.sentinel=-1;
                }
                if (g_hero.items[0].item_id == ITEM_WRENCH) {
                    if ((int)g_hero.items[0].moby) {
                        if (PadPressedWithin(0x80,7,0) && g_hero.ground_distance<0.2f && moby_is_spot_free_of_blockers((char *)object)) {
                            if (state->roll<1.0f) {
                                vec_transform_by_object_or_given((char *)object,(char *)forward,(&g_hero),0);
                                FastVecSub(direction,g_hero.motion.pos,object+0x10);
                                vec_transform_by_object_or_given((char *)object,(char *)direction,(char *)direction,0);
                                zero=0.0f;
                                forward[2]=zero;
                                direction[2]=zero;
                                vec_scale_to_length(direction,direction,1.0f);
                                vec_scale_to_length(forward,forward,1.0f);
                                if (FastVecDot(direction,forward)<0.2f) { hero_l16_set_move_state(HERO_STATE_CRANK,1); cam_start_blend_to_target((char *)object); }
                                moby_set_state(object,2,-1);
                            }
                        }
                    }
                }
            }
        }
    if (state->roll==0.0f) return;
    state->swing_speed-=0.0027777778f;
    state->roll+=state->swing_speed;
    value=state->roll;
    if (!(value<=0.0f)) return;
    state->roll=0.0f;
    if (math_fabs(state->swing_speed)>0.0016666668f) { state->swing_speed*=-0.333f; state->roll=state->swing_speed; }
    else state->swing_speed=0.0f;
        return;
    case 2:
        if (PadPressedWithin(0x80,7,0) && g_hero.state_timer>=21) goto leaveActive;
        if (!(state->roll>=1.0f)) {
            if (g_hero.state.current==HERO_STATE_CRANK) goto active;
        }
leaveActive:
        if (g_hero.state.current==HERO_STATE_CRANK) hero_l16_set_move_state(HERO_STATE_IDLE,1);
        cam_set_mode_state(1);
        state->hop_delay=20;
        (state->line_kind)++;
        if (state->line_kind==3 || state->line_kind==6) subtitle_request_voice_line(0x9C7,30);
        if (state->roll>=1.0f) {
            if (g_current_map_index==26) g_subtitle_history.sentinel=-1;
            state->roll=1.0f;
            moby_set_state(object,4,-1);
        } else {
mode1:
            moby_set_state(object,1,-1);
        }
        return;
active:
            vec_scale_to_length(position,object+0xE0,g_follow_speed_alt);
            FastVecAdd(object+0x10,position,state->last_position);
            hero_switch_push_anim_state((char *)object);
            spinning_object_move_along_ground((char *)object);
            moby_tilt_to_ground_slope((char *)object);
            BlendCameraPose((char *)object);
        return;
    case 4:
        if (flag_set_first_pending(object)) state->ground=g_follow_speed;
        velocity=state->bounce_speed-0.0027777778f;
        value=state->ground+velocity;
        ground=g_follow_ground_height;
        state->bounce_speed=velocity;
        state->ground=value;
        if (value<=ground) {
            state->ground=ground;
            if (math_fabs(state->bounce_speed)>0.0016666668f) state->bounce_speed*=-0.333f;
            else *(u16 *)(object+0x34)|=2;
        }
        vec_scale_to_length(position,object+0xE0,state->ground);
        FastVecAdd(object+0x10,position,state->last_position);
        return;
    default:
        return;
    }
}
