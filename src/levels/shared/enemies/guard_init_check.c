#include "common.h"
#include "structs/moby.h"
#include "pvars/guard.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"

typedef struct {
    char pad0[0xC4];
    char *path;
    short cur;
    short goal;
} Walk;

/* The state getter has identical copies whose placement differs between levels. */
extern Walk *ref_L13_00409840_00(char *);
extern int path_set_follower_nodes(void *, void *, int, int);
extern float vec_distance_xy(void *, void *);

extern int math_random_int_below(int);
extern void moby_init_child_from_parent(char *,char *);
extern void moby_set_controller_speed_limits(char *,float,float,float,float);
extern void moby_set_state(char *,int,int);
extern void anim_start_blended(char *,int,int,int);
extern int FloatToInt(float);
extern void moby_update_ground_check(char *);
extern void moby_transform_joint_point(char *,int,void *);
extern void copy_matrix3x4(char *,void *);
extern void DeleteMoby(char *);
extern int moby_apply_damage_to_object(char *,char *,int);
extern int weapon_select_aim_target(char *,int,float,float,int,int);
extern void SetDeathBits(char *,int,int);
extern void guard_alt_alert_nearby(u8 *);
extern char g_camera_l13_position[];

typedef int Vector128 __attribute__((mode(TI)));
extern int fast_bsphere_check(void *, float);
extern float fast_vec_dist(void *, void *);
extern float FastVecDot(void *, void *);
extern float FastArcSin(float);
extern void part_spawn_explosion(char *, char *);
typedef struct Cam_00435CE8 Cam_00435CE8;
typedef struct CameraManager {
    u8 pad000[0x140];
    f32 f140[4];
    u8 pad150[0x40];
    Cam_00435CE8 *cam;
} CameraManager;
extern CameraManager g_camera_l13_state;
typedef struct SpawnState {
    short life;
    short timer;
    short delay;
    short pad06;
    float outer, inner, fade, size;
    int flags, control, kind, red, green, blue, enabled, extra;
} SpawnState;
typedef struct SpawnObject {
    char pad00[0x10];
    float position[4];
    char status;
    char pad21[0xf];
    unsigned char alpha;
    char pad31;
    short color;
    char pad34[0x34];
    SpawnState *state;
    char pad6c[0x54];
    float forward[4], right[4], up[4];
} SpawnObject;


extern void FastVecScale(void *dst, void *src, float value);

extern void FastVecSub(void *, void *, void *);

extern void vec_scale_to_length(char *, char *, float);

extern void FastVecCross(char *, char *, char *);

extern float FastVecLength(float *);

extern float square_root(float);

extern void quaternion_to_rotation_basis(char *, char *);

extern void multiply_matrix3x3(char *, char *, char *);

extern void mem_copy_aligned(void *, void *, int);

extern int fast_dec_word_timer(void *);

extern int moby_transform_point_and_rotation_by_parent(void *, void *, void *, void *, void *, void *);

extern void value_set_and_smooth(void *, void *, int, int, float);

extern void moby_rotate_toward_dir(char *a0, char *a1, char *a2);

extern int ref_L13_0040A480_00(void *);


extern void gravity_get_up_direction(void *, void *, int);

extern float gravity_get_center_distance(void *);

extern void vec_clear_128(void *);

extern void FastVecAdd(char *, char *, char *);

extern int CollLine(void *, void *, int, void *, int);

extern int coll_test_point(void *, int, void *, float);

extern void matrix_mul_vec3(char *, char *, char *);

extern char g_collision_l13_result[];

