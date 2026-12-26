#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowEnemyTurnVars {
    /* 0x00 */ u8 pad_00[0x250];
    /* 0x250 */ void *target;
    /* 0x254 */ u8 pad_254[0x74];
    /* 0x2C8 */ f32 angle;
} BarlowEnemyTurnVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowLinkedPartVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x26C];
    /* 0x290 */ void *unk_290;
} BarlowLinkedPartVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowLinkedChildrenVars {
    /* 0x00 */ u8 pad_00[0x288];
    /* 0x288 */ void *child_288;
    /* 0x28C */ u8 pad_28C[0x4];
    /* 0x290 */ void *child_290;
    /* 0x294 */ u8 pad_294[0x18];
    /* 0x2AC */ void *child_2AC;
} BarlowLinkedChildrenVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowEnemyWalkVars {
    /* 0x00 */ u8 pad_00[0x28C];
    /* 0x28C */ f32 brake;
    /* 0x290 */ u8 pad_290[0x2B0];
    /* 0x540 */ s32 collision;
    /* 0x544 */ u8 pad_544[0x14];
    /* 0x558 */ f32 unk_558;
    /* 0x55C */ s32 unk_55C;
} BarlowEnemyWalkVars;

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowItemPickupVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} BarlowItemPickupVars;

extern u8 g_barlow_trigger_started;
extern u8 g_barlow_start_trigger_data;

extern void func_2CC1F0(void *a0);
extern void func_30EA08(void *a0);
extern void func_33B9B0(void *a0, s32 a1, s32 a2);
extern void func_3317E8(void *a0);
extern void func_340BB8(void *a0, void *a1);
extern void func_345328(void *a0, void *a1, s32 a2, f32 f12, f32 f13);
extern void func_348708(void *a0, void *a1, s32 a2, s32 a3, f32 f12);
extern int func_34C4C8(void);
extern void *func_33E6B0(void *a0, s32 a1, s32 a2);
extern void func_40A090(int a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5);

/* func_L04_00456628: the sda incomplete arrays keep retail's absolute macro loads
   (lui into the destination register); D_001A7B00 is the inventory have-flag table. */
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern u8 g_game_flag_table[];
extern s32 g_game_tick_counter[] __attribute__((sda));
extern u8 *g_linked_record_table[] __attribute__((sda));
extern void func_2DFC18(void *a0, void *a1, s32 a2, s32 a3);
extern s32 func_342228(void *a0, void *a1);

extern void DeleteMoby(void *a0);
extern int flag_is_third_pending_set(u8 *a0);
extern void moby_mark_table_entry_flagged(u32 a0);
extern s32 req_push_queue(u8 *a0, s32 a1);
extern s32 req_launch_queued(void *a0);
extern void game_set_slowdown_factor(void);
extern float math_spring_float_to_goal(float *a0, float *a1, float f12, float f13, float f14, float f15);
extern int PlayMobySound(s32 a0, s32 a1, char *a2);

extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern int g_moby_l04_pool __attribute__((sda));
extern u8 g_request_l04_queue[];

typedef struct { u8 pad_0[0x20]; u8 flags; } FlareMoby;
typedef struct {
    FlareMoby *moby; s32 state; f32 intensity; s32 pad_c;
    s16 alpha[16]; s16 tex[16]; s32 color[16]; f32 dist[16]; f32 scale[16];
} LensFlare;
typedef struct {
    int width, height, half_width, half_height;
    int left, top, right, bottom;
} ScreenExtent;
extern LensFlare g_lens_flare;
extern u8 g_camera_l04_position[];
extern int g_lens_l04_flare_base_size;
extern ScreenExtent g_screen_width __attribute__((sda));
extern f32 fast_vec_dist(void *, void *);
extern f32 IntToFloat(int);
extern void gfx_project_world_point_to_screen(f32 *, void *);
extern long long GetEffectTextureDescriptor(int);
extern f32 math_fabs(f32);
extern int FloatToInt(f32);
extern void VU1_addGSregister(int, long long);
extern void DrawTexturedQuad(int, int, int, int, int, int, int, int, long long, long long);

