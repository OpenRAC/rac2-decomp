#include "common.h"
#include "enums/text_id_pal.h"
#include "pvars/laser_bot.h"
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
   0.080000006f; part_spawn_masked_debris becomes part_spawn_masked_debris_pal; msg_box_show_short_text_id becomes msg_box_show_short_text_id_pal;
   SetDeathBits becomes SetDeathBits_pal. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/skill_point.h"

extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void *SpawnExplosion_pal(void *,int,int,int,int,int,int,int,float,float,int,int,int,int);
extern void part_spawn_masked_debris_pal(void *,int,void *,float,float,float,float,u8);
extern void msg_box_show_short_text_id_pal(int,int);
extern void SetDeathBits_pal(void *,int,int);
extern LevelPath *g_paths_l03[] NOT_SDA;
extern float g_robot_speed_scale __attribute__((sda));
extern float g_robot_turn_scale __attribute__((sda));
extern float g_laser_bot_damage_scale __attribute__((sda));
extern float g_laser_bot_beam_point[4] SDATA(D_L03_001B1C30) __attribute__((sda));
extern int g_bot_hit_count[] NOT_SDA __attribute__((sda));
extern int g_bot_hit_count_gp SDATA(D_L03_001A9044) __attribute__((sda));
extern int g_scene_trigger_flag_l03[] __attribute__((sda));
extern u8 g_skill_points[] MACRO_ADDR;
extern CameraSystem g_camera_l03 NOT_SDA;
/* Laser bot init and death: sets it up on its first frame, then explodes it when hit (sparks, hit counter) (PAL). */
void laser_bot_init_check_hit_pal(Moby *entity) {
    LaserBotVars *st=entity->pvars;
    float point[4],velocity[4];
    Impact *hit;
    int pathIndex;
    float a,b;
    if(entity->state==0) {
        if(st->voice_index!=-1) {
            snd_stop_voice(st->voice_index);
            st->voice_index=-1;
        }
        entity->pclass->type=5;
        if(st->is_awake) {
            moby_set_state(entity,LASER_BOT_WAITS_FOR_CLANK,1);
            anim_start_immediate(entity,0,0);
            st->info.health=3;
            st->info.max_health=3;
            st->speed=4.5f;
        } else {
            pathIndex=st->path;
            if(pathIndex==-1) {
                if(st->voice_index!=-1) {
                    snd_stop_voice(st->voice_index);
                    st->voice_index=-1;
                }
                DeleteMoby(entity);
                return;
            }
            qcopy(entity->position,(unsigned char *)g_paths_l03[pathIndex]->points);
            st->move.flags|=0x210;
            st->path_point=1;
            if(st->unk_28C) {
                moby_set_state(entity,LASER_BOT_IS_OFF,4);
                anim_start_immediate(entity,0,0);
                st->speed=0;
                entity->collision=0;
                entity->flags=(entity->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
            } else {
                moby_set_state(entity,LASER_BOT_FOLLOWS_PATH,LASER_BOT_IS_CALM);
                anim_start_immediate(entity,0,0);
                st->speed=6;
            }
        }
        st->info.look_range=FloatToInt(20);
        st->info.look_height=FloatToInt(17.6f);
        st->reaction.state=8;
        st->reaction.behavior=LASER_BOT_WAS_HIT;
        st->reaction.radius=0.5f;
        st->reaction.height=0.5f;
        st->reaction.bounce=0.4f;
        st->reaction.min_height=entity->position[2]-1;
        a=g_robot_speed_scale*PAL_ACCEL(PER_SEC_SQ(1));
        b=g_robot_turn_scale*PAL_SPEED(PER_SEC(1));
        st->info.aim_height=0.75f;
        st->move.arrive_distance=0.05f;
        st->move.clearance=0.25f;
        st->move.max_step_up=0.4f;
        st->move.braking=a;
        st->move.radius=0.5f;
        st->move.max_step_down=0.4f;
        st->move.max_slope=DEG(45);
        st->move.walk_angle=DEG(30);
        st->unk_330=1;
        st->move.accel=a;
        st->move.max_speed=b;
        entity->scale=entity->pclass->scale*g_laser_bot_damage_scale;
        st->has_noticed=0;
    }
    hit=moby_get_hit(entity,0x10000,0);
    if(hit && hit->source) {
        Moby *other=hit->source;
        if(other->oclass==MOBY_CLASS_MEGACORP_LASER_BOT && other->position[2]<entity->position[2]+2) entity->hit_slot=MOBY_NO_HIT;
    }
    if(moby_apply_damage_to_object_pal(entity,&st->reaction.fade,0) && st->info.health<=0) {
        matrix_mul_vec3(point,g_laser_bot_beam_point,entity->rot_rows);
        FastVecAdd(point,point,entity->position);
        SpawnExplosion_pal(point,0,25,20,20,20,45,0,0.5f,20.0f,1,0,0,0);
        vec_scale_to_length(velocity,st->reaction.velocity,PAL_SPEED(PER_SEC(4)));
        part_spawn_masked_debris_pal(entity,31,velocity,3,6,3,6,255);
        if(g_hero.state.current==HERO_STATE_RIDE) {
            g_bot_hit_count_gp=g_bot_hit_count[0]+1;
            if(g_bot_hit_count_gp>=10 && !g_skill_points[SKILL_POINT_OPERATE_HEAVY_MACHINERY]) {
                g_skill_points[SKILL_POINT_OPERATE_HEAVY_MACHINERY]=1;
                snd_play_from_global_bank(1,0,0);
                msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT,-1);
                g_scene_trigger_flag_l03[0]=1;
            }
        }
        PlayMobySound(3,0,entity);
        SetDeathBits_pal(entity,0,3);
        if(st->voice_index!=-1) {
            snd_stop_voice(st->voice_index);
            st->voice_index=-1;
        }
        DeleteMoby(entity);
        return;
    }
    if(entity->in_view && fast_vec_dist(entity->position,g_camera_l03.pos)<24) {
        moby_update_ground_check(entity);
        entity->shadow_range=22;
    }
}
