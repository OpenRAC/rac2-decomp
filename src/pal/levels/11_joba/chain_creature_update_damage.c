#include "common.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/render.h"

#include "pvars/chain_creature.h"
#include "structs/moby.h"

typedef struct { char pad[0x330]; int children[10]; char gap[0x28]; unsigned char flags[10]; } ChildSlots;

extern Moby *g_moby_pool_start_l11 __attribute__((sda));
extern CameraSystem g_camera_l11;
extern float moby_update_aim_target_strength_pal(char *, char *);
extern void gfx_start_color_fade_pal(char *, char *);
extern int g_enemy_damage_accum[];
extern void part_spawn_blast_burst_pal(char *, char *);
extern void rotor_aim_at_entry_pal(char *, int, int);
extern void chain_creature_clear_sound_flags(char *);
extern void drone_kill_with_effects_pal(char *);
extern void arena_set_boss_owner(char *, char *);
extern void part_spawn_masked_debris_pal(char *, int, float *, float, float, float, float, unsigned char);
extern int weapon_select_aim_target(char *, int, int, int, float, float);
void chain_creature_update_damage(char *);

/* Sets up the chain creature, then handles damage to its head and body segments, losing segments,
   and its death burst (PAL: 50 Hz timings). */
void chain_creature_update_damage_pal(Moby *obj)
{
    ChainCreatureVars *vars = obj->pvars;
    float v[4], direction[4], velocity[4], random[4], pos[4];
    int i, j, k, consumed;
    Impact *hit;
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
    if (obj->state>=3 && !vars->attacker) {
        consumed=0;
        for (i=0;i<10;i++) {
            if (!((ChildSlots *)vars)->flags[i]) {
                hit=moby_get_hit(&g_moby_pool_start_l11[((ChildSlots *)obj->pvars)->children[i]],0x10000,0);
                damage=moby_update_aim_target_strength_pal(obj,hit);
                if (damage!=0.0f) {
                    g_enemy_damage_accum[vars->info.hit_kind]+=(int)(damage*32.0f);
                    gfx_start_color_fade_pal(&g_moby_pool_start_l11[((ChildSlots *)obj->pvars)->children[i]],&vars->fade);
                    if (hit->damage>3.0f) {
                        scale=damage*0.125f;
                        if (scale>1.0f) scale=1.0f;
                        else if (scale<0.0f) scale=0.0f;
                        vec_scale_to_length(v,hit->push,scale*0.4f);
                        FastVecAdd((char *)vars+0x110+i*16,(char *)vars+0x110+i*16,v);
                        moby_set_state(obj,5,-1);
                    }
                }
                if (vars->links_hit>=4) {
                    vars->damage_taken+=damage;
                    if (!consumed && vars->damage_taken>10.0f) {
                        char *records=(char *)g_moby_pool_start_l11;
                        vars->info.health-=vars->damage_taken;
                        vars->links_hit--;
                        vars->damage_taken=0;
                        consumed=1;
                        part_spawn_blast_burst_pal(obj,records+(((ChildSlots *)(obj->pvars))->children[i]<<8)+0x10);
                        rotor_aim_at_entry_pal(obj,i,1);
                        moby_set_state(obj,5,-1);
                    }
                } else vars->info.health-=damage;
                g_moby_pool_start_l11[((ChildSlots *)(obj->pvars))->children[i]].hit_slot=255;
            }
        }
        hit=moby_get_hit(obj,0x10000,0);
        damage=moby_update_aim_target_strength_pal(obj,hit);
        if (damage!=0.0f) {
            gfx_start_color_fade_pal(obj,&vars->fade);
            g_enemy_damage_accum[vars->info.hit_kind]+=(int)(damage*32.0f);
            if (hit->damage>3.0f) {
                scale=damage*0.125f;
                if (scale>1.0f) scale=1.0f;
                else if (scale<0.0f) scale=0.0f;
                vec_scale_to_length(direction,hit->push,scale*0.8f);
                FastVecAdd(((Moby *)obj)->position,((Moby *)obj)->position,direction);
            }
            if (vars->links_hit>=4) vars->damage_taken+=damage;
            else vars->info.health-=damage;
        }
        obj->hit_slot=MOBY_NO_HIT;
        if (obj->state!=6 && obj->state!=1 &&
            obj->state!=7 && obj->state!=0 && vars->info.health<=0.0f)
            moby_set_state(obj,6,2);
    } else {
        obj->hit_slot=MOBY_NO_HIT;
        for (j=0;j<10;j++) if (!((ChildSlots *)vars)->flags[j]) g_moby_pool_start_l11[((ChildSlots *)(obj->pvars))->children[j]].hit_slot=255;
        vars->damage_taken=0;
    }
    if ((char *)vars->attacker && *(unsigned char *)((char *)vars->attacker+0x20)<2) {
        vars->attacker=0;
        arena_set_boss_owner(obj->parent,obj);
    }
    if (obj->state>=2 && vars->info.morph==2) {
        vars->info.health=0;
        chain_creature_clear_sound_flags(obj);
        FastVecSub(direction,g_camera_l11.pos,obj->position);
        vec_scale_to_length(direction,direction,PAL_SPEED(0.5f));
        qcopy(v,vars->points);
        part_spawn_blast_burst_pal(obj,(char *)v);
        vec_random_direction(random,PAL_SPEED(PER_SEC(2)),PAL_SPEED(PER_SEC(4)));
        FastVecAdd(velocity,direction,random);
        for (k=0;k<10;k++) {
            if (!((ChildSlots *)vars)->flags[k]) {
                qcopy(pos,((char *)vars->points)+k*16);
                vec_random_direction(random,PAL_SPEED(PER_SEC(10)),PAL_SPEED(PER_SEC(20)));
                FastVecAdd(velocity,direction,random);
                part_spawn_masked_debris_pal(&g_moby_pool_start_l11[((ChildSlots *)obj->pvars)->children[k]],3,velocity,3,6,3,6,255);
                part_spawn_blast_burst_pal(obj,(char *)pos);
                drone_kill_with_effects_pal(&g_moby_pool_start_l11[((ChildSlots *)obj->pvars)->children[k]]);
            }
        }
    }
    vars->sees_target=weapon_select_aim_target(obj, vars->aim_target, 0, 0, 255, 255);
    if (obj->in_view && fast_vec_dist(obj->position,g_camera_l11.pos)<48.0f) {
        moby_update_ground_check(obj);
        obj->shadow_range=45;
    }
}

extern unsigned char g_moby_script_data_l11[];
extern void value_set_and_smooth_pal(void *a0, void *a1, int a2, int a3, float f12);
extern void rotor_tick_timers(char *p);
extern void IntegrateVerletChain(char *p);
extern void chain_creature_solve_length(char *p);
extern void chain_creature_update_segments(char *p);
extern void chain_creature_update_linked(char *p);

/* Runs the ten rotors' update, one frame each, and restarts the entry timer. */
void chain_creature_update_body_pal(Moby *moby)
{
    ChainCreatureVars *vars = moby->pvars;
    int i;

    gfx_add_draw_callback_first(g_moby_script_data_l11, moby);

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
        moby->state_time++;
    }
    value_set_and_smooth_pal(moby, &vars->joint1_turn, 1, 1, 2.5f);
}
