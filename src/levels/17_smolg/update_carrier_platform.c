#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/moby.h"

typedef struct {
    float bobPhase, bobOffset, swayPhase, tiltPhase;
    int platform, passenger, destination, timer, path, flags;
    float riseTime, fallTime, rise;
    int motionState, motionTimer;
    float baseZ, minRise, maxRise, minWait, maxWait, spin;
    int sound, source, stopped, idleSound;
} CarrierVars;
extern Moby *g_moby_pool_start_l17 MACRO_ADDR;
extern int g_level_frame_count_l17[] __attribute__((sda));
extern LevelPath *g_paths_l17[];
extern char g_str_carrier_debug_a[] NOT_SDA, g_str_carrier_debug_b[] NOT_SDA;
/* A fixed scalar: storing it does not alias the struct loads scheduled after it. */
extern int g_carrier_moby_state MACRO_ADDR;
extern int g_carrier_platform_state __attribute__((sda));
extern float g_carrier_bob_period __attribute__((sda));
extern float g_carrier_bob_default __attribute__((sda));
extern float g_carrier_bob_no_platform __attribute__((sda));
extern float g_carrier_sway_amplitude __attribute__((sda));
extern float g_carrier_sway_period __attribute__((sda));
extern float g_carrier_tilt_period __attribute__((sda));
extern float g_carrier_hit_seconds __attribute__((sda));
extern float g_carrier_wait_seconds __attribute__((sda));
extern float g_carrier_move_seconds __attribute__((sda));
extern float g_carrier_height_offset_a __attribute__((sda));
extern float g_carrier_snap_distance __attribute__((sda));
extern float g_carrier_height_offset_b __attribute__((sda));
extern float g_carrier_height_offset_c __attribute__((sda));
extern float g_carrier_z_step_a __attribute__((sda));
extern float g_carrier_z_step_b __attribute__((sda));
extern int platform_is_waiting(void *);
extern void DrawIndexedRibbonSegments(void *);
extern void STUB_printf(void *);

/* -ffast-math: combine folds K - (-x) to K + x with K first, retail's add.s order. It would also
   re-associate a literal 0.5f factor, so that value is held in a local. */
