#include "include_asm.h"

#include "common.h"
#include "pvars/trigger_slot.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern SoundVoices g_sound_state;
extern void moby_set_state(u8 *, u8, s32);
extern s32 PlayMobySound(s32, s32, char *);
extern float FastAddRotations(float, float);
extern void *moby_get_hit(void *, u32, s32);
extern void snd_stop_voice(s32);
extern s32 moby_count_group_not_in_state(s32, s32);
extern void part_spawn_scaled_bolts_pal(void *, s32, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void part_spawn_masked_debris_pal(char *, s32, void *, u8, float, float, float, float);
extern void DeleteMoby(void *);

/* Keep the trigger slot alive until touched, then release it and emit the final burst. */
void trigger_slot_burst_update_pal(Moby *object)
{
    Vec4 offset;
    TriggerSlotVars *state = object->pvars;
    VoicePoolRow *record;
    s32 slot;

    switch (object->state) {
    case 0:
        moby_set_state(object, 1, -1);
        break;
    case 1:
        {
            VoicePoolRow *active = VOICE_ROW(state->sound);
            if ((u8 *)active->voice.moby != object || !active->voice.state)
                state->sound = PlayMobySound(1, 4, (char *)object);
        }
        object->rot[2] = FastAddRotations(object->rot[2], state->spin_speed * 0.0003490659f);
        if (moby_get_hit(object, 0x4010000, 0) && state->unbreakable == 0) {
            PlayMobySound(0, 0, (char *)object);
            moby_set_state(object, 2, -1);
            slot = state->sound;
            if (slot != -1) {
                record = VOICE_ROW(slot);
                if ((u8 *)record->voice.moby == object && record->voice.state)
                    snd_stop_voice(slot);
            }
            state->sound = -1;
        }
        object->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        if (moby_count_group_not_in_state(state->watched_group, -1) == 1)
            part_spawn_scaled_bolts_pal(object, 15, 0.0f);
        offset.q = 0;
        offset.f[0] = -0.14000002f;
        matrix_mul_vec3(&offset, &offset, object->rot_rows);
        part_spawn_masked_debris_pal((char *)object, 31, &offset, 255, 3.0f, 6.0f, 3.0f, 6.0f);
        DeleteMoby(object);
        break;
    }
}