/* Defined in L04_00422D40-qcopy.c. */
/* Projects the flare object to the screen and draws its 14 sprites along the line
   through the screen centre, faded by distance and by how far off-centre it is
   (RAC1 draw_lens_flare). The base size is read through a pointer: retail
   rematerializes its address inside the loop. */
void gfx_l04_draw_lens_flare(Moby *object) {
    u8 *vars = object->pvars;
    f32 scr[4], ctr[4], d[4], off[4], at[4];
    f32 dist, fade, fx, fy, half;
    int i, size, rgba, x, y;
    long long tex;
    int *baseSize;

    if (g_lens_flare.state != 1 || (g_lens_flare.moby->flags & 0x80)) {
        g_lens_flare.state = 0;
        return;
    }
    if (g_lens_flare.intensity <= 0.0f)
        return;
    dist = fast_vec_dist(g_camera_l04_position, vars + 0x30);
    ctr[0] = IntToFloat(g_screen_width.half_width);
    ctr[1] = IntToFloat(g_screen_width.half_height);
    baseSize = &g_lens_l04_flare_base_size;
    gfx_project_world_point_to_screen(scr, vars + 0x30);
    scr[0] = (scr[0] - IntToFloat(g_screen_width.left)) * 0.0625f;
    scr[1] = (scr[1] - IntToFloat(g_screen_width.top)) * 0.0625f;
    d[0] = ctr[0] - scr[0];
    d[1] = ctr[1] - scr[1];
    for (i = 0; i < 14; i++) {
        tex = GetEffectTextureDescriptor(g_lens_flare.tex[i] + 0x49);
        off[0] = d[0] * g_lens_flare.dist[i];
        off[1] = d[1] * g_lens_flare.dist[i];
        at[0] = ctr[0] + off[0];
        at[1] = ctr[1] + off[1];
        fade = dist - 5.0f;
        if (fade > 1.0f)
            fade = 1.0f;
        else if (fade < 0.0f)
            fade = 0.0f;
        fx = math_fabs(d[0]) / ctr[0] * -5.0f + 5.5f;
        if (fx > 1.0f)
            fx = 1.0f;
        else if (fx < 0.0f)
            fx = 0.0f;
        fy = math_fabs(d[1]) / ctr[1] * -5.0f + 5.5f;
        if (fy > 1.0f)
            fy = 1.0f;
        else if (fy < 0.0f)
            fy = 0.0f;
        fade *= fx * fy * g_lens_flare.intensity;
        rgba = (FloatToInt(fade * g_lens_flare.alpha[i]) << 24) | (g_lens_flare.color[i] & 0xFFFFFF);
        size = FloatToInt(*baseSize * g_lens_flare.scale[i]);
        VU1_addGSregister(0x42, 0x8000000048LL);
        half = size >> 1;
        x = FloatToInt(at[0] - half);
        y = FloatToInt(at[1] - half);
        DrawTexturedQuad(x, y, size, size, 0, 0, 0x40, 0x40, rgba, tex);
    }
    g_lens_flare.intensity = 0.0f;
}
/* func_L04_00423258 is in L04_00423258-g8.c. */
/* Counts the object's state up, easing its timer down while it is over the
   limit, and hands the level's recorder the object's channel when it runs out. */
void barlow_lift_update(Moby *object) {
    u32 *vars = object->pvars;

    if (object->state == 0)
        object->state = 1;
    if (object->state == 2) {
        f32 height = object->position[2];
        if (height >= 30.0f)
            object->position[2] = height - 0.28333336114883423f;
        if (object->position[2] < 30.0f)
            object->state = 4;
    }
    if (object->state == 3) {
        math_spring_float_to_goal(&object->position[2], (f32 *)vars, 55.0f,
                      0.008333333767950535f, 0.013888888992369175f,
                      0.45000001788139343f);
        if (55.0f <= object->position[2]) {
            PlayMobySound(0, 0, (char *)object);
            vars[1] = 0;
            object->state = 1;
        }
    }
}
typedef struct BarlowEntry { u8 bytes[256]; } BarlowEntry;
extern u16 *g_moby_l04_group_lists[];
extern u8 g_str_linked_groups_debug_a[];
extern u8 g_str_linked_groups_debug_b[];
extern int IsPointInCuboid(void *, int);
extern int moby_count_group_not_in_state(int, int);
extern void STUB_printf(const char *, ...);

