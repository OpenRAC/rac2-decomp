#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
extern int g_moby_l11_table __attribute__((sda));
extern char g_camera_l11_position[];
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void part_spawn_blast_burst_pal(char *, char *);
extern void rotor_aim_at_entry_pal(char *, int, int);
extern void chain_creature_clear_sound_flags(char *);
extern void drone_kill_with_effects_pal(char *);
extern void chain_creature_choose_path(char *);
extern int chain_creature_follow_path_pal(char *);
extern int chain_creature_pick_move_state(char *);
extern void chain_creature_reset_projectile_seq(char *);
extern void chain_creature_fire_projectile_pal(char *);
extern void LayOutVerletChain(char *);
extern void chain_creature_update_body_pal(char *);
extern void moby_set_anim_type_three_pal(char *, int, int);
extern int flag_set_first_pending(char *);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int snd_is_voice_playing_for_owner(char *, int);
extern SoundVoices g_sound_state;
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern void euler_rotation_basis(char *, char *);
extern void vec_random_direction(float *, float, float);
extern void part_spawn_masked_debris_pal(char *, int, float *, float, float, float, float, unsigned char);
typedef struct { char pad[0x330]; int children[10]; char gap[0x28]; unsigned char flags[10]; } ChildSlots;
#define CHILD(o,i) ((char *)(D_L11_001B359C + (((ChildSlots *)(*(char **)((o)+0x68)))->children[i] << 8)))
void chain_creature_update_damage_pal(char *);

/* Runs the chain creature through its states: following its path, firing at the hero, and bursting
   apart when it dies (PAL: 50 Hz timings). */
void UpdateRotorGroupState_pal(char *obj)
{
    char *state=((Moby *)obj)->pvars;
    float target[4], pos[4], direction[4], velocity[4], random[4];
    int i, count;
    char *path;
    chain_creature_update_damage_pal(obj);
    qcopy(target,state+0x50);
    vec_distance_xy(((Moby *)obj)->position,(char *)target);
    { float x=target[0], y=target[1];
      float ox=((Moby *)obj)->position[0], oy=((Moby *)obj)->position[1];
      x-=ox;
      y-=oy;
      FastDiffRots(((Moby *)obj)->rot[2],fast_arc_tan(x,y)); }

    switch (((Moby *)obj)->behavior) {
    case 0: break;
    case 1:
        if (!snd_is_voice_playing_for_owner(obj,*(int *)(state+0x38C))) *(int *)(state+0x38C)=PlayMobySound(0,4,obj);
        break;
    }
    switch (((Moby *)obj)->state) {
    case 2:
        if (flag_set_first_pending(obj)) {
            if (((Moby *)obj)->next_seq!=0) anim_start_blended_pal(obj,0,0,8);
            chain_creature_choose_path(obj);
            path=*(char **)(state+0x324);
            qcopy(((Moby *)obj)->position,path+0x10);
            ((Moby *)obj)->rot[2]=fast_arc_tan(*(float *)(path+0x20)-((Moby *)obj)->position[0],*(float *)(path+0x24)-((Moby *)obj)->position[1]);
            euler_rotation_basis(((Moby *)obj)->rot_rows,((Moby *)obj)->rot);
            LayOutVerletChain(obj);
        } else if (chain_creature_follow_path_pal(obj)==1) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (flag_set_first_pending(obj)) {
            if (((Moby *)obj)->next_seq!=0) anim_start_blended_pal(obj,0,0,8);
            chain_creature_choose_path(obj);
        } else if (chain_creature_follow_path_pal(obj)==1)
            moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
        break;
    case 4:
        if (flag_set_first_pending(obj)) {
            if (((Moby *)obj)->next_seq!=0) anim_start_blended_pal(obj,0,0,8);
            chain_creature_choose_path(obj);
        } else {
            if (chain_creature_follow_path_pal(obj)==1) moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
            if (((Moby *)obj)->in_view) {
                if (*(short *)(state+0x374)==-1) chain_creature_reset_projectile_seq(obj);
                chain_creature_fire_projectile_pal(obj);
            }
        }
        break;
    case 5:
        if (flag_set_first_pending(obj)) {
            if (((Moby *)obj)->next_seq!=4) anim_start_blended_pal(obj,4,0,8);
            if (*(int *)(state+0x38C)!=-1) {
                VoicePoolRow *entry = VOICE_ROW(*(int *)(state+0x38C));
                if ((char *)entry->voice.moby==obj && entry->voice.state) snd_stop_voice(*(int *)(state+0x38C));
            }
            *(int *)(state+0x38C)=-1;
        }
        if (((Moby *)obj)->anim_flags&2) {
            if (((Moby *)obj)->next_seq!=0) anim_start_blended_pal(obj,0,0,6);
        }
        if (chain_creature_follow_path_pal(obj)==1) moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
        break;
    case 7: break;
    case 6:
        if (flag_set_first_pending(obj)) {
            ((Moby *)obj)->state_time=0;
            if (((Moby *)obj)->next_seq!=4) anim_start_blended_pal(obj,4,0,8);
        }
        if (((Moby *)obj)->state_time>8) {
            FastVecSub(direction,(float *)g_camera_l11_position,(float *)((Moby *)obj)->position);
            vec_scale_to_length((char *)direction,(char *)direction,0.6f);
            qcopy(pos,state+0x100);
            part_spawn_blast_burst_pal(obj,(char *)pos);
            vec_random_direction(random,0.040000003f,0.080000006f);
            FastVecAdd((char *)velocity,(char *)direction,(char *)random);
                count=0;
            part_spawn_masked_debris_pal(obj,1,velocity,3,6,3,6,255);
            for (i=0;i<10;i++) {
                if (!((ChildSlots *)state)->flags[i]) {
                    if (count>=4) {
                        qcopy(pos,state+0x100+i*16);
                        vec_random_direction(random,0.20000002f,0.40000004f);
                        FastVecAdd((char *)velocity,(char *)direction,(char *)random);
                        part_spawn_masked_debris_pal(CHILD(obj,i),3,velocity,3,6,3,6,255);
                        part_spawn_blast_burst_pal(obj,(char *)pos);
                        drone_kill_with_effects_pal(CHILD(obj,i));
                    } else {
                        char *records=(char *)g_moby_l11_table;
                        (*(short *)(state+0x378))--;
                        count++;
                        part_spawn_blast_burst_pal(obj,records+(((ChildSlots *)((Moby *)obj)->pvars)->children[i]<<8)+0x10);
                        rotor_aim_at_entry_pal(obj,i,0);
                    }
                }
            }
            qcopy(pos,state+0x1B0);
            vec_random_direction(random,0.40000004f,0.6f);
            FastVecAdd((char *)velocity,(char *)direction,(char *)random);
            part_spawn_masked_debris_pal((char *)(g_moby_l11_table+(*(int *)(((Moby *)obj)->pvars+0x358)<<8)),7,velocity,3,6,3,6,255);
            part_spawn_blast_burst_pal(obj,(char *)pos);
            moby_set_anim_type_three_pal(obj,0,-1);
            chain_creature_clear_sound_flags(obj);
        }
        break;
    }
    chain_creature_update_body_pal(obj);
}
