#include "include_asm.h"

#include "common.h"
#include "pvars/rotating_object.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

typedef struct PoolRecord64 PoolRecord64;
extern SoundVoices g_sound_state;
extern void moby_set_state(unsigned char *, unsigned char, int);
extern void moby_init_child_from_parent(void *, void *);
extern int flag_set_first_pending(unsigned char *);
extern int fast_dec_word_timer(int *);
extern float FastAddRotations(float, float);
extern int PlayMobySound(int, int, char *);
extern void snd_stop_voice(int);
extern int hero_is_current_selected_id(int);
extern PoolRecord64 *cam_alloc_override_slot_pal(int);
extern void cam_end_override(unsigned char *);
extern void object_fill_settings_block(char *);
extern void FastVecSub(void *, const void *, const void *);
extern void mat_combine_and_store(void *, const void *, const void *, const void *);
extern void glow_flicker_update_pal(void *, float *, int);
extern void DeleteMoby(void *);
extern void FastVecScale(void *, const void *, float);
extern void FastVecAdd(void *, const void *, const void *);
extern void func_002A0F48(void *);
extern Vec4 g_camera_l20_position;

/* Updates moby class 4464: a rotating object that turns for a set time, plays a sound while turning, and keeps a copy of itself and any riders moving with it. */
void rotating_object_update_pal(Moby *object) {
    Vec4 old_position, old_rotation, delta, offset;
    RotatingObjectVars *state = object->pvars;
    Moby *child;
    VoicePoolRow *slot;
    int index;
    old_position.q = *(VecQuad *)object->position;
    old_rotation.q = *(VecQuad *)object->rot;
    switch (object->state) {
    case 0: {
        float speed = state->speed * 0.017453294f;
        float range = 6.2831854820251465f;
        float one = 1.0f;
        unsigned int original;
        state->ride.flags |= 1;
        state->range = range;
        state->speed = speed;
        original = object->command;
        state->camera_rotation = 0;
        state->unk_68 = 0;
        state->has_camera = 0;
        state->original = original;
        state->unk_64 = one;
        state->unk_6C = one;
        moby_set_state(object, 1, -1);
        break;
    }
    case 1:
        if ((unsigned)object->command != state->original) {
            if (!(void *)state->child) {
                if (!(state->child = CreateMoby(object->oclass)))
                    goto clone_failed;
            }
            {
                moby_init_child_from_parent((void *)state->child, 0);
                state->child->flags |= 2;
                state->child->collision = 0;
                (((unsigned char *)(void *)state->child))[0x23] = 0;
            }
clone_failed:
            {
                float sign = -1.0f;
                if (g_hero.motion.pos[1] <= object->position[1]) sign = 1.0f;
                state->unk_64 = sign;
            }
            moby_set_state(object, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(object)) state->timer = (int)(state->range / state->speed);
        if (!fast_dec_word_timer((int *)&state->timer)) {
            object->rot[2] = FastAddRotations(object->rot[2], state->speed);
            slot = VOICE_ROW(state->slot);
            if ((unsigned char *)slot->voice.moby != object || !slot->voice.state)
                state->slot = PlayMobySound(1, 4, (char *)object);
        } else {
            object->command = *(unsigned char *)&state->original;
            moby_set_state(object, 1, -1);
            index = state->slot;
            if (index != -1) {
                VoicePoolRow *stopped_slot = VOICE_ROW(index);
                if ((unsigned char *)stopped_slot->voice.moby == object && stopped_slot->voice.state)
                    snd_stop_voice(index);
            }
            state->slot = -1;
        }
        break;
    }
    if (hero_is_current_selected_id((int)object) && !state->has_camera) {
        state->camera = cam_alloc_override_slot_pal(5);
        state->has_camera = 1;
        object_fill_settings_block((char *)object);
    } else if (!hero_is_current_selected_id((int)object) && state->has_camera) {
        cam_end_override(state->camera);
        state->has_camera = 0;
    }
    FastVecSub(&delta, object->position, &old_position);
    mat_combine_and_store(&state->ride, &delta, &old_rotation, object->rot);
    child = (void *)state->child;
    if (child) {
        glow_flicker_update_pal(child, (float *)(&state->glow_phase), object->state == 2);
        child = (void *)state->child;
        if (!child->alpha) {
            DeleteMoby(child);
            state->child = 0;
        } else {
            *(VecQuad *)child->rot = *(VecQuad *)object->rot;
            FastVecSub(&offset, &g_camera_l20_position, object->position);
            FastVecScale(&offset, &offset, 0.01f);
            FastVecAdd(state->child->position, &offset, object->position);
            func_002A0F48((void *)state->child);
        }
    }
}
