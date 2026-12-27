#include "common.h"
#include "enums/text_id_pal.h"
#include "moby_classes.h"
#include "structs/voice.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "structs/camera.h"
/* flying_boss_update_pal, the PAL copy of flying_boss_update: the same C, where rename moby_update_aim_target_strength becomes moby_update_aim_target_strength_pal; rename gfx_start_color_fade becomes gfx_start_color_fade_pal; rename msg_box_show_short_text_id becomes msg_box_show_short_text_id_pal; rename SpawnExplosion becomes SpawnExplosion_pal; rename part_spawn_spark_spray_l12 becomes part_spawn_spark_spray_l12_pal; rename part_spawn_three_sparks becomes part_spawn_three_sparks_pal; rename part_explode_object_into_pieces becomes part_explode_object_into_pieces_pal; rename part_spawn_scaled_bolts becomes part_spawn_scaled_bolts_pal; rename part_spawn_masked_debris becomes part_spawn_masked_debris_pal; rename gfx_update_color_fade becomes gfx_update_color_fade_pal. */
#include "pvars/flying_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "enums/skill_point.h"

extern void timed_explosion_debris_update(void *);
extern void part_spawn_masked_debris_pal(void *,s32,void *,f32,f32,f32,f32,s32);
extern f32 moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *), gfx_update_color_fade_pal(void *, void *);
extern void msg_box_show_short_text_id_pal(s32, s32);
extern void *SpawnExplosion_pal(void *,s32,s32,s32,s32,s32,s32,s32,f32,f32,s32,s32,s32,s32);
extern s32 coll_sweep_from_object(void *,f32,void *,s32,f32,f32,s32,s32,s32);
extern void part_spawn_three_sparks_pal(void *), part_spawn_spark_spray_l12_pal(void *,s32);
extern void part_explode_object_into_pieces_pal(void *,void *,void *,void *,s32,s32,s32,s32,s32,s32,void *);
extern void part_spawn_scaled_bolts_pal(void *,s32,f32);
extern u8 g_hero_position[];
extern u8 g_skill_points[] __attribute__((sda));
extern CameraSystem g_camera_l12;
extern s32 g_flying_boss_piece_counter, g_scene_trigger_flag_alt;
extern u8 *g_moby_pool_end_l12, *g_moby_pool_start_l12;
extern u8 g_explosion_piece_table_a __attribute__((sda)), g_explosion_piece_table_b __attribute__((sda)), g_explosion_piece_table_c __attribute__((sda));
extern s32 g_explosion_piece_effect __attribute__((sda));
extern f32 g_flying_boss_vec_scales[4] __attribute__((sda));
extern s32 g_flying_boss_debris_ids[4] __attribute__((sda));
/* Updates a boss-like flying object. It has health, takes hits, goes through a set of moves, drops down and finally breaks into pieces (PAL: 50 Hz timings). */
void flying_boss_update_pal(Moby *self) {
    union { VecQuad q; f32 f[4]; } posv, vecv;
#define pos posv.f
#define vec vecv.f
    FlyingBossVars *vars = self->pvars;
    u8 *other_moby;
    f32 damage;
    s32 others_alive;
    switch (self->state) {
    case FLYING_BOSS_STARTS:
        vars->info.max_health=100;
        vars->info.health=100.0f;
        vars->exit_z=self->position[2]+50.0f;
        vars->floor_height=coll_probe_ground_height_below(self->position,0,0.5f);
        vars->sound=-1;
        g_flying_boss_piece_counter=0;
        moby_set_state(self,FLYING_BOSS_FIGHTS,-1);
        break;
    case FLYING_BOSS_FIGHTS: {
        s32 i;
        damage=moby_update_aim_target_strength_pal(self,moby_get_hit(self,0x230000,0));
        if (damage>0.0f) {
            vars->fade.color[0]=255; vars->fade.color[1]=128; vars->fade.color[2]=128;
            gfx_start_color_fade_pal(self,&vars->fade);
            vars->info.health-=damage;
        }
        if (vars->info.health<0.0f) {
            u8 *other_moby;
            others_alive=0;
            for (other_moby=g_moby_pool_start_l12;other_moby<g_moby_pool_end_l12;other_moby+=0x100)
                if (((Moby *)other_moby)->oclass==self->oclass && other_moby[0x20]<2 && other_moby!=self) others_alive++;
            if (!others_alive && !g_skill_points[SKILL_POINT_NOTHING_TO_SEE_HERE]) {
                g_skill_points[SKILL_POINT_NOTHING_TO_SEE_HERE]=1;
                snd_play_from_global_bank(1,0,0);
                msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT,-1);
                g_scene_trigger_flag_alt=1;
            }
            i=g_flying_boss_piece_counter;
            if (i==0) moby_set_state(self,FLYING_BOSS_FALLS_OVER,-1);
            else if (i==1) moby_set_state(self,FLYING_BOSS_EXPLODES,-1);
            else if (i==2) moby_set_state(self,FLYING_BOSS_LOSES_FIRST_PART,-1);
            else if (i==3) moby_set_state(self,FLYING_BOSS_LOSES_SECOND_PART,-1);
            else moby_set_state(self,FLYING_BOSS_EXPLODES,-1);
            g_flying_boss_piece_counter++;
        }
        self->hit_slot=MOBY_NO_HIT;
        break;
    }
    case FLYING_BOSS_FALLS_OVER: {
        s32 i;
        if (moby_enters_state(self)) {
            self->collision=0;
            SpawnExplosion_pal(self->position,1,20,20,20,20,20,0,2.5f,20.0f,1,1,1,0);
            PlayMobySound(0,0,self);
        }
        self->rot[0]+=vars->roll_speed;
        vars->roll_speed+=PAL_ACCEL(DEG_PER_SEC_SQ(45));
        if (self->rot[0]>DEG(45)) {
            for (i=0;i<8;i++) {
                moby_compute_local_point(self,pos,0.0f,0.0f,(f32)i*2.03375f);
                coll_sweep_from_object(self,1.2f,pos,0x30008,12.0f,1.0f,0,1,0);
            }
        }
        if (self->rot[0]>DEG(82)) {
            g_camera_l12.shake[2].amplitude=0.2f; g_camera_l12.shake[2].frames=75;
            g_camera_l12.shake[0].amplitude=0.2f; g_camera_l12.shake[0].frames=50; g_camera_l12.shake[0].frames_max=0;
            moby_set_state(self,FLYING_BOSS_IS_BROKEN,-1);
        }
        break;
    }
    case FLYING_BOSS_LOSES_SECOND_PART:
        if (moby_enters_state(self)) {
            vars->timer=217; vars->rise_speed=0;
            g_camera_l12.shake[2].amplitude=0.1f; g_camera_l12.shake[2].frames=75;
            g_camera_l12.shake[0].amplitude=0.2f; g_camera_l12.shake[0].frames=50; g_camera_l12.shake[0].frames_max=0;
            self->update_dist=255;
        }
        part_spawn_spark_spray_l12_pal(self,0);
        {
            VoicePoolRow *slot=VOICE_ROW(vars->sound);
            if (slot->voice.moby!=self || !slot->voice.state) vars->sound=PlayMobySound(3,4,self);
        }
        if (!fast_dec_word_timer(&vars->timer) && vars->timer<183) part_spawn_three_sparks_pal(self);
        self->position[2]+=vars->rise_speed; vars->rise_speed+=PAL_ACCEL(PER_SEC_SQ(0.8f));
        if (self->position[2]>vars->exit_z && !self->in_view) {
            if (vars->sound!=-1) {
                {
                    VoicePoolRow *slot=VOICE_ROW(vars->sound);
                    if (slot->voice.moby==self && slot->voice.state) snd_stop_voice(vars->sound);
                }
            }
            vars->sound=-1;
            moby_set_state(self,FLYING_BOSS_WAITS_FOR_OTHER,-1);
        }
        break;
    case FLYING_BOSS_LOSES_FIRST_PART:
        if (moby_enters_state(self)) {
            vars->timer=150; vars->rise_speed=0;
            g_camera_l12.shake[2].amplitude=0.1f; g_camera_l12.shake[2].frames=75;
            g_camera_l12.shake[0].amplitude=0.2f; g_camera_l12.shake[0].frames=50; g_camera_l12.shake[0].frames_max=0;
        }
        if (vars->timer) {
            {
                VoicePoolRow *slot=VOICE_ROW(vars->sound);
                if (slot->voice.moby!=self || !slot->voice.state) vars->sound=PlayMobySound(3,4,self);
            }
            part_spawn_spark_spray_l12_pal(self,0);
            if (!fast_dec_word_timer(&vars->timer) && vars->timer<117) part_spawn_three_sparks_pal(self);
            self->position[2]+=vars->rise_speed; vars->rise_speed+=PAL_ACCEL(PER_SEC_SQ(0.8f));
        } else {
            if (vars->sound!=-1) {
                {
                    VoicePoolRow *slot=VOICE_ROW(vars->sound);
                    if (slot->voice.moby==self && slot->voice.state) snd_stop_voice(vars->sound);
                }
            }
            vars->sound=-1;
            self->position[2]+=vars->rise_speed; vars->rise_speed-=0.00392f;
            if (self->position[2]<vars->floor_height) moby_set_state(self,FLYING_BOSS_IS_BROKEN,-1);
        }
        break;
    case FLYING_BOSS_WAITS_FOR_OTHER: {
        u8 *other_moby;
        other_moby=g_moby_pool_start_l12+(vars->linked_moby<<8);
        if (other_moby && other_moby[0x20]!=254 && other_moby[0x20]!=253) {
            if (vec_distance_xy(other_moby+0x10,g_hero_position)<45.0f && other_moby[0x31]) {
                self->flags=(self->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
                self->collision=self->pclass->collision;
                vars->ground_height=((Moby *)other_moby)->position[2];
                qcopy(self->position,other_moby+0x10);
                self->position[2]+=60.0f; self->rot[0]=PI;
                vars->rise_speed=-0.3f;
                moby_switch(other_moby,1);
                moby_set_state(self,FLYING_BOSS_FLIES_OFF,-1);
                break;
            }
        }
        self->collision=0;
        self->flags=(self->flags|0x41)&0xefff;
        break;
    }
    case FLYING_BOSS_FLIES_OFF:
        vecv.q=0; vec[0]=self->position[0]; vec[1]=self->position[1]; vec[2]=vars->ground_height;
        posv.q=vecv.q;
        self->position[2]+=vars->rise_speed;
        {
            VoicePoolRow *slot=VOICE_ROW(vars->sound);
            if (slot->voice.moby!=self || !slot->voice.state) vars->sound=PlayMobySound(3,4,self);
        }
        if (self->position[2]<vars->ground_height+6.44f && (self->parts_left&4)) {
            if (vars->sound!=-1) {
                {
                    VoicePoolRow *slot=VOICE_ROW(vars->sound);
                    if (slot->voice.moby==self && slot->voice.state) snd_stop_voice(vars->sound);
                }
            }
            vars->sound=-1;
            SpawnExplosion_pal(pos,1,25,20,20,20,45,1,1.0f,20.0f,1,1,0,0);
            part_explode_object_into_pieces_pal(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,4,255,timed_explosion_debris_update);
            part_spawn_scaled_bolts_pal(self,25,0.0f);
            DeleteMoby(self);
            return;
        }
        if (self->position[2]<vars->ground_height+11.2f && (self->parts_left&2)) {
            SpawnExplosion_pal(pos,1,25,20,20,20,45,1,2.0f,20.0f,1,1,0,0);
            part_explode_object_into_pieces_pal(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,2,255,timed_explosion_debris_update);
            self->parts_left=0x8004;
        } else if (self->position[2]<vars->ground_height+16.27f && !self->parts_left) {
            PlayMobySound(1,0,self);
            SpawnExplosion_pal(pos,1,25,20,20,20,45,1,3.0f,20.0f,1,1,0,0);
            part_explode_object_into_pieces_pal(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,1,255,timed_explosion_debris_update);
            self->parts_left=0x8006;
        } else {
        vecv.q=0; vec[2]=-12.27f;
        FastVecAdd(vec,self->position,vec);
        coll_sweep_from_object(self,4.0f,vec,0x10000,1000.0f,1.0f,0,1,0);
        }
        part_spawn_spark_spray_l12_pal(self,1);
        break;
    case FLYING_BOSS_EXPLODES:
        if (moby_enters_state(self)) PlayMobySound(4,0,self);
        qcopy(pos,self->position);
        SpawnExplosion_pal(pos,1,25,20,20,20,45,1,4.0f,20.0f,1,1,0,0);
        part_explode_object_into_pieces_pal(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,255,255,timed_explosion_debris_update);
        part_spawn_scaled_bolts_pal(self,25,0.0f);
        DeleteMoby(self);
        return;
    case FLYING_BOSS_IS_BROKEN: {
        s32 i; Moby *other_moby;
        for (i=0;i<3;i++) {
            other_moby=CreateMoby(MOBY_CLASS_BURST_PART_3-i);
            if (other_moby) {
                FastVecScale(other_moby->position,self->rot_rows[2],g_flying_boss_vec_scales[i]);
                FastVecAdd(other_moby->position,other_moby->position,self->position);
                qcopy_nc(other_moby->rot,self->rot);
                euler_rotation_basis(other_moby->rot_rows,self->rot);
                other_moby->scale=other_moby->pclass->scale*(self->scale/ self->pclass->scale);
                posv.q=0; pos[2]=PAL_SPEED(PER_SEC(8));
                part_spawn_masked_debris_pal(other_moby,g_flying_boss_debris_ids[i],pos,6.0f,12.0f,6.0f,12.0f,255);
                SpawnExplosion_pal(other_moby->position,0,25,20,20,20,45,1,1.0f,20.0f,1,1,0,0);
                DeleteMoby(other_moby);
            }
        }
        part_spawn_scaled_bolts_pal(self,25,0.0f);
        PlayMobySound(1,0,self);
        DeleteMoby(self);
        return;
    }
    }
    gfx_update_color_fade_pal(self,&vars->fade);
}
