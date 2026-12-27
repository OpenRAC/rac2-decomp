#include "common.h"
#include "moby_classes.h"
#include "globals/scene_playback_state.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "enums/level.h"
#include "globals/scene_marker_state.h"

#include "structs/moby.h"
extern s32 g_current_map_index MACRO_ADDR;
extern ScenePlaybackState g_scene_playback_state_l10;
extern void *moby_spawn_large_explosion_pal(void *,s32,f32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern u8 g_scene_spark_table[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} HrugisUpdateSceneEffectsSpark;

/*
 * hrugis_update_scene_effects_pal, the PAL copy of hrugis_update_scene_effects: the same C at 50 Hz (frames 0x195, 0x187,
 * 0x79 and 0x327 become 0x151, 0x146, 0x65 and 0x2A1, the effect's rates grow by 6/5), and the 0xFA0
 * objects are skipped while g_current_map_index is 0x33. `type` gives 0xFA0 a longer life in the loop, so loop.c
 * hoists it on its first pass, ahead of the object pointer's giv init, and leaves 0x33 for the second.
 */
void hrugis_update_scene_effects_pal(void) {
    f32 pos[4] __attribute__((aligned(16)));
    union { f32 matrix[12]; struct { f32 v[4]; f32 d[4]; } vectors; } scratch __attribute__((aligned(16)));
    HrugisUpdateSceneEffectsSpark *spark;
    u8 *state;
    Moby *boss;
    s32 i;
    f32 side;
    anim_start_startup_animations();
    for(i=0;i<g_scene_playback_state_l10.count;i++) {
        Moby *object=g_scene_playback_state_l10.objects[i];
        if(object && object->oclass==MOBY_CLASS_SCENE_ACTOR) object->flags|=0x800;
        if(object->oclass==MOBY_CLASS_PLAYER_SHIP) ship_update_parts(object);
        if(object) {
            s32 type=MOBY_CLASS_TV_SCREENS;
            if(object->oclass==type && g_current_map_index!=0x33) {
                state=object->pvars;
                if(state) moby_pulse_glow(object,state+0xC,0x80AAAAD2,0x80396464,0.07330384f);
            }
        }
    }
    if(g_current_map_index!=LEVEL_HRUGIS_CLOUD || g_scene_playback_state_l10.selected) return;
    boss=g_scene_playback_state_l10.objects[2];
    if(g_scene_playback_state_l10.frame==0x151) {
        vec_fast_to_int_helper(boss->cur_frame_data+0x10,scratch.matrix);
        quaternion_to_rotation_basis(scratch.matrix,(f32 *)boss->rot_rows);
        moby_compute_local_point(boss,pos,4.0f,3.0f,5.0f);
        moby_spawn_large_explosion_pal(pos,1,1.5f,25,20,20,20,45,1,1,1,0);
        moby_compute_local_point(boss,pos,9.0f,4.0f,4.0f);
        moby_spawn_large_explosion_pal(pos,35,1.0f,50,30,30,30,50,1,1,1,1);
    }
    if(!((u32)(g_scene_playback_state_l10.frame-0x146)<0x65 || g_scene_playback_state_l10.frame>=0x2A1)) return;
    if(math_random_int_below(4)) return;
    side=1.0f;
    if(math_random_int_below(2)) side=-1.0f;
    spark=g_scene_spark_table+math_random_int_below(3)*32;
    moby_compute_local_point(boss,pos,*(f32 *)spark,spark->unk_04,spark->unk_08);
    moby_compute_local_point(boss,scratch.vectors.v,spark->unk_10,spark->unk_14,spark->unk_18);
    scratch.vectors.v[0]+=math_random_signed_float_range(0.5f,1.5f);
    scratch.vectors.v[1]+=math_random_signed_float_range(0.5f,1.5f);
    scratch.vectors.v[2]+=math_random_signed_float_range(0.5f,1.5f);
    FastVecSub(scratch.vectors.d,scratch.vectors.v,pos);
    vec_scale_to_length(scratch.vectors.d,scratch.vectors.d,PAL_SPEED(PER_SEC(70)));
    /* The two packed RGB colours become the effect's start/end colours. */
    moby_spawn_shot_effect(boss,pos,scratch.vectors.d,0x46BE20,0x327814,1,0,1,side);
}