extern void guard_alert_nearby(u8 *);
/* Sets up a guard enemy the first time it runs, then checks its senses and whether it fell too low. */
int guard_init_check(Moby *obj) {
    GuardVars *vars = obj->pvars;
    if (!obj->state) {
        qcopy(vars->start_position,obj->position);
        vars->info.aim_height=1.25f;
        if (math_random_int_below(2)) obj->flags|=0x8000;
        vars->shots_to_fire=vars->min_shots+math_random_int_below(2);
        vars->reaction.state=0x1a; vars->reaction.behavior=4;
        vars->reaction.bounce=0.15f; vars->reaction.air_anim=12;
        vars->shots_fired=0; vars->has_noticed=0;
        vars->reaction.height=vars->reaction.radius=0.5f;
        if (vars->area_path!=-1) vars->reaction.area_path=vars->area_path;
        if (!vars->info.max_health) { vars->info.max_health=1; vars->info.health=1.0f; }
        vars->move.arrive_distance=0.5f; vars->move.clearance=0.2f; vars->move.radius=0.825f;
        vars->move.max_step_down=vars->move.max_step_up=0.75f;
        vars->move.max_slope=1.5707964897155762f; vars->move.walk_angle=0.523598849773407f;
        if (vars->on_curved_ground) {
            vars->move.flags|=4; vars->move.max_step_down=vars->move.max_step_up=0.7f;
            obj->flags|=0x100; vars->move.max_slope=12.56637191772461f;
            vars->move.flags|=1;
        }
        if (vars->on_vehicle) { vars->move.flags|=5; vars->move.radius=0; vars->reaction.min_height=97.5f; }
        moby_set_controller_speed_limits(obj,0.0033333334140479565f,0.10000000894069672f,0.006981317885220051f,0.8377581834793091f);
        moby_set_state(obj,1,0);
        if (obj->next_seq!=21) anim_start_blended(obj,21,0,0);
        if (vars->walk_path!=-1) {
            moby_set_state(obj,3,0); if (obj->next_seq!=3) anim_start_blended(obj,3,0,0);
            moby_set_controller_speed_limits(obj,0.002222222276031971f,0.06666667014360428f,0.006981317885220051f,0.8377581834793091f);
        }
        if (vars->is_hidden && vars->hiding_moby!=-1) moby_set_state(obj,27,5);
        if (vars->plays_rps) { moby_set_state(obj,5,0); if (obj->next_seq!=24) anim_start_blended(obj,24,0,0); }
        if (vars->starts_absent) {
            obj->collision=0; obj->flags=(obj->flags|0x41)&0xefff;
            moby_set_state(obj,1,8);
        }
        vars->info.look_range=FloatToInt(17.0f); vars->info.look_height=FloatToInt(12.0f); vars->info.unk_09=1;
    }
    if (obj->in_view && fast_vec_dist(obj->position,g_camera_l13_position)<24.0f) { moby_update_ground_check(obj); obj->shadow_range=22; }
    if (moby_apply_damage_to_object(obj,&vars->reaction,0)) guard_alert_nearby((u8 *)obj);
    vars->target_in_warn_area=weapon_select_aim_target(obj,vars->warn_area,0.0f,0.0f,0,0);
    vars->target_in_patrol_area=weapon_select_aim_target(obj,vars->patrol_area,0.0f,0.0f,0,0);
    vars->target_in_leave_area=weapon_select_aim_target(obj,vars->leave_area,0.0f,0.0f,0,0);
    vars->target_near=weapon_select_aim_target(obj,vars->near_area,vars->near_range,0.0f,0,0);
    vars->target_far=weapon_select_aim_target(obj,vars->far_area,vars->far_range,0.0f,0,0);
    if (obj->position[2]<89.0f || (vars->on_vehicle && obj->position[2]<98.0f)) {
        vars->info.health=0; SetDeathBits(obj,0,3); return 1;
    }
    return 0;
}
/* Turns an object a little toward a direction, a small step each time. */
void moby_rotate_toward_dir(char *basis, char *axis, char *out_copy)
{
    float rotation[12];
    float vec[4];
    float scaled_axis[4];
    float dot;

    vec_scale_to_length((char *)scaled_axis, axis, 1.0f);
    FastVecCross((char *)vec, (char *)scaled_axis, basis + 0x20);
    FastVecScale(vec, vec, 0.05f);
    dot = FastVecLength(vec);
    vec[3] = -square_root(1.0f - dot * dot);
    quaternion_to_rotation_basis((char *)vec, (char *)rotation);
    multiply_matrix3x3(basis, (char *)rotation, basis);
    if (out_copy != 0) {
        mem_copy_aligned(out_copy, rotation, 0x30);
    }
}

/* Turns an object a little away from a direction. */
void moby_rotate_away_from_dir(void *self, void *base, void *arg)
{
    float tmp[4];
    FastVecScale(tmp, base, -1.0f);
    moby_rotate_toward_dir(self, tmp, arg);
}

/* func_L13_004095F8 lives in L13_004095F8.c. */

extern int func_L13_004094C0(char *, char *);

extern void func_003357C8(char *, char *, int, int);

extern int creature_move_along_ground(char *, char *);

