#include "common.h"
#include "structs/impact.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "structs/moby.h"

extern CheckpointState g_level_checkpoint_l08;

#include "pvars/crystal_shell.h"

extern CameraSystem g_camera_l08;
extern char g_moby_kill_counts[];
extern Vec4 g_zero_vector_l08 __attribute__((sda));
extern int g_current_map_index;
extern int g_current_game_mode_l08 __attribute__((sda));
extern float g_crystal_shell_speed __attribute__((sda)), g_crystal_shell_random_low __attribute__((sda)), g_crystal_shell_random_high __attribute__((sda));
extern void gfx_draw_glowing_spark_rings_pal(void *);
extern float moby_update_aim_target_strength_pal(void *,void *);
extern void gfx_start_color_fade_pal(void *,void *), gfx_update_color_fade_pal(void *,void *);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern s32 moby_spawn_spinning_object_pal(void *,void *,void *,float,float);

typedef struct {
    /* 0x00 */ u8 pad_00[0x7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
} CrystalShellUpdateDamageColorFade;

/* Applies damage, updates hit effects, and spawns debris when health reaches zero. */
void crystal_shell_update_damage_pal(Moby *moby) {
    CrystalShellVars *pvars=moby->pvars;
    Impact *hit_record;
    Moby *spawned;
    CrystalShellUpdateDamageColorFade *color_fade;
    char *health;
    float damage, z, angle, speed, random_value;
    int pieces_left, save_bits, sound;
    float effect_vec[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    if(moby->in_view && fast_vec_dist(moby->position,g_camera_l08.pos)<48.0f) {
        moby_update_ground_check(moby); moby->shadow_range=45;
    }
    if(moby->mission != MISSION_NONE) {
        unsigned short index=((u16)moby->uid);
        if(g_level_checkpoint_l08.mobys.gone[(short)index]) {DeleteMoby(moby);return;}
        save_bits=(*(u8 *)((char *)g_moby_kill_counts+(((short)index>>1)+(g_current_map_index<<10))));
        if((index&1) ? ((save_bits>>4)&7) : (save_bits&7)) {DeleteMoby(moby);return;}
    }
    if(!moby_is_in_selected_zone(moby->position)) return;
    if(g_current_game_mode_l08==2) {moby->in_view=0;moby->flags|=MOBY_HIDDEN;}
    else {moby->in_view=1;moby->flags&=~MOBY_HIDDEN;}
    if(game_is_either_mode_two())return;
    if(!moby->state) {
        z=coll_probe_ground_height_below(moby->position,0,0.5f);
        z-=math_random_float_range(0.2f,0.7f);
        moby->position[2]=z;
        moby_set_state(moby,1,-1);
    }
    if(!pvars)return;
    if(moby->in_view)gfx_draw_glowing_spark_rings_pal(moby);
    health=((char *)&pvars->info.health);color_fade=&pvars->fade;
    hit_record=moby_get_hit(moby,0x230000,0);
    damage=moby_update_aim_target_strength_pal(moby,hit_record);
    if(damage>0) {
        (*(float *)((char *)health+0))-=damage;
        (color_fade->unk_07)=255;(color_fade->unk_08)=255;(color_fade->unk_09)=255;
        gfx_start_color_fade_pal(moby,color_fade);
        moby_transform_joint_to_world(moby,0,effect_vec);
        anim_start_immediate(moby,3,FloatToInt(IntToFloat(pvars->info.max_health)-(*(float *)((char *)health+0)))<16 ? FloatToInt(IntToFloat(pvars->info.max_health)-(*(float *)((char *)health+0))) : 15);
        moby->anim_speed=0;
        z=moby->anim_speed;
        SpawnExplosionEffects_pal(moby,&g_zero_vector_l08,effect_vec,z,z,4,2,5,2,1,9,1,-1,z,0,0,-1,0,0x810001);
        part_spawn_effect_burst(moby,-1,0,0x96D,1,3,0,&g_zero_vector_l08);
        sound=math_random_int_range(0,2);
        if((*(float *)((char *)health+0))>z)PlayMobySound(sound,0,moby);
    }
    moby->hit_slot=255;
    gfx_update_color_fade_pal(moby,color_fade);
    if((*(float *)((char *)health+0))<=0) {
        qzero(effect_vec);effect_vec[2]=PAL_SPEED(PER_SEC(10));
        if(hit_record)qcopy(target,hit_record);
        else {qcopy(target,moby->position);target[2]+=2;}
        spawned=CreateMoby(MOBY_CLASS_ORB);
        if(spawned) {
            spawned->alpha=80;spawned->flags|=0x800;
            spawned->scale=spawned->pclass->scale*0.65f;
            spawned->update_dist=255;((u16)spawned->draw_dist)=255;
            spawned->in_view=1;spawned->state=0;
            spawned->command=0;
            qcopy(spawned->position,moby->position);
            refresh_moby_spatial_bounds(spawned);moby_copy_hero_light(spawned);
            (((CrystalShellVars *)spawned->pvars)->blocks.unk_04)=moby;
            SpawnExplosionEffects_pal(moby,effect_vec,target,0,0,20,6,32,6,4,3,2,-1,20,1,3,-1,0,0x810001);
            part_spawn_effect_burst(moby,0x96D,3,0,0,0,0,&g_zero_vector_l08);
            PlayMobySound(3,0,moby);
            angle=math_random_angle();
            pieces_left=0;
            do {
                speed=g_crystal_shell_speed*PAL_SPEED(PER_SEC(1));
                random_value=math_random_float_range(g_crystal_shell_random_low,g_crystal_shell_random_high);
                --pieces_left;
                vec_build_spherical_offset(velocity,speed,angle,random_value*DEG(1));
                angle+=DEG(120);
                FastVecAdd(position,target,velocity);
                random_value=math_random_float_range(1,10);
                z=math_random_float_range(8,12);
                moby_spawn_spinning_object_pal(moby,position,velocity,random_value,z);
            }while(pieces_left>=0);
            DeleteMoby(moby);
        }
    }
}
