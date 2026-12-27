#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "pvars/ranged_enemy.h"

/* linked_child_update is a unit of its own: it reads $gp data (-G8) and reaches
 * g_level_frame_count_l02 through an unsplit lui/lw pair (MACRO_ADDR), which conflicts with the
 * main file's sda declaration of that word. The two constant-store runs keep retail's
 * order only in the source order below (sched1 issues a shared constant's REG_DEAD
 * store at its own position and the other one last). */
extern CameraSystem g_camera_l02;
extern int g_level_frame_count_l02 MACRO_ADDR;
extern int g_linked_child_frame_counter __attribute__((sda));
extern void linked_effect_update(void *);
extern int weapon_select_aim_target(void *,int,int,int,float,float);
/* Update for a moby that owns a linked child object. It sets itself up on the first frame, keeps the child on its matrix, and checks hits, timers and when the player may use it. */
int linked_child_update(Moby *obj) {
    RangedEnemyVars *data=obj->pvars;
    unsigned char *hit;
    Moby *child;
    float mat[16] __attribute__((aligned(16)));
    int value, allowed;
    if (!(unsigned char)obj->state) {
        data->info.look_range=FloatToInt(15.0f);
        data->info.look_height=FloatToInt(19.2f);
        data->info.is_living=1;
        if (data->path==-1 || data->unk_31C==-1) return 1;
        {
            qcopy(data->target,obj->position); qcopy(&data->goal_x,obj->position);
            data->reaction.state=16; data->reaction.behavior=3; data->reaction.radius=0.5f;
            data->reaction.height=0.5f; data->reaction.burn_particles=0xfe; data->reaction.bounce=0.4f;
            data->reaction.min_height=obj->position[2]-6.0f; data->reaction.area_path=data->unk_330;
            data->reaction.air_anim=19; data->info.weight=3; data->info.aim_height=1.25f;
            if (!data->unk_310) data->attached_moby=CreateMoby(MOBY_CLASS_LINKED_EFFECT);
            else data->attached_moby=CreateMoby(MOBY_CLASS_LINKED_EFFECT_2);
            child=data->attached_moby;
            if (!child) return 1;
            moby_init_child_from_parent(child,obj);
            ((Moby *)data->attached_moby)->draw_dist=(unsigned short)obj->draw_dist;
            ((Moby *)data->attached_moby)->flags|=0x100;
            data->glow_phase=math_random_angle();
            data->phase=math_random_angle();
            data->move.arrive_distance=0.05f; data->move.clearance=0.2f; data->move.radius=0.825f; data->move.max_step_up=0.4f;
            data->move.max_step_down=0.4f; data->move.max_slope=DEG(90); data->move.walk_angle=DEG(30);
            data->move.area_path=data->path; data->move.body_turns[1]=&data->joint1_turn;
            data->info.morph=1;
            if (math_random_int_below(2)) obj->flags|=MOBY_MIRRORED; else obj->flags&=~MOBY_MIRRORED;
            if (data->unk_312) {
                moby_set_state(obj,23,BRUTE_ARRIVES);
                obj->collision=0; obj->flags=(obj->flags|0x41)&0xefff;
                ((Moby *)data->attached_moby)->flags|=0x41;
                ((Moby *)data->attached_moby)->flags&=0xefff; ((Moby *)data->attached_moby)->collision=0;
            } else if (data->path_2!=-1 && data->cuboid_index_324!=-1) moby_set_state(obj,BRUTE_WAITS_FOR_PATH,BRUTE_ARRIVES);
            else if (data->group!=-1) moby_set_state(obj,BRUTE_GROUP_WAITS,BRUTE_ARRIVES);
            else moby_set_state(obj,BRUTE_STANDS,BRUTE_IS_CALM);
        }
    }
    if (obj->in_view && fast_vec_dist(obj->position,g_camera_l02.pos)<24.0f) {
        moby_update_ground_check(obj); obj->shadow_range=22;
    }
    moby_transform_joint_point(obj,0,mat);
    copy_matrix3x4(data->attached_moby->rot_rows[0],mat);
    qcopy(data->attached_moby->position,mat+12);
    hit=moby_get_hit(obj,0x10000,0);
    if (hit && *(char **)((u8 *)hit + 0x20) && *(short *)((u8 *)*(char **)((u8 *)hit + 0x20) + 0xaa)==MOBY_CLASS_PROJECTILE_2) obj->hit_slot=MOBY_NO_HIT;
    if (moby_apply_damage_to_object(obj,&data->reaction,0)) moby_set_group_state_timer(obj);
    if ((unsigned char)data->info.morph==2) linked_effect_update(obj);
    if (data->unk_314!=-1 && (g_linked_child_frame_counter&15)==(((int)obj>>8)&15)) {
        value=moby_count_group_not_in_state(data->unk_314,-1);
        if (value<data->unk_37A) data->timer_386=300;
        data->unk_37A=value;
    }
    if (((unsigned char)obj->behavior!=BRUTE_WAS_HIT && (unsigned char)obj->state!=23) || !(g_level_frame_count_l02&15))
        weapon_select_aim_target(obj,data->unk_31C,0,0,16.0f,0.0f);
    if (data->aim.found==1) {
        if (data->was_called) {
            allowed=0;
            if (g_hero.coll_hit_moby==obj || g_hero.moby_ahead==obj || (g_hero.grounded_frames && !(int)g_hero.ground_moby)) allowed=1;
            else if (FastDiffRots(obj->rot[2],fast_arc_tan(data->aim.position[0]-obj->position[0],data->aim.position[1]-obj->position[1]))<DEG(90)) allowed=1;
            if (!allowed) data->aim.found=0; else data->timer_386=300;
        } else data->timer_386=300;
    } else if (data->timer_386) {
        data->aim.moby=(int)g_hero.moby; qcopy(&data->aim,g_hero.motion.near_ground_point); data->aim.found=1;
    }
    return 0;
}
