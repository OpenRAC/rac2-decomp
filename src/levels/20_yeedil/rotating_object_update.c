#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/rotating_object.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/hero.h"

extern void rotating_object_setup_camera(char *);
extern CameraSystem g_camera_l20;

/* Updates moby class 4464: a rotating object that turns for a set time, plays a sound while turning, and keeps a copy of itself and any riders moving with it. */
void rotating_object_update(Moby *moby) {
    Vec4 oldPosition, oldRotation, delta, offset;
    RotatingObjectVars *state = moby->pvars;
    Moby *child;
    VoicePoolRow *slot;
    int index;
    oldPosition.q = *(VecQuad *)moby->position;
    oldRotation.q = *(VecQuad *)moby->rot;
    switch (moby->state) {
    case 0: {
        float speed = state->speed * DEG(1);
        float range = 2 * PI;
        float one = 1.0f;
        unsigned int saved_value;
        state->ride.flags |= 1;
        state->range = range;
        state->speed = speed;
        saved_value = moby->command;
        state->camera_rotation = 0;
        state->unk_68 = 0;
        state->has_camera = 0;
        state->original = saved_value;
        state->unk_64 = one;
        state->unk_6C = one;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
        if ((unsigned)moby->command != state->original) {
            if (!state->child) {
                if (!(state->child = CreateMoby(moby->oclass)))
                    goto clone_failed;
            }
            {
                moby_init_child_from_parent(state->child, 0);
                state->child->flags |= MOBY_NO_UPDATE;
                state->child->collision = 0;
                (((unsigned char *)state->child))[0x23] = 0;
            }
clone_failed:
            {
                float sign = -1.0f;
                if (g_hero.motion.pos[1] <= moby->position[1]) sign = 1.0f;
                state->unk_64 = sign;
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_enters_state(moby)) state->timer = (int)(state->range / state->speed);
        if (!fast_dec_word_timer((int *)&state->timer)) {
            moby->rot[2] = FastAddRotations(moby->rot[2], state->speed);
            slot = VOICE_ROW(state->slot);
            if ((unsigned char *)slot->voice.moby != moby || !slot->voice.state)
                state->slot = PlayMobySound(1, 4, moby);
        } else {
            moby->command = state->original;
            moby_set_state(moby, 1, -1);
            index = state->slot;
            if (index != -1) {
                VoicePoolRow *stoppedSlot = VOICE_ROW(index);
                if ((unsigned char *)stoppedSlot->voice.moby == moby && stoppedSlot->voice.state)
                    snd_stop_voice(index);
            }
            state->slot = -1;
        }
        break;
    }
    if (hero_is_current_selected_id(moby) && !state->has_camera) {
        state->camera = cam_alloc_override_slot(5);
        state->has_camera = 1;
        rotating_object_setup_camera(moby);
    } else if (!hero_is_current_selected_id(moby) && state->has_camera) {
        cam_end_override(state->camera);
        state->has_camera = 0;
    }
    FastVecSub(&delta, moby->position, &oldPosition);
    moby_ride_from_poses(&state->ride, &delta, &oldRotation, moby->rot);
    child = (void *)state->child;
    if (child) {
        glow_flicker_update(child, (float *)(&state->glow_phase), moby->state == 2);
        child = (void *)state->child;
        if (!child->alpha) {
            DeleteMoby(child);
            state->child = 0;
        } else {
            vec_copy(child->rot, moby->rot);
            FastVecSub(&offset, g_camera_l20.pos, moby->position);
            FastVecScale(&offset, &offset, 0.01f);
            FastVecAdd(state->child->position, &offset, moby->position);
            refresh_moby_spatial_bounds(state->child);
        }
    }
}