extern float func_002F8938(char *, char *);

extern int g_current_map_index __attribute__((section(".sdata")));

/* Walks an object along a path toward its goal point and says when it has arrived. */
int AdvancePathWaypoint(char *obj, char *path)
{
    Walk *w = ref_L13_00409840_00(obj);

    if (w == 0)
        return 0;
    if (path != w->path)
        path_set_follower_nodes(obj, path, -1, 0);
    if (g_current_map_index == 0x45) {
        creature_move_along_ground(obj, path + (w->cur * 16 + 0x10));
        if (vec_distance_xy(obj + 0x10, path + (w->cur * 16 + 0x10)) <= 0.5f) {
            if (w->goal == w->cur)
                return 1;
            if (w->goal < w->cur)
                w->cur = w->cur - 1;
            else
                w->cur = w->cur + 1;
        }
    } else {
        creature_move_along_ground(obj, path + (w->goal * 16 + 0x10));
        if (vec_distance_xy(obj + 0x10, path + (w->goal * 16 + 0x10)) <= 0.5f) {
            if (w->goal == w->cur)
                return 1;
            if (w->goal < w->cur)
                w->cur = w->cur - 1;
            else
                w->cur = w->cur + 1;
        }
    }
    return 0;
}


/* Moves an object along with the moving thing it stands on. */
void moby_follow_platform(char *object, MoveController *state)
{
    if ((int)state->ground_moby != 0) {
        if (moby_transform_point_and_rotation_by_parent(object, (int)state->ground_moby, object + 0x10, object + 0xF0, object + 0x10,
                         object + 0xF0) != 0) {
            state->result |= 0x40;
        }
    }
}

/* Looks at the ground below an object and records how high it is and what it is standing on. */
void moby_probe_ground(char *object, MoveController *state)
{
    float up[4];
    float top[4];
    float bottom[4];
    float height;
    char *hit;
    char *record;

    gravity_get_up_direction(object + 0x10, (char *)up, 1);
    vec_scale_to_length((char *)top, (char *)up, state->max_step_up + 0.1f);
    vec_scale_to_length((char *)bottom, (char *)up, -state->max_step_down - 0.1f);
    FastVecAdd((char *)top, (char *)top, object + 0x10);
    FastVecAdd((char *)bottom, (char *)bottom, object + 0x10);
    if (CollLine(top, bottom, 0, object, 0) != 0) {
        hit = g_collision_l13_result + 0x20;
        height = gravity_get_center_distance(hit);
        record = hit - 0x20;
        state->ground_height = height;
        *(int *)&state->ground_moby = *(int *)(record + 0x18);
        state->ground_shape = *(int *)(record + 0x1C);
        vec_scale_to_length(state->ground_normal, hit + 0x20, 1.0f);
    } else {
        state->ground_height = 0.0f;
        *(int *)&state->ground_moby = 0;
        state->ground_shape = 0;
        vec_clear_128(state->ground_normal);
    }
}

typedef union { Vector128 q; float f[4]; } MotionVector;
extern float creature_turn_toward_target(char *, char *, char *, int);
extern float moby_measure_step_angle(char *, Vector128 *, char *);
extern void moby_build_forward_vector(char *, float *, float);
extern void vec_transform_and_set_height(char *, char *, char *, float, char *);
extern void vec_clamp_length(float *, float);
extern float vec_get_horizontal_offset_length(char *, char *, char *);
extern void moby_mix_on_inner_data(u8 *, float *, float *, float);
extern float vec_get_vertical_offset(char *, char *, char *);
extern void math_approach_target_with_braking(float *, float, float, float, float);

