#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/animation.h"
#include "structs/moby_blocks.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/collision.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "globals/target_lock_aim_angles.h"

extern TargetLockAimAngles g_target_lock_aim_angles;
extern HeroEase g_hero_joint_eases[];
extern CameraSystem g_camera_l00;
extern CollisionHit g_collision_hit_l00;
typedef struct {
    unsigned char *target;
    short targetId, delay;
    union { int bits; float value; } height;
    unsigned char *candidate;
    int timer, special, mode;
    unsigned char pad1c[4];
    Vec4 origin, direction;
    union { int bits; float value; } charge;
    int charge2, held, handle;
} AimState;
extern AimState *g_target_lock_aim_state __attribute__((sda));
extern int g_target_lock_timer __attribute__((sda));
extern int g_target_lock_disabled __attribute__((sda));
extern int g_target_lock_delay __attribute__((sda));
extern float g_target_lock_range MACRO_ADDR, g_target_lock_cone MACRO_ADDR;
extern float g_target_lock_aim_acceleration __attribute__((sda));
extern float g_target_lock_aim_damping __attribute__((sda));
extern void moby_collect_special_into_table(void),moby_save_and_clear_values(void),moby_restore_saved_values(void);
extern unsigned char *SelectCurrentOrPreferredTarget(void *,void *,float,float,float,float,float,void *);
extern void hud_add_moby_marker(void *,float,unsigned int,void *,int,float,int,float,int);
extern s32 hero_l00_set_move_state_pal(int,int);
extern void start_equipped_item_animation_pal(void),cancel_hero_item_animation_pal(void);
extern void target_tether_draw_beam_pal(void);

/* Handles the targeting and lock-on beam of the player's grabbing tool. It picks targets, tracks
 * them, aims the tool and handles the charge sound and button. (PAL: 50 Hz timings) */