/* Waits for a trigger, then switches on the linked groups of objects, and switches them back off when the trigger ends. */
void linked_groups_toggle(Moby *object) {
    int *data = object->pvars;
    int i;
    if (object->state == 0) {
        if (IsPointInCuboid(&g_hero.motion, data[4]))
            object->state = 1;
    }
    if (object->state == 1) {
        u16 *ids;
        Moby *entry;
        BarlowEntry *base;
        for (i = 0; i < 4; i++) {
            if (g_moby_l04_group_lists[*(int *)((u32)data + (i << 2))] && moby_count_group_not_in_state(*(int *)((u32)data + (i << 2)), -1) >= 2) {
                base = (BarlowEntry *)g_moby_l04_pool;
                ids = g_moby_l04_group_lists[*(int *)((u32)data + (i << 2))];
                do {
                    entry = base[*ids & 0x7FFF].bytes;
                    entry->flags |= MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_ANIM;
                    entry->collision = 0;
                } while ((s16)*ids++ >= 0);
            }
        }
        STUB_printf(g_str_linked_groups_debug_a);
        object->state = 2;
    }
    if (object->state == 2) {
        if (!IsPointInCuboid(&g_hero.motion, data[4]))
            object->state = 3;
    }
    if (object->state == 3) {
        u16 *ids;
        Moby *entry;
        BarlowEntry *base;
        for (i = 0; i < 4; i++) {
            if (g_moby_l04_group_lists[*(int *)((u32)data + (i << 2))] && moby_count_group_not_in_state(*(int *)((u32)data + (i << 2)), -1) >= 2) {
                base = (BarlowEntry *)g_moby_l04_pool;
                ids = g_moby_l04_group_lists[*(int *)((u32)data + (i << 2))];
                do {
                    entry = base[*ids & 0x7FFF].bytes;
                    entry->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                    entry->collision = entry->pclass->collision;
                    entry->flags &= ~MOBY_NO_UPDATE;
                } while ((s16)*ids++ >= 0);
            }
        }
        STUB_printf(g_str_linked_groups_debug_b);
        DeleteMoby(object);
    }
}

/* func_L04_00439870 is defined in L04_00422A00-g8.c (this unit's -G8 profile gives the
   retail's address forms). */
extern void func_40A090(int a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4, u8 *a5);

extern u8 g_barlow_l04_path_points_a[] __attribute__((sda));
extern u8 g_barlow_l04_path_points_b[] __attribute__((sda));
extern u8 g_barlow_path_points_c[] __attribute__((sda));
extern u8 g_barlow_path_points_d[] __attribute__((sda));
extern u8 g_barlow_path_points_e[] __attribute__((sda));
extern u8 g_barlow_l04_path_vectors_b[] __attribute__((sda));
extern u8 g_barlow_l04_path_vectors_d[] __attribute__((sda));
extern u8 g_barlow_path_vectors_e[] __attribute__((sda));
extern u8 g_barlow_path_lengths_a[] __attribute__((sda));
extern u8 g_barlow_path_lengths_b[] __attribute__((sda));
extern u8 g_barlow_path_lengths_c[] __attribute__((sda));
extern u8 g_barlow_path_lengths_d[] __attribute__((sda));
extern u8 g_barlow_path_lengths_e[] __attribute__((sda));
extern u8 g_barlow_path_lengths_f[] __attribute__((sda));
extern u8 g_barlow_path_lengths_g[] __attribute__((sda));
extern u8 g_barlow_path_starts_a[] __attribute__((sda));
extern u8 g_barlow_path_starts_b[] __attribute__((sda));
extern u8 g_barlow_path_starts_c[] __attribute__((sda));
extern u8 g_barlow_path_starts_d[] __attribute__((sda));
extern u8 g_barlow_path_starts_e[] __attribute__((sda));
extern u8 g_barlow_path_starts_f[] __attribute__((sda));
extern u8 g_barlow_path_starts_g[] __attribute__((sda));
extern u8 g_barlow_path_total_a[] __attribute__((sda));
extern u8 g_barlow_path_total_b[] __attribute__((sda));
extern u8 g_barlow_path_total_c[] __attribute__((sda));
extern u8 g_barlow_path_total_d[] __attribute__((sda));
extern u8 g_barlow_path_total_e[] __attribute__((sda));
extern u8 g_barlow_path_total_f[] __attribute__((sda));
extern u8 g_barlow_path_total_g[] __attribute__((sda));
extern u8 g_barlow_path_vectors_a[];
extern u8 g_barlow_l04_path_vectors_b_2[];
extern u8 g_barlow_path_vectors_c[];
extern u8 g_barlow_l04_path_vectors_d_2[];
extern u8 g_barlow_l04_path_points_a_2[];
extern u8 g_barlow_l04_path_points_b_2[];

