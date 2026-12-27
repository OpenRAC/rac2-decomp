#include "common.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/gs_packet.h"
#include "pvars/countdown_explosive.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/armed_enemy.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"


extern void sky_update_effects(void);

extern int g_current_map_index;

extern int g_vram_zbuffer_address;

extern char g_level_background_data[];

extern int g_sky_shell_heights_l02;

/* path_enemy_refresh_timer needs a $gp member and an absolute one; the measured
   92-of-96-byte candidate is recorded in nonmatching/levels/func_L02_003CB090.c
   (residue: branch-likely + which register gets the absolute address). */


extern CameraSystem g_camera_l02;

extern Cuboid *g_cuboids_l02;

extern float g_black_fade_l02 __attribute__((sda));

/* Runs the level's background update each frame: the sky when the game state is 2, the normal backdrop otherwise. */
void level_update_background(void) {
    gfx_resident_table_reset();
    g_sky_shell_heights_l02 = (int)g_level_background_data;

    if (g_current_map_index == LEVEL_MAKTAR_NEBULA)
        sky_update_effects();
    else
        gfx_update_all_view_transforms();
    gfx_link_packet_chain();
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    VU1_addGSregister(GS_REG_ZBUF, GS_ZBUF_24(g_vram_zbuffer_address));
}

/* Flags the actor's target when its record is on screen, and refreshes it afterwards. */
void grab_target_update_highlight(Moby *self) {
    CountdownExplosiveVars *state = self->pvars;
    float offset[4];

    if (state->is_lit == 0) {
        if (IsPointInCuboid(g_hero.motion.pos, state->cuboid_index) != 0) {
            FastVecSub(offset, g_camera_l02.pos,
                          (float *)g_cuboids_l02[state->cuboid_index].position);
            matrix_mul_vec3(offset, offset, (float *)g_cuboids_l02[state->cuboid_index].inverse[0]);
            if (offset[0] > 0.0f) {
                state->is_lit = 1;
                timer_start_countdown(1, 10.0f);
            }
        }
    } else {
        if (g_black_fade_l02 >= 1.0f) {
            hero_reset_position_and_direction(g_hero.motion.pos,
                              g_cuboids_l02[state->cuboid_index].rotation, 0, 1);
            g_hero.move_lock_timer = 10;
        }
    }
}

extern unsigned short *g_moby_group_lists_l02[];

extern Moby *g_moby_pool_start_l02;

/* Answers 1 when the object's group holds an armed 0x9CA entity (class byte 6, state word
   +0x2F6 == 1) that is not being freed (state byte 0xFE or 0xFD). */
int armed_enemy_has_partner_in_group(Moby *self) {
    unsigned short *groupList;
    unsigned short *entry;
    Moby *entity;

    if (self->group == MOBY_NO_GROUP)
        return 0;
    groupList = g_moby_group_lists_l02[self->group];
    if (groupList == 0)
        return 0;
    entry = groupList;
    do {
        entity = &g_moby_pool_start_l02[*entry & 0x7FFF];
        if (entity != 0 && entity->state != MOBY_FREE && entity->state != MOBY_DELETED && entity->oclass == MOBY_CLASS_MEGACORP_GLADIATOR &&
            entity->behavior == 6 && ((ArmedEnemyVars *)entity->pvars)->partner_state == 1)
            return 1;
    } while (*(short *)entry++ >= 0);
    return 0;
}

extern int g_moby_group_count_l02 __attribute__((sda));

extern int weapon_select_aim_target(char *, int, float, float, int, int);

extern int arena_take_enemy_quota(Moby *, short);


/* Pairs the actor with a partner: keeps the one it already has (state +0x2E0, mode +0x2F6),
   or picks the nearest free 0x9CA entity of its group and links the two.
   The early exit writes its own `+0x2F6 = 0` (jump2's cross-jumping merges it with the last
   one, which gives retail's `b` to that store); a `goto` to the shared store instead leaves
   `state` one reference short, and global.c then gives `self` the lower saved register. The
   two early stores are in the reverse of retail's order (the scheduler swaps them). */
void armed_enemy_find_partner(Moby *self) {
    ArmedEnemyVars *state = self->pvars;
    Moby *partner;
    unsigned short *entry;
    Moby *entity;
    Moby *nearestEntity;
    float nearestDist;

    if (self->state < 4) {
        state->partner_state = 0;
        state->partner = 0;
        return;
    }
    if (state->partner_state == 1) {
        state->unk_2FA =
            weapon_select_aim_target(self, state->aim_target, 100.0f, 100.0f, 0, 0);
        state->partner = state->aim.moby;
    } else if (arena_take_enemy_quota(self->parent, self->oclass) != MOBY_CLASS_RATCHET) {
        state->partner_state = 1;
        state->unk_2FA =
            weapon_select_aim_target(self, state->aim_target, 100.0f, 100.0f, 0, 0);
        state->partner = state->aim.moby;
    } else if (state->partner_state == 2 && state->partner != 0) {
        ArmedEnemyVars *partnerState;

        partner = state->partner;
        partnerState = partner->pvars;
        if (partner->state != MOBY_FREE) {
            if (partner->state != MOBY_DELETED) {
                if (partner->behavior != 0) {
                    if (partner->behavior != 1 && partnerState->partner_state == 2 &&
                        partnerState->partner == self) {
                        state->unk_2FA = 2;
                        partnerState->unk_2FA = 2;
                        return;
                    }
                }
            }
        }
        state->partner = 0;
        state->partner_state = 0;
    } else {
        nearestDist = 1000.0f;
        nearestEntity = 0;
        for (entry = g_moby_group_lists_l02[self->group];
             self->group != MOBY_NO_GROUP &&
             self->group <= g_moby_group_count_l02 && entry != 0 &&
             ((entry != 0 && (short)entry[-1] >= 0) ||
              entry == g_moby_group_lists_l02[self->group]);
             entry++) {
            entity = &g_moby_pool_start_l02[*entry & 0x7FFF];
            if (entity == 0)
                break;
            if (entity->state != MOBY_FREE) {
                if (entity->state != MOBY_DELETED && entity != (unsigned char *)self && entity->state >= 3 &&
                    entity->oclass == MOBY_CLASS_MEGACORP_GLADIATOR &&
                    ((ArmedEnemyVars *)entity->pvars)->partner_state == 0) {
                    if (vec_distance_xy(self->position, entity->position) < nearestDist) {
                        nearestEntity = entity;
                        nearestDist = vec_distance_xy(self->position, entity->position);
                    }
                }
            }
        }
        if (nearestEntity != 0) {
            ArmedEnemyVars *bestState;

            state->partner = nearestEntity;
            state->partner_state = 2;
            state->unk_2FA = 2;
            bestState = nearestEntity->pvars;
            bestState->partner_state = 2;
            bestState->partner = self;
            bestState->unk_2FA = 2;
        } else {
            state->partner_state = 0;
        }
    }
}
