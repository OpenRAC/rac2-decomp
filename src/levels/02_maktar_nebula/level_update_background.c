#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/armed_enemy.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GrabTargetVars {
    /* 0x00 */ u8 pad_00[0xC4];
    /* 0xC4 */ s32 cuboid_index;
    /* 0xC8 */ u8 pad_C8[0x14];
    /* 0xDC */ s32 unk_DC;
} GrabTargetVars;

extern void gfx_resident_table_reset(void);

extern void gfx_update_all_view_transforms(void);

extern void gfx_link_packet_chain(void);

extern void VU1_addGSregister(unsigned int, unsigned long);

extern void sky_update_effects(void);

extern int g_current_map_index;

extern int g_vram_zbuffer_address;

extern char g_level_background_data[];

extern int g_level_background_ptr;

/* func_L02_003CB090 needs a $gp member and an absolute one; the measured
   92-of-96-byte candidate is recorded in nonmatching/levels/func_L02_003CB090.c
   (residue: branch-likely + which register gets the absolute address). */

extern int IsPointInCuboid(void *point, int index);

extern void FastVecSub(float *out, const float *a, const float *b);

extern void matrix_mul_vec3(float *out, const float *a, const float *b);

extern void timer_start_countdown(int a0, float a1);

extern void hero_reset_position_and_direction(int a0, int a1, int a2, int a3);


extern char g_camera_l02_position[];

extern char *g_matrix_l02_record_table;

extern float g_grab_highlight_level __attribute__((sda));


/* Runs the level's background update each frame: the sky when the game state is 2, the normal backdrop otherwise. */
void level_update_background(void) {
    gfx_resident_table_reset();
    g_level_background_ptr = (int)g_level_background_data;

    if (g_current_map_index == 2)
        sky_update_effects();
    else
        gfx_update_all_view_transforms();
    gfx_link_packet_chain();
    VU1_addGSregister(0x47, 0x5360B);
    VU1_addGSregister(0x4E, 0x01000000 | (g_vram_zbuffer_address >> 13));
}

/* Flags the actor's target when its record is on screen, and refreshes it afterwards. */
void grab_target_update_highlight(Moby *self) {
    GrabTargetVars *state = self->pvars;
    float offset[4];

    if (state->unk_DC == 0) {
        if (IsPointInCuboid(&g_hero.motion, state->cuboid_index) != 0) {
            FastVecSub(offset, (float *)g_camera_l02_position,
                          (float *)(g_matrix_l02_record_table + (state->cuboid_index << 7) + 0x30));
            matrix_mul_vec3(offset, offset, (float *)(g_matrix_l02_record_table + (state->cuboid_index << 7) + 0x40));
            if (offset[0] > 0.0f) {
                state->unk_DC = 1;
                timer_start_countdown(1, 10.0f);
            }
        }
    } else {
        if (g_grab_highlight_level >= 1.0f) {
            hero_reset_position_and_direction((int)&g_hero.motion,
                              (int)(g_matrix_l02_record_table + (state->cuboid_index << 7) + 0x70), 0, 1);
            g_hero.move_lock_timer = 10;
        }
    }
}

extern unsigned short *g_entity_group_lists[];

extern unsigned char *g_moby_l02_pool;

/* Answers 1 when the object's group holds an armed 0x9CA entity (class byte 6, state word
   +0x2F6 == 1) that is not being freed (state byte 0xFE or 0xFD). */
int armed_enemy_has_partner_in_group(Moby *self) {
    unsigned short *groupList;
    unsigned short *entry;
    Moby *entity;

    if (self->group == MOBY_NO_GROUP)
        return 0;
    groupList = g_entity_group_lists[self->group];
    if (groupList == 0)
        return 0;
    entry = groupList;
    do {
        entity = g_moby_l02_pool + ((*entry & 0x7FFF) << 8);
        if (entity != 0 && entity->state != MOBY_FREE && entity->state != MOBY_DELETED && entity->oclass == 0x9CA /* moby class 2506 */ &&
            entity->behavior == 6 && *(short *)(entity->pvars + 0x2F6) == 1)
            return 1;
    } while (*(short *)entry++ >= 0);
    return 0;
}

extern int g_group_max_index __attribute__((sda));

extern int weapon_select_aim_target(char *, int, float, float, int, int);

extern int arena_take_enemy_quota(int, short);

extern float vec_distance_xy(void *, void *);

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
    unsigned char *nearestEntity;
    float nearestDist;

    if (self->state < 4) {
        state->unk_2F6 = 0;
        *(int *)&state->partner = 0;
        return;
    }
    if (state->unk_2F6 == 1) {
        state->unk_2FA =
            weapon_select_aim_target(self, state->unk_2F0, 100.0f, 100.0f, 0, 0);
        *(int *)&state->partner = state->unk_200;
    } else if (arena_take_enemy_quota((int)self->parent, self->oclass) != 0) {
        state->unk_2F6 = 1;
        state->unk_2FA =
            weapon_select_aim_target(self, state->unk_2F0, 100.0f, 100.0f, 0, 0);
        *(int *)&state->partner = state->unk_200;
    } else if (state->unk_2F6 == 2 && state->partner != 0) {
        char *partnerState;

        partner = state->partner;
        partnerState = partner->pvars;
        if (partner->state != MOBY_FREE) {
            if (partner->state != MOBY_DELETED) {
                if (partner->behavior != 0) {
                    if (partner->behavior != 1 && *(short *)(partnerState + 0x2F6) == 2 &&
                        *(char **)(partnerState + 0x2E0) == self) {
                        state->unk_2FA = 2;
                        *(short *)(partnerState + 0x2FA) = 2;
                        return;
                    }
                }
            }
        }
        *(int *)&state->partner = 0;
        state->unk_2F6 = 0;
    } else {
        nearestDist = 1000.0f;
        nearestEntity = 0;
        for (entry = g_entity_group_lists[self->group];
             self->group != MOBY_NO_GROUP &&
             self->group <= g_group_max_index && entry != 0 &&
             ((entry != 0 && (short)entry[-1] >= 0) ||
              entry == g_entity_group_lists[self->group]);
             entry++) {
            entity = g_moby_l02_pool + ((*entry & 0x7FFF) << 8);
            if (entity == 0)
                break;
            if (entity->state != MOBY_FREE) {
                if (entity->state != MOBY_DELETED && entity != (unsigned char *)self && entity->state >= 3 &&
                    entity->oclass == 0x9CA /* moby class 2506 */ &&
                    *(short *)(entity->pvars + 0x2F6) == 0) {
                    if (vec_distance_xy(self->position, entity->position) < nearestDist) {
                        nearestEntity = entity;
                        nearestDist = vec_distance_xy(self->position, entity->position);
                    }
                }
            }
        }
        if (nearestEntity != 0) {
            char *bestState;

            state->partner = nearestEntity;
            state->unk_2F6 = 2;
            state->unk_2FA = 2;
            bestState = *(char **)(nearestEntity + 0x68);
            *(short *)(bestState + 0x2F6) = 2;
            *(char **)(bestState + 0x2E0) = self;
            *(short *)(bestState + 0x2FA) = 2;
        } else {
            state->unk_2F6 = 0;
        }
    }
}
