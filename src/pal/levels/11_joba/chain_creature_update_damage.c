#include "include_asm.h"



#include "common.h"
#include "pvars/chain_creature.h"
#include "structs/moby.h"
extern int g_moby_l11_table __attribute__((sda));
extern char g_camera_l11_position[];
extern void FastVecSub(float *, const float *, const float *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern int FloatToInt(float);
extern void moby_set_state(void *, int, int);
extern char *moby_get_hit(char *, int, int);
extern float moby_update_aim_target_strength_pal(char *, char *);
extern void gfx_start_color_fade_pal(char *, char *);
extern int g_enemy_damage_accum[];
extern void part_spawn_blast_burst_pal(char *, char *);
extern void rotor_aim_at_entry_pal(char *, int, int);
extern void chain_creature_clear_sound_flags(char *);
extern void drone_kill_with_effects_pal(char *);
extern void arena_set_boss_owner(char *, char *);
extern void vec_random_direction(float *, float, float);
extern void part_spawn_masked_debris_pal(char *, int, float *, float, float, float, float, unsigned char);
extern int weapon_select_aim_target(char *, int, int, int, float, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
typedef struct { char pad[0x330]; int children[10]; char gap[0x28]; unsigned char flags[10]; } ChildSlots;
void chain_creature_update_damage(char *);

/* Sets up the chain creature, then handles damage to its head and body segments, losing segments,
   and its death burst (PAL: 50 Hz timings). */
void chain_creature_update_damage_pal(Moby *obj)
{
    ChainCreatureVars *state = obj->pvars;
    float vec[4], direction[4], velocity[4], random[4], pos[4];
    int i, j, k, consumed;
    char *hit;
    float damage, scale;
    if (obj->state==0) {
        state->info.look_range=FloatToInt(15.0f);
        state->info.look_height=FloatToInt(4.0f);
        state->sound=-1;
        if (state->info.max_health==0) {
            state->info.max_health=30;
            state->info.health=3e+01f;
        }
        chain_creature_clear_sound_flags(obj);
    }
    if (obj->state>=3 && !state->attacker) {
        consumed=0;
        for (i=0;i<10;i++) {
            if (!((ChildSlots *)state)->flags[i]) {
                hit=moby_get_hit(((char *)(g_moby_l11_table + (((ChildSlots *)(obj->pvars))->children[i] << 8))),0x10000,0);
                damage=moby_update_aim_target_strength_pal(obj,hit);
                if (damage!=0.0f) {
                    g_enemy_damage_accum[state->info.hit_kind]+=(int)(damage*32.0f);
                    gfx_start_color_fade_pal(((char *)(g_moby_l11_table + (((ChildSlots *)(obj->pvars))->children[i] << 8))),(char *)state+0x70);
                    if (*(float *)(hit+0x2C)>3.0f) {
                        scale=damage*0.125f;
                        if (scale>1.0f) scale=1.0f;
                        else if (scale<0.0f) scale=0.0f;
                        vec_scale_to_length((char *)vec,hit+0x10,scale*0.4f);
                        FastVecAdd((char *)state+0x110+i*16,(char *)state+0x110+i*16,(char *)vec);
                        moby_set_state(obj,5,-1);
                    }
                }
                if (state->links_hit>=4) {
                    state->damage_taken+=damage;
                    if (!consumed && state->damage_taken>10.0f) {
                        char *records=(char *)g_moby_l11_table;
                        state->info.health-=state->damage_taken;
                        (state->links_hit)--;
                        state->damage_taken=0;
                        consumed=1;
                        part_spawn_blast_burst_pal(obj,records+(((ChildSlots *)obj->pvars)->children[i]<<8)+0x10);
                        rotor_aim_at_entry_pal(obj,i,1);
                        moby_set_state(obj,5,-1);
                    }
                } else state->info.health-=damage;
                *(unsigned char *)((((ChildSlots *)obj->pvars)->children[i]<<8)+g_moby_l11_table+0xA8)=255;
            }
        }
        hit=moby_get_hit(obj,0x10000,0);
        damage=moby_update_aim_target_strength_pal(obj,hit);
        if (damage!=0.0f) {
            gfx_start_color_fade_pal(obj,(char *)state+0x70);
            g_enemy_damage_accum[state->info.hit_kind]+=(int)(damage*32.0f);
            if (*(float *)(hit+0x2C)>3.0f) {
                scale=damage*0.125f;
                if (scale>1.0f) scale=1.0f;
                else if (scale<0.0f) scale=0.0f;
                vec_scale_to_length((char *)direction,hit+0x10,scale*0.8f);
                FastVecAdd(((Moby *)obj)->position,((Moby *)obj)->position,(char *)direction);
            }
            if (state->links_hit>=4) state->damage_taken+=damage;
            else state->info.health-=damage;
        }
        obj->hit_slot=255;
        if (obj->state!=6 && obj->state!=1 &&
            obj->state!=7 && obj->state!=0 && state->info.health<=0.0f)
            moby_set_state(obj,6,2);
    } else {
        obj->hit_slot=255;
        for (j=0;j<10;j++) if (!((ChildSlots *)state)->flags[j]) *(unsigned char *)((((ChildSlots *)obj->pvars)->children[j]<<8)+g_moby_l11_table+0xA8)=255;
        state->damage_taken=0;
    }
    if ((char *)state->attacker && *(unsigned char *)((char *)state->attacker+0x20)<2) {
        state->attacker=0;
        arena_set_boss_owner((char *)obj->parent,obj);
    }
    if (obj->state>=2 && state->info.morph==2) {
        state->info.health=0;
        chain_creature_clear_sound_flags(obj);
        FastVecSub(direction,(float *)g_camera_l11_position,(float *)obj->position);
        vec_scale_to_length((char *)direction,(char *)direction,0.6f);
        qcopy(vec,state->points);
        part_spawn_blast_burst_pal(obj,(char *)vec);
        vec_random_direction(random,0.040000003f,0.080000006f);
        FastVecAdd((char *)velocity,(char *)direction,(char *)random);
        for (k=0;k<10;k++) {
            if (!((ChildSlots *)state)->flags[k]) {
                qcopy(pos,((char *)state->points)+k*16);
                vec_random_direction(random,0.20000002f,0.40000004f);
                FastVecAdd((char *)velocity,(char *)direction,(char *)random);
                part_spawn_masked_debris_pal(((char *)(g_moby_l11_table + (((ChildSlots *)(obj->pvars))->children[k] << 8))),3,velocity,3,6,3,6,255);
                part_spawn_blast_burst_pal(obj,(char *)pos);
                drone_kill_with_effects_pal(((char *)(g_moby_l11_table + (((ChildSlots *)(obj->pvars))->children[k] << 8))));
            }
        }
    }
    state->sees_target=weapon_select_aim_target(obj,state->aim_target,0,0,255,255);
    if (obj->in_view && fast_vec_dist(((Moby *)obj)->position,g_camera_l11_position)<48.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range=45;
    }
}


extern unsigned char g_moby_l11_script_data[];
extern void func_802F8AD0(void *a0, void *a1);
extern void func_80338398(void *a0, void *a1, int a2, int a3, float f12);
extern void rotor_tick_timers(char *p);
extern void IntegrateVerletChain(char *p);
extern void chain_creature_solve_length(char *p);
extern void chain_creature_update_segments(char *p);
extern void chain_creature_update_linked(char *p);

/* Runs the ten rotors' update, one frame each, and restarts the entry timer. */
void chain_creature_update_body_pal(Moby *moby)
{
    ChainCreatureVars *state = moby->pvars;
    int i;

    func_802F8AD0((void *)g_moby_l11_script_data, moby);

    for (i = 12; i >= 0; i--)
        ;

    if (moby->state >= 2) {
        rotor_tick_timers(moby);
        IntegrateVerletChain(moby);
        chain_creature_solve_length(moby);
        chain_creature_update_segments(moby);
        chain_creature_update_linked(moby);
    }
    if (moby->state_time <= 0xFFFE) {
        (moby->state_time)++;
    }
    func_80338398(moby, &state->joint1_turn, 1, 1, 2.5f);
}

