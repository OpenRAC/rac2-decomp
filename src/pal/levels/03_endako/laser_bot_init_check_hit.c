#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/animation.h"
/* laser_bot_init_check_hit_pal, the PAL copy of laser_bot_init_check_hit: the same C, where 0.00027777778f
   becomes 0.00040000002f; 0.016666668f becomes 0.020000001f; moby_apply_damage_to_object becomes
   moby_apply_damage_to_object_pal; SpawnExplosion becomes SpawnExplosion_pal; 0.06666667f becomes
   0.080000006f; part_spawn_masked_debris becomes part_spawn_masked_debris_pal; msg_box_show_short_text_id becomes value_set_entry_by_index_pal;
   SetDeathBits becomes SetDeathBits_pal. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,u8);
extern void value_set_entry_by_index_pal(int,int);
extern void SetDeathBits_pal(void *,int,int);
extern LevelPath *g_paths_l03[] NOT_SDA;
extern float g_robot_speed_scale __attribute__((sda));
extern float g_robot_turn_scale __attribute__((sda));
extern float g_laser_bot_damage_scale __attribute__((sda));
extern float g_laser_bot_beam_point[4] SDATA(D_L03_001B1C30) __attribute__((sda));
extern int g_bot_hit_count[] NOT_SDA __attribute__((sda));
extern int g_bot_hit_count_gp SDATA(D_L03_001A9044) __attribute__((sda));
extern int g_scene_trigger_flag_l03[] __attribute__((sda));
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern CameraSystem g_camera_l03 NOT_SDA;
typedef struct {
    u8 pad0[0x20];
    float f20;
    s16 f24;
    u8 pad26[0xA];
    float f30;
    u8 pad34[0x14];
    u8 f48;
    u8 pad49[0x1];
    u8 f4A;
    u8 pad4B[0x15];
    u8 f60[0x10];
    u8 f70;
    u8 pad71[0x1F];
    float f90;
    float f94;
    u8 pad98[0x4];
    float f9C;
    float fA0;
    u8 padA4[0x4];
    int fA8;
    u8 padAC[0x34];
    float fE0[4];
    u8 padF0[0x20];
    float f110;
    float f114;
    float f118;
    float f11C;
    float f120;
    u8 pad124[0xC];
    float f130;
    float f134;
    float f138;
    u8 pad13C[0x4];
    float f140;
    float f144;
    int f148;
    u8 pad14C[0x134];
    int f280;
    u8 pad284[0x4];
    int f288;
    int f28C;
    int f290;
    u8 pad294[0x98];
    s16 f32C;
    u8 pad32E[0x2];
    float f330;
    u8 pad334[0x8];
    float f33C;
    int f340;
} StateEAE0;
/* Laser bot init and death: sets it up on its first frame, then explodes it when hit (sparks, hit counter) (PAL). */
void laser_bot_init_check_hit_pal(Moby *entity) {
    StateEAE0 *st=entity->pvars;
    float point[4],velocity[4];
    Impact *hit;
    int pathIndex;
    float a,b;
    if(entity->state==0) {
        if(st->f340!=-1) {
            snd_stop_voice(st->f340);
            st->f340=-1;
        }
        entity->pclass->type=5;
        if(st->f288) {
            moby_set_state(entity,4,1);
            anim_start_immediate(entity,0,0);
            st->f20=3;
            st->f24=3;
            st->f33C=4.5f;
        } else {
            pathIndex=st->f280;
            if(pathIndex==-1) {
                if(st->f340!=-1) {
                    snd_stop_voice(st->f340);
                    st->f340=-1;
                }
                DeleteMoby(entity);
                return;
            }
            qcopy(entity->position,(unsigned char *)g_paths_l03[pathIndex]->points);
            st->f148|=0x210;
            st->f32C=1;
            if(st->f28C) {
                moby_set_state(entity,9,4);
                anim_start_immediate(entity,0,0);
                st->f33C=0;
                entity->collision=0;
                entity->flags=(entity->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
            } else {
                moby_set_state(entity,3,0);
                anim_start_immediate(entity,0,0);
                st->f33C=6;
            }
        }
        st->f48=FloatToInt(20);
        st->f4A=FloatToInt(17.6f);
        st->f70=8;
        st->fA8=3;
        st->f90=0.5f;
        st->f94=0.5f;
        st->f9C=0.4f;
        st->fA0=entity->position[2]-1;
        a=g_robot_speed_scale*PAL_ACCEL(PER_SEC_SQ(1));
        b=g_robot_turn_scale*PAL_SPEED(PER_SEC(1));
        st->f30=0.75f;
        st->f144=0.05f;
        st->f114=0.25f;
        st->f118=0.4f;
        st->f134=a;
        st->f110=0.5f;
        st->f11C=0.4f;
        st->f120=DEG(45);
        st->f140=DEG(30);
        st->f330=1;
        st->f130=a;
        st->f138=b;
        entity->scale=entity->pclass->scale*g_laser_bot_damage_scale;
        st->f290=0;
    }
    hit=moby_get_hit(entity,0x10000,0);
    if(hit && hit->source) {
        Moby *other=hit->source;
        if(other->oclass==MOBY_CLASS_MEGACORP_LASER_BOT && other->position[2]<entity->position[2]+2) entity->hit_slot=MOBY_NO_HIT;
    }
    if(moby_apply_damage_to_object_pal(entity,st->f60,0) && st->f20<=0) {
        matrix_mul_vec3(point,g_laser_bot_beam_point,entity->rot_rows);
        FastVecAdd(point,point,entity->position);
        SpawnExplosion_pal(point,0,25,20,20,20,45,0,0.5f,20.0f,1,0,0,0);
        vec_scale_to_length(velocity,st->fE0,PAL_SPEED(PER_SEC(4)));
        part_spawn_masked_debris_pal(entity,31,velocity,3,6,3,6,255);
        if(g_hero.state.current==HERO_STATE_RIDE) {
            g_bot_hit_count_gp=g_bot_hit_count[0]+1;
            if(g_bot_hit_count_gp>=10 && !g_item_enabled_flags[ITEM_PLASMA_COIL]) {
                g_item_enabled_flags[ITEM_PLASMA_COIL]=1;
                snd_play_from_global_bank(1,0,0);
                value_set_entry_by_index_pal(0x1233,-1);
                g_scene_trigger_flag_l03[0]=1;
            }
        }
        PlayMobySound(3,0,entity);
        SetDeathBits_pal(entity,0,3);
        if(st->f340!=-1) {
            snd_stop_voice(st->f340);
            st->f340=-1;
        }
        DeleteMoby(entity);
        return;
    }
    if(entity->in_view && fast_vec_dist(entity->position,g_camera_l03.pos)<24) {
        moby_update_ground_check(entity);
        entity->shadow_range=22;
    }
}