extern void path_measure_segments(int, void *, void *, void *, void *, void *);

/* Sets up the seven animation walk paths used by the Barlow cutscene. */
void barlow_init_animation_paths(void) {
    path_measure_segments(7, g_barlow_l04_path_points_a, g_barlow_path_vectors_a, g_barlow_path_lengths_a, g_barlow_path_starts_a, g_barlow_path_total_a);
    path_measure_segments(3, g_barlow_l04_path_points_b, g_barlow_l04_path_vectors_b, g_barlow_path_lengths_b, g_barlow_path_starts_b, g_barlow_path_total_b);
    {
        u8 *data = g_barlow_l04_path_points_a_2;
        path_measure_segments(11, data, g_barlow_l04_path_vectors_b_2, g_barlow_path_lengths_c, g_barlow_path_starts_c, g_barlow_path_total_c);
    }
    path_measure_segments(6, g_barlow_path_points_c, g_barlow_path_vectors_c, g_barlow_path_lengths_d, g_barlow_path_starts_d, g_barlow_path_total_d);
    path_measure_segments(9, g_barlow_l04_path_points_b_2, g_barlow_l04_path_vectors_d_2, g_barlow_path_lengths_e, g_barlow_path_starts_e, g_barlow_path_total_e);
    path_measure_segments(3, g_barlow_path_points_d, g_barlow_l04_path_vectors_d, g_barlow_path_lengths_f, g_barlow_path_starts_f, g_barlow_path_total_f);
    path_measure_segments(2, g_barlow_path_points_e, g_barlow_path_vectors_e, g_barlow_path_lengths_g, g_barlow_path_starts_g, g_barlow_path_total_g);
}



/* On its first update waits for a go signal, then sets a level flag and moves to the next state. */
void barlow_start_trigger_update(u8 *object) {
    if (object[0x20] != 0)
        return;
    if (func_34C4C8() != 0) {
        func_2CC1F0(&g_barlow_start_trigger_data);
        g_barlow_trigger_started = 1;
        func_33B9B0(object, 1, -1);
    }
}
/* func_L04_0044AAC8 is defined in L04_00422A00-g8.c (it reads small data through $gp). */
/* func_L04_0044BC90 is defined in L04_0044BC90-g8.c. */

/* Defined in L04_0044BC90-g8.c. */
/* func_L04_0044C598 is in L04_0044C598-g8.c. */
/* func_L04_0044D0C0 is in L04_0044D0C0-g8.c. */
/* func_L04_0044D428 is in L04_0044D428-g8.c. */
extern void func_30E9D8(void *a0);
extern f32 func_30F468(f32 a, f32 b);
extern f32 func_30FE88(f32 a, f32 b);
extern f32 func_30FE40(f32 a, f32 b);

