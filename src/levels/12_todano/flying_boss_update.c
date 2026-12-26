#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingBossVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u8 pad_26[0x3E];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ s32 timer;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ s32 sound;
} FlyingBossVars;

extern void timed_explosion_debris_update(void *);
extern void part_spawn_masked_debris(void *,s32,void *,f32,f32,f32,f32,s32);
extern f32 coll_probe_ground_height_below(void *, s32, f32);
extern void *moby_get_hit(void *, u32, s32);
extern f32 moby_update_aim_target_strength(void *, void *);
extern void gfx_start_color_fade(void *, void *), gfx_update_color_fade(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern s32 snd_play_from_global_bank(s32, u32, void *);
extern void snd_stop_voice(s32);
extern void value_set_entry_by_index(s32, s32);
extern s32 flag_set_first_pending(void *), fast_dec_word_timer(void *);
extern void *SpawnExplosion(void *,s32,s32,s32,s32,s32,s32,s32,f32,f32,s32,s32,s32,s32);
extern void moby_compute_local_point(void *,void *,f32,f32,f32);
extern s32 coll_sweep_from_object(void *,f32,void *,s32,f32,f32,s32,s32,s32);
extern void part_spawn_three_sparks(void *), part_l12_spawn_spark_spray(void *,s32);
extern f32 vec_distance_xy(void *,void *);
extern void moby_set_flag_bit(void *,s32);
extern void part_explode_object_into_pieces(void *,void *,void *,void *,s32,s32,s32,s32,s32,s32,void *);
extern void part_spawn_scaled_bolts(void *,s32,f32);
extern void FastVecAdd(void *,void *,void *), FastVecScale(void *,void *,f32), euler_rotation_basis(void *,void *);
extern void DeleteMoby(void *);
extern u8 g_sound_state[], g_hero_position[];
extern u8 g_item_enabled_flags[] __attribute__((sda));
typedef struct {
    u8 pad[0x160];
    f32 value160;
    s32 value164, value168, value16c;
    u8 gap[0x10];
    f32 value180;
    s32 value184, value188;
} L12EffectState;
extern L12EffectState g_hero_state_copy_a;
extern s32 g_flying_boss_piece_counter, g_scene_trigger_flag;
extern u8 *g_moby_l12_list_end, *g_moby_list_start;
extern u8 g_explosion_piece_table_a __attribute__((sda)), g_explosion_piece_table_b __attribute__((sda)), g_explosion_piece_table_c __attribute__((sda));
extern s32 g_explosion_piece_effect __attribute__((sda));
extern f32 g_flying_boss_vec_scales[4] __attribute__((sda));
extern s32 g_flying_boss_debris_ids[4] __attribute__((sda));
typedef struct { u8 pad[0x74]; u8 active; u8 gap[0x13]; u8 *owner; } L12Sound;
/* Updates a boss-like flying object. It has health, takes hits, goes through a set of moves, drops down and finally breaks into pieces. */
void flying_boss_update(Moby *self) {
    union { VecQuad q; f32 f[4]; } posv, vecv;
#define pos posv.f
#define vec vecv.f
    FlyingBossVars *pvars = self->pvars;
    u8 *other_moby;
    f32 damage;
    s32 others_alive;
    switch (self->state) {
    case 0:
        pvars->unk_24=100;
        pvars->unk_20=100.0f;
        pvars->unk_70=self->position[2]+50.0f;
        pvars->unk_7C=coll_probe_ground_height_below(self->position,0,0.5f);
        pvars->sound=-1;
        g_flying_boss_piece_counter=0;
        moby_set_state(self,1,-1);
        break;
    case 1: {
        s32 i;
        damage=moby_update_aim_target_strength(self,moby_get_hit(self,0x230000,0));
        if (damage>0.0f) {
            ((u8 *)pvars)[0x57]=255; ((u8 *)pvars)[0x58]=128; ((u8 *)pvars)[0x59]=128;
            gfx_start_color_fade(self,(u8 *)pvars+0x50);
            pvars->unk_20-=damage;
        }
        /* Out of health. The way it goes down depends on how many of these have been destroyed
           before it. */
        if (pvars->unk_20<0.0f) {
            u8 *other_moby;
            others_alive=0;
            for (other_moby=g_moby_list_start;other_moby<g_moby_l12_list_end;other_moby+=0x100)
                if (*(s16 *)(other_moby+0xaa)==self->oclass && other_moby[0x20]<2 && other_moby!=self) others_alive++;
            if (!others_alive && !g_item_enabled_flags[ITEM_CLANK_ZAPPER]) {
                g_item_enabled_flags[ITEM_CLANK_ZAPPER]=1;
                snd_play_from_global_bank(1,0,0);
                value_set_entry_by_index(0x1233,-1);
                g_scene_trigger_flag=1;
            }
            i=g_flying_boss_piece_counter;
            if (i==0) moby_set_state(self,2,-1);
            else if (i==1) moby_set_state(self,7,-1);
            else if (i==2) moby_set_state(self,3,-1);
            else if (i==3) moby_set_state(self,4,-1);
            else moby_set_state(self,7,-1);
            g_flying_boss_piece_counter++;
        }
        self->hit_slot=MOBY_NO_HIT;
        break;
    }
    case 2: {
        s32 i;
        if (flag_set_first_pending(self)) {
            self->collision=0;
            SpawnExplosion(self->position,1,20,20,20,20,20,0,2.5f,20.0f,1,1,1,0);
            PlayMobySound(0,0,self);
        }
        self->rot[0]+=pvars->unk_64;
        pvars->unk_64+=0.0002181661839131266f;
        if (self->rot[0]>0.7853982448577881f) {
            for (i=0;i<8;i++) {
                moby_compute_local_point(self,pos,0.0f,0.0f,(f32)i*2.033750057220459f);
                coll_sweep_from_object(self,1.2f,pos,0x30008,12.0f,1.0f,0,1,0);
            }
        }
        if (self->rot[0]>1.431170105934143f) {
            g_hero_state_copy_a.value180=0.2f; g_hero_state_copy_a.value188=90;
            g_hero_state_copy_a.value160=0.2f; g_hero_state_copy_a.value168=60; g_hero_state_copy_a.value16c=0;
            moby_set_state(self,8,-1);
        }
        break;
    }
    case 4:
        if (flag_set_first_pending(self)) {
            pvars->timer=260; pvars->unk_6C=0;
            g_hero_state_copy_a.value180=0.1f; g_hero_state_copy_a.value188=90;
            g_hero_state_copy_a.value160=0.2f; g_hero_state_copy_a.value168=60; g_hero_state_copy_a.value16c=0;
            self->update_dist=255;
        }
        part_l12_spawn_spark_spray(self,0);
        {
            L12Sound *slot=(L12Sound *)(g_sound_state+pvars->sound*0x70);
            if (slot->owner!=self || !slot->active) pvars->sound=PlayMobySound(3,4,self);
        }
        if (!fast_dec_word_timer((u8 *)pvars+0x68) && pvars->timer<220) part_spawn_three_sparks(self);
        self->position[2]+=pvars->unk_6C; pvars->unk_6C+=0.00022222222469281405f;
        if (self->position[2]>pvars->unk_70 && !self->in_view) {
            if (pvars->sound!=-1) {
                {
                    L12Sound *slot=(L12Sound *)(g_sound_state+pvars->sound*0x70);
                    if (slot->owner==self && slot->active) snd_stop_voice(pvars->sound);
                }
            }
            pvars->sound=-1;
            moby_set_state(self,5,-1);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) {
            pvars->timer=180; pvars->unk_6C=0;
            g_hero_state_copy_a.value180=0.1f; g_hero_state_copy_a.value188=90;
            g_hero_state_copy_a.value160=0.2f; g_hero_state_copy_a.value168=60; g_hero_state_copy_a.value16c=0;
        }
        if (pvars->timer) {
            {
                L12Sound *slot=(L12Sound *)(g_sound_state+pvars->sound*0x70);
                if (slot->owner!=self || !slot->active) pvars->sound=PlayMobySound(3,4,self);
            }
            part_l12_spawn_spark_spray(self,0);
            if (!fast_dec_word_timer((u8 *)pvars+0x68) && pvars->timer<140) part_spawn_three_sparks(self);
            self->position[2]+=pvars->unk_6C; pvars->unk_6C+=0.00022222222469281405f;
        } else {
            if (pvars->sound!=-1) {
                {
                    L12Sound *slot=(L12Sound *)(g_sound_state+pvars->sound*0x70);
                    if (slot->owner==self && slot->active) snd_stop_voice(pvars->sound);
                }
            }
            pvars->sound=-1;
            self->position[2]+=pvars->unk_6C; pvars->unk_6C-=0.0027222223579883575f;
            if (self->position[2]<pvars->unk_7C) moby_set_state(self,8,-1);
        }
        break;
    case 5: {
        u8 *other_moby;
        other_moby=g_moby_list_start+(pvars->unk_74<<8);
        if (other_moby && other_moby[0x20]!=254 && other_moby[0x20]!=253) {
            if (vec_distance_xy(other_moby+0x10,g_hero_position)<45.0f && other_moby[0x31]) {
                self->flags=(self->flags&0xffbe)|0x1000;
                self->collision=self->pclass->collision;
                pvars->unk_78=*(f32 *)((u8 *)other_moby + 0x18);
                qcopy(self->position,other_moby+0x10);
                self->position[2]+=60.0f; self->rot[0]=3.1415927410125732f;
                pvars->unk_6C=-0.25f;
                moby_set_flag_bit(other_moby,1);
                moby_set_state(self,6,-1);
                break;
            }
        }
        self->collision=0;
        self->flags=(self->flags|0x41)&0xefff;
        break;
    }
    case 6:
        vecv.q=0; vec[0]=self->position[0]; vec[1]=self->position[1]; vec[2]=pvars->unk_78;
        posv.q=vecv.q;
        self->position[2]+=pvars->unk_6C;
        {
            L12Sound *slot=(L12Sound *)(g_sound_state+pvars->sound*0x70);
            if (slot->owner!=self || !slot->active) pvars->sound=PlayMobySound(3,4,self);
        }
        if (self->position[2]<pvars->unk_78+6.44f && (self->parts_left&4)) {
            if (pvars->sound!=-1) {
                {
                    L12Sound *slot=(L12Sound *)(g_sound_state+pvars->sound*0x70);
                    if (slot->owner==self && slot->active) snd_stop_voice(pvars->sound);
                }
            }
            pvars->sound=-1;
            SpawnExplosion(pos,1,25,20,20,20,45,1,1.0f,20.0f,1,1,0,0);
            part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,4,255,timed_explosion_debris_update);
            part_spawn_scaled_bolts(self,25,0.0f);
            DeleteMoby(self);
            return;
        }
        if (self->position[2]<pvars->unk_78+11.2f && (self->parts_left&2)) {
            SpawnExplosion(pos,1,25,20,20,20,45,1,2.0f,20.0f,1,1,0,0);
            part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,2,255,timed_explosion_debris_update);
            self->parts_left=0x8004;
        } else if (self->position[2]<pvars->unk_78+16.27f && !self->parts_left) {
            PlayMobySound(1,0,self);
            SpawnExplosion(pos,1,25,20,20,20,45,1,3.0f,20.0f,1,1,0,0);
            part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,1,255,timed_explosion_debris_update);
            self->parts_left=0x8006;
        } else {
        vecv.q=0; vec[2]=-12.27f;
        FastVecAdd(vec,self->position,vec);
        coll_sweep_from_object(self,4.0f,vec,0x10000,1000.0f,1.0f,0,1,0);
        }
        part_l12_spawn_spark_spray(self,1);
        break;
    case 7:
        if (flag_set_first_pending(self)) PlayMobySound(4,0,self);
        qcopy(pos,self->position);
        SpawnExplosion(pos,1,25,20,20,20,45,1,4.0f,20.0f,1,1,0,0);
        part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,255,255,timed_explosion_debris_update);
        part_spawn_scaled_bolts(self,25,0.0f);
        DeleteMoby(self);
        return;
    /* Splits into three falling pieces (classes 0x12E2 down to 0x12E0) and removes itself. */
    case 8: {
        s32 i; u8 *other_moby;
        for (i=0;i<3;i++) {
            other_moby=CreateMoby(0x12e2-i);
            if (other_moby) {
                FastVecScale(other_moby+0x10,self->rot_rows[2],g_flying_boss_vec_scales[i]);
                FastVecAdd(other_moby+0x10,other_moby+0x10,self->position);
                qcopy_nc(other_moby+0xf0,self->rot);
                euler_rotation_basis(other_moby+0xc0,self->rot);
                *(f32 *)((u8 *)other_moby + 0x2c)=*(f32 *)((u8 *)*(u8 **)((u8 *)other_moby + 0x24) + 0x24)*(self->scale/ self->pclass->scale);
                posv.q=0; pos[2]=0.13333334028720856f;
                part_spawn_masked_debris(other_moby,g_flying_boss_debris_ids[i],pos,6.0f,12.0f,6.0f,12.0f,255);
                SpawnExplosion(other_moby+0x10,0,25,20,20,20,45,1,1.0f,20.0f,1,1,0,0);
                DeleteMoby(other_moby);
            }
        }
        part_spawn_scaled_bolts(self,25,0.0f);
        PlayMobySound(1,0,self);
        DeleteMoby(self);
        return;
    }
    }
    gfx_update_color_fade(self,(u8 *)pvars+0x50);
}
