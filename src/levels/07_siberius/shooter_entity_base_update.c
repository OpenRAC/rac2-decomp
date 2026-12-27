#include "common.h"
#include "pvars/siberius_entity_actions.h"
#include "structs/camera.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/collision.h"
#include "structs/impact.h"
#include "game/gameplay.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */

extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern void entity_set_group_alert_b(void *);
extern void entity_spawn_death_effects(void *);
extern float g_shooter_turn_rate __attribute__((sda));
extern unsigned short g_shooter_timer_init __attribute__((sda));
extern unsigned short g_shooter_timer_table[] __attribute__((sda));
extern LevelChunks g_level_chunks_l07 NOT_SDA;
extern char *g_areas_l07[] __attribute__((sda));
extern CameraSystem g_camera_l07;

/* Initialize the entity, handle nearby collision targets, and update its animation. */
int shooter_entity_base_update(Moby *moby)
{
    float from[4] __attribute__((aligned(16)));
    float to[4] __attribute__((aligned(16)));
    SiberiusEntityActionsVars *vars=moby->pvars;
    Impact *hit_record;
    float turn;
    if (!moby->state) {
        ((unsigned char *)vars)[0x48]=FloatToInt(15.0f);
        ((unsigned char *)vars)[0x4A]=FloatToInt(9.6f);
        qcopy(vars->target_offset,moby->position);
        if (math_random_int_below(2)) moby->flags|=MOBY_MIRRORED;
        else moby->flags&=~MOBY_MIRRORED;
        ((unsigned char *)vars)[0x150]=8;
        vars->reaction.behavior=3;
        vars->reaction.bounce=0.15f;
        vars->reaction.radius=1.0f;
        vars->reaction.height=1.0f;
        turn=g_shooter_turn_rate;
        turn*=DEG(1);
        vars->reaction.min_height=moby->position[2]-3.0f;
        vars->move.clearance=0.3f;
        vars->move.radius=1.0f;
        vars->move.max_slope=PI;
        if (math_random_int_below(2)) turn=-turn;
        *(float *)((unsigned char *)vars + 0x12C)=turn;
        vars->move.weave_min_frames=g_shooter_timer_init;
        vars->move.weave_max_frames=g_shooter_timer_table[0];
        ((unsigned char *)vars)[0x2E]=1;
        enemy_spawn_child_parts(moby,(unsigned char *)vars+0x330,0,2);
        if (moby->position[2]>g_level_chunks_l07.plane_points[0][2]) {
            vars->needed_cutscene=1;
            moby->update_dist=255;
        }
        moby->position[2]+=0.5f;
        coll_get_ground_distance_below(moby->position,moby,moby->position);
        if (vars->unk_2B0!=-1) {
            char *entry=g_areas_l07[0]+vars->unk_2B0*0x30;
            if (*(short *)(entry+0x30)) vars->move.area_path=**(int **)(entry+0x3C);
            else vars->move.area_path=-1;
        }
        if (!vars->unk_2BC) {
            moby->collision=0;
            moby->flags=(moby->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
            moby_set_state(moby,11,4);
            if (moby->next_seq) anim_start_blended(moby,0,0,0);
        } else if (vars->watched_group==-1) {
            moby_set_state(moby,SIBERIUS_ENTITY_STANDS,SIBERIUS_ENTITY_IS_CALM);
            if (moby->next_seq!=2) anim_start_blended(moby,2,0,0);
        } else {
            moby_set_state(moby,SIBERIUS_ENTITY_WAITS_FOR_GROUP,4);
            if (moby->next_seq) anim_start_blended(moby,0,0,0);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position,(char *)g_camera_l07.pos)<24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range=22;
    }
    hit_record=moby_get_hit(moby,0x10000,0);
    if (hit_record && *(char **)(&hit_record->source) && fast_vec_dist(*(char **)(&hit_record->source)+0x10,moby->position)<32.0f) {
        qcopy(from,*(char **)(&hit_record->source)+0x10);
        from[2]+=0.5f;
        qcopy(to,moby->position);
        to[2]+=0.5f;
        if (CollLine(from,to,2,moby,0)) moby->hit_slot=MOBY_NO_HIT;
    }
    if (moby_apply_damage_to_object(moby,(unsigned char *)vars+0x140,0)) {
        entity_set_group_alert_b(moby);
        if (vars->info.health<=0) {
            entity_spawn_death_effects(moby);
            return 1;
        }
        if (g_level_chunks_l07.current) vars->reaction.min_height=0;
    }
    if (((unsigned char *)vars)[0x2E]==2) {
        if ((unsigned char *)vars+0x330)
            group_destroy_attached_parts(moby,(unsigned char *)vars+0x330);
        return 1;
    }
    *(int *)((unsigned char *)vars + 0x2D4)=weapon_select_aim_target(moby, vars->unk_2B0, vars->unk_2B4, 0, 0, 0);
    if (g_level_chunks_l07.current) FastVecAdd(vars->aim.position,vars->aim.position,g_hero.motion.platform_carry);
    return 0;
}
