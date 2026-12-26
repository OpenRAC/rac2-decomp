#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateRotorGroupStateVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ u8 pad_60[0xA0];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0xA0];
    /* 0x1B0 */ f32 unk_1B0[4];
    /* 0x1C0 */ u8 pad_1C0[0x164];
    /* 0x324 */ void *unk_324;
    /* 0x328 */ u8 pad_328[0x4C];
    /* 0x374 */ s16 unk_374;
    /* 0x376 */ u8 pad_376[0x2];
    /* 0x378 */ s16 unk_378;
    /* 0x37A */ u8 pad_37A[0x12];
    /* 0x38C */ s32 sound;
} UpdateRotorGroupStateVars;

extern int g_moby_l11_table __attribute__((sda));
extern char g_camera_l11_position[];
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern int FloatToInt(float);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern char *moby_get_hit(char *, int, int);
extern float moby_update_aim_target_strength(char *, char *);
extern void gfx_start_color_fade(char *, char *);
extern int g_enemy_damage_accum[];
extern void part_spawn_blast_burst(char *, char *);
extern void rotor_aim_at_entry(char *, int, int);
extern void chain_creature_clear_sound_flags(char *);
extern void drone_kill_with_effects(char *);
extern void arena_set_boss_owner(char *, char *);
extern void chain_creature_choose_path(char *);
extern int chain_creature_follow_path(char *);
extern int chain_creature_pick_move_state(char *);
extern void chain_creature_reset_projectile_seq(char *);
extern void chain_creature_fire_projectile(char *);
extern void LayOutVerletChain(char *);
extern void chain_creature_update_body(char *);
extern void moby_set_anim_type_three(char *, int, int);
extern int flag_set_first_pending(char *);
extern int PlayMobySound(int, int, char *);
extern void func_3739C0(int);
extern int func_373978(char *, int);
extern SoundVoices g_sound_state;
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern void euler_rotation_basis(char *, char *);
extern void vec_random_direction(float *, float, float);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);
extern int weapon_select_aim_target(char *, int, int, int, float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
typedef struct { char pad[0x330]; int children[10]; char gap[0x28]; unsigned char flags[10]; } ChildSlots;
#define CHILD(o,i) ((char *)(D_L11_001B359C + (((ChildSlots *)(*(char **)((o)+0x68)))->children[i] << 8)))

void chain_creature_update_damage(char *);

/* Runs the chain creature through its states: following its path, firing at the hero, and bursting apart when it dies. */
void UpdateRotorGroupState(Moby *obj)
{
    UpdateRotorGroupStateVars *vars=obj->pvars;
    float target[4], pos[4], direction[4], velocity[4], random[4];
    int i, count;
    char *p;
    chain_creature_update_damage(obj);
    qcopy(target,vars->unk_50);
    vec_distance_xy(obj->position,(char *)target);
    { float x=target[0], y=target[1];
      float ox=obj->position[0], oy=obj->position[1];
      x-=ox;
      y-=oy;
      FastDiffRots(obj->rot[2],fast_arc_tan(x,y)); }

    switch (obj->behavior) {
    case 0: break;
    case 1:
        if (!func_373978(obj,vars->sound)) vars->sound=PlayMobySound(0,4,obj);
        break;
    }
    switch (obj->state) {
    case 2:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=0) anim_start_blended(obj,0,0,10);
            chain_creature_choose_path(obj);
            p=vars->unk_324;
            qcopy(obj->position,p+0x10);
            obj->rot[2]=fast_arc_tan(*(float *)(p+0x20)-obj->position[0],*(float *)(p+0x24)-obj->position[1]);
            euler_rotation_basis(obj->rot_rows,obj->rot);
            LayOutVerletChain(obj);
        } else if (chain_creature_follow_path(obj)==1) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=0) anim_start_blended(obj,0,0,10);
            chain_creature_choose_path(obj);
        } else if (chain_creature_follow_path(obj)==1)
            moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
        break;
    case 4:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=0) anim_start_blended(obj,0,0,10);
            chain_creature_choose_path(obj);
        } else {
            if (chain_creature_follow_path(obj)==1) moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
            if (obj->in_view) {
                if (vars->unk_374==-1) chain_creature_reset_projectile_seq(obj);
                chain_creature_fire_projectile(obj);
            }
        }
        break;
    case 5:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=4) anim_start_blended(obj,4,0,10);
            if (vars->sound!=-1) {
                VoicePoolRow *entry = VOICE_ROW(vars->sound);
                if ((char *)entry->voice.moby==obj && entry->voice.state) func_3739C0(vars->sound);
            }
            vars->sound=-1;
        }
        if (obj->anim_flags&MOBY_ANIM_ENDED) {
            if (obj->next_seq!=0) anim_start_blended(obj,0,0,7);
        }
        if (chain_creature_follow_path(obj)==1) moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
        break;
    case 7: break;
    case 6:
        if (flag_set_first_pending(obj)) {
            obj->state_time=0;
            if (obj->next_seq!=4) anim_start_blended(obj,4,0,10);
        }
        if (obj->state_time>10) {
            FastVecSub(direction,(float *)g_camera_l11_position,obj->position);
            vec_scale_to_length((char *)direction,(char *)direction,0.5f);
            qcopy(pos,vars->unk_100);
            part_spawn_blast_burst(obj,(char *)pos);
            vec_random_direction(random,0.03333333507180214f,0.06666667014360428f);
            FastVecAdd((char *)velocity,(char *)direction,(char *)random);
                count=0;
            part_spawn_masked_debris(obj,1,velocity,3,6,3,6,255);
            for (i=0;i<10;i++) {
                if (!((ChildSlots *)vars)->flags[i]) {
                    if (count>=4) {
                        qcopy(pos,(char *)vars+0x100+i*16);
                        vec_random_direction(random,0.1666666716337204f,0.3333333432674408f);
                        FastVecAdd((char *)velocity,(char *)direction,(char *)random);
                        part_spawn_masked_debris(CHILD((char *)obj,i),3,velocity,3,6,3,6,255);
                        part_spawn_blast_burst(obj,(char *)pos);
                        drone_kill_with_effects(CHILD((char *)obj,i));
                    } else {
                        char *records=(char *)g_moby_l11_table;
                        (vars->unk_378)--;
                        count++;
                        part_spawn_blast_burst(obj,records+(((ChildSlots *)((char *)obj->pvars))->children[i]<<8)+0x10);
                        rotor_aim_at_entry(obj,i,0);
                    }
                }
            }
            qcopy(pos,vars->unk_1B0);
            vec_random_direction(random,0.3333333432674408f,0.5f);
            FastVecAdd((char *)velocity,(char *)direction,(char *)random);
            part_spawn_masked_debris((char *)(g_moby_l11_table+(*(int *)(((char *)obj->pvars)+0x358)<<8)),7,velocity,3,6,3,6,255);
            part_spawn_blast_burst(obj,(char *)pos);
            moby_set_anim_type_three(obj,0,-1);
            chain_creature_clear_sound_flags(obj);
        }
        break;
    }
    chain_creature_update_body(obj);
}

