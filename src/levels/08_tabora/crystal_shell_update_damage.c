#include "common.h"
#define F(p,T,o) (*(T *)((char *)(p)+(o)))
extern char g_hero_position_vec[], g_moby_nibble_table[];
extern char g_str_effect_name[] __attribute__((sda));
/* GCC 2.9 uses a zero-length tail for the variable-sized flag table. */
extern struct { char pad[0x464]; u8 flags[0]; } g_moby_spawn_state_flags_b;
extern int g_current_map_index;
extern int g_cutscene_l08_active_flag __attribute__((sda));
extern float g_crystal_shell_speed __attribute__((sda)), g_crystal_shell_random_low __attribute__((sda)), g_crystal_shell_random_high __attribute__((sda));
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *), moby_mark_spawned(void *);
extern int moby_is_in_selected_zone(void *),game_is_either_mode_two(void);
extern float coll_probe_ground_height_below(void *,int,float),math_random_float_range(float,float),math_random_angle(void),IntToFloat(int);
extern int FloatToInt(float),math_random_int_range(int,int);
extern void moby_set_state(void *,int,int),gfx_draw_glowing_spark_rings(void *);
extern void *part_find_owned_effect_slot(void *,int,int);
extern float moby_update_aim_target_strength(void *,void *);
extern void gfx_start_color_fade(void *,void *), gfx_update_color_fade(void *,void *), anim_start_immediate(void *,int,int);
extern void moby_transform_joint_to_world(void *,int,void *);
extern void SpawnExplosionEffects(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_spawn_effect_burst(void *,int,int,int,int,int,int,void *);
extern int PlayMobySound(int,int,void *);
extern void *CreateMoby(int);
extern void func_002A0F48(void *),hero_copy_field_to_moby(void *),vec_build_spherical_offset(void *,float,float,float);
extern void FastVecAdd(void *,void *,void *);
extern s32 moby_spawn_spinning_object(void *,void *,void *,float,float);
/* Applies damage, updates hit effects, and spawns debris when health reaches zero. */
void crystal_shell_update_damage(char *moby) {
    char *pvars=F(moby,char *,0x68), *hit_record, *spawned, *health, *color_fade;
    float damage, z, angle, speed, random_value;
    int pieces_left, save_bits, sound;
    float effect_vec[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    if(F(moby,u8,0x31) && fast_vec_dist(moby+0x10,g_hero_position_vec)<48.0f) {
        moby_update_ground_check(moby); F(moby,u8,0x6F)=45;
    }
    if(F(moby,u8,0xB0)!=255) {
        unsigned short index=F(moby,u16,0xB2);
        if(g_moby_spawn_state_flags_b.flags[(short)index]) {moby_mark_spawned(moby);return;}
        save_bits=F(g_moby_nibble_table,u8,((short)index>>1)+(g_current_map_index<<10));
        if((index&1) ? ((save_bits>>4)&7) : (save_bits&7)) {moby_mark_spawned(moby);return;}
    }
    if(!moby_is_in_selected_zone(moby+0x10)) return;
    if(g_cutscene_l08_active_flag==2) {F(moby,u8,0x31)=0;F(moby,u16,0x34)|=1;}
    else {F(moby,u8,0x31)=1;F(moby,u16,0x34)&=0xFFFE;}
    if(game_is_either_mode_two())return;
    if(!F(moby,u8,0x20)) {
        z=coll_probe_ground_height_below(moby+0x10,0,0.5f);
        z-=math_random_float_range(0.2f,0.7f);
        F(moby,float,0x18)=z;
        moby_set_state(moby,1,-1);
    }
    if(!pvars)return;
    if(F(moby,u8,0x31))gfx_draw_glowing_spark_rings(moby);
    health=pvars+0x20;color_fade=pvars+0x50;
    hit_record=part_find_owned_effect_slot(moby,0x230000,0);
    damage=moby_update_aim_target_strength(moby,hit_record);
    if(damage>0) {
        F(health,float,0)-=damage;
        F(color_fade,u8,7)=255;F(color_fade,u8,8)=255;F(color_fade,u8,9)=255;
        gfx_start_color_fade(moby,color_fade);
        moby_transform_joint_to_world(moby,0,effect_vec);
        anim_start_immediate(moby,3,FloatToInt(IntToFloat(F(pvars,s16,0x24))-F(health,float,0))<16 ? FloatToInt(IntToFloat(F(pvars,s16,0x24))-F(health,float,0)) : 15);
        F(moby,int,0x48)=0;
        z=F(moby,float,0x48);
        SpawnExplosionEffects(moby,g_str_effect_name,effect_vec,z,z,4,2,5,2,1,9,1,-1,z,0,0,-1,0,0x810001);
        part_spawn_effect_burst(moby,-1,0,0x96D,1,3,0,g_str_effect_name);
        sound=math_random_int_range(0,2);
        if(F(health,float,0)>z)PlayMobySound(sound,0,moby);
    }
    F(moby,u8,0xA8)=255;
    gfx_update_color_fade(moby,color_fade);
    if(F(health,float,0)<=0) {
        qzero(effect_vec);effect_vec[2]=0.16666667f;
        if(hit_record)qcopy(target,hit_record);
        else {qcopy(target,moby+0x10);target[2]+=2;}
        spawned=CreateMoby(0x8C4 /* moby class 2244 */);
        if(spawned) {
            F(spawned,u8,0x23)=80;F(spawned,u16,0x34)|=0x800;
            F(spawned,float,0x2C)=F(F(spawned,char *,0x24),float,0x24)*0.65f;
            F(spawned,u8,0x30)=255;F(spawned,u16,0x32)=255;
            F(spawned,u8,0x31)=1;F(spawned,u8,0x20)=0;
            F(spawned,u8,0xBC)=0;
            qcopy(spawned+0x10,moby+0x10);
            func_002A0F48(spawned);hero_copy_field_to_moby(spawned);
            F(F(spawned,char *,0x68),char *,4)=moby;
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
            moby_mark_spawned(moby);
        }
    }
}