/* Counts the object up, turns it towards the hero and keeps the turn inside
   a sixty degree limit, then hands the result to the frame helpers. */
void enemy_turn_toward_hero(Moby *object) {
    BarlowEnemyTurnVars *vars = object->pvars;
    u8 *target;
    f32 angle, negLimit, deltaX, deltaY, limit;

    func_340BB8(object, (u8 *)vars + 0x50);
    func_30E9D8((u8 *)vars + 0x2FC);
    func_30EA08((u8 *)vars + 0x302);
    if (object->state_time <= 0xFFFE)
        object->state_time = object->state_time + 1;
    if (object->behavior == 2) {
        target = vars->target;
        deltaX = *(f32 *)(target + 0x10) - object->position[0];
        deltaY = *(f32 *)(target + 0x14) - object->position[1];
        limit = 1.047197699546814f;
        angle = func_30F468(deltaX, deltaY);
        angle = func_30FE88(angle, object->rot[2]);
        if (limit < angle) {
            angle = limit;
        } else {
            negLimit = -limit;
            if (angle < negLimit)
                angle = negLimit;
        }
        if (object->flags & 0x8000)
            angle = -angle;
        angle = func_30FE40(angle, vars->angle);
        vars->angle = angle;
        if (limit < angle) {
            vars->angle = limit;
        } else {
            negLimit = -limit;
            if (angle < negLimit)
                vars->angle = negLimit;
        }
    }
    func_348708(object, (u8 *)vars + 0x260, 1, 1, 2.5f);
}
/* Defined in L04_0044D860-g8.c. */

/* subtracts the sub-structure's field from the owner's timer and reports it */
int linked_part_consume_timer(Moby *object) {
    BarlowLinkedPartVars *vars = object->pvars;
    char *part = func_33E6B0(vars->unk_290, 0x10000, 0);

    if (part != 0) {
        vars->unk_20 -= *(f32 *)(part + 0x2C);
        return 1;
    }
    return 0;
}

/* Frees up to three linked child objects and clears the links to them. */
void linked_children_free(Moby *object) {
    BarlowLinkedChildrenVars *vars = object->pvars;
    void *child;

    child = vars->child_2AC;
    if (child != 0) {
        func_3317E8(child);
        vars->child_2AC = 0;
    }
    child = vars->child_288;
    if (child != 0) {
        func_3317E8(child);
        vars->child_288 = 0;
    }
    child = vars->child_290;
    if (child != 0) {
        func_3317E8(child);
        vars->child_290 = 0;
    }
}
/* Defined in L04_004502D0-g8.c. */
extern float FastVecLength(void *);
extern void FastVecSub(void *, void *, void *);
extern int ComputeRegionRouteHeading(void *, void *, void *, void *, int, void *, void *, f32, f32);
extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, int);
extern f32 FastDiffRots(f32, f32);
extern float math_step_value_toward_target(void *, void *, f32, f32, f32, f32);
extern f32 ApproachValue(f32 *, f32, f32);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern int moby_move_over_ground(void *, void *, void *, f32, f32, f32, f32, int);

