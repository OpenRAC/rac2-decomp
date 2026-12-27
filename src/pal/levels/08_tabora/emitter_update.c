#include "common.h"
#include "structs/impact.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"

#include "pvars/emitter.h"
#include "pvars/emitter_alt.h"
#include "pvars/emitter_burst.h"
#include "structs/moby.h"

extern Moby *g_moby_pool_start_l08 __attribute__((sda));
extern f32 g_frame_time_scale_l08 __attribute__((sda));
extern s32 g_active_emitter_count __attribute__((sda));
extern Vec4 g_zero_vector_l08 MACRO_ADDR;
extern void part_spawn_masked_debris_pal(char *moby, f32 f12, f32 f13, s32 a1, char *a2,
                        f32 f14, f32 f15, s32 a3);
extern void part_spawn_scaled_bolts_pal(char *moby, s32 a1, f32 f12);

/* Waits for the player, then fires its burst of particles and counts itself in the level counter
   until its timer runs out (PAL version). */
void emitter_update_pal(Moby *spawner) {
    EmitterVars *vars = spawner->pvars;
    u8 state = spawner->state;
    Impact *hit;
    s32 target_id;
    u8 child_state;

    switch (state) {
    case 0:
        moby_set_state(spawner, 1, -1);
        return;
    case 1:
        hit = moby_get_hit((s32)spawner, 0x04010000, 0);
        if (hit != 0 && vars->unbreakable == 0) {
            moby_set_state(spawner, 2, -1);
            return;
        }
        spawner->hit_slot = MOBY_NO_HIT;
        target_id = vars->child_index;
        if (target_id > 0) {
            Moby *child = &g_moby_pool_start_l08[target_id];

            if (child == 0) {
                return;
            }
            child_state = child->state;
            if (child_state == MOBY_FREE || (child_state == MOBY_DELETED || child_state == 3)) {
                moby_set_state(spawner, 2, -1);
            }
        }
        return;
    case 2:
        if (spawner->in_view != 0 && g_frame_time_scale_l08 < 0.9f &&
            g_active_emitter_count < 10) {
            part_spawn_masked_debris_pal(spawner, 3.0f, 6.0f, 15, &g_zero_vector_l08, 3.0f, 6.0f, 0xFF);
        } else {
            part_spawn_masked_debris_pal(spawner, 3.0f, 6.0f, 9, &g_zero_vector_l08, 3.0f, 6.0f, 0xFF);
        }
        part_spawn_scaled_bolts_pal(spawner, 1, 0.0f);
        PlayMobySound(0, 0, spawner);
        moby_set_state(spawner, 3, -1);
        return;
    case 3:
        if (flag_set_first_pending(spawner) != 0) {
            s32 count;
            spawner->in_view = 0;
            count = g_active_emitter_count;
            spawner->flags |= MOBY_HIDDEN;
            spawner->collision = 0;
            g_active_emitter_count = count + 1;
            vars->timer = 0x64;
        }
        if (fast_dec_word_timer(&vars->timer) != 0) {
            g_active_emitter_count = g_active_emitter_count - 1;
            DeleteMoby(spawner);
        }
        return;
    }
}

extern void SpawnExplosionEffects_pal(char *,float,float,float,float,float,float,float,char *,void *,int,int,int,int,int,int,int,int,int);

/* Waits for the player, then fires its burst of particles and counts itself in the level counter
   until its timer runs out (PAL version). */
