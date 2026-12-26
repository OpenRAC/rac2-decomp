#include "include_asm.h"

#include "common.h"
#include "pvars/chain_creature.h"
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
void chain_creature_update_damage_pal(char *);

/* Runs the chain creature through its states: following its path, firing at the hero, and bursting
   apart when it dies (PAL: 50 Hz timings). */
void UpdateRotorGroupState_pal(Moby *obj)
{
    ChainCreatureVars *state=obj->pvars;
    float target[4], pos[4], direction[4], velocity[4], random[4];
    int i, count;
    char *path;
    chain_creature_update_damage_pal(obj);
    qcopy(target,state->aim.position);
    vec_distance_xy(((Moby *)obj)->position,(char *)target);
    { float x=target[0], y=target[1];
      float ox=obj->position[0], oy=obj->position[1];
      x-=ox;
      y-=oy;
      FastDiffRots(obj->rot[2],fast_arc_tan(x,y)); }

    switch (obj->behavior) {
    case 0: break;
    case 1:
        if (!snd_is_voice_playing_for_owner(obj,state->sound)) state->sound=PlayMobySound(0,4,obj);
        break;
    }
    switch (obj->state) {
    case 2:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=0) anim_start_blended_pal(obj,0,0,8);
            chain_creature_choose_path(obj);
            path=(char *)state->path;
            qcopy(((Moby *)obj)->position,path+0x10);
            obj->rot[2]=fast_arc_tan(*(float *)(path+0x20)-obj->position[0],*(float *)(path+0x24)-obj->position[1]);
            euler_rotation_basis(((Moby *)obj)->rot_rows,((Moby *)obj)->rot);
            LayOutVerletChain(obj);
        } else if (chain_creature_follow_path_pal(obj)==1) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=0) anim_start_blended_pal(obj,0,0,8);
            chain_creature_choose_path(obj);
        } else if (chain_creature_follow_path_pal(obj)==1)
            moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
        break;
    case 4:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=0) anim_start_blended_pal(obj,0,0,8);
            chain_creature_choose_path(obj);
        } else {
            if (chain_creature_follow_path_pal(obj)==1) moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
            if (obj->in_view) {
                if (state->unk_374==-1) chain_creature_reset_projectile_seq(obj);
                chain_creature_fire_projectile_pal(obj);
            }
        }
        break;
    case 5:
        if (flag_set_first_pending(obj)) {
            if (obj->next_seq!=4) anim_start_blended_pal(obj,4,0,8);
            if (state->sound!=-1) {
                VoicePoolRow *entry = VOICE_ROW(state->sound);
                if ((char *)entry->voice.moby==obj && entry->voice.state) snd_stop_voice(state->sound);
            }
            state->sound=-1;
        }
        if (obj->anim_flags&2) {
            if (obj->next_seq!=0) anim_start_blended_pal(obj,0,0,6);
        }
        if (chain_creature_follow_path_pal(obj)==1) moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
        break;
    case 7: break;
    case 6:
        if (flag_set_first_pending(obj)) {
            obj->state_time=0;
            if (obj->next_seq!=4) anim_start_blended_pal(obj,4,0,8);
        }
        if (obj->state_time>8) {
            FastVecSub(direction,(float *)g_camera_l11_position,(float *)obj->position);
            vec_scale_to_length((char *)direction,(char *)direction,0.6f);
            qcopy(pos,state->unk_100);
            part_spawn_blast_burst_pal(obj,(char *)pos);
            vec_random_direction(random,0.040000003f,0.080000006f);
            FastVecAdd((char *)velocity,(char *)direction,(char *)random);
                count=0;
            part_spawn_masked_debris_pal(obj,1,velocity,3,6,3,6,255);
            for (i=0;i<10;i++) {
                if (!((ChildSlots *)state)->flags[i]) {
                    if (count>=4) {
                        qcopy(pos,((char *)state->unk_100)+i*16);
                        vec_random_direction(random,0.20000002f,0.40000004f);
                        FastVecAdd((char *)velocity,(char *)direction,(char *)random);
                        part_spawn_masked_debris_pal(((char *)(g_moby_l11_table + (((ChildSlots *)(obj->pvars))->children[i] << 8))),3,velocity,3,6,3,6,255);
                        part_spawn_blast_burst_pal(obj,(char *)pos);
                        drone_kill_with_effects_pal(((char *)(g_moby_l11_table + (((ChildSlots *)(obj->pvars))->children[i] << 8))));
                    } else {
                        char *records=(char *)g_moby_l11_table;
                        (state->unk_378)--;
                        count++;
                        part_spawn_blast_burst_pal(obj,records+(((ChildSlots *)obj->pvars)->children[i]<<8)+0x10);
                        rotor_aim_at_entry_pal(obj,i,0);
                    }
                }
            }
            qcopy(pos,state->unk_1B0);
            vec_random_direction(random,0.40000004f,0.6f);
            FastVecAdd((char *)velocity,(char *)direction,(char *)random);
            part_spawn_masked_debris_pal((char *)(g_moby_l11_table+(*(int *)(obj->pvars+0x358)<<8)),7,velocity,3,6,3,6,255);
            part_spawn_blast_burst_pal(obj,(char *)pos);
            moby_set_anim_type_three_pal(obj,0,-1);
            chain_creature_clear_sound_flags(obj);
        }
        break;
    }
    chain_creature_update_body_pal(obj);
}