void UpdateCarrierPlatform(Moby *moby)
{
    Vec4 offset, target, rotation, result;
    Vec4 *rotationPtr;
    CarrierVars *vars = moby->pvars;
    Moby *platform, *destination, *passenger;
    CarrierVars *destinationVars;
    float bob, ratio, wave, half, distance, blend, angle, pitch;
    float heightDelta, randomSpin, travelDistance;
    int color, lo, hi, ready, flash;
    if (vars->platform == -1) bob = g_carrier_bob_no_platform;
    else bob = g_carrier_bob_default;
    flash = (g_level_frame_count_l17[0] + moby->uid) % 60 < 15;
    color = flash ? 0x80FFFFFF : 0x80404040;
    moby->glow_color = color;
    if (moby->state == 0) {
        vars->idleSound = -1;
        if (vars->source != -1) {
            qcopy_nc(moby->position,g_moby_pool_start_l17[vars->source].position);
            moby->position[2] += g_carrier_z_step_a;
            qcopy_nc(g_moby_pool_start_l17[vars->platform].position,g_moby_pool_start_l17[vars->source].position);
            g_moby_pool_start_l17[vars->platform].position[2] += g_carrier_z_step_b;
            moby_set_state(moby,1,-1);
            return;
        }
        if (vars->destination != -1 && vars->path != -1) {
            LevelPath *path = g_paths_l17[vars->path];
            moby->position[2] = path->points[path->count-1].z + g_carrier_height_offset_a + g_carrier_height_offset_b + 10.0f;
        }
        if (vars->platform != -1)
            g_moby_pool_start_l17[vars->platform].position[2] = moby->position[2] - g_carrier_height_offset_c - g_carrier_height_offset_a;
        vars->baseZ = moby->position[2];
        randomSpin = math_random_float_range(PER_SEC(DEG(15)),PER_SEC(DEG(45)));
        if (math_random_int_below(2)) randomSpin = -randomSpin;
        vars->spin = randomSpin;
        moby_set_state(moby,1,-1);
    }
    if (vars->source != -1) {
        gfx_add_draw_callback_first(DrawIndexedRibbonSegments,moby);
        qcopy_nc(moby->position,g_moby_pool_start_l17[vars->source].position);
        moby->position[2] += g_carrier_z_step_a;
        qcopy_nc(g_moby_pool_start_l17[vars->platform].position,g_moby_pool_start_l17[vars->source].position);
        g_moby_pool_start_l17[vars->platform].position[2] += g_carrier_z_step_b;
        return;
    }
    if (vars->platform == -1) {
        switch (vars->motionState) {
        case 0:
            vars->baseZ = moby->position[2];
            vars->rise = math_random_float_range(vars->minRise,vars->maxRise);
            if (math_random_int_below(2)) { moby->position[2] += vars->rise; vars->motionState=3; }
            else vars->motionState=1;
            lo=FloatToInt(vars->minWait*60.0f); hi=FloatToInt(vars->maxWait*60.0f);
            vars->motionTimer=math_random_int_range(lo,hi);
            vars->motionTimer=math_random_int_range(0,vars->motionTimer);
            break;
        case 1:
            if (fast_dec_word_timer(&vars->motionTimer)) { vars->motionTimer=FloatToInt(vars->riseTime*60.0f); vars->motionState=2; }
            moby->position[2]=vars->baseZ; break;
        case 2:
            if (fast_dec_word_timer(&vars->motionTimer)) {
                moby->position[2]=vars->baseZ+vars->rise; vars->motionState=3;
                lo=FloatToInt(vars->minWait*60.0f); hi=FloatToInt(vars->maxWait*60.0f);
                vars->motionTimer=math_random_int_range(lo,hi);
            } else {
                ratio=IntToFloat(vars->motionTimer)/(vars->riseTime*60.0f);
                wave=FastCos(ratio*DEG(180));
                half=0.5f;
                moby->position[2]=vars->baseZ+vars->rise*(wave*half)+vars->rise*half;
            } break;
        case 3:
            if (fast_dec_word_timer(&vars->motionTimer)) { vars->motionTimer=FloatToInt(vars->fallTime*60.0f); vars->motionState=4; }
            moby->position[2]=vars->baseZ+vars->rise; break;
        case 4:
            if (fast_dec_word_timer(&vars->motionTimer)) {
                moby->position[2]=vars->baseZ; vars->motionState=1;
                lo=FloatToInt(vars->minWait*60.0f); hi=FloatToInt(vars->maxWait*60.0f);
                vars->motionTimer=math_random_int_range(lo,hi);
            } else {
                ratio=IntToFloat(vars->motionTimer)/(vars->fallTime*60.0f);
                wave=FastCos((1.0f-ratio)*DEG(180));
                half=0.5f;
                moby->position[2]=vars->baseZ+vars->rise*(wave*half)+vars->rise*half;
            } break;
        }
    } else moby->position[2]=vars->baseZ;
    moby_bob(moby,&vars->bobPhase,&vars->bobOffset,bob,360.0f/g_carrier_bob_period*DEG_PER_SEC(1),moby->position[2]);
    moby_wobble(moby,&vars->swayPhase,&vars->tiltPhase,g_carrier_sway_amplitude,360.0f/g_carrier_sway_period*DEG_PER_SEC(1),360.0f/g_carrier_tilt_period*DEG_PER_SEC(1));
    moby->rot[2]=FastAddRotations(moby->rot[2],vars->spin);
    qzero(&offset); offset.f[2]=g_carrier_height_offset_c;
    matrix_mul_vec3(&offset,&offset,moby->rot_rows);
    add_vectors(&target,&offset,moby->position);
    if ((Moby *)g_sound_state.voices[vars->idleSound].moby != moby || !g_sound_state.voices[vars->idleSound].state)
        vars->idleSound=PlayMobySound(2,4,moby);
    if (vars->platform == -1 || g_moby_pool_start_l17[vars->platform].oclass != MOBY_CLASS_COLOR_PULSE) return;
    gfx_add_draw_callback_first(DrawIndexedRibbonSegments,moby);
    if (vars->passenger == -1 || vars->path == -1 || vars->destination == -1) return;
    destination=&g_moby_pool_start_l17[vars->destination]; destinationVars=destination->pvars;
    platform=&g_moby_pool_start_l17[vars->platform]; passenger=&g_moby_pool_start_l17[vars->passenger];
    target.q=*(VecQuad *)destination->position;
    target.f[2]+=g_carrier_height_offset_b;
    bob=offset.f[2]-g_carrier_height_offset_a;
    heightDelta=bob-target.f[2];
    *(VecQuad *)platform->position=offset.q; platform->position[2]=bob;
    switch (moby->state) {
    case 1:
        if (vars->sound != -1 && (Moby *)g_sound_state.voices[vars->sound].moby==moby && g_sound_state.voices[vars->sound].state) snd_stop_voice(vars->sound);
        vars->sound=-1;
        if (passenger->command) { moby_set_state(moby,2,-1); vars->timer=FloatToInt(g_carrier_hit_seconds*60.0f); }
        platform->position[2]=bob; vars->stopped=0; break;
    case 2:
        ratio=IntToFloat(vars->timer)/(g_carrier_hit_seconds*60.0f);
        platform->position[2]=bob-heightDelta*FastSin((1.0f-ratio)*DEG(90));
        if ((Moby *)g_sound_state.voices[vars->sound].moby!=moby || !g_sound_state.voices[vars->sound].state) vars->sound=PlayMobySound(0,4,moby);
        STUB_printf(g_str_carrier_debug_a); vars->stopped=0;
        if (fast_dec_word_timer(&vars->timer)) { moby_set_state(moby,3,-1); vars->timer=FloatToInt(g_carrier_wait_seconds*60.0f); }
        break;
    case 3:
        if (flag_set_first_pending(moby)) PlayMobySound(0,0,platform);
        platform->position[2]=bob-heightDelta; ready=0;
        if (platform_is_waiting(destination)) {
            if (vars->sound != -1 && (Moby *)g_sound_state.voices[vars->sound].moby==moby && g_sound_state.voices[vars->sound].state) snd_stop_voice(vars->sound);
            vars->sound=-1;
        } else if ((Moby *)g_sound_state.voices[vars->sound].moby!=moby || !g_sound_state.voices[vars->sound].state) vars->sound=PlayMobySound(1,4,moby);
        if (vars->destination && destination->oclass==MOBY_CLASS_TWO_TRIGGER_PATH_PLATFORM && destinationVars) {
            if ((*(int *)((char *)destinationVars+0xAC)==2 || *(int *)((char *)destinationVars+0xA0)==-1) && *(int *)((char *)destinationVars+0xBC)!=3) {
                ready=1; *(VecQuad *)platform->position=target.q; vars->timer=0;
            } else if (*(int *)((char *)destinationVars+0xAC)==1 && fast_vec_dist(platform->position,&target)<1.0f) { vars->timer=0; ready=1; }
        }
        if (!ready && fast_dec_word_timer(&vars->timer)) {
            if (vars->sound != -1 && (Moby *)g_sound_state.voices[vars->sound].moby==moby && g_sound_state.voices[vars->sound].state) snd_stop_voice(vars->sound);
            vars->sound=-1; moby_set_state(moby,4,-1); snd_play_from_class_bank(1,0,moby,0x93B); vars->timer=FloatToInt(g_carrier_move_seconds*60.0f);
        } break;
    case 4:
        ratio=IntToFloat(vars->timer)/(g_carrier_move_seconds*60.0f);
        platform->position[2]=bob-heightDelta*FastSin(ratio*DEG(90));
        passenger->command=0;
        if ((Moby *)g_sound_state.voices[vars->sound].moby!=moby || !g_sound_state.voices[vars->sound].state) vars->sound=PlayMobySound(1,4,moby);
        STUB_printf(g_str_carrier_debug_b);
        if (fast_dec_word_timer(&vars->timer)) moby_set_state(moby,1,-1);
        break;
    }
    distance=fast_vec_dist(&target,platform->position);
    if (distance<g_carrier_snap_distance && distance>0.01f) {
        blend=1.0f-distance/g_carrier_snap_distance;
        travelDistance=offset.f[2]-platform->position[2];
        angle=vec_distance_xy(&offset,&target);
        pitch=-fast_arc_tan(angle,target.f[2]-offset.f[2]);
        pitch=DEG(90)-(DEG(90)-pitch)*blend;
        rotationPtr=&rotation;
        angle=fast_arc_tan(target.f[0]-offset.f[0],target.f[1]-offset.f[1]);
        pitch=-pitch;
        vec_build_spherical_offset(rotationPtr,travelDistance,angle,pitch);
        FastVecAdd(&result,&offset,rotationPtr);
        *(VecQuad *)platform->position=result.q;
        platform->rot[1]=FastAddRotations(pitch,DEG(90));
        moby->rot[1]=FastAddRotations(moby->rot[1],platform->rot[1]);
        g_carrier_moby_state=moby->state; g_carrier_platform_state=platform->state;
        if (vars->sound != -1 && (Moby *)g_sound_state.voices[vars->sound].moby==moby && g_sound_state.voices[vars->sound].state) snd_stop_voice(vars->sound);
        vars->sound=-1;
    }
}