void emitter_burst_update_pal(Moby *spawner) {
    EmitterBurstVars *vars = spawner->pvars;
    u8 state = spawner->state;
    Impact *hit;
    s32 target_id;
    u8 child_state;

    switch (state) {
    case 0:
        g_active_emitter_count = 0;
        moby_set_state(spawner, 1, -1);
        return;
    case 1:
        hit = moby_get_hit((s32)spawner, 0x04010000, 0);
        if (hit != 0 && vars->unbreakable == 0) {
            moby_set_state(spawner, 2, -1);
            return;
        }
        spawner->hit_slot = MOBY_NO_HIT;
        target_id = vars->child_index;
        if (target_id > 0) {
            Moby *child = &g_moby_pool_start_l08[target_id];

            if (child == 0) {
                return;
            }
            child_state = child->state;
            if (child_state == MOBY_FREE || (child_state == MOBY_DELETED || child_state == 3)) {
                moby_set_state(spawner, 2, -1);
            }
        }
        return;
    case 2:
        { float v[4];
        vec_local_offset_to_world(spawner,v,0.0f,0.0f,3.0f);
        if (spawner->in_view != 0 && g_frame_time_scale_l08 < 0.9f &&
            g_active_emitter_count < 10) {
            SpawnExplosionEffects_pal(spawner,0.0f,0.0f,1.0f,0.5f,9.0f,spawner->scale*1.3f,15.0f,
                         &g_zero_vector_l08,v,10,3,16,-1,0,1,-1,0,0);
            part_spawn_masked_debris_pal(spawner, 3.0f, 6.0f, 15, &g_zero_vector_l08, 3.0f, 6.0f, 0xFF);
        } else {
            part_spawn_masked_debris_pal(spawner, 3.0f, 6.0f, 1, &g_zero_vector_l08, 3.0f, 6.0f, 0xFF);
        }
        part_spawn_scaled_bolts_pal(spawner, 1, 0.0f);
        PlayMobySound(0, 0, spawner);
        moby_set_state(spawner, 3, -1);
        return; }
    case 3:
        if (flag_set_first_pending(spawner) != 0) {
            s32 count;
            spawner->in_view = 0;
            count = g_active_emitter_count;
            spawner->flags |= MOBY_HIDDEN;
            spawner->collision = 0;
            g_active_emitter_count = count + 1;
            vars->timer = 0x64;
        }
        if (fast_dec_word_timer(&vars->timer) != 0) {
            g_active_emitter_count = g_active_emitter_count - 1;
            DeleteMoby(spawner);
        }
        return;
    }
}

/* Waits for the player, then fires its burst of particles and counts itself in the level counter
   until its timer runs out (PAL version). */
void emitter_alt_update_pal(Moby *spawner) {
    EmitterAltVars *vars = spawner->pvars;
    u8 state = spawner->state;
    Impact *hit;
    s32 target_id;
    u8 child_state;

    switch (state) {
    case 0:
        moby_set_state(spawner, 1, -1);
        return;
    case 1:
        hit = moby_get_hit((s32)spawner, 0x04010000, 0);
        if (hit != 0 && vars->unbreakable == 0) {
            moby_set_state(spawner, 2, -1);
            return;
        }
        spawner->hit_slot = MOBY_NO_HIT;
        target_id = vars->child_index;
        if (target_id > 0) {
            Moby *child = &g_moby_pool_start_l08[target_id];

            if (child == 0) {
                return;
            }
            child_state = child->state;
            if (child_state == MOBY_FREE || (child_state == MOBY_DELETED || child_state == 3)) {
                moby_set_state(spawner, 2, -1);
            }
        }
        return;
    case 2:
        if (spawner->in_view != 0 && g_frame_time_scale_l08 < 0.9f &&
            g_active_emitter_count < 10) {
            part_spawn_masked_debris_pal(spawner, 3.0f, 6.0f, 15, &g_zero_vector_l08, 3.0f, 6.0f, 0xFF);
        } else {
            part_spawn_masked_debris_pal(spawner, 3.0f, 6.0f, 1, &g_zero_vector_l08, 3.0f, 6.0f, 0xFF);
        }
        part_spawn_scaled_bolts_pal(spawner, 1, 0.0f);
        PlayMobySound(0, 0, spawner);
        moby_set_state(spawner, 3, -1);
        return;
    case 3:
        if (flag_set_first_pending(spawner) != 0) {
            s32 count;
            spawner->in_view = 0;
            count = g_active_emitter_count;
            spawner->flags |= MOBY_HIDDEN;
            spawner->collision = 0;
            g_active_emitter_count = count + 1;
            vars->timer = 0x64;
        }
        if (fast_dec_word_timer(&vars->timer) != 0) {
            g_active_emitter_count = g_active_emitter_count - 1;
            DeleteMoby(spawner);
        }
        return;
    }
}
