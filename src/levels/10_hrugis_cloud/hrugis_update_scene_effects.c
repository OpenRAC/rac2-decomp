#include "common.h"
#include "moby_classes.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "globals/scene_marker_state.h"

extern s32 g_current_map_index MACRO_ADDR;
extern ScenePlaybackState g_scene_playback_state_l10;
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

/* Per-frame effects for the level 10 story scene: marks some objects as always drawn,
   and in the boss scene sets off explosions and random sparks on the boss. */
void hrugis_update_scene_effects(void) {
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
        if(object && object->oclass==MOBY_CLASS_TV_SCREENS) {
            state=object->pvars;
            if(state) moby_pulse_glow(object,state+0xC,0x80AAAAD2,0x80396464,PER_SEC(DEG(210)));
        }
    }
    if(g_current_map_index!=LEVEL_HRUGIS_CLOUD || g_scene_playback_state_l10.selected) return;
    boss=g_scene_playback_state_l10.objects[2];
    if(g_scene_playback_state_l10.frame==0x195) {
        vec_fast_to_int_helper(boss->cur_frame_data+0x10,scratch.matrix);
        quaternion_to_rotation_basis(scratch.matrix,(f32 *)boss->rot_rows);
        moby_compute_local_point(boss,pos,4.0f,3.0f,5.0f);
        part_spawn_shockwave_burst(pos, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 1.5f);
        moby_compute_local_point(boss,pos,9.0f,4.0f,4.0f);
        part_spawn_shockwave_burst(pos, 35, 50, 30, 30, 30, 50, 1, 1, 1, 1, 1.0f);
    }
    if(!((u32)(g_scene_playback_state_l10.frame-0x187)<0x79 || g_scene_playback_state_l10.frame>=0x327)) return;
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
    vec_scale_to_length(scratch.vectors.d,scratch.vectors.d,PER_SEC(70));
    /* The two packed RGB colours become the effect's start/end colours. */
    moby_spawn_shot_effect(boss,pos,scratch.vectors.d,0x46BE20,0x327814,1,0,1,side);
}