/* Works out how an object moves this frame, including turning, speed and falling. */
void creature_compute_motion(char *object, MoveController *data, void *target, Vector128 *input, void *unused0, void *unused1, char *transform) {
    MotionVector desired, change;
    float vertical;
    float heading, distance, speed, height, drop;
    if (!(data->flags & 0x10))
        creature_turn_toward_target(object, data, (char *)input, (int)transform);
    heading = 0.0f;
    if (!(data->flags & 0x10))
        heading = moby_measure_step_angle(object, input, transform);
    if (data->walk_angle < heading) {
        vec_clear_128(&desired.q);
    } else {
        float gap;
        distance = fast_vec_dist(object + 0x10, target);
        data->target_distance = distance;
        gap = data->arrive_distance;
        if (distance <= gap) {
            qzero(&desired);
        } else {
            gap = distance - gap;
            speed = square_root((gap + gap) * data->braking);
            if (data->max_speed < speed)
                speed = data->max_speed;
            moby_build_forward_vector(object, desired.f, speed);
        }
    }
    FastVecSub(change.f, desired.f, data->velocity);
    vec_transform_and_set_height(object, (char *)&change, (char *)&change, 0.0f, transform);
    if (FastVecDot(&desired, data->velocity) > 0.0f)
        vec_clamp_length(change.f, data->accel);
    else
        vec_clamp_length(change.f, data->braking);
    FastVecAdd(data->velocity, data->velocity, &change);
    data->speed = vec_get_horizontal_offset_length(object, data->velocity, transform);
    if (!(data->flags & 4)) {
        height = gravity_get_center_distance(object + 0x10);
        if (data->ground_height < height) {
            moby_mix_on_inner_data((u8 *)object, data->velocity, data->velocity, data->gravity);
            if (data->ground_frames == 0)
                data->result |= 0x20;
        } else {
            vertical = vec_get_vertical_offset(object, data->velocity, transform);
            drop = vertical;
            if (data->ground_height - height < drop)
                vertical = data->ground_height - height;
            else if (vertical < 0.0f)
                vertical = 0.0f;
            math_approach_target_with_braking(&vertical, data->ground_height - height, 0.011111111380159855f, 0.011111111380159855f, 1.0f);
            vec_transform_and_set_height(object, data->velocity, data->velocity, vertical, transform);
        }
    }
}

extern int creature_push_out_of_coll(char *, char *);
extern void vec_transform_and_scale(char *, char *, char *, float, char *);
extern void vec_add_transformed_point(char *, char *, float, float, float);
/* Pushes an object away from walls and obstacles near it. */
void creature_push_from_walls(char *obj, MoveController *data, char *target, char *unused, char *transform)
{
    Vector128 old;
    int any, hit, i;
    float height, speed;
    FastVecAdd(obj + 0x10, obj + 0x10, data->velocity);
    qcopy(&old, obj + 0x10);
    *(int *)&data->wall_moby = 0;
    qzero(data->wall_point);
    any = 0; hit = 0;
    for (i = 0; i < 8; i++) {
        hit |= creature_push_out_of_coll(obj, data);
        any |= hit;
        if (!hit) break;
    }
    if (any) {
        FastVecSub(data->velocity, obj + 0x10, target);
        speed = vec_get_horizontal_offset_length(obj, data->velocity, transform);
        if (data->speed < speed)
            vec_transform_and_scale(obj, data->velocity, data->velocity, data->speed, transform);
        else data->speed = speed;
        height = gravity_get_center_distance(obj + 0x10);
        if (height <= data->ground_height) {
            vec_add_transformed_point(obj, obj + 0x10, 0.0f, 0.0f, data->ground_height - height);
            vec_transform_and_set_height(obj, data->velocity, data->velocity, 0.0f, transform);
        }
        if (data->speed < data->max_speed * 0.5f)
            (data->blocked_frames)++;
        else data->blocked_frames = 0;
    } else data->blocked_frames = 0;
    FastVecSub(data->last_step, obj + 0x10, &old);
}

/* func_L13_0040A0A0 is defined in L13_0040A0A0.c. */



extern float func_0032E870(char *, void *, char *);

extern float func_003281B8(void *, char *, int, float, float, float, float);

extern void func_002F8FA0(void *, void *);

extern void func_002F92E8(char *, char *, void *);

extern float func_002F86B0(float);

typedef int TI128 __attribute__((mode(TI)));

/* func_L13_0040A3B0 is matched in L13_0040A3B0.c (built with -frac2-zero-ti-barrier). */


/* Turns an object to face the hero. */
void moby_turn_toward_hero(char *object)
{
    char tmp[16];
    FastVecSub(tmp, g_hero.motion.pos, object + 0x10);
    creature_turn_toward_target(object, (void *)ref_L13_0040A480_00(object), tmp, 0);
}

/* Counts frames and updates the hit reaction of a guard. */
void guard_update_hit_timer(Moby *object)
{
    GuardVars *vars = object->pvars;
    u16 frame_count;

    fast_dec_word_timer(&vars->alert_timer);
    fast_dec_word_timer(&vars->unk_244);
    frame_count = object->state_time;
    if (frame_count <= 0xFFFEu) {
        object->state_time = frame_count + 1;
    }
    value_set_and_smooth(object, &vars->head_turn, 1, 1, 2.5f);
}

