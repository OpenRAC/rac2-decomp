#include "common.h"
#define F(p,o) (*(f32 *)((u8 *)(p)+(o)))
#define I(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))
extern void timed_explosion_debris_update(void *);
extern void part_spawn_masked_debris(void *,s32,void *,f32,f32,f32,f32,s32);
extern f32 coll_probe_ground_height_below(void *, s32, f32);
extern void *part_find_owned_effect_slot(void *, u32, s32);
extern f32 moby_update_aim_target_strength(void *, void *);
extern void gfx_start_color_fade(void *, void *), gfx_update_color_fade(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 PlayMobySound(s32, s32, void *);
extern s32 snd_play_from_global_bank(s32, u32, void *);
extern void snd_stop_voice(s32);
extern void value_set_entry_by_index(s32, s32);
extern s32 flag_set_first_pending(void *), math_fast_float_d(void *);
extern void *SpawnExplosion(void *,s32,s32,s32,s32,s32,s32,s32,f32,f32,s32,s32,s32,s32);
extern void moby_compute_local_point(void *,void *,f32,f32,f32);
extern s32 coll_sweep_from_object(void *,f32,void *,s32,f32,f32,s32,s32,s32);
extern void part_spawn_three_sparks(void *), part_l12_spawn_spark_spray(void *,s32);
extern f32 vec_distance_xy(void *,void *);
extern void moby_set_flag_bit(void *,s32);
extern void part_explode_object_into_pieces(void *,void *,void *,void *,s32,s32,s32,s32,s32,s32,void *);
extern void part_spawn_scaled_bolts(void *,s32,f32);
extern void FastVecAdd(void *,void *,void *), FastVecScale(void *,void *,f32), euler_rotation_basis(void *,void *);
extern u8 *CreateMoby(s32);
extern void moby_mark_spawned(void *);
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
void flying_boss_update(u8 *self) {
    typedef u32 Q __attribute__((mode(TI)));
    union { Q q; f32 f[4]; } posv, vecv;
#define pos posv.f
#define vec vecv.f
    u8 *pvars = P(self,0x68), *other_moby;
    f32 damage;
    s32 others_alive;
    switch (self[0x20]) {
    case 0:
        H(pvars,0x24)=100;
        F(pvars,0x20)=100.0f;
        F(pvars,0x70)=F(self,0x18)+50.0f;
        F(pvars,0x7c)=coll_probe_ground_height_below(self+0x10,0,0.5f);
        I(pvars,0x80)=-1;
        g_flying_boss_piece_counter=0;
        moby_set_state(self,1,-1);
        break;
    case 1: {
        s32 i;
        damage=moby_update_aim_target_strength(self,part_find_owned_effect_slot(self,0x230000,0));
        if (damage>0.0f) {
            pvars[0x57]=255; pvars[0x58]=128; pvars[0x59]=128;
            gfx_start_color_fade(self,pvars+0x50);
            F(pvars,0x20)-=damage;
        }
        /* Out of health. The way it goes down depends on how many of these have been destroyed
           before it. */
        if (F(pvars,0x20)<0.0f) {
            u8 *other_moby;
            others_alive=0;
            for (other_moby=g_moby_list_start;other_moby<g_moby_l12_list_end;other_moby+=0x100)
                if (*(s16 *)(other_moby+0xaa)==*(s16 *)(self+0xaa) && other_moby[0x20]<2 && other_moby!=self) others_alive++;
            if (!others_alive && !g_item_enabled_flags[9]) {
                g_item_enabled_flags[9]=1;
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
        self[0xa8]=255;
        break;
    }
    case 2: {
        s32 i;
        if (flag_set_first_pending(self)) {
            I(self,0x98)=0;
            SpawnExplosion(self+0x10,1,20,20,20,20,20,0,2.5f,20.0f,1,1,1,0);
            PlayMobySound(0,0,self);
        }
        F(self,0xf0)+=F(pvars,0x64);
        F(pvars,0x64)+=0.0002181661839131266f;
        if (F(self,0xf0)>0.7853982448577881f) {
            for (i=0;i<8;i++) {
                moby_compute_local_point(self,pos,0.0f,0.0f,(f32)i*2.033750057220459f);
                coll_sweep_from_object(self,1.2f,pos,0x30008,12.0f,1.0f,0,1,0);
            }
        }
        if (F(self,0xf0)>1.431170105934143f) {
            g_hero_state_copy_a.value180=0.2f; g_hero_state_copy_a.value188=90;
            g_hero_state_copy_a.value160=0.2f; g_hero_state_copy_a.value168=60; g_hero_state_copy_a.value16c=0;
            moby_set_state(self,8,-1);
        }
        break;
    }
    case 4:
        if (flag_set_first_pending(self)) {
            I(pvars,0x68)=260; I(pvars,0x6c)=0;
            g_hero_state_copy_a.value180=0.1f; g_hero_state_copy_a.value188=90;
            g_hero_state_copy_a.value160=0.2f; g_hero_state_copy_a.value168=60; g_hero_state_copy_a.value16c=0;
            self[0x30]=255;
        }
        part_l12_spawn_spark_spray(self,0);
        {
            L12Sound *slot=(L12Sound *)(g_sound_state+I(pvars,0x80)*0x70);
            if (slot->owner!=self || !slot->active) I(pvars,0x80)=PlayMobySound(3,4,self);
        }
        if (!math_fast_float_d(pvars+0x68) && I(pvars,0x68)<220) part_spawn_three_sparks(self);
        F(self,0x18)+=F(pvars,0x6c); F(pvars,0x6c)+=0.00022222222469281405f;
        if (F(self,0x18)>F(pvars,0x70) && !self[0x31]) {
            if (I(pvars,0x80)!=-1) {
                {
                    L12Sound *slot=(L12Sound *)(g_sound_state+I(pvars,0x80)*0x70);
                    if (slot->owner==self && slot->active) snd_stop_voice(I(pvars,0x80));
                }
            }
            I(pvars,0x80)=-1;
            moby_set_state(self,5,-1);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) {
            I(pvars,0x68)=180; I(pvars,0x6c)=0;
            g_hero_state_copy_a.value180=0.1f; g_hero_state_copy_a.value188=90;
            g_hero_state_copy_a.value160=0.2f; g_hero_state_copy_a.value168=60; g_hero_state_copy_a.value16c=0;
        }
        if (I(pvars,0x68)) {
            {
                L12Sound *slot=(L12Sound *)(g_sound_state+I(pvars,0x80)*0x70);
                if (slot->owner!=self || !slot->active) I(pvars,0x80)=PlayMobySound(3,4,self);
            }
            part_l12_spawn_spark_spray(self,0);
            if (!math_fast_float_d(pvars+0x68) && I(pvars,0x68)<140) part_spawn_three_sparks(self);
            F(self,0x18)+=F(pvars,0x6c); F(pvars,0x6c)+=0.00022222222469281405f;
        } else {
            if (I(pvars,0x80)!=-1) {
                {
                    L12Sound *slot=(L12Sound *)(g_sound_state+I(pvars,0x80)*0x70);
                    if (slot->owner==self && slot->active) snd_stop_voice(I(pvars,0x80));
                }
            }
            I(pvars,0x80)=-1;
            F(self,0x18)+=F(pvars,0x6c); F(pvars,0x6c)-=0.0027222223579883575f;
            if (F(self,0x18)<F(pvars,0x7c)) moby_set_state(self,8,-1);
        }
        break;
    case 5: {
        u8 *other_moby;
        other_moby=g_moby_list_start+(I(pvars,0x74)<<8);
        if (other_moby && other_moby[0x20]!=254 && other_moby[0x20]!=253) {
            if (vec_distance_xy(other_moby+0x10,g_hero_position)<45.0f && other_moby[0x31]) {
                H(self,0x34)=(H(self,0x34)&0xffbe)|0x1000;
                I(self,0x98)=I(P(self,0x24),0x10);
                F(pvars,0x78)=F(other_moby,0x18);
                qcopy(self+0x10,other_moby+0x10);
                F(self,0x18)+=60.0f; F(self,0xf0)=3.1415927410125732f;
                F(pvars,0x6c)=-0.25f;
                moby_set_flag_bit(other_moby,1);
                moby_set_state(self,6,-1);
                break;
            }
        }
        I(self,0x98)=0;
        H(self,0x34)=(H(self,0x34)|0x41)&0xefff;
        break;
    }
    case 6:
        vecv.q=0; vec[0]=F(self,0x10); vec[1]=F(self,0x14); vec[2]=F(pvars,0x78);
        posv.q=vecv.q;
        F(self,0x18)+=F(pvars,0x6c);
        {
            L12Sound *slot=(L12Sound *)(g_sound_state+I(pvars,0x80)*0x70);
            if (slot->owner!=self || !slot->active) I(pvars,0x80)=PlayMobySound(3,4,self);
        }
        if (F(self,0x18)<F(pvars,0x78)+6.44f && (H(self,0x7c)&4)) {
            if (I(pvars,0x80)!=-1) {
                {
                    L12Sound *slot=(L12Sound *)(g_sound_state+I(pvars,0x80)*0x70);
                    if (slot->owner==self && slot->active) snd_stop_voice(I(pvars,0x80));
                }
            }
            I(pvars,0x80)=-1;
            SpawnExplosion(pos,1,25,20,20,20,45,1,1.0f,20.0f,1,1,0,0);
            part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,4,255,timed_explosion_debris_update);
            part_spawn_scaled_bolts(self,25,0.0f);
            moby_mark_spawned(self);
            return;
        }
        if (F(self,0x18)<F(pvars,0x78)+11.2f && (H(self,0x7c)&2)) {
            SpawnExplosion(pos,1,25,20,20,20,45,1,2.0f,20.0f,1,1,0,0);
            part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,2,255,timed_explosion_debris_update);
            H(self,0x7c)=0x8004;
        } else if (F(self,0x18)<F(pvars,0x78)+16.27f && !H(self,0x7c)) {
            PlayMobySound(1,0,self);
            SpawnExplosion(pos,1,25,20,20,20,45,1,3.0f,20.0f,1,1,0,0);
            part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,1,255,timed_explosion_debris_update);
            H(self,0x7c)=0x8006;
        } else {
        vecv.q=0; vec[2]=-12.27f;
        FastVecAdd(vec,self+0x10,vec);
        coll_sweep_from_object(self,4.0f,vec,0x10000,1000.0f,1.0f,0,1,0);
        }
        part_l12_spawn_spark_spray(self,1);
        break;
    case 7:
        if (flag_set_first_pending(self)) PlayMobySound(4,0,self);
        qcopy(pos,self+0x10);
        SpawnExplosion(pos,1,25,20,20,20,45,1,4.0f,20.0f,1,1,0,0);
        part_explode_object_into_pieces(self,&g_explosion_piece_table_a,&g_explosion_piece_table_b,&g_explosion_piece_table_c,255,-1,g_explosion_piece_effect,15,255,255,timed_explosion_debris_update);
        part_spawn_scaled_bolts(self,25,0.0f);
        moby_mark_spawned(self);
        return;
    /* Splits into three falling pieces (classes 0x12E2 down to 0x12E0) and removes itself. */
    case 8: {
        s32 i; u8 *other_moby;
        for (i=0;i<3;i++) {
            other_moby=CreateMoby(0x12e2-i);
            if (other_moby) {
                FastVecScale(other_moby+0x10,self+0xe0,g_flying_boss_vec_scales[i]);
                FastVecAdd(other_moby+0x10,other_moby+0x10,self+0x10);
                qcopy_nc(other_moby+0xf0,self+0xf0);
                euler_rotation_basis(other_moby+0xc0,self+0xf0);
                F(other_moby,0x2c)=F(P(other_moby,0x24),0x24)*(F(self,0x2c)/F(P(self,0x24),0x24));
                posv.q=0; pos[2]=0.13333334028720856f;
                part_spawn_masked_debris(other_moby,g_flying_boss_debris_ids[i],pos,6.0f,12.0f,6.0f,12.0f,255);
                SpawnExplosion(other_moby+0x10,0,25,20,20,20,45,1,1.0f,20.0f,1,1,0,0);
                moby_mark_spawned(other_moby);
            }
        }
        part_spawn_scaled_bolts(self,25,0.0f);
        PlayMobySound(1,0,self);
        moby_mark_spawned(self);
        return;
    }
    }
    gfx_update_color_fade(self,pvars+0x50);
}
