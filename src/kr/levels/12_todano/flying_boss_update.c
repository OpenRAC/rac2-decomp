#include "common.h"
#include "moby_classes.h"
#include "enums/text_id_kr.h"
#include "structs/voice.h"
#include "units.h"
#include "pvars/flying_boss.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/particles.h"
#include "game/collision.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "structs/camera.h"
#include "enums/skill_point.h"

extern void msg_box_show_short_text_id_kr(int first, int second);

extern void timed_explosion_debris_update(void *);
extern void part_spawn_masked_debris(void *,s32,void *,f32,f32,f32,f32,s32);
extern void *SpawnExplosion(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 coll_sweep_from_object(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern void part_spawn_three_sparks(void *), part_spawn_spark_spray_l12(void *,s32);
extern u8 g_hero_position[];
extern u8 g_skill_points[] __attribute__((sda));
extern CameraSystem g_camera_l12;
extern s32 g_flying_boss_piece_counter, g_scene_trigger_flag_alt;
extern u8 *g_moby_pool_end_l12, *g_moby_pool_start_l12;
extern u8 g_explosion_piece_table_a __attribute__((sda)), g_explosion_piece_table_b __attribute__((sda)), g_explosion_piece_table_c __attribute__((sda));
extern s32 g_explosion_piece_effect __attribute__((sda));
extern f32 g_flying_boss_vec_scales[4] __attribute__((sda));
extern s32 g_flying_boss_debris_ids[4] __attribute__((sda));
/* Updates a boss-like flying object. It has health, takes hits, goes through a set of moves, drops down and finally breaks into pieces. */
void flying_boss_update_kr(Moby *self) {
    union { VecQuad q; f32 f[4]; } posv, vecv;
#define pos posv.f
#define vec vecv.f
    FlyingBossVars *pvars = self->pvars;
    u8 *other_moby;
    f32 damage;
    s32 others_alive;
    switch (self->state) {
    case FLYING_BOSS_STARTS:
        pvars->info.max_health=100;
        pvars->info.health=100.0f;
        pvars->exit_z=self->position[2]+50.0f;
        pvars->floor_height=coll_probe_ground_height_below(self->position,0,0.5f);
        pvars->sound=-1;
        g_flying_boss_piece_counter=0;
        moby_set_state(self,FLYING_BOSS_FIGHTS,-1);
        break;
    case FLYING_BOSS_FIGHTS: {
        s32 i;
        damage=moby_update_aim_target_strength(self,moby_get_hit(self,0x230000,0));
        if (damage>0.0f) {
            pvars->fade.color[0]=255; pvars->fade.color[1]=128; pvars->fade.color[2]=128;
            gfx_start_color_fade(self,&pvars->fade);
            pvars->info.health-=damage;
        }
        /* Out of health. The way it goes down depends on how many of these have been destroyed
           before it. */
        if (pvars->info.health<0.0f) {
            u8 *other_moby;
            others_alive=0;
            for (other_moby=g_moby_pool_start_l12;other_moby<g_moby_pool_end_l12;other_moby+=0x100)
                if (((Moby *)other_moby)->oclass==self->oclass && other_moby[0x20]<2 && other_moby!=self) others_alive++;
            if (!others_alive && !g_skill_points[SKILL_POINT_NOTHING_TO_SEE_HERE]) {
                g_skill_points[SKILL_POINT_NOTHING_TO_SEE_HERE]=1;
                snd_play_from_global_bank(1,0,0);
                msg_box_show_short_text_id_kr(TEXT_YOU_GOT_A_SKILL_POINT,-1);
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
            SpawnExplosion(self->position, 2.5f, 1, 20, 20, 20, 20, 20, 0, 1, 1, 1, 0, 20.0f);
            PlayMobySound(0,0,self);
        }
        self->rot[0]+=pvars->roll_speed;
        pvars->roll_speed+=DEG_PER_SEC_SQ(45);
        if (self->rot[0]>DEG(45)) {
            for (i=0;i<8;i++) {
                moby_compute_local_point(self,pos,0.0f,0.0f,(f32)i*2.03375f);
                coll_sweep_from_object(self, pos, 1.2f, 0x30008, 12.0f, 1.0f, 0, 1, 0);
            }
        }
        if (self->rot[0]>DEG(82)) {
            g_camera_l12.shake[2].amplitude=0.2f; g_camera_l12.shake[2].frames=90;
            g_camera_l12.shake[0].amplitude=0.2f; g_camera_l12.shake[0].frames=60; g_camera_l12.shake[0].frames_max=0;
            moby_set_state(self,FLYING_BOSS_IS_BROKEN,-1);
        }
        break;
    }
    case FLYING_BOSS_LOSES_SECOND_PART:
        if (moby_enters_state(self)) {
            pvars->timer=260; pvars->rise_speed=0;
            g_camera_l12.shake[2].amplitude=0.1f; g_camera_l12.shake[2].frames=90;
            g_camera_l12.shake[0].amplitude=0.2f; g_camera_l12.shake[0].frames=60; g_camera_l12.shake[0].frames_max=0;
            self->update_dist=255;
        }
        part_spawn_spark_spray_l12(self,0);
        {
            VoicePoolRow *slot=VOICE_ROW(pvars->sound);
            if (slot->voice.moby!=self || !slot->voice.state) pvars->sound=PlayMobySound(3,4,self);
        }
        if (!fast_dec_word_timer(&pvars->timer) && pvars->timer<220) part_spawn_three_sparks(self);
        self->position[2]+=pvars->rise_speed; pvars->rise_speed+=PER_SEC_SQ(0.8f);
        if (self->position[2]>pvars->exit_z && !self->in_view) {
            if (pvars->sound!=-1) {
                {
                    VoicePoolRow *slot=VOICE_ROW(pvars->sound);
                    if (slot->voice.moby==self && slot->voice.state) snd_stop_voice(pvars->sound);
                }
            }
            pvars->sound=-1;
            moby_set_state(self,FLYING_BOSS_WAITS_FOR_OTHER,-1);
        }
        break;
    case FLYING_BOSS_LOSES_FIRST_PART:
        if (moby_enters_state(self)) {
            pvars->timer=180; pvars->rise_speed=0;
            g_camera_l12.shake[2].amplitude=0.1f; g_camera_l12.shake[2].frames=90;
            g_camera_l12.shake[0].amplitude=0.2f; g_camera_l12.shake[0].frames=60; g_camera_l12.shake[0].frames_max=0;
        }
        if (pvars->timer) {
            {
                VoicePoolRow *slot=VOICE_ROW(pvars->sound);
                if (slot->voice.moby!=self || !slot->voice.state) pvars->sound=PlayMobySound(3,4,self);
            }
            part_spawn_spark_spray_l12(self,0);
            if (!fast_dec_word_timer(&pvars->timer) && pvars->timer<140) part_spawn_three_sparks(self);
            self->position[2]+=pvars->rise_speed; pvars->rise_speed+=PER_SEC_SQ(0.8f);
        } else {
            if (pvars->sound!=-1) {
                {
                    VoicePoolRow *slot=VOICE_ROW(pvars->sound);
                    if (slot->voice.moby==self && slot->voice.state) snd_stop_voice(pvars->sound);
                }
            }
            pvars->sound=-1;
            self->position[2]+=pvars->rise_speed; pvars->rise_speed-=PER_SEC_SQ(9.8f);
            if (self->position[2]<pvars->floor_height) moby_set_state(self,FLYING_BOSS_IS_BROKEN,-1);
        }
        break;
    case FLYING_BOSS_WAITS_FOR_OTHER: {
        u8 *other_moby;
        other_moby=g_moby_pool_start_l12+(pvars->linked_moby<<8);
        if (other_moby && other_moby[0x20]!=254 && other_moby[0x20]!=253) {
            if (vec_distance_xy(other_moby+0x10,g_hero_position)<45.0f && other_moby[0x31]) {
                self->flags=(self->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
                self->collision=self->pclass->collision;
                pvars->ground_height=((Moby *)other_moby)->position[2];
                qcopy(self->position,other_moby+0x10);
                self->position[2]+=60.0f; self->rot[0]=PI;
                pvars->rise_speed=-0.25f;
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
        vecv.q=0; vec[0]=self->position[0]; vec[1]=self->position[1]; vec[2]=pvars->ground_height;
        posv.q=vecv.q;
        self->position[2]+=pvars->rise_speed;
        {
            VoicePoolRow *slot=VOICE_ROW(pvars->sound);
            if (slot->voice.moby!=self || !slot->voice.state) pvars->sound=PlayMobySound(3,4,self);
        }
        if (self->position[2]<pvars->ground_height+6.44f && (self->parts_left&4)) {
            if (pvars->sound!=-1) {
                {
                    VoicePoolRow *slot=VOICE_ROW(pvars->sound);
                    if (slot->voice.moby==self && slot->voice.state) snd_stop_voice(pvars->sound);
                }
            }
            pvars->sound=-1;
            SpawnExplosion(pos, 1.0f, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
            part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,4,255,timed_explosion_debris_update);
            part_spawn_scaled_bolts(self,25,0.0f);
            DeleteMoby(self);
            return;
        }
        if (self->position[2]<pvars->ground_height+11.2f && (self->parts_left&2)) {
            SpawnExplosion(pos, 2.0f, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
            part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,2,255,timed_explosion_debris_update);
            self->parts_left=0x8004;
        } else if (self->position[2]<pvars->ground_height+16.27f && !self->parts_left) {
            PlayMobySound(1,0,self);
            SpawnExplosion(pos, 3.0f, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
            part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,1,255,timed_explosion_debris_update);
            self->parts_left=0x8006;
        } else {
        vecv.q=0; vec[2]=-12.27f;
        FastVecAdd(vec,self->position,vec);
        coll_sweep_from_object(self, vec, 4.0f, 0x10000, 1000.0f, 1.0f, 0, 1, 0);
        }
        part_spawn_spark_spray_l12(self,1);
        break;
    case FLYING_BOSS_EXPLODES:
        if (moby_enters_state(self)) PlayMobySound(4,0,self);
        qcopy(pos,self->position);
        SpawnExplosion(pos, 4.0f, 1, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
        part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,255,255,timed_explosion_debris_update);
        part_spawn_scaled_bolts(self,25,0.0f);
        DeleteMoby(self);
        return;
    /* Splits into three falling pieces (classes 0x12E2 down to 0x12E0) and removes itself. */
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
                posv.q=0; pos[2]=PER_SEC(8);
                part_spawn_masked_debris(other_moby,g_flying_boss_debris_ids[i],pos,6.0f,12.0f,6.0f,12.0f,255);
                SpawnExplosion(other_moby->position, 1.0f, 0, 25, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
                DeleteMoby(other_moby);
            }
        }
        part_spawn_scaled_bolts(self,25,0.0f);
        PlayMobySound(1,0,self);
        DeleteMoby(self);
        return;
    }
    }
    gfx_update_color_fade(self,&pvars->fade);
}