typedef struct L13State {
    char pad[0x244];
    int f244;
    int pad2;
    int f24C;
} L13State;

/* The per-entity state: the index at 0x2C0, the kind at 0x2C4 and the partner kind at 0x2CC. */
typedef struct L13EntState {
    u8 pad0[0x2C0];
    s32 f2C0;
    s32 f2C4;
    u8 pad1[4];
    s32 f2CC;
} L13EntState;

extern u16 *g_door_list_table[];
extern u8 *g_object_table_base __attribute__((section(".sdata")));
extern int g_level_l13_progress_stage __attribute__((section(".sdata")));

/* Raises the +0x24C flag of each entity of kind 0xEA3 or 0xEA4 in the object's group, and the
   +0x244 flag of kind 0xF35. The kinds are tested one by one, as retail's separate branches show. */
/* Tells the nearby rock-paper-scissors creatures in the same group that this one was hit. */
void guard_alert_nearby(u8 *object)
{
    u16 *list_start;
    u16 *entry;
    Moby *other;

    if (object[0x21] == 0xFF)
        return;
    list_start = g_door_list_table[object[0x21]];
    if (list_start == 0)
        return;
    for (entry = list_start; object[0x21] != 0xFF && object[0x21] <= g_level_l13_progress_stage && entry != 0 &&
           ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_door_list_table[object[0x21]]);
         entry++) {
        other = g_object_table_base + ((*entry & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->oclass == 0xEA3) {
            ((L13State *)((u8 *)other->pvars))->f24C = 1;
        } else if (other->oclass == 0xEA4) {
            ((L13State *)((u8 *)other->pvars))->f24C = 1;
        } else if (other->oclass == 0xF35) {
            ((L13State *)((u8 *)other->pvars))->f244 = 1;
        }
    }
}

/* Compares the kind at +0x2C4 of the object's state with the kind the pointed-at entity's
   state carries (+0x2CC for a 0xEA3 entity, +0x2C4 for a 0xEA4 one): 1 when the second is the
   successor of the first in 0,1,2, 0 when it is the predecessor, and 2 otherwise. */
/* Decides who wins a rock-paper-scissors round: 1 if this one wins, 0 if it loses, 2 for a draw. */
s32 rps_judge_round(Moby *object)
{
    L13EntState *vars = object->pvars;
    Moby *entity = g_object_table_base + (vars->f2C0 << 8);
    s32 kind = entity->oclass;
    s32 mine, other;

    if (kind == 0xEA3) {
        mine = vars->f2C4;
        other = ((L13EntState *)((u8 *)entity->pvars))->f2CC;
    } else if (kind == 0xEA4) {
        mine = vars->f2C4;
        other = ((L13EntState *)((u8 *)entity->pvars))->f2C4;
    } else {
        other = vars->f2C4;
        mine = other;
    }
    if (mine == other)
        return 2;
    if (mine == 0) {
        if (other == 1)
            return 1;
    }
    if (mine == 1) {
        if (other == 2)
            return 1;
    }
    if (mine == 2) {
        if (other == 0)
            return 1;
    }
    if (mine == 0) {
        if (other == 2)
            return 0;
    }
    if (mine == 1) {
        if (other == 0)
            return 0;
    }
    if (mine == 2) {
        if (other == 1)
            return 0;
    }
    return 2;
}

