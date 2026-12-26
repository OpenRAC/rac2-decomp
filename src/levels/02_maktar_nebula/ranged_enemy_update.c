#include "names.h"
/* func_L02_003CB0F0 (5,824 bytes; twin func_L15_003DBB08). The last spot, in case 11, was
 * D_L02_001B30C8's absolute macro read (lui $v1; lw $v1 in one register, before the sra of
 * self): the sda incomplete-array declaration at -G0 gives it (docs/build/compiler-notes.md), and
 * retail compares the table value first.
 * The shape (big13): case bodies of the second switch in jump-table address order;
 * every state change written out per arm (retail cross-jumps the func_002A7750 tails); hero
 * fields through g_hero directly (no resident pointer, which cost $s5 and the 0xC0 frame);
 * switch statements for the func_002A77E0 choices; retail's compare senses and arm orders;
 * case 10's own contact local and the collision record through L02Collision *col;
 * func_002B1C20 returns int; func_L02_00401530 is (p, p, p, float, float, float, int, int, int);
 * one frame area with two views (union work) for case 21's matrix, as func_L16_0040ECC0 does.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RangedEnemyVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x110];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad_138[0x48];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ u8 pad_184[0x6C];
    /* 0x1F0 */ f32 target_1F0[4];
    /* 0x200 */ u8 pad_200[0x4];
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 pad_208[0x70];
    /* 0x278 */ f32 unk_278;
    /* 0x27C */ u8 pad_27C[0xA4];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ s32 cuboid_index_324;
    /* 0x328 */ s32 group;
    /* 0x32C */ s32 cuboid_index_32C;
    /* 0x330 */ u8 pad_330[0xC];
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ f32 target_340[4];
    /* 0x350 */ f32 unk_350;
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ u8 pad_358[0x8];
    /* 0x360 */ f32 unk_360[4];
    /* 0x370 */ void *unk_370;
    /* 0x374 */ s16 unk_374;
    /* 0x376 */ u8 pad_376[0x2];
    /* 0x378 */ s16 timer_378;
    /* 0x37A */ u8 pad_37A[0x2];
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ s16 timer_380;
    /* 0x382 */ s16 unk_382;
    /* 0x384 */ s16 unk_384;
    /* 0x386 */ s16 unk_386;
} RangedEnemyVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad quad; float f[4]; } Vector;
struct L02NearObject;
struct L02GroupObject;
typedef struct { char pad[0x18]; char *hit; int count; } L02Collision;
extern L02Collision g_collision_l02_result;
extern char *g_route_polygons[];
extern int g_frame_l02_counter[] __attribute__((sda));
extern int linked_child_update(char *), moby_compute_aligned_direction(char *, void *);
extern void moby_update_glow_pulse_timers(char *), turret_l02_aim_at_hero(char *), moby_set_random_spread_velocity(char *, void *), linked_effect_update(char *);
extern void moby_delay_group_except_nearest(struct L02NearObject *), moby_randomize_group_timers(struct L02GroupObject *), moby_teleport_to_new_pose(char *, void *, void *);
extern u8 *moby_find_group_in_state_13(int);
extern void DeleteMoby(void *), moby_set_state(u8 *, int, int), anim_start_blended(char *, int, int, int), SetDeathBits(char *, void *, int);
extern int flag_set_first_pending(u8 *), flag_set_second_pending(u8 *), math_random_int_below(int), math_random_int_range(int, int), FastDecTimer(short *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern int moby_dispatch_action_by_kind(void *, void *);
extern void part_queue_moby_for_glow(char *, int, void (*)(char *));
/* The retail wrapper forwards B50E0's GPR flags. */
extern int moby_l01_turn_toward_target(char *, char *), moby_start_effect_from_entry(int, float), moby_move_to_target_temp_limits(void *, void *, int, float, float, float), moby_check_target_point_from_offset(char *, void *);
extern float fast_arc_tan(float, float), FastDiffRots(float, float), fast_vec_dist(void *, void *), vec_distance_xy(void *, void *), math_fabs(float), FastVecDot(void *, void *), moby_get_anim_value(char *);
extern int CollLine(void *, void *, int, char *, void *), moby_is_in_special_class_range(char *), math_is_value_within_step(char *, float), IsPointInCuboid(void *, int), path_follow_nodes(char *, char *), coll_check_object_inside_polygon(u8 *);
extern int coll_test_hit_at_bone(float, float, float, void *, void *, int, int, int, int);
extern void moby_transform_joint_point(char *, int, char *), FastVecSub(void *, void *, void *), vec_scale_to_length(void *, void *, float), FastVecScale(void *, void *, float);
extern void *part_spawn_trail_effect_moby(void *, void *, void *, float, float, float, int, int, int);
/* Runs a ranged enemy's patrol, attack, group coordination and projectile states. */
/* Per-frame update of the ranged enemy (moby class 2501). */
void ranged_l02_enemy_update(Moby *self) {
    /* One frame area, two layouts: the aiming states and the case-21 hand-off. */
    union {
        struct { Vector muzzle, velocity, acceleration, transform[4]; } aim;
        struct { Vector frame[4], direction, origin; } relay;
    } work;
    RangedEnemyVars *state = self->pvars;
    char *path, *other;
    L02Collision *col;
    int flags;
    float angle, time, power;

    int choice, animation, collision, contact;
    if (linked_child_update(self)) { DeleteMoby(self); return; }
    switch (((u8 *)self)[0x95]) {
    case 0:
        if (flag_set_second_pending((u8 *)self)) moby_set_controller_speed_limits((u8 *)self, 0.0011111111380159855f, 0.050000004f, 0.0034906589426100254f, 0.41887909173965454f);
        if (state->unk_204 == 1) {
            if (state->unk_33C) { state->unk_33C = 0; moby_set_state((u8 *)self, 8, 2); }
            else moby_set_state((u8 *)self, 10, 2);
        } else if (state->unk_382) {
            moby_set_state((u8 *)self, 3, 1); state->unk_382 = 0; state->unk_374 = math_random_int_range(480, 600);
        }
        break;
    case 1:
        if (flag_set_second_pending((u8 *)self)) moby_set_controller_speed_limits((u8 *)self, 0.002222222276031971f, 0.10000001f, 0.0034906589426100254f, 0.41887909173965454f);
        if (state->unk_204 == 1) moby_set_state((u8 *)self, 10, 2);
        else if (!state->unk_374) {
            if (vec_distance_xy(self->position, (Vector *)g_hero.motion.pos) > 26) moby_set_state((u8 *)self, 1, 0);
            else state->unk_374 = 120;
        }
        break;
    case 2:
        if (flag_set_second_pending((u8 *)self)) {
            moby_delay_group_except_nearest((struct L02NearObject *)self);
            moby_set_controller_speed_limits((u8 *)self, 0.002222222276031971f, 0.10000001f, 0.0034906589426100254f, 0.41887909173965454f);
        }
        if (state->unk_204 != 1 && (((u8 *)self)[0x60] & 2) && ((u8 *)self)[0x20] != 11) {
            if (fast_vec_dist(self->position, state->target_340) > 4) moby_set_state((u8 *)self, 6, -1);
            else {
                switch (math_random_int_below(4)) {
                case 0: moby_set_state((u8 *)self, 3, 1); break;
                case 1: moby_set_state((u8 *)self, 4, 1); break;
                case 2: moby_set_state((u8 *)self, 5, 1); break;
                case 3: moby_set_state((u8 *)self, 7, 1); break;
                }
            }
            state->unk_374 = math_random_int_range(580, 600);
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(self, (char *)state + 0x50);
        if (flags & 1) {
            *(u16 *)(((char *)state->unk_370) + 0x34) |= 0x41; *(u16 *)(((char *)state->unk_370) + 0x34) &= 0xEFFF; *(int *)(((char *)state->unk_370) + 0x98) = 0;
            SetDeathBits(self, 0, 3); part_queue_moby_for_glow(self, 0, linked_effect_update); return;
        }
        if (flags & 2) {
            state->unk_33C = 0;
            if (state->unk_320 != -1) moby_set_state((u8 *)self, 18, 4);
            else if (state->unk_204 == 1) moby_set_state((u8 *)self, 10, 2);
            else { moby_set_state((u8 *)self, 3, 1); state->unk_374 = math_random_int_range(580, 600); }

        }
        break;
    case 4:
        if (flag_set_second_pending((u8 *)self)) {
            moby_set_controller_speed_limits((u8 *)self, 0.0033333334140479565f, 0.10000001f, 0.0034906589426100254f, 0.41887909173965454f); state->unk_134 = 0.25f;
        }
        break;
    }
    switch (((u8 *)self)[0x20]) {
    case 1:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43]) anim_start_blended(self, 0, 0, 20);
        if (!(((u8 *)self)[0x60] & 2)) break;
        if (!math_random_int_below(4)) { moby_set_state((u8 *)self, 5, -1); break; }
        else if (!state->unk_33C) { moby_set_state((u8 *)self, 2, -1); break; }
        break;
    case 2:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 5) anim_start_blended(self, 5, 0, 20); moby_set_random_spread_velocity(self, &state->unk_350);
        }
        if ((moby_l01_turn_toward_target(self, &state->unk_350) & 0x80) || self->state_time >= 181 || state->unk_180 >= 21) { moby_set_state((u8 *)self, 5, -1); break; }
        break;
    case 3:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != 9) anim_start_blended(self, 9, 0, 20);
        angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) > 0.26179942f) { moby_set_state((u8 *)self, 9, -1); break; }
        else if ((((u8 *)self)[0x60] & 2) && math_random_int_below(2)) {
            switch (math_random_int_below(3)) {
            case 0: moby_set_state((u8 *)self, 4, -1); break;
            case 1: moby_set_state((u8 *)self, 5, -1); break;
            case 2: moby_set_state((u8 *)self, 7, -1); break;
            }

        }
        break;
    case 4:
        if (flag_set_first_pending((u8 *)self)) {
            animation = moby_compute_aligned_direction(self, &state->unk_350) ? 18 : 17;
            if (self->flags & MOBY_MIRRORED) animation = animation == 17 ? 18 : 17;
            if (((u8 *)self)[0x43] != animation) anim_start_blended(self, animation, 0, 10);
        }
        angle = fast_arc_tan(state->unk_350 - self->position[0], state->unk_354 - self->position[1]);
        if ((moby_move_to_target_temp_limits(self, &state->unk_350, 16, angle, -1, -1) & 0x80) || self->state_time >= 121) { moby_set_state((u8 *)self, 3, -1); break; }
        break;
    case 5:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x95]) { if (((u8 *)self)[0x95] == 1 && ((u8 *)self)[0x43] != math_random_int_below(2) + 3) anim_start_blended(self, math_random_int_below(2) + 3, 0, 20); }
            else if (((u8 *)self)[0x43] != 1) anim_start_blended(self, 1, 0, 20);
        }
        if (((u8 *)self)[0x60] & 2) { if (((u8 *)self)[0x95]) { if (((u8 *)self)[0x95] == 1) { moby_set_state((u8 *)self, 3, -1); break; } } else { moby_set_state((u8 *)self, 1, -1); break; } }

        break;
    case 7:
        if (flag_set_first_pending((u8 *)self)) { animation = math_random_int_below(2) ? 20 : 21; if (((u8 *)self)[0x43] != animation) anim_start_blended(self, animation, 0, 15); }
        if (((u8 *)self)[0x60] & 2) { moby_set_state((u8 *)self, 3, -1); break; }
        break;
    case 6:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != 6) anim_start_blended(self, 6, 0, 15);
        if ((moby_l01_turn_toward_target(self, state->target_340) & 0x80) || self->state_time >= 241) { moby_set_state((u8 *)self, 3, -1); break; }
        break;
    case 9:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != 5) anim_start_blended(self, 5, 0, 10);
        angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
        moby_start_effect_from_entry((int)self, angle); turret_l02_aim_at_hero(self);
        angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) < 0.087266475f) {
            switch (((u8 *)self)[0x95]) {
            case 2: moby_set_state((u8 *)self, 10, -1); break;
            case 1: moby_set_state((u8 *)self, 3, -1); break;
            }

        }

        break;
    case 8:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != 2) anim_start_blended(self, 2, 0, 10);
        angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
        moby_start_effect_from_entry((int)self, angle); turret_l02_aim_at_hero(self); if (((u8 *)self)[0x60] & 2) { moby_set_state((u8 *)self, 10, -1); break; }
        break;
    case 10:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != 9) anim_start_blended(self, 9, 0, 20);
        turret_l02_aim_at_hero(self);
        angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) > 0.52359885f) { { moby_set_state((u8 *)self, 9, -1); break; } break; }
        if (!state->timer_378 && self->state_time > 15) {
            moby_transform_joint_to_world(state->unk_370, 0, (char *)&work.aim.muzzle);
            contact = CollLine(&work.aim.muzzle, (Vector *)g_hero.motion.near_ground_point, 16, self, 0);
            if (contact && g_collision_l02_result.hit && *(short *)(g_collision_l02_result.hit + 0xAA) == 0xC1B /* moby class 3099 */) { { moby_set_state((u8 *)self, 13, -1); break; } break; }
            if (contact && (col = &g_collision_l02_result)->hit != g_hero.moby && !state->unk_386) {
                if (!col->hit || (!moby_is_in_special_class_range(col->hit) && (!*(char **)(col->hit + 0x24) || *(short *)(*(char **)(col->hit + 0x24) + 0x46) != 22))) break;
            }
            { moby_set_state((u8 *)self, 11, -1); break; }
        } else {
            if (vec_distance_xy(self->position, (Vector *)g_hero.motion.pos) < 3 && math_fabs(self->position[2] - g_hero.motion.pos[2]) < 0.5f) { { moby_set_state((u8 *)self, 14, -1); break; } break; }
            if ((((u8 *)self)[0x60] & 2) && !math_random_int_below(2)) { moby_set_state((u8 *)self, 13, -1); break; }
        }
        break;
    case 13:
        if (flag_set_first_pending((u8 *)self)) {
            animation = moby_compute_aligned_direction(self, &state->unk_350) ? 18 : 17;
            if (self->flags & MOBY_MIRRORED) animation = animation == 17 ? 18 : 17;
            if (((u8 *)self)[0x43] != animation) anim_start_blended(self, animation, 0, 10);
        }
        angle = fast_arc_tan(state->unk_350 - self->position[0], state->unk_354 - self->position[1]);
        if ((moby_move_to_target_temp_limits(self, &state->unk_350, 16, angle, -1, -1) & 0x80) || self->state_time > 120 || state->unk_180 >= 21) { moby_set_state((u8 *)self, 10, -1); break; }
        break;
    case 11:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 10) anim_start_blended(self, 10, 0, 10);
            state->timer_380 = math_random_int_range(3, 5); moby_randomize_group_timers((struct L02GroupObject *)self);
            qcopy(state->unk_360,state->target_1F0); state->unk_360[2] += 0.5f;
        }
        turret_l02_aim_at_hero(self);
        if ((g_frame_l02_counter[0] & 15) == (((int)self >> 8) & 15))
 moby_randomize_group_timers((struct L02GroupObject *)self);
        if (math_is_value_within_step(self, 5)) {
            moby_transform_joint_to_world(state->unk_370, 0, (char *)&work.aim.muzzle);
            FastVecSub(&work.aim.velocity, state->unk_360, &work.aim.muzzle); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, 0.23333334922790527f);
            FastVecScale(&work.aim.acceleration, &work.aim.velocity, 0.25f);
            power = (float)(u8)((char *)state)[0x34];
            if (state->timer_380 >= 2)
                part_spawn_trail_effect_moby(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, 0.0055555556900799274f, 10, 30, 1);
            else
                part_spawn_trail_effect_moby(&work.aim.muzzle, &work.aim.acceleration, &work.aim.velocity, power, power, 0.0055555556900799274f, 30, 80, 1);
            break;
        }
        if (!(((u8 *)self)[0x60] & 2)) break;
        moby_transform_joint_to_world(state->unk_370, 0, (char *)&work.aim.muzzle);
        collision = CollLine(&work.aim.muzzle, (Vector *)g_hero.motion.near_ground_point, 0, self, 0);
        if (FastDecTimer((short *)&state->timer_380) || (collision && g_collision_l02_result.hit != g_hero.moby)) {
            state->timer_378 += 15; { if (!math_random_int_below(3)) moby_set_state((u8 *)self, 12, -1); else moby_set_state((u8 *)self, 13, -1); break; }
        } else {
            angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
            if (FastDiffRots(self->rot[2], angle) > 0.52359885f) { moby_set_state((u8 *)self, 9, -1); break; }
            else if (g_hero.state.control_mode == HERO_MODE_HURT && g_hero.damage_source_moby && g_hero.damage_source_moby->oclass == 0xB5A /* moby class 2906 */) { moby_set_state((u8 *)self, 12, -1); break; }
        }
        break;
    case 14:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != 13) anim_start_blended(self, 13, 0, 10);
        angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
        moby_start_effect_from_entry((int)self, angle); time = moby_get_anim_value(self);
        if (time >= 11 && time < 12.5f) coll_test_hit_at_bone(0.6f, (float)(u8)((char *)state)[0x35], 3.0f, self, (void *)3, 1, 0, 1, 0);
        if (((u8 *)self)[0x60] & 2) { moby_set_state((u8 *)self, 15, -1); break; }
        break;
    case 15:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != 11) anim_start_blended(self, 11, 10, 10);
        turret_l02_aim_at_hero(self); if (!(((u8 *)self)[0x60] & 2)) break;
        angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) > 0.52359885f) moby_set_state((u8 *)self, 9, -1); else moby_set_state((u8 *)self, 11, -1);
        break;
    case 12:
        if (flag_set_first_pending((u8 *)self)) {
            if (g_hero.state.control_mode == HERO_MODE_HURT) { if (((u8 *)self)[0x43] != 12) anim_start_blended(self, 12, 0, 20); }
            else if (((u8 *)self)[0x43] != 11) anim_start_blended(self, 11, 0, 20);
        }

        turret_l02_aim_at_hero(self); if (((u8 *)self)[0x60] & 2) { moby_set_state((u8 *)self, 10, -1); break; }
        break;
    case 16:
        if (!(state->unk_20 > 0)) {

            if (flag_set_first_pending((u8 *)self)) { state->timer_378 = math_random_int_range(10, 15); state->unk_384 = math_random_int_below(3) == 0; }
            if (state->unk_384 && FastDecTimer((short *)&state->timer_378)) {
                moby_transform_joint_point(state->unk_370, 0, (char *)work.aim.transform);
                vec_scale_to_length(&work.aim.muzzle, work.aim.transform, 0.23333334922790527f);
                FastVecSub(&work.aim.velocity, g_hero.motion.body_center, &work.aim.transform[3]); vec_scale_to_length(&work.aim.velocity, &work.aim.velocity, 1);
                if (FastVecDot(&work.aim.velocity, work.aim.transform) < 0.2f) {
                part_spawn_trail_effect_moby(&work.aim.transform[3], &work.aim.muzzle, &work.aim.muzzle, 1.0f, 0.0f, 1.0f, 30, 80, 1);
                    state->timer_378 = math_random_int_range(15, 30);
                }
            }
        }
        break;
    case 17:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43]) anim_start_blended(self, 0, 0, 20);
        if (IsPointInCuboid((Vector *)&g_hero.motion, state->cuboid_index_324) || state->unk_204 == 1) { moby_set_state((u8 *)self, 18, -1); break; }
        break;
    case 18:
        path = g_route_polygons[state->unk_320];
        if (flag_set_first_pending((u8 *)self)) { if (((u8 *)self)[0x43] != 6) anim_start_blended(self, 6, 0, 20); coll_check_object_inside_polygon((u8 *)self); }
        if (!(vec_distance_xy(self->position, path + *(int *)path * 16) < state->unk_134) && !path_follow_nodes(self, path)) break;

        if (((u8 *)self)[0x43] != 2) {
            angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
            if (FastDiffRots(self->rot[2], angle > 0.3490659f ? 1.0f : 0.0f) != 0 && ((u8 *)self)[0x43] != 2) anim_start_blended(self, 2, 5, 10);
        }
        moby_check_target_point_from_offset(self, state->target_1F0);
        angle = fast_arc_tan(state->target_1F0[0] - self->position[0], state->target_1F0[1] - self->position[1]);
        if (FastDiffRots(self->rot[2], angle) < 0.087266475f && (((u8 *)self)[0x43] != 2 || (((u8 *)self)[0x60] & 2))) {
            state->unk_320 = -1; qcopy(state->target_340,self->position);
            if (state->group != -1) moby_set_state((u8 *)self, 19, 4); else moby_set_state((u8 *)self, 1, 0);

        }
        break;
    case 22:
        if (flag_set_first_pending((u8 *)self)) { if (((u8 *)self)[0x43] != 6) anim_start_blended(self, 6, 0, 20); coll_check_object_inside_polygon((u8 *)self); }
        if (moby_l01_turn_toward_target(self, state->target_340) & 0x80) { moby_set_state((u8 *)self, 1, 0); qcopy(state->target_340,self->position); }
        break;
    case 19:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43]) anim_start_blended(self, 0, 0, 20);
        if (state->cuboid_index_32C == -1 || IsPointInCuboid((Vector *)&g_hero.motion, state->cuboid_index_32C) || state->unk_204 == 1) { moby_set_state((u8 *)self, 20, -1); break; }
        break;
    case 20:
        if (flag_set_first_pending((u8 *)self)) {
            if (((u8 *)self)[0x43] != 9) anim_start_blended(self, 9, 0, 20);
            if (state->unk_37C == 0) state->unk_37C = math_random_int_below(2) ? 0.3490659f : -0.3490659f;
            else state->unk_37C = -state->unk_37C;
        }
        state->unk_278 = state->unk_37C;
        if (self->state_time < 11) break;
        if (moby_find_group_in_state_13(state->group)) moby_set_state((u8 *)self, 21, -1); else moby_set_state((u8 *)self, 3, 1);
        break;
    case 21:
        if (flag_set_first_pending((u8 *)self) && ((u8 *)self)[0x43] != 10) anim_start_blended(self, 10, 0, 10);
        state->unk_278 = state->unk_37C;
        if (math_is_value_within_step(self, 5)) {
            if ((other = (char *)moby_find_group_in_state_13(state->group)) != 0) {
                moby_transform_joint_point(state->unk_370, 0, (char *)work.relay.frame);
                vec_scale_to_length(&work.relay.direction, work.relay.frame, 0.23333334922790527f);
                {
                    Quad q = *(Quad *)&work.relay.frame[3];
                    *(Quad *)&work.relay.origin = q;
                }
                moby_teleport_to_new_pose(other, &work.relay.origin, &work.relay.direction);
            }
        } else if (((u8 *)self)[0x60] & 2) moby_set_state((u8 *)self, 20, -1);

        break;
    }
    moby_update_glow_pulse_timers(self);
}
