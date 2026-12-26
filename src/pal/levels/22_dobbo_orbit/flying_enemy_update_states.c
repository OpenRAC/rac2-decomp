#include "names.h"
/* func_PAL_L22_004123B0, the PAL copy of func_L22_0040D638: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_002B0ED8 becomes func_PAL_002B1A50; scale D_L22_001B119C. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlyingEnemyUpdateStatesVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x2A];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x1C];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0xC4];
    /* 0x150 */ u8 unk_150;
    /* 0x151 */ u8 pad_151[0x1F];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ s16 unk_178;
    /* 0x17A */ u8 pad_17A[0x2];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ u8 pad_180[0x8];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0xF8];
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ f32 unk_290[4];
    /* 0x2A0 */ f32 unk_2A0[4];
} FlyingEnemyUpdateStatesVars;

typedef union { unsigned int q __attribute__((mode(TI))); float f[4]; } Vec;
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int math_random_int_below(int);
extern void gravity_get_up_direction(void *,void *,int);
extern void moby_set_controller_speed_limits(void *,float,float,float,float);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern int coll_test_point(void *,int,int,float);
extern int lane_pick_random_point_away_from_ship(void *,int,float);
extern void arena_push_point_out(void *,float);
extern float fast_vec_dist(void *,void *);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void vec_negate_and_forward(void *,void *,int);
extern char *g_space_ship_owner_moby;
extern short g_space_ship_mode;
extern int g_flying_enemy_spawn_count, g_flying_enemy_spawn_blocked;
extern char g_flying_enemy_target_point[], g_flying_enemy_home_point[];
extern float g_enemy_random_scale;
extern int g_flyer_default_state __attribute__((sda));
extern char *g_collision_l22_hit __attribute__((section(".data")));
/* Updates a flying enemy: sets it up, picks a random point to fly to, respawns it at the home point when far away and refreshes its facing. (PAL: 50 Hz timings) */
void flying_enemy_update_states_pal(Moby *moby) {
    Vec offset;
    int state = moby->state;
    FlyingEnemyUpdateStatesVars *vars = moby->pvars;
    if (state == 0) {
        moby->draw_dist=80; moby->update_dist=255; moby->flags|=0x100;
        vars->unk_150=5; vars->unk_188=3;
        vars->unk_17C=0.15f; vars->unk_170=0.5f; vars->unk_174=0.5f;
        if (vars->unk_24==0) { vars->unk_24=1; vars->unk_20=1.0f; }
        vars->unk_88|=5;
        vars->unk_84=0.5f; vars->unk_54=-7.0f; vars->unk_50=7.0f;
        vars->unk_58=0.4f; vars->unk_5C=0.4f;
        vars->unk_60=1.5707964897155762f;
        vars->unk_80=1.5533431768417358f;
        moby_set_controller_speed_limits(moby,0.0096f,0.24000001f,0.0025132746f,0.25132746f);
        vars->unk_288=0; vars->unk_28C=1; moby->collision=0;
        moby->flags=(moby->flags|0x41)&0xefff;
        moby_set_state(moby,1,4);
    } else if (state == 1) {
        if (!g_space_ship_owner_moby) goto finish;
        moby_set_state(moby,6,4);
        if (math_random_int_below(2)) {
            vars->unk_178=0;
            moby->flags=(moby->flags&0xffbe)|0x1000;
            moby->collision=moby->pclass->collision;
            lane_pick_random_point_away_from_ship(moby->position,1,7.2f);
            if (coll_test_point(moby->position,1,0,3.0f) && *(short *)((u8 *)g_collision_l22_hit + 0xaa)==0xedd && *(unsigned char *)((u8 *)g_collision_l22_hit + 0x20)!=6) {
                char *axis=(char *)moby+0xc0+16*math_random_int_below(2);
                float scale;
                if (math_random_int_below(2)) scale=g_enemy_random_scale;
                else scale=-g_enemy_random_scale;
                FastVecScale(&offset,axis,scale);
                FastVecAdd(moby->position,moby->position,&offset);
                arena_push_point_out(moby->position,7.2f);
            }
            qcopy(vars->unk_2A0,moby->position);
            vars->unk_284=0;
            moby_set_state(moby,2,0);
            if (moby->next_seq!=1) anim_start_blended_pal(moby,1,0,0);
        } else vars->unk_284=state;
    } else if (g_space_ship_mode==2) {
        if ((*(unsigned short *)((u8 *)g_space_ship_owner_moby + 0x34)^1)&1) {
            float distance;
            if (state == 6) goto respawn;
            {
                distance=fast_vec_dist(g_flying_enemy_target_point,moby->position);
                if (moby->state!=6 && distance<55.0f) vars->unk_288=g_space_ship_mode;
            }
            if (moby->state==6 || distance>55.0f) {
respawn:
                if (g_flying_enemy_spawn_count<16 && !g_flying_enemy_spawn_blocked) {
                    g_flying_enemy_spawn_count++;
                    vars->unk_178=0;
                    moby->flags=(moby->flags&0xffbe)|0x1000;
                    moby->collision=moby->pclass->collision;
                    qcopy(moby->position,g_flying_enemy_home_point);
                    moby_set_state(moby,8,5);
                    g_flying_enemy_spawn_blocked=(((int)(g_flyer_default_state) * 5 + 2) / 6);
                    vars->unk_288=g_space_ship_mode;
                }
            }
        }
    }
finish:
    if (moby->state!=6) {
        moby->scale=moby->pclass->scale*0.4f;
        moby_apply_damage_to_object_pal(moby,(char *)vars+0x140,0);
        gravity_get_up_direction(moby->position,vars->unk_290,0);
        vec_negate_and_forward(moby->rot_rows,vars->unk_290,0);
    }
}
