#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/collision.h"
/* UpdateSteeredMoby: the update of a moby steered with the stick, by its state byte at +0x20.
 * State 0 copies the yaw at +0x18 to +0x44 and starts animation 1. State 1 turns and moves the
 * moby, probes the move with collision lines and slides along what they hit; on Circle it spawns
 * an explosion, damages the mobys in range and starts the timer at +0x40 (state 2). State 2 waits
 * for the timer, then calls cam_set_mode_state and SetHeroMoveState and deletes the moby, as state 1
 * does when the moby leaves the 2..1021 box. */
#include "pvars/steered.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "enums/item_id.h"

extern float g_hover_turn_rate_scale __attribute__((sda));
extern float g_hover_collision_radius __attribute__((sda));
extern int g_hover_state_flags __attribute__((sda));
extern float g_moby_probe_length __attribute__((sda));
extern float g_hover_vertical_smoothing __attribute__((sda));
extern float g_hover_adjust_length __attribute__((sda));
extern float g_hover_edge_length_a __attribute__((sda));
extern float g_hover_edge_length_b __attribute__((sda));
extern float g_hover_path_length __attribute__((sda));
extern float g_hover_offset_length __attribute__((sda));
extern float g_hover_shift_speed __attribute__((sda));
extern float g_hover_max_step_speed __attribute__((sda));
extern float g_hover_push_strength __attribute__((sda));
extern float g_hover_max_angle_degrees __attribute__((sda));
extern float g_debris_velocity_vector[] MACRO_ADDR;
extern WeaponRow g_weapon_table_l01[];
extern CollisionHit g_collision_hit_l01;
extern u8 g_nearby_mobys_l01[];
extern int g_underwater_l01;
extern void hero_get_clamped_stick_tilt(float *,float *);
extern void moby_move_with_collision(void *);
extern void gfx_draw_vehicle_beam(void *,void *);
extern int coll_process_hit(void *, float, int, void *, void *);
/* Runs a vehicle that the player steers with the stick. Pressing the fire button blows it up and hurts things nearby, then it disappears. */
void UpdateSteeredMoby(Moby *object)
{
    float previous[4], velocity[4], position[4];
    float horizontal, vertical;
    float maximum, speed, progress, sign, angle, half;
    SteeredVars *state = object->pvars;
    int collision, count;
    /* Arguments named for the callees' parameters. They are set before the switch and read
       in its cases, so gcse folds them; they bring the RTL count to the 536 insns (269 hash
       buckets) that give retail's spill-slot order at 0x1B8-0x1C8. */
    int lineFlags = 0;          /* CollLine flags */
    void *linePacket = 0;       /* CollLine result packet: none */
    int detonate = 0x20;        /* PAD_CIRCLE in the pressed mask */
    int sphereFlags = 0x10;     /* coll_process_hit flags */
    void *sphereHit = 0;        /* coll_process_hit result: none */
    int spared = 0;             /* moby_queue_knockback_for_nodes: no moby is left out */
    float *explosionAt = 0;     /* SpawnExplosionEffects position: the owner's */
    int sparks = 10, flashes = 3, smoke = 16;

    qcopy(previous, object->position);
    switch (object->state) {
    case 0:
        state->turn = state->lean;
        object->state = 1;
        if (object->next_seq != 1) anim_start_blended(object,1,0,10);
        break;
    case 1:
        /* The vectors' block closes inside the matrices' block, so both sets of slots are freed
           and merged; the displacement block below then reuses them from the rotation matrix
           on (retail: displacement 0x50, inverse 0x60, center 0xA0). */
        {
            float rotation[16], basis[4][4], matrix[16];
            {
                float start[4], angles[4], finish[4], shift[4], offset[4], hit[4], normal[4], force[4], adjustment[4], edge[4];

                hero_get_clamped_stick_tilt(&horizontal,&vertical);
                state->lean = state->turn = FastAddRotations(state->turn,g_hover_turn_rate_scale*(horizontal*DEG_PER_SEC(1)));
                maximum = (&g_weapon_table_l01[g_item_slot_to_record[ITEM_SPIDERBOT_GLOVE]])->shot_speed*PER_SEC(1);
                state->speed += (vertical*maximum-state->speed)*g_hover_vertical_smoothing;
                speed = state->speed/maximum;
                object->anim_speed = speed+speed+horizontal;
                vec_scale_to_length(velocity,g_debris_velocity_vector,state->speed);
                matrix_mul_vec3(velocity,velocity,object->rot_rows);
                velocity[2] += state->fall_speed;
                FastVecAdd(position,object->position,velocity);
                qcopy(object->position, position);
                moby_move_with_collision(object);
                if (state->speed < 0.0f) state->speed = -FastVecLength(velocity);
                else state->speed = FastVecLength(velocity);
                gfx_draw_vehicle_beam(object,state);
                *(VecQuad *)angles = 0;
                angles[2] = g_hover_turn_rate_scale*(horizontal*DEG_PER_SEC(1));
                vec_copy(start, angles);
                qzero_nc(rotation);
                qzero_nc(basis[0]);
                qzero_nc(matrix);
                euler_to_matrix(rotation,start);
                progress = 0.0f;
                collision = 0;
                while (progress <= g_hover_path_length && !collision) {
                    sign = vertical < 0.0f ? -1.0f : 1.0f;
                    vec_scale_to_length(angles,object->rot_rows[2],g_moby_probe_length);
                    FastVecAdd(angles,angles,object->position);
                    vec_scale_to_length(shift,object->rot_rows,g_hover_shift_speed*progress*sign);
                    FastVecAdd(angles,angles,shift);
                    vec_scale_to_length(offset,object->rot_rows[2],g_hover_offset_length);
                    FastVecSub(finish,object->position,offset);
                    FastVecScale(normal,velocity,math_fabs(vertical));
                    half = g_hover_path_length*0.5f;
                    FastVecScale(shift,normal,(g_hover_push_strength*(half-progress))/half);
                    FastVecAdd(finish,finish,shift);
                    collision = CollLine(angles,finish,lineFlags,object,linePacket);
                    progress += 1.0f;
                }
                if (collision) {
                    qcopy(hit, ((unsigned char *)g_collision_hit_l01.point.i));
                    vec_scale_to_length(normal,object->rot_rows[2],1.0f);
                    vec_scale_to_length(force,(unsigned char *)g_collision_hit_l01.normal.i,1.0f);
                    angle = (PI / 2)-FastArcSin(FastVecDot(normal,force));
                    if (g_hover_max_angle_degrees*DEG(1) < angle) {
                        qcopy(object->position, previous);
                    } else {
                        vec_scale_to_length(adjustment,(unsigned char *)g_collision_hit_l01.normal.i,g_hover_adjust_length);
                        vec_scale_to_length(angles,object->rot_rows[2],g_moby_probe_length);
                        FastVecSub(finish,object->position,angles);
                        FastVecAdd(angles,angles,object->position);
                        if (CollLine(angles,finish,lineFlags,object,linePacket)) {
                            vec_scale_to_length(edge,(unsigned char *)g_collision_hit_l01.normal.i,g_hover_edge_length_a);
                            FastVecAdd(adjustment,adjustment,edge);
                        }
                        vec_scale_to_length(edge,object->rot_rows[2],g_hover_edge_length_b);
                        FastVecAdd(adjustment,adjustment,edge);
                        copy_matrix_rotation(basis[0],object->rot_rows);
                        vec_scale_to_length(basis[2],adjustment,-1.0f);
                        FastVecCross(basis[1],basis[2],basis[0]);
                        FastVecCross(basis[0],basis[1],basis[2]);
                        multiply_matrix(matrix,basis[0],rotation);
                        mat_get_euler_angles(matrix,object->rot);
                        FastVecSub(edge,hit,object->position);
                        vec_scale_to_length(edge,edge,
                            g_hover_max_step_speed*PER_SEC(1) < FastVecLength(edge)
                            ? g_hover_max_step_speed*PER_SEC(1) : FastVecLength(edge));
                        FastVecAdd(object->position,object->position,edge);
                        state->fall_speed = 0.0f;
                    }
                } else {
                    qcopy(object->position, previous);
                    copy_matrix_rotation(basis[0],object->rot_rows);
                    copy_matrix3x4(object->rot_rows,matrix);
                    multiply_matrix(matrix,basis[0],rotation);
                    copy_matrix3x4(object->rot_rows,matrix);
                }
            }
        }
        moby_move_with_collision(object);
        {
            float displacement[4], inverse[16], center[4];

            matrix_from_basis_rows(inverse,object->rot_rows);
            FastVecSub(displacement,object->position,previous);
            transform_vector(displacement,displacement,inverse);
            clamp_vec_length_xy(displacement,displacement,math_fabs(state->speed));
            matrix_mul_vec3(displacement,displacement,object->rot_rows);
            FastVecAdd(object->position,previous,displacement);
            if (g_pad_state.pressed & detonate) {
                SpawnExplosionEffects(object,velocity,explosionAt,0.0f,0.0f,sparks,flashes,smoke,4.0f,2.0f,0.0f,1.0f,1,20.0f,1,1,-1,0,0x810001);
                count = coll_process_hit(object->position, g_hover_collision_radius, sphereFlags, object, sphereHit);
                vec_copy(center, object->position);
                moby_queue_knockback_for_nodes(object,center,g_nearby_mobys_l01,count,spared,0x830000,3,2,(&g_weapon_table_l01[g_item_slot_to_record[ITEM_SPIDERBOT_GLOVE]])->damage,1.0f,1.0f);
                state->timer = g_hover_state_flags;
                object->collision = 0;
                object->flags = (object->flags | (MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
                g_underwater_l01 = 0;
                object->state = 2;
            }
        }
        if (object->position[0]<2.0f || object->position[0]>1021.0f || object->position[1]<2.0f || object->position[1]>1021.0f || object->position[2]<2.0f || object->position[2]>1021.0f) {
            DeleteMoby(object);
            return;
        }
        break;
    case 2:
        if (fast_dec_word_timer(&state->timer)) {
            cam_set_mode_state(0);
            SetHeroMoveState(0,1);
            DeleteMoby(object);
            return;
        }
        break;
    }
    part_queue_ground_shadow(object,g_moby_probe_length);
}