/* Sets up a second kind of guard enemy the first time it runs, then checks its senses and whether it fell too low. */
int guard_alt_init_check(Moby *obj) {
    char mat[0x40] __attribute__((aligned(16)));
    GuardAltVars *vars = obj->pvars;
    int kind;
    if (!obj->state) {
        qcopy(vars->start_position,obj->position);
        vars->info.morph=1; vars->info.aim_height=1.25f;
        vars->shots_to_fire=vars->min_shots+math_random_int_below(4);
        vars->patrols=0; vars->has_noticed=0;
        if (math_random_int_below(2)) obj->flags|=0x8000;
        vars->reaction.state=0x1a; vars->reaction.behavior=3;
        vars->reaction.height=vars->reaction.radius=0.5f; vars->reaction.bounce=0.15f; vars->reaction.air_anim=0xb;
        if (vars->area_path!=-1) vars->reaction.area_path=vars->area_path;
        if (!vars->info.max_health) { vars->info.max_health=1; vars->info.health=1.0f; }
        vars->weapon=CreateMoby(0xea9);
        if (vars->weapon && vars->weapon->oclass==0xea9) {
            moby_init_child_from_parent(vars->weapon,obj);
            vars->weapon->draw_dist=(unsigned short)obj->draw_dist;
            vars->weapon->flags|=0x100;
        }
        vars->move.arrive_distance=0.5f;
        vars->move.clearance=0.2f; vars->move.radius=0.825f; vars->move.max_step_down=vars->move.max_step_up=0.4f;
        vars->move.max_slope=1.5707964897155762f; vars->move.walk_angle=0.523598849773407f;
        if (vars->on_curved_ground) {
            vars->move.flags|=4; vars->move.max_step_down=vars->move.max_step_up=0.7f;
            obj->flags|=0x100; vars->move.max_slope=12.56637191772461f;
            vars->move.arrive_distance=0.5f; vars->move.flags|=1;
        }
        if (vars->on_vehicle) { vars->move.flags|=5; vars->move.radius=0; vars->reaction.min_height=97.5f; }
        moby_set_controller_speed_limits(obj,0.0033333334140479565f,0.10000000894069672f,0.006981317885220051f,0.8377581834793091f);
        moby_set_state(obj,1,0);
        if (obj->next_seq!=13) anim_start_blended(obj,13,0,0);
        kind=vars->idle_kind;
        if (kind==1) { moby_set_state(obj,2,0); if (obj->next_seq!=18) anim_start_blended(obj,18,0,0); }
        else if (kind==2) { moby_set_state(obj,3,0); if (obj->next_seq!=kind) anim_start_blended(obj,2,0,0); }
        if (vars->starts_in_behavior_4) moby_set_state(obj,1,4);
        if (vars->walk_path!=-1) {
            moby_set_state(obj,7,0); if (obj->next_seq!=2) anim_start_blended(obj,2,0,0);
            moby_set_controller_speed_limits(obj,0.0016666667070239782f,0.0416666679084301f,0.006981317885220051f,0.8377581834793091f);
        }
        if (vars->is_hidden && vars->hiding_moby!=-1) moby_set_state(obj,28,6);
        if (vars->plays_rps) { moby_set_state(obj,9,0); if (obj->next_seq!=18) anim_start_blended(obj,18,0,0); }
        if (vars->starts_absent) {
            obj->collision=0; obj->flags=(obj->flags|0x41)&0xefff;
            vars->weapon->flags|=0x41; vars->weapon->flags&=0xefff;
            vars->weapon->collision=0; moby_set_state(obj,1,8);
        }
        vars->info.unk_09=1; vars->info.look_range=FloatToInt(17.0f); vars->info.look_height=FloatToInt(12.0f);
    }
    if (obj->in_view && fast_vec_dist(obj->position,g_camera_l13_position)<24.0f) { moby_update_ground_check(obj); obj->shadow_range=22; }
    if (vars->weapon && vars->weapon->oclass==0xea9) {
        moby_transform_joint_point(obj,0,mat); copy_matrix3x4(vars->weapon->rot_rows,mat); qcopy(vars->weapon->position,mat+0x30);
    }
    if (vars->info.morph==2) {
        if (vars->weapon && vars->weapon->oclass==0xea9) DeleteMoby(vars->weapon);
        DeleteMoby(obj); return 1;
    }
    if (moby_apply_damage_to_object(obj,&vars->reaction,0)) guard_alt_alert_nearby((u8 *)obj);
    vars->target_in_patrol_area=weapon_select_aim_target(obj,vars->patrol_area,0.0f,0.0f,0,0);
    vars->target_in_leave_area=weapon_select_aim_target(obj,vars->leave_area,0.0f,0.0f,0,0);
    vars->target_near=weapon_select_aim_target(obj,vars->near_area,vars->near_range,0.0f,0,0);
    vars->target_far=weapon_select_aim_target(obj,vars->far_area,vars->far_range,0.0f,0,0);
    if (obj->position[2]<89.0f || (vars->on_vehicle && obj->position[2]<98.0f)) {
        if (vars->weapon && vars->weapon->oclass==0xea9) DeleteMoby(vars->weapon);
        vars->info.health=0; SetDeathBits(obj,0,3); return 1;
    }
    return 0;
}


