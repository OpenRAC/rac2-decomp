#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/collision.h"
#include "pvars/spawner1885.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/hero.h"
extern unsigned char g_bouncing_weapon_index;
extern int g_shot_model_id_l06 __attribute__((sda));
extern CollisionHit g_collision_hit_l06;
extern WeaponRow g_weapon_table_l06[];

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    unsigned char pad00[0x20];
    unsigned char tracker[0x3C];
    int flags;
    Vector home;
    unsigned char pad70[0x10];
    int level;
    int step;
    int sound;
    int zone;
} PlatformState;


typedef struct { char prefix[0x80]; Vector position; } PlatformPlayer;


/* Implemented in moby_find_nearest_target.c. */


typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} FallingObjectVars2;

/* Updates a falling object: it moves, checks what it touches, and bounces or breaks when it hits something. */
void falling_object_update_l06(Moby *obj) {
    struct {
        Vec4 velocity, normal, old, surface;
        struct {
            Vec4 vector;
            Moby *moby;
            int flags;
            unsigned char kind, active;
            unsigned short class_id;
            float material;
            int enabled;
        } packet;
    } frame;
    FallingObjectVars2 *ctx = obj->pvars;
    char *position = obj->position;
    Moby *hit;

    frame.velocity.q = 0;
    frame.velocity.f[2] = PER_SEC(2);
    frame.normal.q = 0;
    frame.normal.f[2] = 1.0f;
    qcopy(&frame.old, position);
    FastVecAdd(position, position, ctx);
    gravity_get_up_direction(position, &frame.surface, 0);
    FastVecScale(&frame.surface, &frame.surface, 0.0003055556f);
    part_spawn_random_bubble(obj);
    frame.packet.moby = obj;
    frame.packet.flags = 0x830000;
    if (ctx->unk_18 < 0x122)
        frame.packet.flags = 0x830001;
    frame.packet.enabled = 1;
    frame.packet.material = (&g_weapon_table_l06[g_bouncing_weapon_index])->damage;
    qcopy(&frame.packet.vector, ctx);
    vec_set_length_xy(&frame.packet.vector, &frame.packet.vector, 1.0f);
    frame.packet.kind = 2;
    frame.packet.vector.f[3] = 5627.925f;
    frame.packet.class_id = obj->oclass;
    frame.packet.vector.f[2] = 1.0f;
    frame.packet.active = 1;
    (ctx->unk_14)++;
    if (CollLine(&frame.old, position, 0x10, obj, &frame.packet)) {
        hit = g_collision_hit_l06.moby;
        if (hit) {
            Moby *model;
            if ((hit != g_hero.moby && hit->oclass != MOBY_CLASS_BOMB_GLOVE) || ctx->unk_18 < 0x122) {
                model = g_collision_hit_l06.moby;
                if (((int)model->update) != g_shot_model_id_l06 || model->oclass == MOBY_CLASS_METROPOLIS_TRAIN_LOCOMOTIVE) {
                    obj->command = 1;
                    {
                        Vec4 *source = &g_collision_hit_l06.point;
                        void *dest = obj->position;
                        qcopy(dest, source);
                    }
                    reflect_vector(&frame.velocity, ctx, &g_collision_hit_l06.normal);
                    vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                    vec_scale_to_length(&frame.normal, &g_collision_hit_l06.normal, 1.0f);
                }
            }
        } else {
            if (g_collision_hit_l06.surface > 0) {
                obj->command = 1;
                qcopy(position, &g_collision_hit_l06.point);
                reflect_vector(&frame.velocity, ctx, &g_collision_hit_l06.normal);
                vec_scale_to_length(&frame.velocity, &frame.velocity, PER_SEC(2));
                vec_scale_to_length(&frame.normal, &g_collision_hit_l06.normal, 1.0f);
            }
        }
    } else if (fast_dec_word_timer(&ctx->unk_18)) {
        obj->command = 1;
        FastVecAdd((char *)&frame.velocity, &frame.velocity, ctx);
    }
    if (obj->command) {
        effect_slot_free(ctx->unk_1C);
        if (ctx->unk_14 < 20)
            part_spawn_big_explosion(obj, &frame.velocity, &frame.normal);
        else
            part_spawn_impact_burst_l00(obj, &frame.velocity, &frame.normal);
    }
}


typedef struct {
    unsigned char pad00[0x68];
    short f68;
    unsigned char pad6A[2];
    int f6C;
    unsigned char pad70[0x24];
    int f94;
} MobyPart;

typedef struct {
    float value;
    short limit;
    unsigned char pad06[0x1A];
    int f20;
    int f24;
} MobyRecord;

typedef struct {
    unsigned char pad00[0x81];
    unsigned char count;
    unsigned char pad82;
    unsigned char small;
    int group;
} SpawnerState;

