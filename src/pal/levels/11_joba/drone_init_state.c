#include "common.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/joba_drone.h"

typedef struct {
    u8 pad00[0x28];
    u8 f28;
    u8 f29;
    u8 pad2A[4];
    u8 f2E;
    u8 pad2F;
    float f30;
    u8 pad34[0x48 - 0x34];
    u8 f48;
    u8 pad49;
    u8 f4A;
    u8 pad4B[5];
    char contact[0x10];
    u8 f60;
    u8 pad61[0x80 - 0x61];
    float f80;
    float f84;
    u8 pad88[4];
    float f8C;
    u8 pad90[8];
    s32 f98;
    u8 pad9C[0xE0 - 0x9C];
    s32 fE0;
    float fE4;
    u8 padE8[0x100 - 0xE8];
    float f100;
    float f104;
    float f108;
    float f10C;
    float f110;
    u8 pad114[0x12C - 0x114];
    float f12C;
    float f130;
    float f134;
    u8 pad138[0x256 - 0x138];
    s16 f256;
} JobaActorState;

/* Aims the object's stage, re-arms its effect and stores the new heading. */
void drone_init_state_pal(Moby *moby, int delay, int is_arena_mode)
{
    JobaDroneVars *vars = moby->pvars;
    MobyClass *definition;
    unsigned short flags;
    int cache;
    float value;

    value = (float)vars->info.max_health;
    vars->mode = is_arena_mode;
    vars->has_aimed = 0;
    vars->info.morph = 1;
    vars->info.health = value;
    if (moby->next_seq != 0)
        anim_start_blended(moby, 0, 0, 8);
    flags = moby->flags;
    moby->death_count = 0;
    moby->flags = (flags | 0x1000) & 0xFFB9;
    definition = moby->pclass;
    cache = definition->collision;
    moby->collision = cache;
    if (vars->mode != 0) {
        moby_set_state(moby, JOBA_DRONE_FOLLOWS_PATH, JOBA_DRONE_FIGHTS);
        moby->flags |= MOBY_OWN_MATRIX;
        moby_spawn_linked(moby, 0, 2.0f, 2.0f);
    } else {
        moby_set_state(moby, JOBA_DRONE_ENTERS, 1);
        moby->in_view = 1;
        moby->flags &= ~(MOBY_HIDDEN | MOBY_OWN_MATRIX);
    }
    vec_clear_128(vars->spin);
    value = math_random_float_range(20.0f, 30.0f) * DEG(1);
    vars->delay = delay;
    vars->rise_goal = value;
    if (vars->flash != 0) {
        vars->flash = 0;
        set_moby_color(moby, vars->color, vars->color_2, vars->color_3);
        *(s16 *)((u8 *)vars + 0x52) = 1;
    }
}

extern void arena_add_waiting_fighter(char *p, int id);
extern char *SpawnExplosion(char *, int, int, int, int, int, int, int, float, float, int,
                         int, int, int);

/* Releases the object's slot in the shared table and drops it to the idle flag block. */
void drone_reset_to_idle_pal(Moby *moby)
{
    JobaDroneVars *vars = moby->pvars;
    int voice_index = vars->slot;
    VoicePoolRow *entry;

    if (voice_index != -1) {
        entry = VOICE_ROW(voice_index);
        if ((char *)entry->voice.moby == moby && entry->voice.state != VOICE_FREE)
            snd_stop_voice(voice_index);
    }
    vars->slot = -1;
    if (vars->has_aimed == 1) {
        vars->has_aimed = 0;
        arena_add_waiting_fighter(moby->parent, moby->oclass);
    }
    if (moby->in_view != 0) {
        SpawnExplosion(moby->position, 0, 10, 30, 0, 10, 45, 1, 0.3f, 0.0f, 0, 0, 0, 0);
        snd_play_from_class_bank(0, 0, moby, 0xDF7);
    }
    anim_start_blended(moby, 0, 0, 3);
    MobyAnimAdvance(moby);
    moby_set_state(moby, JOBA_DRONE_IS_OFF, 0);
    moby->flags = (moby->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
    moby->collision = 0;
    moby->in_view = 0;
    vars->has_aimed = 0;
    vars->target = 0;
}

extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern CameraSystem g_camera_l11;
extern void fighter_reset_to_idle(char *);
extern void fighter_update_lock_on(char *);

/* Sets up the actor's tuning on its first stage, handles contacts while active, and runs the
   attack-state update. */
void fighter_update_contacts_pal(Moby *obj)
{
    JobaActorState *state = obj->pvars;
    Impact *hit;
    Moby *other;

    if (obj->state == 0) {
        state->f48 = FloatToInt(15.0f);
        state->f4A = FloatToInt(12.0f);
        state->f80 = 0.5f;
        state->f84 = 0.5f;
        state->f108 = 0.5f;
        state->f256 = 0;
        state->f60 = 13;
        state->f98 = 4;
        state->f8C = 0.4f;
        state->f100 = 1.0f;
        state->f104 = 0.25f;
        state->f10C = 0.5f;
        state->f110 = DEG(90);
        state->f130 = DEG(30);
        state->f134 = 0.01f;
        state->f12C = PAL_ACCEL(PER_SEC_SQ(20));
        state->f28 = 3;
        state->f30 = 0.75f;
        state->f29 = 1;
        fighter_reset_to_idle(obj);
    }

    if (obj->in_view) {
        if (obj->state >= JOBA_DRONE_ENTERS) {
            hit = moby_get_hit(obj, 0x10000, 1);
            if (hit && (other = hit->source) && !obj->in_view) {
                if (other->oclass == MOBY_CLASS_JOBA_COMBAT_ACTOR || other->oclass == MOBY_CLASS_BEAM_HAZARD)
                    hit->damage = 0;
            }
            if (moby_apply_damage_to_object_pal(obj, state->contact, 0) == 5) {
                state->fE0 = 0;
                state->fE4 = PAL_SPEED(PER_SEC(DEG(2880)));
            }
        }
        if (obj->in_view && fast_vec_dist(obj->position, g_camera_l11.pos) < 24.0f) {
            moby_update_ground_check(obj);
            obj->shadow_range = 22;
        }
    }

    if (obj->state >= 2 && state->f2E == 2)
        fighter_reset_to_idle(obj);
    fighter_update_lock_on(obj);
}