/* Walks the object toward a target while turning to face it. Returns 1 when it has arrived and finished turning, or when it has been stuck for too long. */
int enemy_walk_toward_target(Moby *object, void *target, f32 desiredHeading, f32 speed, f32 stopDistance, f32 margin) {
    f32 delta[4], displacement[4], destination[4];
    f32 angle, frameSpeed = 0.0f;
    BarlowEnemyWalkVars *data = object->pvars;
    int done = 0;
    f32 distance, acceleration;
    FastVecSub(delta, target, object->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    acceleration = speed * 0.0008333333535119891f;
    if (stopDistance < distance) {
        int collision = data->collision;
        angle = 0.0f;
        ComputeRegionRouteHeading(object->position, target, &angle, (u8 *)data + 0x340, collision, (u8 *)data + 0x550, (u8 *)data + 0x554, margin, 0.4f);
        math_approach_target_with_direction_mode(&object->rot[2], angle, 0.006981317885220051f, 0.0034906589426100254f, 0.20943954586982727f, &data->brake, 0);
        if (FastDiffRots(object->rot[2], angle) < 0.523598849773407f) {
            math_step_value_toward_target(&frameSpeed, &data->unk_558, distance, acceleration, acceleration, speed * 0.01666666753590107f);
        } else {
            data->unk_558 = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&object->rot[2], desiredHeading, 0.006981317885220051f, 0.2f, 0.20943954586982727f, &data->brake, 0);
        ApproachValue(&data->unk_558, 0.0f, acceleration);
        if (data->unk_558 == 0.0f && FastDiffRots(object->rot[2], desiredHeading) < 0.0872664749622345f) {
            data->brake = 0.0f;
            done = 1;
        }
    }
    vec_scale_to_length(displacement, object->rot_rows, data->unk_558);
    FastVecAdd(destination, displacement, object->position);
    if (!moby_move_over_ground(object, object->position, destination, 0.75f, 0.75f, 0.4f, 0.523598849773407f, 0))
        data->unk_55C += 1;
    if (data->unk_55C >= 30) {
        data->unk_55C = 0;
        done = 1;
    }
    return done;
}


/* Counts down the object's timers, ages the object by one tick and updates its animation blending. */
void enemy_tick_timers_blend(Moby *object) {
    char *vars = object->pvars;
    u16 age;

    func_340BB8(object, vars + 0x50);
    func_30EA08(vars + 0x270);
    func_30EA08(vars + 0x272);
    func_30EA08(vars + 0x26);
    age = object->state_time;
    if (age <= 0xFFFE) {
        object->state_time = age + 1;
    }
    vars += 0x2C0;
    func_345328(object, vars, 4, 0.03f, 0.3f);
    func_348708(object, vars, 4, 1, 2.5f);
}
/* Starts the object's encounter state and, once it is running, hands the level's
   camera table the object's slot and asks the frame helpers to update it. */
void barlow_encounter_trigger_update(Moby *object) {
    u32 *links = object->pvars;

    if (object->state == 0) {
        if (g_moby_group_flags[object->mission + g_current_map_index * 16] & 0x80) {
            DeleteMoby(object);
            return;
        }
        object->state = 1;
    }
    if (object->state == 1) {
        if (flag_is_third_pending_set((u8 *)(g_moby_l04_pool + (*links << 8)))) {
            moby_mark_table_entry_flagged(object->mission);
            req_push_queue(g_request_l04_queue, 0x38);
            req_launch_queued(g_request_l04_queue);
            game_set_slowdown_factor();
            DeleteMoby(object);
        }
    }
}
/* On the first update: with inventory item 0x1F owned, the byte at D_001395B8+0x12
   clear and the level counter D_L04_001B2008 below 5, passes the +0x30/+0x70 vectors
   of the level record the object names to func_2DFC18 (RAC1's Hero_ResetToPosition
   call shape); with the item owned and that byte set, hands the object to
   func_3317E8. Later, once func_342228 accepts the hero position (D_00189EA0) for
   the object's volume and the item is still owned, sets the byte and does the same. */
void barlow_item_pickup_trigger_update(Moby *object) {
    BarlowItemPickupVars *vars = object->pvars;
    u8 *record;
    if (object->state == 0) {
        if (g_inventory_have_flags[0x1F] != 0 && g_game_flag_table[0x12] == 0 && g_game_tick_counter[0] < 5) {
            record = g_linked_record_table[0] + (vars->unk_04 << 7);
            func_2DFC18(record + 0x30, record + 0x70, 0, 1);
        } else if (g_inventory_have_flags[0x1F] != 0 && g_game_flag_table[0x12] != 0) {
            func_3317E8(object);
            return;
        } else {
            object->state = 1;
        }
        object->update_dist = 0xFF;
    }
    if (object->state == 1) {
        if (func_342228(&g_hero.motion, *(void **)vars) != 0) {
            if (g_inventory_have_flags[0x1F] != 0) {
                g_game_flag_table[0x12] = 1;
                func_3317E8(object);
            }
        }
    }
}