extern unsigned int return_zero_l00(Moby *);
extern void STUB_printf(const char *, ...);
extern char g_str_falling_object_debug[];
extern int g_level_frame_count_l06[] __attribute__((sda));

/* Allocate a child and initialize its rendering, health and parent linkage. */
Moby *SpawnSpawnerChild(Moby *parent, VecQuad *position)
{
    VecQuad spawnPoint;
    VecQuad *savedPoint = &spawnPoint;
    SpawnerState *state;
    Moby *child, *result;
    MobyPart *part;
    MobyRecord *record;

    *savedPoint = *position;
    if (!parent)
        return 0;

    state = parent->pvars;
    result = 0;
    child = 0;
    if (GetFirstMobyInGroup(&child, state->group, 1, 1) == 0) {
        state->count++;
        {
            Moby *spawned = child;

            qcopy(spawned->position, savedPoint);
            spawned->position[3] = 0;
        }
        child->state = 0;
        child->command = 0;
        child->flags = child->pclass->flags;
        child->scale = child->pclass->scale;
        child->update_dist = 0xFF;
        child->draw_dist = 0xFF;
        child->in_view = 1;
        if (child->pclass->glow_color)
            child->flags |= MOBY_GLOWS;
        if (child->pclass->has_shadow)
            child->flags |= MOBY_HAS_SHADOW;
        child->occlusion = 0x7F80;
        child->bounds_frame = 0xFF;
        child->lod_dist = 0xFF;
        child->hit_slot = 0xFF;
        if (state->small)
            child->scale = child->pclass->scale * 0.1f;

        part = return_zero_l00(child);
        if (part) {
            part->f94 = 0;
            part->f68 = 0;
            part->f6C = 0;
        }

        if (parent->bolts < child->bolts)
            child->bolts = parent->bolts;
        parent->bolts -= child->bolts;
        if (parent->bolts < 0)
            parent->bolts = 0;
        child->parent = parent;
        child->collision = child->pclass->collision;
        moby_copy_hero_light(child);
        refresh_moby_spatial_bounds(child);
        result = child;

        record = moby_get_target_info(result);
        if (record) {
            record->f24 = 0;
            record->f20 = 0;
            record->value = (float)record->limit;
        }
    } else {
        STUB_printf(g_str_falling_object_debug, parent->uid, g_level_frame_count_l06[0]);
    }
    return result;
}


/* runs a moby's timer down and picks the dying or the revived path from what is left */
void spawner_update_damage_timer(Moby *moby, Spawner1885Vars *vars)
{
    float damage_step = moby_update_aim_target_strength(moby, moby_get_hit(moby, 0xC30000, 0));

    if (damage_step > 0.0f) {
        float time_left = vars->time_left - damage_step;

        vars->time_left = time_left;
        if (time_left > 0.0f) {
            vars->fade.color[0] = 0x5A;
            gfx_start_color_fade(moby, &vars->fade);
        } else {
            SetDeathBits(moby, 0, 3);
            moby->state = 2;
            vars->fade.color[0] = 0x78;
            gfx_start_color_fade(moby, &vars->fade);
        }
    }
    moby->hit_slot = 0xFF;
    gfx_update_color_fade(moby, &vars->fade);
}


/* counts the 0x75E-slot entries that are live and returns the last free one */
int flock_count_members_find_free(int spawner_moby, char *vars_in)
{
    Spawner1885Vars *vars = vars_in;
    int free_slot = -1;
    int i;

    vars->alive_count = moby_count_group_not_in_state(vars->group, -1);
    for (i = 0; i < 20; i++) {
        Moby *member = ((char **)vars->members)[i];

        if (member != 0 && member->oclass == MOBY_CLASS_FLOCK_MEMBER
            && member->state != MOBY_FREE && member->state != MOBY_DELETED)
            vars->alive_count++;
        else
            free_slot = i;
    }
    return free_slot;
}


/* clears one word of a 0x75D moby's state block when it is neither dying nor gone */
void flock_release_member(char *moby, Spawner1885Vars *vars)
{
    Moby *spawner_moby = vars->unk_010;

    if (spawner_moby != 0 && spawner_moby->oclass == MOBY_CLASS_SPAWNER_2
        && spawner_moby->state != MOBY_FREE && spawner_moby->state != MOBY_DELETED) {
        int *spawner_vars = spawner_moby->pvars;

        spawner_vars += vars->unk_01C;
        spawner_vars[40] = 0;
    }
    DeleteMoby(moby);
}


extern int g_child_slot_used[];

/* zeroes the six words a finished moby left behind */
void moby_clear_shared_and_delete(Moby *moby)
{
    if (moby->state == 0) {
        int i;

        for (i = 5; i >= 0; i--)
            g_child_slot_used[i] = 0;
        DeleteMoby(moby);
    }
}


