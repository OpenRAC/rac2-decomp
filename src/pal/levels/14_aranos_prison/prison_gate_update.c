#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"

#include "structs/hero.h"
extern Vec4 g_zero_vector_l14 __attribute__((sda));
extern Moby *g_moby_l14_pool_gp SDATA(D_L14_001B259C);
extern char *g_moby_pool_start_l14 __attribute__((sda));
extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_test_point(void *, float, int, void *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern u8 g_saved_mission_flags[];
extern u8 g_saved_mission_flags[];
extern unsigned char *g_moby_group_lists_l14[];
typedef struct {
    int linked[4];
    int f10;
    int f14;
    int f18;
    int group;
} PrisonGateState;
typedef struct {
    char pad00[0x10];
    float pos[4];
    u8 mode;
    char pad21[3];
    int *next;
    char pad28[0xC];
    u16 flags;
    char pad36[0xD];
    u8 anim;
    char pad44[0x1C];
    u8 anim_flags;
    char pad61[7];
    PrisonGateState *state;
    char pad6C[0xC];
    int f78;
    char pad7C[0x19];
    u8 f95;
    char pad96[2];
    int f98;
    char pad9C[0x5C];
    float angle;
    char padFC[4];
} PrisonEntity;

/* Gate logic: opens when the player nears, is hit open by linked objects, and
   hands off to the next object when it slides clear. */
void prison_gate_update_pal(PrisonEntity *self)
{
    float work_vec[4] __attribute__((aligned(16)));
    float front[4] __attribute__((aligned(16)));
    float left[4] __attribute__((aligned(16)));
    float right[4] __attribute__((aligned(16)));
    /* Passed unwritten to the left/right additions below, as retail does; the matching code needs that. */
    float left_offset[4] __attribute__((aligned(16)));
    float right_offset[4] __attribute__((aligned(16)));
    PrisonGateState *state = self->state;
    int i;
    int list_entry;
    int group;
    PrisonEntity *other;
    char *base;

    if (self->mode == 0) {
        /* Mark the group's members busy. */
        if (g_moby_group_lists_l14[group = state->group] && moby_count_group_not_in_state(group, -1) >= 2) {
            unsigned short *list;

            list = (unsigned short *)g_moby_group_lists_l14[state->group];
            base = g_moby_pool_start_l14;
            do {
                list_entry = *list;
                other = (PrisonEntity *)(base + ((list_entry & 0x7FFF) << 8));
                other->flags |= 0x43;
            } while ((group = (short)*list++) >= 0);
        }

        if (vec_distance_xy(&self->pos, g_hero.motion.pos) < 6.0f && moby_is_switched_on(self) &&
            !IsPointInCuboid(g_hero.motion.pos, state->f14) &&
            !IsPointInCuboid(g_hero.motion.pos, state->f18)) {
            self->mode = 1;
            self->f78 = 0x24C102;
            if (self->anim != 1)
                anim_start_blended_pal(self, 1, 0, 0);
            self->f98 = 0;

            /* Release the group's members. */
            if (g_moby_group_lists_l14[group = state->group] && moby_count_group_not_in_state(group, -1) >= 2) {
                unsigned short *list;

                list = (unsigned short *)g_moby_group_lists_l14[state->group];
                base = g_moby_pool_start_l14;
                do {
                    list_entry = *list;
                    other = (PrisonEntity *)(base + ((list_entry & 0x7FFF) << 8));
                    other->flags &= 0xFFBC;
                } while ((group = (short)*list++) >= 0);
            }
        } else if (IsPointInCuboid(g_hero.motion.pos, state->f14)) {
            self->mode = 5;
        }

        for (i = 0; i < 4; i++) {
            int id = state->linked[i];

            if (id != -1) {
                other = (PrisonEntity *)&g_moby_l14_pool_gp[id];
                if (other->f95 || (s8)other->mode < 0) {
                    if (state->f10) {
                        self->mode = 2;
                        qcopy(work_vec, self->pos);
                        work_vec[2] += 1.0f;
                        PlayMobySound(2, 0, self);
                        SpawnExplosionEffects_pal(self, &g_zero_vector_l14, work_vec, 0.0f, 0.0f, 10, 3, 16,
                            4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 0, 9, -1, 0, 0x810001);
                        return;
                    }
                    self->mode = 1;
                    if (self->anim != 1)
                        anim_start_blended_pal(self, 1, 0, 0);
                    self->f98 = 0;
                }
            }
        }
    }

    if (self->mode == 1 && (self->anim_flags & MOBY_ANIM_ENDED)) {
        self->mode = 3;
        self->f78 = 0x224C1;
        if (self->anim != 2)
            anim_start_blended_pal(self, 2, 0, 0);
    }

    if (self->mode == 2) {
        work_vec[0] = FastCos(self->angle - 1.5707965f) * 0.36f;
        work_vec[1] = FastSin(self->angle - 1.5707965f) * 0.36f;
        work_vec[2] = 0;
        FastVecAdd(self->pos, self->pos, work_vec);
        qcopy(front, self->pos);
        qcopy(left, self->pos);
        qcopy(right, self->pos);
        front[2] += 0.75f;
        left[2] += 0.75f;
        right[2] += 0.75f;
        work_vec[0] = FastCos(self->angle) * 0.8f;
        work_vec[1] = FastSin(self->angle) * 0.8f;
        work_vec[2] = 0;
        work_vec[0] = FastCos(self->angle + 3.141593f) * 0.8f;
        work_vec[1] = FastSin(self->angle + 3.141593f) * 0.8f;
        work_vec[2] = 0;
        FastVecAdd(left, left, left_offset);
        FastVecAdd(right, right, right_offset);
        if (coll_test_point(front, 0.6f, 0, self) || coll_test_point(left, 0.68f, 0, self) || coll_test_point(right, 0.68f, 0, self)) {
            PlayMobySound(2, 0, self);
            SpawnExplosionEffects_pal(self, &g_zero_vector_l14, front, 0.0f, 0.0f, 10, 3, 16,
                4.0f, 2.0f, 9.0f, 1.0f, -1, 15.0f, 0, 9, -1, 0, 0x810001);
            DeleteMoby(self);
            return;
        }
    }

    if (self->mode == 3 && IsPointInCuboid(g_hero.motion.pos, state->f14)) {
        self->mode = 4;
        if (self->anim != 3)
            anim_start_blended_pal(self, 3, 0, 0);
    }

    if (self->mode == 4 && (self->anim_flags & MOBY_ANIM_ENDED)) {
        self->mode = 5;
        self->f98 = self->next[4];
        if (self->anim)
            anim_start_blended_pal(self, 0, 0, 0);
    }
}
