#include "include_asm.h"
#include "names.h"
/* func_PAL_L19_0043054C, the PAL copy of func_L19_0042A9A0: the same C, where the 10-tick blends
 * become 8, 120 becomes 100, the two random timers take the (x * 5 + 2) / 6 scale, blend is set
 * beside rate in both paths (retail loads 0.3f in each), and both final arguments are multiplied
 * by 1.44f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateGrelbinCharacterLookAtVars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ f32 pitch;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0x74];
    /* 0xE8 */ f32 unk_E8;
    /* 0xEC */ u8 pad_EC[0x14];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ s16 timer_11E;
    /* 0x120 */ u8 pad_120[0x4];
    /* 0x124 */ s32 unk_124;
} UpdateGrelbinCharacterLookAtVars;

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vector;
typedef struct { u8 prefix[0x30]; int field30,field34,field38,field3c,field40,field44; } L19UtilityQueueView;
extern int g_frame_l19_counter[] __attribute__((sda));
extern int g_glow_state_flags[4] __attribute__((sda));
extern int g_hero_l19_mode __attribute__((sda));
extern u8 *g_moby_l19_array __attribute__((sda));
extern u8 g_unlocked_item_flags[] __attribute__((sda));
extern u32 g_glow_class_flags;
extern L19UtilityQueueView g_request_l19_queue;
extern void mystic_glow_all(void);
extern int text_sum_subtitle_lengths(void);
extern void DeleteMoby(void *);
extern void moby_set_state(u8 *,u8,int);
extern void moby_reset_vars_defaults(char *);
extern int hero_is_reachable_for_count(u8 *,int,float);
extern void level_apply_index_for_key(u8 *);
extern int req_push_queue(u8 *,int);
extern int req_launch_queued(L19UtilityQueueView *);
extern int game_is_either_mode_two(void);
extern int FastDecTimer(void *);
extern int fast_dec_word_timer(void *);
extern float math_random_float_range(float,float);
extern int FloatToInt(float);
extern void anim_start_blended_pal(u8 *,int,int,int);
extern float vec_distance_xy(void *,void *);
extern float fast_arc_tan(float,float);
extern float FastDiffRots(float,float);
extern float FastVecLength(void *);
extern float FastAddRotations(float,float);
extern void vec_build_spherical_offset(float *,float,float,float);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern float fast_subtract_rotations(float,float);
extern float vec_length_xy(void *);
extern void moby_update_eased_node(void *,void *,int,float,float);

/* Runs a talking character. It shows a short scripted message, then turns its head and body to look at the player or at random spots. (PAL: 50 Hz timings) */
void UpdateGrelbinCharacterLookAt_pal(Moby *moby)
{
    Vector target, origin, direction;
    UpdateGrelbinCharacterLookAtVars *vars = moby->pvars;
    float rate, yaw, pitch, rotation, radians;
    int aiming;
    float blend;

    mystic_glow_all();
    if (g_frame_l19_counter[0] == 5) text_sum_subtitle_lengths();
    switch (moby->state) {
    case 0:
        text_sum_subtitle_lengths();
        if (g_glow_class_flags & 0x4000000) {
            if (vars->unk_124 != -1)
                DeleteMoby(g_moby_l19_array + vars->unk_124*0x100);
            vars->unk_124 = -1;
            DeleteMoby(moby);
            return;
        }
        if (g_glow_class_flags & 0x1000000) {
            DeleteMoby(moby);
            return;
        }
        moby_set_state(moby,1,-1);
        moby_reset_vars_defaults((char *)moby);
        break;
    case 1:
        if (hero_is_reachable_for_count(moby,10,2.5f)) {
            level_apply_index_for_key(moby);
            if (req_push_queue((u8 *)&g_request_l19_queue,0x98)) {
                req_launch_queued(&g_request_l19_queue);
                moby_set_state(moby,2,-1);
            }
        }
        break;
    case 2:
        g_glow_state_flags[1] = 1;
        if (g_hero_l19_mode == 2) {
            moby->in_view=0;
            moby->flags |= MOBY_HIDDEN;
        }
        if (!game_is_either_mode_two()) {
            g_glow_state_flags[1] = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            DeleteMoby(moby);
            return;
        }
        break;
    }
    if (moby->state) {
        if (moby->next_seq == 1 && FastDecTimer(&vars->timer_11E)) {
            vars->timer_11E = FloatToInt((math_random_float_range(1200.0f,2400.0f) * 5.0f + 2.0f) * 0.16666667f);
            if (moby->next_seq != 2) anim_start_blended_pal(moby,2,0,8);
        } else if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 1) anim_start_blended_pal(moby,1,0,8);
        }
    }
    aiming = 0;
    rate = 0.02f;
    blend = 0.3f;
    if (moby->next_seq == 1) {
        aiming = 1;
        if (vec_distance_xy(moby->position,g_hero.motion.pos) < 8.0f &&
            FastDiffRots(moby->rot[2],
                fast_arc_tan(g_hero.motion.body_center[0]-moby->position[0],
                             g_hero.motion.body_center[1]-moby->position[1])) < 1.5707965f) {
            if (FastVecLength(g_hero.motion.displacement)>0.01f) vars->timer_114=100;
            else fast_dec_word_timer(&vars->timer_114);
        } else if (vars->timer_114) {
            vars->timer_114=0;
            qcopy(vars->unk_100, g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer_118)) {
            radians=0.017453294f;
            vars->timer_118=FloatToInt((math_random_float_range(180.0f,300.0f) * 5.0f + 2.0f) * 0.16666667f);
            rotation=FastAddRotations(moby->rot[2],math_random_float_range(-90.0f,90.0f)*radians);
            vec_build_spherical_offset(vars->unk_100,6.0f,rotation,math_random_float_range(0.0f,30.0f)*radians);
            FastVecAdd(vars->unk_100,vars->unk_100,moby->position);
        }
        if (vars->timer_114) {
            qcopy(&target, g_hero.motion.body_center);
            rate=0.04f;
            blend=0.3f;
        } else qcopy(&target, vars->unk_100);
    }
    if (aiming) {
        qcopy(&origin, moby->position);
        origin.f[2]+=2.0f;
        FastVecSub(&direction,&target,&origin);
        yaw=fast_subtract_rotations(fast_arc_tan(direction.f[0],direction.f[1]),moby->rot[2]);
        pitch=-fast_arc_tan(vec_length_xy(&direction),direction.f[2]);
        if (yaw>1.5707965f) yaw=1.5707965f;
        else if (yaw< -1.5707965f) yaw= -1.5707965f;
        if (pitch>0.52359885f) pitch=0.52359885f;
        else if (pitch< -0.52359885f) pitch= -0.52359885f;
        vars->pitch=pitch;
        vars->unk_68=yaw*0.6f;
        vars->unk_E8=yaw*0.4f;
    }
    if (g_unlocked_item_flags[0]) vars->unk_70=1.9f;
    moby_update_eased_node(moby,vars,0,rate*1.44f,blend*1.44f);
    moby_update_eased_node(moby,(u8 *)vars+0x80,1,rate*1.44f,blend*1.44f);
}
