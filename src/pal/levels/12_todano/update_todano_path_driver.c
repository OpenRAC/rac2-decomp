/* UpdateTodanoPathDriver_pal, the PAL copy of UpdateTodanoPathDriver: the same C, where rename part_spawn_driver_spark_bursts becomes part_spawn_driver_spark_bursts_pal; rename anim_start_blended becomes anim_start_blended_pal; rename space_tourist_launch becomes space_tourist_launch_pal; rename SpawnExplosionEffects becomes SpawnExplosionEffects_pal; rename SetDeathBits becomes SetDeathBits_pal. */
/* Path driver with child coordination, sound phases and pose oscillation. */
#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"

typedef struct {
    u8 pad[0x50];
    s32 path0, path1, path2, trigger, child;
    u8 pad64[12];
    f32 position[4], rotation[4];
    f32 length, phase0, phase1, phase2;
    f32 progress, velocity;
    s32 timer, sound, soundTimer;
} DriverState;
/* Partial sound anchor: indices advance by 0x70, independently of this view. */
typedef struct {
    u8 pad[0x74];
    u8 active;
    u8 pad75[9];
    s16 kind;
    u8 pad80[8];
    Moby *owner;
} DriverSound;
extern u8 g_sound_state[];
extern Moby *g_moby_pool_start_l12 MACRO_ADDR;
extern Moby *g_moby_list_start_gp SDATA(D_L12_001B2E9C);
extern LevelPath *g_paths_l12[];
extern float g_driver_sight_start_local[2] __attribute__((sda));
extern float g_driver_sight_end_local[2] __attribute__((sda));
extern float g_driver_bob_amplitude __attribute__((sda));
extern float g_driver_bob_speed __attribute__((sda));
extern float g_driver_tilt_y_amplitude __attribute__((sda));
extern float g_driver_tilt_y_speed __attribute__((sda));
extern float g_driver_tilt_x_amplitude __attribute__((sda));
extern float g_driver_tilt_x_speed __attribute__((sda));
extern float g_driver_turn_speed __attribute__((sda));
extern float g_driver_move_speed __attribute__((sda));
extern void anim_start_blended_pal(void *,int,void *,int);
extern void part_spawn_driver_spark_bursts_pal(void *);
extern float coll_probe_ground_height_below(float,void *,int);
extern int space_tourist_launch_pal(int,void *,void *);
extern int space_tourist_all_idle(int);
extern void moby_reset_to_saved_position(void *);
extern int path_is_at_last_point(void *);
extern void SpawnExplosionEffects_pal(void *,void *,void *,float,float,int,int,int,float,float,float,float,int,float,int,int,int,int,int);
extern void SetDeathBits_pal(void *,int,int);

#define SOUND_ENTRY(index) ((DriverSound *)((s32)g_sound_state + (index) * 0x70))
#define SOUND_LIVE(index) (SOUND_ENTRY(index)->owner == self && SOUND_ENTRY(index)->active)
static __inline__ void driver_clear_sound(Moby *self, DriverState *state)
{
    int slot = state->sound;
    if (slot != -1) {
        DriverSound *entry = SOUND_ENTRY(slot);
        if (entry->owner == self && entry->active) snd_stop_voice(slot);
    }
    state->sound = -1;
}
#define CLEAR_SOUND() driver_clear_sound(self, state)

