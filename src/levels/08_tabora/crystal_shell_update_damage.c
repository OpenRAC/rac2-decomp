#include "common.h"
#include "structs/moby.h"
#include "pvars/crystal_shell.h"
extern char g_hero_position_vec[], g_moby_nibble_table[];
extern char g_str_effect_name[] __attribute__((sda));
/* GCC 2.9 uses a zero-length tail for the variable-sized flag table. */
extern struct { char pad[0x464]; u8 flags[0]; } g_moby_spawn_state_flags_b;
extern int g_current_map_index;
extern int g_cutscene_l08_active_flag __attribute__((sda));
extern float g_crystal_shell_speed __attribute__((sda)), g_crystal_shell_random_low __attribute__((sda)), g_crystal_shell_random_high __attribute__((sda));
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *), DeleteMoby(void *);
extern int moby_is_in_selected_zone(void *),game_is_either_mode_two(void);
extern float coll_probe_ground_height_below(void *,int,float),math_random_float_range(float,float),math_random_angle(void),IntToFloat(int);
extern int FloatToInt(float),math_random_int_range(int,int);
extern void moby_set_state(void *,int,int),gfx_draw_glowing_spark_rings(void *);
extern void *moby_get_hit(void *,int,int);
extern float moby_update_aim_target_strength(void *,void *);
extern void gfx_start_color_fade(void *,void *), gfx_update_color_fade(void *,void *), anim_start_immediate(void *,int,int);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_spawn_effect_burst(void *,int,int,int,int,int,int,void *);
extern int PlayMobySound(int,int,void *);
extern void func_002A0F48(void *),hero_copy_field_to_moby(void *),vec_build_spherical_offset(void *,float,float,float);
extern void FastVecAdd(void *,void *,void *);
extern s32 moby_spawn_spinning_object(void *,void *,void *,float,float);
/* Applies damage, updates hit effects, and spawns debris when health reaches zero. */
void crystal_shell_update_damage(Moby *moby) {
    char *pvars=(moby->pvars), *hit_record, *spawned, *health, *color_fade;
    float damage, z, angle, speed, random_value;
    int pieces_left, save_bits, sound;
    float effect_vec[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    if((moby->in_view) && fast_vec_dist(moby->position,g_hero_position_vec)<48.0f) {
        moby_update_ground_check(moby); (moby->shadow_range)=45;
    }
    if((moby->mission)!=255) {
        unsigned short index=((u16)moby->uid);
        if(g_moby_spawn_state_flags_b.flags[(short)index]) {DeleteMoby(moby);return;}
        save_bits=(*(u8 *)((char *)(g_moby_nibble_table)+(((short)index>>1)+(g_current_map_index<<10))));
        if((index&1) ? ((save_bits>>4)&7) : (save_bits&7)) {DeleteMoby(moby);return;}
    }
    if(!moby_is_in_selected_zone(moby->position)) return;
    if(g_cutscene_l08_active_flag==2) {(moby->in_view)=0;(moby->flags)|=1;}
    else {(moby->in_view)=1;(moby->flags)&=0xFFFE;}
    if(game_is_either_mode_two())return;
    if(!(moby->state)) {
        z=coll_probe_ground_height_below(moby->position,0,0.5f);
        z-=math_random_float_range(0.2f,0.7f);
        (moby->position[2])=z;
        moby_set_state(moby,1,-1);
    }
    if(!pvars)return;
    if((moby->in_view))gfx_draw_glowing_spark_rings(moby);
    health=((char *)&((CrystalShellVars *)pvars)->info.health);color_fade=pvars+0x50;
    hit_record=moby_get_hit(moby,0x230000,0);
    damage=moby_update_aim_target_strength(moby,hit_record);
    if(damage>0) {
        (*(float *)((char *)(health)+0))-=damage;
        (*(u8 *)((char *)(color_fade)+7))=255;(*(u8 *)((char *)(color_fade)+8))=255;(*(u8 *)((char *)(color_fade)+9))=255;
        gfx_start_color_fade(moby,color_fade);
        moby_transform_joint_to_world(moby,0,effect_vec);
        anim_start_immediate(moby,3,FloatToInt(IntToFloat((((CrystalShellVars *)pvars)->info.max_health))-(*(float *)((char *)(health)+0)))<16 ? FloatToInt(IntToFloat((((CrystalShellVars *)pvars)->info.max_health))-(*(float *)((char *)(health)+0))) : 15);
        (*(int *)&moby->anim_speed)=0;
        z=(moby->anim_speed);
        SpawnExplosionEffects(moby,g_str_effect_name,effect_vec,z,z,4,2,5,2,1,9,1,-1,z,0,0,-1,0,0x810001);
        part_spawn_effect_burst(moby,-1,0,0x96D,1,3,0,g_str_effect_name);
        sound=math_random_int_range(0,2);
        if((*(float *)((char *)(health)+0))>z)PlayMobySound(sound,0,moby);
    }
    (moby->hit_slot)=255;
    gfx_update_color_fade(moby,color_fade);
    if((*(float *)((char *)(health)+0))<=0) {
        qzero(effect_vec);effect_vec[2]=0.16666667f;
        if(hit_record)qcopy(target,hit_record);
        else {qcopy(target,moby->position);target[2]+=2;}
        spawned=CreateMoby(0x8C4 /* moby class 2244 */);
        if(spawned) {
            (((Moby *)spawned)->alpha)=80;(((Moby *)spawned)->flags)|=0x800;
            (((Moby *)spawned)->scale)=(*(float *)((char *)(((char *)((Moby *)spawned)->pclass))+0x24))*0.65f;
            (((Moby *)spawned)->update_dist)=255;((u16)((Moby *)spawned)->draw_dist)=255;
            (((Moby *)spawned)->in_view)=1;(((Moby *)spawned)->state)=0;
            (((Moby *)spawned)->unk_BC)=0;
            qcopy(((Moby *)spawned)->position,moby->position);
            func_002A0F48(spawned);hero_copy_field_to_moby(spawned);
            (*(char * *)((char *)((((Moby *)spawned)->pvars))+4))=moby;
            SpawnExplosionEffects(moby,effect_vec,target,0,0,20,6,32,6,4,3,2,-1,20,1,3,-1,0,0x810001);
            part_spawn_effect_burst(moby,0x96D,3,0,0,0,0,g_str_effect_name);
            PlayMobySound(3,0,moby);
            angle=math_random_angle();
            pieces_left=0;
            do {
                speed=g_crystal_shell_speed*0.016666668f;
                random_value=math_random_float_range(g_crystal_shell_random_low,g_crystal_shell_random_high);
                --pieces_left;
                vec_build_spherical_offset(velocity,speed,angle,random_value*0.017453294f);
                angle+=2.0943954f;
                FastVecAdd(position,target,velocity);
                random_value=math_random_float_range(1,10);
                z=math_random_float_range(8,12);
                moby_spawn_spinning_object(moby,position,velocity,random_value,z);
            }while(pieces_left>=0);
            DeleteMoby(moby);
        }
    }
}
