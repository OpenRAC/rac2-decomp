#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

#include "structs/hero.h"
typedef struct {
    char pad00[0x50];
    char f50[0x40];              
    float velocity[4];           
    Moby *above;                 
    Moby *below;                 
    char padA8[4];
    int flags;                   
    float height;                
    int frame;                   
    char padB8[0xD0 - 0xB8];
    float attachOffset[4];       
    float attachRotation[4];     
    void *attachment;            
    float lift;                  
} CrateVars;
typedef struct {
    char pad00[0x3C];
    int flags;                   
} AttachmentInfo;
typedef struct {
    char pad00[0x20];
    float point[4];              
} Collision;
extern int g_game_time __attribute__((sda));
extern Collision g_collision_hit;
extern int moby_is_in_special_class_range(Moby *moby);
extern void DestroyCrate(Moby *moby, int, int);
extern void crate_drop_loot_us2(Moby *moby);
extern void moby_ride_from_poses(void *, void *movement, void *previous_rotation, void *rotation);
extern AttachmentInfo *moby_get_ride(void *attachment);
extern int CollLine(void *start, void *end, int, void *moby, int);

/* Adapted from RAC1 update_crate_stack_motion (GPL-3.0).
 * Moves a stack of crates once a frame, from the bottom crate up: breaks a crate the hero
 * touches from below, then lets each one ride what it is attached to, or fall until it lands
 * on the ground or on the crate below. */
void UpdateCrateStackMotion_us2(Moby *moby)
{
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    float hit[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float attach_position[4] __attribute__((aligned(16)));
    float previous_position[4] __attribute__((aligned(16)));
    float previous_rotation[4] __attribute__((aligned(16)));
    float movement[4] __attribute__((aligned(16)));
    CrateVars *vars;
    Moby *bottom;
    Moby *next;
    Moby *below;
    int landed;

    if (moby->state == 0)
        return;
    vars = moby->pvars;
    if (vars->frame == g_game_time)
        return;

    next = moby;
    do {
        bottom = next;
        next = ((CrateVars *)bottom->pvars)->below;
    } while (next != 0);

    next = bottom;
    do {
        moby = next;
        vars = moby->pvars;
        next = vars->above;
        if (!(vars->flags & 4))
            vars->flags &= ~0x10;
        vars->flags &= ~4;
        if (!moby_is_in_special_class_range(moby) || (vars->flags & 2))
            return;
        vars->frame = g_game_time;
        if (moby->state != 0) {
            /* A crate the hero touches from below breaks and drops its loot. */
            FastVecSub(delta, (g_hero.motion.pos), moby->position);
            matrix_mul_vec3(delta, delta, moby->rot_rows);
            if (math_fabs(delta[0]) < 0.55f && math_fabs(delta[1]) < 0.55f &&
                delta[2] < 0.0f && delta[2] > -(g_hero.capsule_top + g_hero.capsule_radius) &&
                (moby->state == 1 || moby->state == 5)) {
                DestroyCrate(moby, moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE, 0);
                crate_drop_loot_us2(moby);
            }

            {
                float fall = vars->velocity[2] - 0.0027222224f;

                fall = fall < -0.3f ? -0.3f : fall;
                fall = fall > 0.3f ? 0.3f : fall;
                vars->velocity[2] = fall;
            }

            if (vars->attachment != 0) {
                /* Ride the attachment, the lift easing towards its target. */
                if (vars->below == 0) {
                    vars->velocity[3] -= 0.0027777778f;
                    if (ApproachValue(&vars->lift, 0.0f, math_fabs(vars->velocity[3])) == 0.0f)
                        vars->velocity[3] = 0.0f;
                } else {
                    float target;

                    vars->velocity[3] -= 0.0027777778f;
                    target = ((CrateVars *)vars->below->pvars)->lift + 1.0f;
                    if (ApproachValue(&vars->lift, target,
                                      math_fabs(vars->velocity[3])) == 0.0f)
                        vars->velocity[3] = 0.0f;
                }
                qcopy(attach_position, vars->attachOffset);
                attach_position[2] += vars->lift;
                if (moby != 0)
                    moby->occlusion = 0x7F80;
                qcopy(previous_position, moby->position);
                qcopy(previous_rotation, moby->rot);
                coll_apply_push_to_object(moby, vars->attachment, attach_position, vars->attachRotation,
                              moby->position, moby->rot);
                if (moby_get_ride(vars->attachment)->flags & 4) {
                    qcopy(vars->attachOffset, attach_position);
                    vars->attachOffset[2] -= vars->lift;
                }
                FastVecSub(movement, moby->position, previous_position);
                movement[3] = vars->velocity[3];
                qcopy(vars->velocity, movement);
                moby_ride_from_poses(vars->f50, vars->velocity, previous_rotation, moby->rot);
            } else {
                /* Fall until the line down from the crate hits the ground, or onto the crate
                 * below. */
                if (vars->below == 0) {
                    qcopy(start, moby->position);
                    qcopy(end, moby->position);
                    start[2] += vars->height * 0.75f;
                    end[2] += vars->velocity[2];
                    landed = CollLine(start, end, 2, 0, 0);
                    qcopy(hit, g_collision_hit.point);
                } else {
                    qcopy(hit, vars->below->position);
                    hit[2] += 1.0f;
                    landed = 0;
                    if (moby->position[2] + vars->velocity[2] < hit[2])
                        landed = 1;
                }
                if (landed) {
                    /* A fast landing sets off a class 0x1F9 crate in state 1: this one, or the
                     * one below. */
                    if ((vars->flags & 0x20) && FastVecLength(vars->velocity) > 0.008333334f) {
                        if (moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE && moby->state == 1) {
                            moby->command = 0;
                            moby->state = 5;
                        } else {
                            below = vars->below;
                            if (below != 0 && below->oclass == MOBY_CLASS_EXPLOSIVE_CRATE && below->state == 1) {
                                below->state = 5;
                                vars->below->command = 0;
                            }
                        }
                    }
                    moby->position[2] = hit[2];
                    vars->velocity[2] = 0.0f;
                } else {
                    vars->flags |= 4;
                    FastVecAdd(moby->position, moby->position, vars->velocity);
                }
            }
        }
    } while (next != 0);
}