/* Counts frames and updates the hit reaction of the second kind of guard. */
void guard_alt_update_hit_timer(Moby *object)
{
    GuardAltVars *vars = object->pvars;
    u16 frame_count;

    fast_dec_word_timer(&vars->alert_timer);
    fast_dec_word_timer(&vars->unk_244);
    frame_count = object->state_time;
    if (frame_count <= 0xFFFEu) {
        object->state_time = frame_count + 1;
    }
    value_set_and_smooth(object, &vars->head_turn, 4, 1, 2.5f);
}

/* Raises the +0x24C flag of each entity of kind 0xEA3 or 0xEA4 in the object's group, tested one
   by one as in func_L13_0040A540. */
/* Tells the nearby rock-paper-scissors creatures in the same group that this one was hit. */
void guard_alt_alert_nearby(u8 *object)
{
    u16 *list_start;
    u16 *entry;
    Moby *other;

    if (object[0x21] == 0xFF)
        return;
    list_start = g_door_list_table[object[0x21]];
    if (list_start == 0)
        return;
    for (entry = list_start; object[0x21] != 0xFF && object[0x21] <= g_level_l13_progress_stage && entry != 0 &&
           ((entry != 0 && (s16)entry[-1] >= 0) || entry == g_door_list_table[object[0x21]]);
         entry++) {
        other = g_object_table_base + ((*entry & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other->oclass == 0xEA3) {
            ((L13State *)((u8 *)other->pvars))->f24C = 1;
        } else if (other->oclass == 0xEA4) {
            ((L13State *)((u8 *)other->pvars))->f24C = 1;
        }
    }
}

/* func_L13_0040D930 is in L13_0040D930-g8.c. */

/* func_L13_0040DC20 is defined in L13_0040DC20-g8.c. */



/* Creates a flash effect at a position, sized and coloured by the arguments, and shakes the camera if it is close. */
char *part_l13_spawn_flash(float size, char *position, int trigger, int kind, int red, int green, int blue, int enabled, int flags, int extra, int control)
{
    Vector128 direction[1], up[1], sphere[1], difference[1];
    Moby *object = CreateMoby(0xeae);
    SpawnState *state;
    SpawnObject *m;
    char *camera;
    float angle;
    if (object != 0) {
        m = (SpawnObject *)object;
        state = m->state;
        object->update_dist = 0xff;
        object->draw_dist = 0xff;
        object->state = 0;
        qcopy(object->position, position);
        object->position[3] = 1.0f;
        camera = (char *)g_camera_l13_state.f140;
        FastVecSub(direction, camera, object->position);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(object->position, (char *)up, 1);
        qcopy(object->rot_rows, direction);
        FastVecCross(object->rot_rows[1], object->rot_rows, up);
        vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
        FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
        m->forward[3] = m->right[3] = m->up[3] = 0.0f;
        /* Both countdowns start together. */
        state->timer = state->life = 60;
        state->outer = size + size;
        state->inner = size*4.0f;
        state->kind = kind;
        state->red = red;
        state->green = green;
        state->blue = blue;
        state->enabled = enabled;
        state->extra = extra;
        state->control = control;
        state->flags = flags;
        state->size = size;
        qcopy(sphere, object->position);
        ((float *)sphere)[3] = size*3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            state->delay = 10;
            state->fade = 0.1f;
            if (fast_vec_dist(position, camera) < 48.0f && trigger != 0) {
                char *manager = camera - 0x140;
                *(int *)(manager + 0x16c) = 0;
                *(volatile float *)(manager + 0x160) = 0.075f;
                *(volatile int *)(manager + 0x168) = 40;
            }
            if (state->flags != 0) {
                FastVecSub(difference, object->position, g_camera_l13_state.f140);
                vec_scale_to_length(difference, difference, 1.0f);
                angle = FastArcSin(FastVecDot(difference, (char *)&g_camera_l13_state + 0x370));
                if (1.5707963705f - angle < 0.4537856579f)
                    state->flags = 1;
                else
                    state->flags = 0;
            }
        } else {
            state->delay = 0;
            state->flags = 0;
        }
        part_spawn_explosion(object, (char *)up);
    }
    return object;
}


/* func_L13_00412C18 is matched in L13_00412C18-g8.c. */


/* func_L13_0041AD00 is matched in L13_0041AD00-g8.c. */