void target_lock_on_update_pal(Moby *object,AimState *state)
{
    Vec4 target, origin, direction, temp;
    unsigned char matrix[64] __attribute__((aligned(16)));
    Moby *candidate;
    unsigned char *old, *entry;
    float range, cone, angle;
    int initialized=state->mode;
    g_target_lock_aim_state=state;
    if (!initialized) {
        state->targetId=-1;
        state->charge.bits=0; state->charge2=0; state->target=0;
        state->delay=0; state->height.bits=0; state->special=0;
        state->timer=PAL_FRAMES(g_target_lock_timer);
        g_target_lock_disabled=0; state->handle=-1;
        FastMemSet(&g_target_lock_aim_angles,0,128);
        state->mode=1;
        moby_collect_special_into_table();
    }
    moby_save_and_clear_values();
    range=g_target_lock_range; cone=g_target_lock_cone;
    g_target_lock_range=35.0f;
    if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON && (g_hero.moby->flags&1)) {
        qcopy(&state->origin,(Vec4 *)g_camera_l00.pos); qcopy(&origin,(Vec4 *)g_camera_l00.pos);
        g_target_lock_cone=DEG(6); angle=DEG(5);
        if (!state->special) state->target=0;
        state->special=1;
    } else {
        FastVecScale(&origin,g_hero.moby->rot_rows[2],0.75f);
        FastVecAdd(&origin,g_hero.motion.pos,&origin);
        if (g_hero.vehicle_mode!=HERO_AS_RECEIVER_BOT) moby_transform_joint_to_world(object,1,&state->origin);
        else moby_transform_joint_to_world(g_hero.moby,5,&state->origin);
        angle=DEG_PER_SEC(900); g_target_lock_cone=angle; state->special=0;
    }
    FastDecTimer(&state->delay); old=state->target;
    if (old) {
        TargetInfo *descriptor;
        entry=old;
        descriptor=moby_get_target_info(entry);
        if (descriptor) {
            FastVecScale(&direction,entry+0xe0,descriptor->aim_height);
            FastVecAdd(&target,entry+0x10,&direction);
        } else qcopy(&target,entry+0x10);
        if (!old || *(unsigned char *)((u8 *)old + 0x20)==254 || *(unsigned char *)((u8 *)old + 0x20)==253 ||
            (descriptor && descriptor->health<=0.0f) || !*(unsigned char *)((u8 *)old + 0x31) || g_hero.item_near_wall) {
            state->target=0; state->targetId=-1; state->height.bits=0;
        } else g_hero.aim_target=old;
    }
    if (state->mode==1 && !g_hero.item_near_wall && !state->delay && !g_target_lock_disabled && !g_hero.move_lock_timer) {
        qcopy(&direction,(Vec4 *)g_camera_l00.matrix[0]);
        if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) direction.f[2]=0;
        FastVecScale(&state->direction,&direction,1.0f);
        candidate=SelectCurrentOrPreferredTarget(&origin,&direction,angle,cone,range,DEG(45),DEG(35),state->target);
        if (!candidate) {
            vec_scale_to_length(&temp,&direction,g_target_lock_range);
            FastVecAdd(&temp,&temp,&origin);
            if (CollLine(&origin,&temp,0,g_hero.moby,0)) {
                Moby *hit=g_collision_hit_l00.moby;
                if (hit && hit->state!=MOBY_FREE && hit->state!=MOBY_DELETED && hit->oclass==MOBY_CLASS_RECEIVER_BOT) {
                    entry=hit->pvars;
                    if ((*(unsigned char *)((u8 *)entry + 0x3b1)&0x80) && (*(float *)((u8 *)entry + 0x3e4)==0.0f || vec_distance_xy(&origin,object->position)<*(float *)((u8 *)entry + 0x3e4)))
                        candidate=g_collision_hit_l00.moby;
                }
            }
        }
        if (candidate) {
            if (candidate==state->candidate) {
                if (fast_dec_word_timer(&state->timer)) {
                    TargetInfo *newDescriptor;
                    if (state->handle!=-1) {
                        int handle=state->handle;
                        VoicePoolRow *sound = VOICE_ROW(handle);
                        if ((unsigned char *)sound->voice.moby==object && sound->voice.state) snd_stop_voice(handle);
                    }
                    state->target=candidate; state->handle=-1;
                    state->targetId=(unsigned short)candidate->oclass; state->height.bits=0; state->delay=PAL_FRAMES(g_target_lock_delay);
                    newDescriptor=moby_get_target_info(candidate);
                    if (newDescriptor) {
                        state->height.value=newDescriptor->aim_height;
                        FastVecScale(&temp,state->target+0xe0,newDescriptor->aim_height);
                        FastVecAdd(&target,state->target+0x10,&temp);
                    } else qcopy(&target,state->target+0x10);
                }
            } else state->timer=PAL_FRAMES(g_target_lock_timer);
        } else {
            state->targetId=-1; state->target=0; state->height.bits=0; state->timer=PAL_FRAMES(g_target_lock_timer);
        }
        state->candidate=candidate;
    }
    if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) hud_add_moby_marker(object,1.0f,0x600fff0f,0,38,0.0f,-1,90.0f,4);
    if (state->target) {
        float opacity=math_fabs(0.9f-fast_vec_dist((Vec4 *)g_camera_l00.pos,&target)*0.006666667f*0.65f);
        hud_add_moby_marker(object,opacity,0xff0fff0f,&target,38,0.0f,-1,90.0f,4);
        FastVecSub(&state->direction,&target,&state->origin);
        vec_scale_to_length(&state->direction,&state->direction,1.0f);
    }
    {
        matrix_from_basis_rows(matrix,object->rot_rows);
        transform_vector(&direction,&state->direction,matrix);
        if (g_hero.vehicle_mode!=HERO_AS_RECEIVER_BOT) {
            g_target_lock_aim_angles.yaw=FastAddRotations((PI / 2),fast_arc_tan(direction.f[0],direction.f[1]));
            g_target_lock_aim_angles.pitch=-fast_arc_tan(vec_length_xy(&direction),direction.f[2]);
        } else {
            g_hero_joint_eases[36].rot_target.f[2]=fast_arc_tan(direction.f[0],direction.f[1]);
            g_hero_joint_eases[36].rot_target.f[1]=fast_arc_tan(vec_length_xy(&direction),direction.f[2]);
        }
    }
    if (state->mode==1 && g_hero.state.current!=HERO_STATE_VISIBOMB && g_hero.state.current!=HERO_STATE_RIDE) {
        if (g_hero.state.current==HERO_STATE_LOOK) hero_l00_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON,1);
        if (g_hero.vehicle_mode!=HERO_AS_RECEIVER_BOT) joint_turn_update(object,&g_target_lock_aim_angles,g_hero.vehicle_mode==HERO_AS_RECEIVER_BOT?5:0,g_target_lock_aim_acceleration*1.44f,g_target_lock_aim_damping*1.44f);
        if (g_hero.grounded_frames && !g_hero.air_frames && !g_target_lock_disabled && !g_hero.item_use_locked && (g_pad_state.held&g_hero.items[0].button_mask) && (g_hero.items[0].ready_frames>=13 || g_hero.vehicle_mode==HERO_AS_RECEIVER_BOT)) {
            if (!state->held) {
                if (g_hero.vehicle_mode!=HERO_AS_RECEIVER_BOT) {
                    VoicePoolRow *sound;
                    start_equipped_item_animation_pal(); sound=VOICE_ROW(state->handle);
                    if ((unsigned char *)sound->voice.moby!=object || !sound->voice.state) state->handle=PlayMobySound(0,4,object);
                }
                state->held=1;
            }
            if (g_hero.grounded_frames && !g_hero.air_frames && (g_pad_state.pressed&g_hero.items[0].button_mask)) {
                VoicePoolRow *sound;
                state->charge.bits=0; state->charge2=0;
                sound=VOICE_ROW(state->handle);
                if ((unsigned char *)sound->voice.moby!=object || !sound->voice.state) state->handle=PlayMobySound(0,4,object);
            }
        }
        if (state->charge.value>0.0f || (g_pad_state.held&g_hero.items[0].button_mask) || !g_hero.grounded_frames || g_hero.air_frames)
            gfx_add_draw_callback_first(target_tether_draw_beam_pal,object);
        if (!(g_pad_state.held&g_hero.items[0].button_mask) && (g_hero.item_anim_frames>=8 || !g_hero.item_anim_active || !g_hero.grounded_frames || g_hero.air_frames)) {
            if (state->handle!=-1) {
                int handle=state->handle;
                VoicePoolRow *sound = VOICE_ROW(handle);
                if ((unsigned char *)sound->voice.moby==object && sound->voice.state) snd_stop_voice(handle);
            }
            state->handle=-1;
            if (g_hero.vehicle_mode!=HERO_AS_RECEIVER_BOT) cancel_hero_item_animation_pal();
            state->held=0;
        }
    }
    moby_restore_saved_values();
}
