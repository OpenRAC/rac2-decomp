#include "common.h"
#include "structs/moby.h"
#include "pvars/chain_creature.h"
#include "structs/vector.h"
extern int g_moby_l11_table __attribute__((sda));
extern char g_camera_l11_position[];
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern int FloatToInt(float);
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
extern void vec_random_direction(float *, float, float);
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);
extern int weapon_select_aim_target(char *, int, int, int, float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
typedef struct { char pad[0x330]; int children[10]; char gap[0x28]; unsigned char flags[10]; } ChildSlots;

void chain_creature_update_damage(Moby *);

/* Sets up the chain creature, then handles damage to its head and body segments, losing segments, and its death burst. */
void chain_creature_update_damage(Moby *obj)
{
    ChainCreatureVars *vars = obj->pvars;
    float v[4], direction[4], velocity[4], random[4], pos[4];
    int i, j, k, consumed;
    char *hit;
    float damage, scale;
    if (obj->state==0) {
        vars->info.look_range=FloatToInt(15.0f);
        vars->info.look_height=FloatToInt(4.0f);
        vars->sound=-1;
        if (vars->info.max_health==0) {
            vars->info.max_health=30;
            vars->info.health=30.0f;
        }
        chain_creature_clear_sound_flags(obj);
    }
    if (obj->state>=3 && !vars->unk_364) {
        consumed=0;
        for (i=0;i<10;i++) {
            if (!((ChildSlots *)vars)->flags[i]) {
                hit=moby_get_hit(((char *)(g_moby_l11_table + (((ChildSlots *)(*(char **)(((char *)obj)+0x68)))->children[i] << 8))),0x10000,0);
                damage=moby_update_aim_target_strength(obj,hit);
                if (damage!=0.0f) {
                    g_enemy_damage_accum[vars->info.hit_kind]+=(int)(damage*32.0f);
                    gfx_start_color_fade(((char *)(g_moby_l11_table + (((ChildSlots *)(*(char **)(((char *)obj)+0x68)))->children[i] << 8))),(char *)vars+0x70);
                    if (*(float *)(hit+0x2C)>3.0f) {
                        scale=damage*0.125f;
                        if (scale>1.0f) scale=1.0f;
                        else if (scale<0.0f) scale=0.0f;
                        vec_scale_to_length((char *)v,hit+0x10,scale*0.2777777910232544f);
                        FastVecAdd((char *)vars+0x110+i*16,(char *)vars+0x110+i*16,(char *)v);
                        moby_set_state(obj,5,-1);
                    }
                }
                if (vars->unk_378>=4) {
                    vars->unk_360+=damage;
                    if (!consumed && vars->unk_360>10.0f) {
                        char *records=(char *)g_moby_l11_table;
                        vars->info.health-=vars->unk_360;
                        (vars->unk_378)--;
                        vars->unk_360=0;
                        consumed=1;
                        part_spawn_blast_burst(obj,records+(((ChildSlots *)((char *)obj->pvars))->children[i]<<8)+0x10);
                        rotor_aim_at_entry(obj,i,1);
                        moby_set_state(obj,5,-1);
                    }
                } else vars->info.health-=damage;
                *(unsigned char *)((((ChildSlots *)((char *)obj->pvars))->children[i]<<8)+g_moby_l11_table+0xA8)=255;
            }
        }
        hit=moby_get_hit(obj,0x10000,0);
        damage=moby_update_aim_target_strength(obj,hit);
        if (damage!=0.0f) {
            gfx_start_color_fade(obj,(char *)vars+0x70);
            g_enemy_damage_accum[vars->info.hit_kind]+=(int)(damage*32.0f);
            if (*(float *)(hit+0x2C)>3.0f) {
                scale=damage*0.125f;
                if (scale>1.0f) scale=1.0f;
                else if (scale<0.0f) scale=0.0f;
                vec_scale_to_length((char *)direction,hit+0x10,scale*0.5555555820465088f);
                FastVecAdd(obj->position,obj->position,(char *)direction);
            }
            if (vars->unk_378>=4) vars->unk_360+=damage;
            else vars->info.health-=damage;
        }
        obj->hit_slot=MOBY_NO_HIT;
        if (obj->state!=6 && obj->state!=1 &&
            obj->state!=7 && obj->state!=0 && vars->info.health<=0.0f)
            moby_set_state(obj,6,2);
    } else {
        obj->hit_slot=MOBY_NO_HIT;
        for (j=0;j<10;j++) if (!((ChildSlots *)vars)->flags[j]) *(unsigned char *)((((ChildSlots *)((char *)obj->pvars))->children[j]<<8)+g_moby_l11_table+0xA8)=255;
        vars->unk_360=0;
    }
    if ((char *)vars->unk_364 && *(unsigned char *)((char *)vars->unk_364+0x20)<2) {
        vars->unk_364=0;
        arena_set_boss_owner(obj->parent,obj);
    }
    if (obj->state>=2 && vars->info.morph==2) {
        vars->info.health=0;
        chain_creature_clear_sound_flags(obj);
        FastVecSub(direction,(float *)g_camera_l11_position,obj->position);
        vec_scale_to_length((char *)direction,(char *)direction,0.5f);
        qcopy(v,vars->unk_100);
        part_spawn_blast_burst(obj,(char *)v);
        vec_random_direction(random,0.03333333507180214f,0.06666667014360428f);
        FastVecAdd((char *)velocity,(char *)direction,(char *)random);
        for (k=0;k<10;k++) {
            if (!((ChildSlots *)vars)->flags[k]) {
                qcopy(pos,((char *)vars->unk_100)+k*16);
                vec_random_direction(random,0.1666666716337204f,0.3333333432674408f);
                FastVecAdd((char *)velocity,(char *)direction,(char *)random);
                part_spawn_masked_debris(((char *)(g_moby_l11_table + (((ChildSlots *)(*(char **)(((char *)obj)+0x68)))->children[k] << 8))),3,velocity,3,6,3,6,255);
                part_spawn_blast_burst(obj,(char *)pos);
                drone_kill_with_effects(((char *)(g_moby_l11_table + (((ChildSlots *)(*(char **)(((char *)obj)+0x68)))->children[k] << 8))));
            }
        }
    }
    vars->unk_328=weapon_select_aim_target(obj,vars->unk_36C,0,0,255,255);
    if (obj->in_view && fast_vec_dist(obj->position,g_camera_l11_position)<48.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range=45;
    }
}