/* Move a platform between its two paths according to the player's height. */
void UpdateHeightTriggeredPlatform(Moby *moby)
{
    Vector oldPosition, oldRotation, movement;
    PlatformState *state = moby->pvars;
    VoicePoolRow *sound;
    int handle;

    qcopy(oldPosition, moby->position);
    qcopy(oldRotation, moby->rot);
    switch (moby->state) {
    case 0:
        state->flags |= 1;
        qcopy(state->home, moby->position);
        moby->state = 1;
        state->sound = -1;
        state->level = 0;
        state->step = 0;
        break;
    case 1:
        if (hero_is_current_selected_id(moby)) {
            if (state->level == 0) {
                moby_set_state(moby, 3, -1);
                if (!snd_is_voice_playing_for_owner(moby, state->sound))
                    state->sound = PlayMobySound(0, 4, moby);
            } else {
                moby_set_state(moby, 2, -1);
                if (!snd_is_voice_playing_for_owner(moby, state->sound))
                    state->sound = PlayMobySound(1, 4, moby);
            }
        }
        if (((PlatformPlayer *)&g_hero)->position[2] < 55.0f && state->level == 0) {
            if (!snd_is_voice_playing_for_owner(moby, state->sound))
                state->sound = PlayMobySound(0, 4, moby);
            moby_set_state(moby, 3, -1);
        } else if (((PlatformPlayer *)&g_hero)->position[2] > 57.0f && state->level == 1 &&
                   IsPointInCuboid(g_hero.motion.pos, state->zone)) {
            if (!snd_is_voice_playing_for_owner(moby, state->sound))
                state->sound = PlayMobySound(1, 4, moby);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (fast_vec_dist(moby->position, state->home) > 0.04f) {
            movement[0] = FastCos(moby->rot[2] + DEG(90)) * 0.05f;
            movement[1] = FastSin(moby->rot[2] + DEG(90)) * 0.05f;
            movement[2] = 0.0f;
            FastVecAdd(moby->position, moby->position, movement);
            if (state->step < 104)
                moby->position[2] += 0.07f;
            state->step++;
        } else if (!hero_is_current_selected_id(moby)) {
            state->level = 0;
            handle = state->sound;
            if (handle != -1) {
                sound = VOICE_ROW(handle);
                if (sound->voice.moby == moby && sound->voice.state)
                    snd_stop_voice(handle);
            }
            state->sound = -1;
            moby_set_state(moby, 1, -1);
            qcopy(moby->position, state->home);
            state->step = 0;
        } else {
            goto stop;
        }
        break;
    case 3:
        if (moby->position[2] >= 50.75f) {
            if (moby->position[2] < 53.0f &&
                IsPointInCuboid(g_hero.motion.pos, state->zone) &&
                ((PlatformPlayer *)&g_hero)->position[2] < moby->position[2])
                break;
            movement[0] = FastCos(moby->rot[2] - DEG(90)) * 0.05f;
            movement[1] = FastSin(moby->rot[2] - DEG(90)) * 0.05f;
            movement[2] = 0.0f;
            FastVecAdd(moby->position, moby->position, movement);
            if (state->step >= 61)
                moby->position[2] -= 0.07f;
            state->step++;
        } else if (!hero_is_current_selected_id(moby) && moby->position[2] < 50.75f) {
            state->level = 1;
            handle = state->sound;
            if (handle != -1) {
                sound = VOICE_ROW(handle);
                if (sound->voice.moby == moby && sound->voice.state)
                    snd_stop_voice(handle);
            }
            state->sound = -1;
            moby_set_state(moby, 1, -1);
            state->step = 0;
        } else {
            goto stop;
        }
        break;
    }
    goto done;
stop:
    handle = state->sound;
    if (handle != -1) {
        sound = VOICE_ROW(handle);
        if (sound->voice.moby == moby && sound->voice.state)
            snd_stop_voice(handle);
    }
    state->sound = -1;
done:
    FastVecSub(movement, moby->position, oldPosition);
    moby_ride_from_poses(state->tracker, movement, oldRotation, moby->rot);
}


/* clears one word of a 0xA58 moby's state block when it is neither dying nor gone */
void flock_release_second_member(char *moby, Spawner1885Vars *vars)
{
    Moby *spawner_moby = vars->unk_010;

    if (spawner_moby != 0 && spawner_moby->oclass == MOBY_CLASS_LAUNCH_SPAWNER
        && spawner_moby->state != MOBY_FREE && spawner_moby->state != MOBY_DELETED) {
        int *spawner_vars = spawner_moby->pvars;

        spawner_vars += vars->unk_01C;
        spawner_vars[40] = 0;
    }
    DeleteMoby(moby);
}
