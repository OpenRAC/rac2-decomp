#include "names.h"
/* Second spawner state machine: waits for the player, then emits while its target is alive and
   the level counter (D_L08_001B3AA0) is below 10. */

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EmitterBurstVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 child_index;
    /* 0x08 */ s32 timer;
} EmitterBurstVars;

extern s32 g_moby_array __attribute__((sda));
extern f32 g_emitter_spawn_fraction __attribute__((sda));
extern s32 g_active_emitter_count __attribute__((sda));
extern char g_str_effect_name[] MACRO_ADDR;
extern char *moby_get_hit(s32 a, s32 b, s32 c);
extern void moby_set_state(char *a0, s32 a1, s32 a2);
extern void part_spawn_masked_debris(char *a0, f32 f12, f32 f13, s32 a1, char *a2,
                        f32 f14, f32 f15, s32 a3);
extern void part_spawn_scaled_bolts(char *a0, s32 a1, f32 f12);
extern int PlayMobySound(s32 a0, s32 a1, char *a2);
extern s32 flag_set_first_pending(char *a0);
extern s32 fast_dec_word_timer(char *a0);
extern void DeleteMoby(char *a0);

extern void vec_local_offset_to_world(char *,void *,float,float,float);
extern void SpawnExplosionEffects(char *,float,float,float,float,float,float,float,char *,void *,int,int,int,int,int,int,int,int,int);
/* Waits for the player, then fires its burst of particles and counts itself in the level counter
   until its timer runs out. */
void emitter_burst_update(Moby *spawner) {
    EmitterBurstVars *vars = spawner->pvars;
    u8 state = spawner->state;
    char *hit;
    s32 child_index;
    u8 child_state;

    switch (state) {
    case 0:
        g_active_emitter_count = 0;
        moby_set_state(spawner, 1, -1);
        return;
    case 1:
        hit = moby_get_hit((s32)spawner, 0x04010000, 0);
        if (hit != 0 && *(s32 *)vars == 0) {
            moby_set_state(spawner, 2, -1);
            return;
        }
        spawner->hit_slot = MOBY_NO_HIT;
        child_index = vars->child_index;
        if (child_index > 0) {
            char *child = (char *)(g_moby_array + (child_index << 8));

            if (child == 0) {
                return;
            }
            child_state = *(u8 *)(child + 0x20);
            if (child_state == 0xFE || (child_state == 0xFD || child_state == 3)) {
                moby_set_state(spawner, 2, -1);
            }
        }
        return;
    case 2:
        { float v[4];
        vec_local_offset_to_world(spawner,v,0.0f,0.0f,3.0f);
        if (spawner->in_view != 0 && g_emitter_spawn_fraction < 0.9f &&
            g_active_emitter_count < 10) {
            SpawnExplosionEffects(spawner,0.0f,0.0f,1.0f,0.5f,9.0f,spawner->scale*1.3f,15.0f,
                         g_str_effect_name,v,10,3,16,-1,0,1,-1,0,0);
            part_spawn_masked_debris(spawner, 3.0f, 6.0f, 15, g_str_effect_name, 3.0f, 6.0f, 0xFF);
        } else {
            part_spawn_masked_debris(spawner, 3.0f, 6.0f, 1, g_str_effect_name, 3.0f, 6.0f, 0xFF);
        }
        part_spawn_scaled_bolts(spawner, 1, 0.0f);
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
            vars->timer = 0x78;
        }
        if (fast_dec_word_timer((char *)vars + 8) != 0) {
            g_active_emitter_count = g_active_emitter_count - 1;
            DeleteMoby(spawner);
        }
        return;
    }
}
