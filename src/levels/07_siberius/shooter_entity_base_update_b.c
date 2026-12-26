#include "common.h"
#include "structs/moby.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SiberiusShooterEntityVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0xE];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35[0x1B];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 pad_58[0x8];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 pad_64[0x18];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 pad_80[0x8];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 pad_90[0x40];
    /* 0xD0 */ s32 unk_D0;
    /* 0xD4 */ u8 pad_D4[0x58];
    /* 0x12C */ f32 turn;
    /* 0x130 */ u8 pad_130[0x2];
    /* 0x132 */ u16 unk_132;
    /* 0x134 */ u16 unk_134;
    /* 0x136 */ u8 pad_136[0x3A];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 pad_178[0x4];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0x4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad_18C[0x84];
    /* 0x210 */ f32 unk_210[4];
    /* 0x220 */ void *unk_220;
    /* 0x224 */ u8 pad_224[0x8C];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 cuboid_index;
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad_2C8[0x8];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ u8 pad_2D8[0x4];
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ f32 unk_2E0[4];
    /* 0x2F0 */ f32 unk_2F0[4];
    /* 0x300 */ u8 pad_300[0x14];
    /* 0x314 */ void *platform;
    /* 0x318 */ u8 pad_318[0x8];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ f32 unk_324;
    /* 0x328 */ u8 pad_328[0x28];
    /* 0x350 */ s32 unk_350;
} SiberiusShooterEntityVars;

extern int FloatToInt(float);
extern int math_random_int_below(int);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern float coll_get_ground_distance_below(void *,void *,void *);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern char *moby_get_hit(void *,int,int);
extern int CollLine(void *,void *,int,void *,void *);
extern int moby_apply_damage_to_object(void *,void *,int);
extern int weapon_select_aim_target(void *,int,float,float,int,int);
extern void DeleteMoby(void *);
extern void entity_set_group_alert_c(void *);
extern void entity_spawn_death_effects_b(void *);
extern float g_shooter_alt_turn_rate __attribute__((sda));
extern unsigned short g_shooter_alt_timer_init __attribute__((sda));
extern unsigned short g_shooter_alt_timer_table[] __attribute__((sda));
extern int g_cutscene_l07_active_flag NOT_SDA;
extern char *g_shooter_path_table[] __attribute__((sda));
extern char g_hero_position_block[];

/* Initialize the entity, handle nearby collision targets, and update its animation. */
void shooter_entity_base_update_b(Moby *moby)
{
    float from[4] __attribute__((aligned(16)));
    float to[4] __attribute__((aligned(16)));
    SiberiusShooterEntityVars *vars=moby->pvars;
    char *hit_record;
    float turn;
    if (!moby->state) {
        ((unsigned char *)vars)[0x48]=FloatToInt(15.0f);
        ((unsigned char *)vars)[0x4A]=FloatToInt(9.6f);

        if (math_random_int_below(2)) moby->flags|=MOBY_MIRRORED;
        else moby->flags&=~MOBY_MIRRORED;
        ((unsigned char *)vars)[0x150]=6;
        vars->unk_188=3;
        vars->unk_17C=0.15f;
        vars->unk_170=1.0f;
        vars->unk_174=1.0f;
        turn=g_shooter_alt_turn_rate;
        turn*=0.017453294f;
        vars->unk_180=moby->position[2]-3.0f;
        vars->unk_88|=0x201;
        vars->unk_54=0.3f;
        vars->unk_50=1.0f;
        vars->unk_60=3.1415927f;
        if (math_random_int_below(2)) turn=-turn;
        *(float *)((unsigned char *)vars + 0x12C)=turn;
        vars->unk_132=g_shooter_alt_timer_init;
        vars->unk_134=g_shooter_alt_timer_table[0];
        vars->unk_7C=0.0055555557f;
        if (vars->unk_2B0!=-1) {
            char *entry=g_shooter_path_table[0]+vars->unk_2B0*0x30;
            if (*(short *)(entry+0x30)) vars->unk_8C=**(int **)(entry+0x3C);
            else vars->unk_8C=-1;
        }
        qcopy(vars->unk_2E0,moby->position);
        if (moby->position[2]>*(float *)(((char *)&g_cutscene_l07_active_flag) + 0x28)) {
            moby->update_dist=255;
            vars->unk_320=1;
        }
        moby->position[2]+=0.5f;
        coll_get_ground_distance_below(moby->position,moby,moby->position);
        if (vars->unk_2B0!=-1) {
            char *entry=g_shooter_path_table[0]+vars->unk_2B0*0x30;
            if (*(short *)(entry+0x30)) vars->unk_8C=**(int **)(entry+0x3C);
            else vars->unk_8C=-1;
        }
        if (!vars->unk_2BC) {
            moby->collision=0;
            moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
            moby_set_state(moby,11,4);
            if (moby->next_seq) anim_start_blended(moby,0,0,0);
        } else if (vars->unk_2B8==-1) {
            moby_set_state(moby,1,0);
            if (moby->next_seq!=2) anim_start_blended(moby,2,0,0);
        } else {
            moby_set_state(moby,7,4);
            if (moby->next_seq) anim_start_blended(moby,0,0,0);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position,g_hero_position_block)<24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range=22;
    }
    hit_record=moby_get_hit(moby,0x10000,0);
    if (hit_record && *(char **)(hit_record+0x20)) {
        if (*(short *)(*(char **)(hit_record+0x20)+0xAA)==0xB7F /* moby class 2943 */) moby->hit_slot=MOBY_NO_HIT;
        else if (fast_vec_dist(*(char **)(hit_record+0x20)+0x10,moby->position)<32.0f) {
            qcopy(from,*(char **)(hit_record+0x20)+0x10);
            from[2]+=0.5f;
            qcopy(to,moby->position);
            to[2]+=0.5f;
            if (CollLine(from,to,2,moby,0)) moby->hit_slot=MOBY_NO_HIT;
        }
    }
    if (moby_apply_damage_to_object(moby,(unsigned char *)vars+0x140,0)) {
        entity_set_group_alert_c(moby);
        if (vars->unk_20<=0) {
            entity_spawn_death_effects_b(moby);
            DeleteMoby(moby);
            return;
        }
    }
    vars->unk_2DC=weapon_select_aim_target(moby,vars->unk_2B0,vars->unk_2B4,0,0,0);
}
