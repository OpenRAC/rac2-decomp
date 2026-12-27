#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/chain_creature.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/audio.h"

extern Moby *g_moby_pool_start_l11 __attribute__((sda));
extern CameraSystem g_camera_l11;
extern void part_spawn_blast_burst(char *, char *);
extern void rotor_aim_at_entry(char *, int, int);
extern void chain_creature_clear_sound_flags(char *);
extern void drone_kill_with_effects(char *);
extern void chain_creature_choose_path(char *);
extern int chain_creature_follow_path(char *);
extern int chain_creature_pick_move_state(char *);
extern void chain_creature_reset_projectile_seq(char *);
extern void chain_creature_fire_projectile(char *);
extern void LayOutVerletChain(char *);
extern void chain_creature_update_body(char *);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);

void chain_creature_update_damage(char *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} UpdateRotorGroupStateP;

/* Runs the chain creature through its states: following its path, firing at the hero, and bursting apart when it dies. */
void UpdateRotorGroupState(Moby *obj)
{
    ChainCreatureVars *vars=obj->pvars;
    float target[4], pos[4], direction[4], velocity[4], random[4];
    int i, count;
    UpdateRotorGroupStateP *p;
    chain_creature_update_damage(obj);
    qcopy(target,vars->aim.position);
    vec_distance_xy(obj->position,target);
    { float x=target[0], y=target[1];
      float ox=obj->position[0], oy=obj->position[1];
      x-=ox;
      y-=oy;
      FastDiffRots(obj->rot[2],fast_arc_tan(x,y)); }

    switch (obj->behavior) {
    case 0: break;
    case 1:
        if (!snd_is_voice_playing_for_owner(obj,vars->sound)) vars->sound=PlayMobySound(0,4,obj);
        break;
    }
    switch (obj->state) {
    case 2:
        if (moby_enters_state(obj)) {
            if (obj->next_seq!=0) anim_start_blended(obj,0,0,10);
            chain_creature_choose_path(obj);
            p=(void *)vars->path;
            qcopy(obj->position,(u8 *)p+0x10);
            obj->rot[2]=fast_arc_tan(p->unk_20-obj->position[0],p->unk_24-obj->position[1]);
            euler_rotation_basis(obj->rot_rows,obj->rot);
            LayOutVerletChain(obj);
        } else if (chain_creature_follow_path(obj)==1) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (moby_enters_state(obj)) {
            if (obj->next_seq!=0) anim_start_blended(obj,0,0,10);
            chain_creature_choose_path(obj);
        } else if (chain_creature_follow_path(obj)==1)
            moby_set_state(obj,chain_creature_pick_move_state(obj),-1);
        break;
    case 4:
        if (moby_enters_state(obj)) {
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
        if (moby_enters_state(obj)) {
            if (obj->next_seq!=4) anim_start_blended(obj,4,0,10);
            if (vars->sound!=-1) {
                VoicePoolRow *entry = VOICE_ROW(vars->sound);
                if ((char *)entry->voice.moby==obj && entry->voice.state) snd_stop_voice(vars->sound);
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
        if (moby_enters_state(obj)) {
            obj->state_time=0;
            if (obj->next_seq!=4) anim_start_blended(obj,4,0,10);
        }
        if (obj->state_time>10) {
            FastVecSub(direction,g_camera_l11.pos,obj->position);
            vec_scale_to_length(direction,direction,0.5f);
            qcopy(pos,vars->points);
            part_spawn_blast_burst(obj,(char *)pos);
            vec_random_direction(random,PER_SEC(2),PER_SEC(4));
            FastVecAdd(velocity,direction,random);
                count=0;
            part_spawn_masked_debris(obj,1,velocity,3,6,3,6,255);
            for (i=0;i<10;i++) {
                if (!((ChainCreatureVars *)vars)->joints_on[i]) {
                    if (count>=4) {
                        qcopy(pos,((char *)vars->points)+i*16);
                        vec_random_direction(random,PER_SEC(10),PER_SEC(20));
                        FastVecAdd(velocity,direction,random);
                        part_spawn_masked_debris(&g_moby_pool_start_l11[((ChainCreatureVars *)obj->pvars)->children[i]],3,velocity,3,6,3,6,255);
                        part_spawn_blast_burst(obj,(char *)pos);
                        drone_kill_with_effects(&g_moby_pool_start_l11[((ChainCreatureVars *)obj->pvars)->children[i]]);
                    } else {
                        char *records=(char *)g_moby_pool_start_l11;
                        vars->links_hit--;
                        count++;
                        part_spawn_blast_burst(obj,records+(((ChainCreatureVars *)(obj->pvars))->children[i]<<8)+0x10);
                        rotor_aim_at_entry(obj,i,0);
                    }
                }
            }
            qcopy(pos,vars->unk_1B0);
            vec_random_direction(random,PER_SEC(20),0.5f);
            FastVecAdd(velocity,direction,random);
            part_spawn_masked_debris(&g_moby_pool_start_l11[((ChainCreatureVars *)obj->pvars)->linked_moby],7,velocity,3,6,3,6,255);
            part_spawn_blast_burst(obj,(char *)pos);
            moby_set_anim_type_three(obj,0,-1);
            chain_creature_clear_sound_flags(obj);
        }
        break;
    }
    chain_creature_update_body(obj);
}