/* Path driver with child coordination, sound phases and pose oscillation (PAL: 50 Hz timings). */
void UpdateTodanoPathDriver_pal(Moby *self)
{
    DriverState *state = self->pvars;
    LevelPath *path;
    float launch_start[4] __attribute__((aligned(16)));
    float launch_end[4] __attribute__((aligned(16)));
    Impact *damage_effect;
    int ignored_hit;
    switch (self->state) {
    case 0: {
        LevelPath *first_path;
        state->sound = -1;
        if (state->path0 == -1 && state->path2 == -1 && state->path1 != 0 &&
            state->trigger == -1 && state->child == -1) {
            moby_set_state(self,7,-1);
            break;
        }
        first_path = g_paths_l12[state->path0];
        state->length = fast_vec_dist((unsigned char *)first_path->points,&first_path->points[1]);
        moby_set_state(self,3,-1);
        self->update_dist = 0xff;
        self->draw_dist = 0xff;
        qcopy(state->position,self->position);
        qcopy(state->rotation,self->rot);
        state->phase0 = math_random_angle();
        state->phase1 = math_random_angle();
        state->phase2 = math_random_angle();
        moby_set_state(self,1,-1);
        break;
    }
    case 1:
        if (flag_set_first_pending(self)) CLEAR_SOUND();
        if (moby_is_first_state(&g_moby_pool_start_l12[state->child]))
            moby_set_state(self,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(self)) CLEAR_SOUND();
        path = g_paths_l12[state->path0];
        math_step_value_toward_target(&state->progress,&state->velocity,(float)(path->count-1),
                     PAL_ACCEL(PER_SEC_SQ(50)),PAL_ACCEL(PER_SEC_SQ(5)),PAL_SPEED(PER_SEC(20)));
        path_sample_position(path,0,state->position,state->rotation,0,state->progress);
        part_spawn_driver_spark_bursts_pal(self);
        state->rotation[1] *= -0.333f;
        if (!SOUND_LIVE(state->sound))
            state->sound = PlayMobySound(0,4,self);
        if (state->progress >= (float)(path->count-1)) {
            moby_set_state(self,3,-1);
            state->timer = 50;
            if (self->next_seq != 1) anim_start_blended_pal(self,1,0,25);
            CLEAR_SOUND();
            state->sound = PlayMobySound(1,0,self);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) CLEAR_SOUND();
        if (fast_dec_word_timer(&state->timer)) {
            matrix_mul_vec3(launch_start,g_driver_sight_start_local,self->rot_rows);
            FastVecAdd(launch_start,launch_start,self->position);
            matrix_mul_vec3(launch_end,g_driver_sight_end_local,self->rot_rows);
            FastVecAdd(launch_end,launch_end,self->position);
            launch_end[2] += 2.0f;
            launch_end[2] = coll_probe_ground_height_below(0.5f,launch_end,0);
            if (!space_tourist_launch_pal(state->trigger,launch_start,launch_end)) {
                moby_reset_to_saved_position(&g_moby_pool_start_l12[state->child]);
                moby_set_state(self,4,-1);
                if (self->next_seq != 0) anim_start_blended_pal(self,0,0,25);
                CLEAR_SOUND();
                state->sound = PlayMobySound(2,0,self);
                state->soundTimer = 12;
                state->progress = 0;
                state->velocity = 0;
            } else state->timer = 37;
        } else if (state->timer >= 38) {
            if (state->sound == -1 || !SOUND_LIVE(state->sound) ||
                SOUND_ENTRY(state->sound)->kind != 1)
                state->sound = PlayMobySound(1,0,self);
        }
        break;
    case 4:
        if (flag_set_first_pending(self)) CLEAR_SOUND();
        path = g_paths_l12[state->path1];
        math_step_value_toward_target(&state->progress,&state->velocity,(float)(path->count-1),
                     PAL_ACCEL(PER_SEC_SQ(5)),PAL_ACCEL(PER_SEC_SQ(5)),PAL_SPEED(PER_SEC(20)));
        path_sample_position(path,0,state->position,state->rotation,0,state->progress);
        part_spawn_driver_spark_bursts_pal(self);
        state->rotation[1] *= -0.333f;
        if (!fast_dec_word_timer(&state->soundTimer)) {
            if (state->sound == -1 || !SOUND_LIVE(state->sound))
                state->sound = PlayMobySound(2,0,self);
        }
        if (state->progress >= (float)(path->count-1)) {
            moby_set_state(self,5,-1);
            state->progress = 0;
        }
        break;
    case 5:
        if (flag_set_first_pending(self)) CLEAR_SOUND();
        if (self->next_seq == 0 &&
            path_is_at_last_point(&g_moby_list_start_gp[state->child])) {
            if (self->next_seq != 1) anim_start_blended_pal(self,1,0,25);
            state->soundTimer = 12;
            CLEAR_SOUND();
            state->sound = PlayMobySound(1,0,self);
        } else if (space_tourist_all_idle(state->trigger)) {
            moby_set_state(self,6,-1);
            if (self->next_seq != 0) anim_start_blended_pal(self,0,0,25);
            CLEAR_SOUND();
            if (!SOUND_LIVE(state->sound))
                state->sound = PlayMobySound(2,4,self);
        } else if (self->seq == 1 && !fast_dec_word_timer(&state->soundTimer)) {
            if (state->sound == -1 || !SOUND_LIVE(state->sound) ||
                SOUND_ENTRY(state->sound)->kind != 1)
                state->sound = PlayMobySound(1,0,self);
        }
        break;
    case 6:
        if (flag_set_first_pending(self)) CLEAR_SOUND();
        path = g_paths_l12[state->path2];
        math_step_value_toward_target(&state->progress,&state->velocity,(float)(path->count-1),
                     g_driver_turn_speed*PAL_ACCEL(PER_SEC_SQ(1)),
                     g_driver_turn_speed*PAL_ACCEL(PER_SEC_SQ(1)),
                     g_driver_move_speed*PAL_SPEED(PER_SEC(1)));
        path_sample_position(path,0,state->position,state->rotation,0,state->progress);
        part_spawn_driver_spark_bursts_pal(self);
        state->rotation[1] *= -0.333f;
        if (!SOUND_LIVE(state->sound)) state->sound = PlayMobySound(0,4,self);
        if (state->progress >= (float)(path->count-1)) {
            moby_set_state(self,1,-1);
            state->progress = 0;
        }
        break;
    case 7:
        if (flag_set_first_pending(self)) CLEAR_SOUND();
        damage_effect = moby_get_hit(self,0x10000,0);
        if (damage_effect) {
            Moby *attacker = damage_effect->source;
            ignored_hit = 0;
            if (attacker && (attacker->oclass == MOBY_CLASS_PROTOPET || attacker->oclass == MOBY_CLASS_FIREBALL))
                ignored_hit = 1;
            if (!ignored_hit) {
                SpawnExplosionEffects_pal(self,self->position,0,0,0,10,3,9,4,2,9,0,-1,15,1,1,-1,0,0x810001);
                SetDeathBits_pal(self,0,3);
                DeleteMoby(self);
                return;
            }
        }
        break;
    }
    if (self->state != 7) {
        qcopy(self->position,state->position);
        qcopy(self->rot,state->rotation);
        state->phase0 = FastAddRotations(state->phase0,g_driver_tilt_x_speed*PAL_SPEED(DEG_PER_SEC(1)));
        self->rot[0] = FastAddRotations(g_driver_tilt_x_amplitude*(FastSin(state->phase0)*DEG(1)),state->rotation[0]);
        state->phase1 = FastAddRotations(state->phase1,g_driver_tilt_y_speed*PAL_SPEED(DEG_PER_SEC(1)));
        self->rot[1] = FastAddRotations(g_driver_tilt_y_amplitude*(FastSin(state->phase1)*DEG(1)),state->rotation[1]);
        state->phase2 = FastAddRotations(state->phase2,g_driver_bob_speed*PAL_SPEED(DEG_PER_SEC(1)));
        self->position[2] += g_driver_bob_amplitude*FastSin(state->phase2);
    }
}
