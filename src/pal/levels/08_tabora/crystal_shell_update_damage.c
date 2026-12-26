#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/crystal_shell.h"
extern char g_hero_position_vec[], g_moby_nibble_table[];
extern char g_str_effect_name[] __attribute__((sda));
extern struct { char pad[0x464]; u8 flags[0]; } g_moby_spawn_state_flags_b;
extern int g_current_map_index;
extern int g_cutscene_l08_active_flag __attribute__((sda));
extern float g_crystal_shell_speed __attribute__((sda)), g_crystal_shell_random_low __attribute__((sda)), g_crystal_shell_random_high __attribute__((sda));
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *), DeleteMoby(void *);
extern int moby_is_in_selected_zone(void *),game_is_either_mode_two(void);
extern float coll_probe_ground_height_below(void *,int,float),math_random_float_range(float,float),math_random_angle(void),IntToFloat(int);
extern int FloatToInt(float),math_random_int_range(int,int);
extern void moby_set_state(void *,int,int),gfx_draw_glowing_spark_rings_pal(void *);
extern void *moby_get_hit(void *,int,int);
extern float moby_update_aim_target_strength_pal(void *,void *);
extern void gfx_start_color_fade_pal(void *,void *), gfx_update_color_fade_pal(void *,void *), anim_start_immediate(void *,int,int);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void part_spawn_effect_burst(void *,int,int,int,int,int,int,void *);
extern int PlayMobySound(int,int,void *);
extern void func_002A0F48(void *),hero_copy_field_to_moby(void *),vec_build_spherical_offset(void *,float,float,float);
extern void FastVecAdd(void *,void *,void *);
extern s32 moby_spawn_spinning_object_pal(void *,void *,void *,float,float);

/* Applies damage, updates hit effects, and spawns debris when health reaches zero. */
void crystal_shell_update_damage_pal(Moby *o) {
    char *p=(o->pvars), *hit, *spawn, *health, *effect;
    float impact, z, angle, speed, t;
    int n, bits, sound;
    float at[4] __attribute__((aligned(16)));
    float target[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    if((o->in_view) && fast_vec_dist(o->position,g_hero_position_vec)<48.0f) {
        moby_update_ground_check(o); (o->shadow_range)=45;
    }
    if((o->mission)!=255) {
        unsigned short index=((u16)o->uid);
        if(g_moby_spawn_state_flags_b.flags[(short)index]) {DeleteMoby(o);return;}
        bits=(*(u8 *)((char *)(g_moby_nibble_table)+(((short)index>>1)+(g_current_map_index<<10))));
        if((index&1) ? ((bits>>4)&7) : (bits&7)) {DeleteMoby(o);return;}
    }
    if(!moby_is_in_selected_zone(o->position)) return;
    if(g_cutscene_l08_active_flag==2) {(o->in_view)=0;(o->flags)|=1;}
    else {(o->in_view)=1;(o->flags)&=0xFFFE;}
    if(game_is_either_mode_two())return;
    if(!(o->state)) {
        z=coll_probe_ground_height_below(o->position,0,0.5f);
        z-=math_random_float_range(0.2f,0.7f);
        (o->position[2])=z;
        moby_set_state(o,1,-1);
    }
    if(!p)return;
    if((o->in_view))gfx_draw_glowing_spark_rings_pal(o);
    health=((char *)&((CrystalShellVars *)p)->info.health);effect=p+0x50;
    hit=moby_get_hit(o,0x230000,0);
    impact=moby_update_aim_target_strength_pal(o,hit);
    if(impact>0) {
        (*(float *)((char *)(health)+0))-=impact;
        (*(u8 *)((char *)(effect)+7))=255;(*(u8 *)((char *)(effect)+8))=255;(*(u8 *)((char *)(effect)+9))=255;
        gfx_start_color_fade_pal(o,effect);
        moby_transform_joint_to_world(o,0,at);
        anim_start_immediate(o,3,FloatToInt(IntToFloat((((CrystalShellVars *)p)->info.max_health))-(*(float *)((char *)(health)+0)))<16 ? FloatToInt(IntToFloat((((CrystalShellVars *)p)->info.max_health))-(*(float *)((char *)(health)+0))) : 15);
        (*(int *)&o->anim_speed)=0;
        z=(o->anim_speed);
        SpawnExplosionEffects_pal(o,g_str_effect_name,at,z,z,4,2,5,2,1,9,1,-1,z,0,0,-1,0,0x810001);
        part_spawn_effect_burst(o,-1,0,0x96D,1,3,0,g_str_effect_name);
        sound=math_random_int_range(0,2);
        if((*(float *)((char *)(health)+0))>z)PlayMobySound(sound,0,o);
    }
    (o->hit_slot)=255;
    gfx_update_color_fade_pal(o,effect);
    if((*(float *)((char *)(health)+0))<=0) {
        qzero(at);at[2]=0.20000002f;
        if(hit)qcopy(target,hit);
        else {qcopy(target,o->position);target[2]+=2;}
        spawn=CreateMoby(0x8C4);
        if(spawn) {
            (((Moby *)spawn)->alpha)=80;(((Moby *)spawn)->flags)|=0x800;
            (((Moby *)spawn)->scale)=(*(float *)((char *)(((char *)((Moby *)spawn)->pclass))+0x24))*0.65f;
            (((Moby *)spawn)->update_dist)=255;((u16)((Moby *)spawn)->draw_dist)=255;
            (((Moby *)spawn)->in_view)=1;(((Moby *)spawn)->state)=0;
            (((Moby *)spawn)->unk_BC)=0;
            qcopy(((Moby *)spawn)->position,o->position);
            func_002A0F48(spawn);hero_copy_field_to_moby(spawn);
            (*(char * *)((char *)((((Moby *)spawn)->pvars))+4))=o;
            SpawnExplosionEffects_pal(o,at,target,0,0,20,6,32,6,4,3,2,-1,20,1,3,-1,0,0x810001);
            part_spawn_effect_burst(o,0x96D,3,0,0,0,0,g_str_effect_name);
            PlayMobySound(3,0,o);
            angle=math_random_angle();
            n=0;
            do {
                speed=g_crystal_shell_speed*0.020000001f;
                t=math_random_float_range(g_crystal_shell_random_low,g_crystal_shell_random_high);
                --n;
                vec_build_spherical_offset(velocity,speed,angle,t*0.017453294f);
                angle+=2.0943954f;
                FastVecAdd(position,target,velocity);
                t=math_random_float_range(1,10);
                z=math_random_float_range(8,12);
                moby_spawn_spinning_object_pal(o,position,velocity,t,z);
            }while(n>=0);
            DeleteMoby(o);
        }
    }
}
