#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateLampGlowEffectsVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 sound;
    /* 0x1C */ u8 pad_1C[0x14];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ f32 unk_50[4];
    /* 0x60 */ u8 pad_60[0x14];
    /* 0x74 */ s16 timer;
    /* 0x76 */ u8 pad_76[0x2];
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 pad_7C[0x10];
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 to_camera_90;
    /* 0x94 */ s32 to_camera_94;
} UpdateLampGlowEffectsVars;

/* Model-specific lamp glow rendering; calls retain all eight GPR inputs. */
extern int g_current_map_index __attribute__((sda));
extern SoundVoices g_sound_state;
extern float g_camera_l02_position[4];
extern int PlayMobySound(int, int, char *);
extern int FastDecTimer(void *);
extern u32 FastTweenColor(u32, u32, float);
extern float fast_vec_dist(void *, void *);
/* Retail consumes all eight GPR inputs, including the culling range in t3. */
extern void *part_spawn_object_following_effect(void *, void *, u32, int, int, float, float, int, int, int);

/* Draws the glow of lamp-style mobys and plays their hum sound. */
void UpdateLampGlowEffects(Moby *object) {
    UpdateLampGlowEffectsVars *data = object->pvars;
    short kind = object->oclass;
    float distance;
    if (kind == MOBY_CLASS_SCENERY_SHIP || kind == 0x9B0 /* moby class 2480 */ || kind == 0xD2C /* moby class 3372 */ || kind == MOBY_CLASS_TRAIN_WITH_RAIL) {
        if (g_current_map_index != 13) {
            VoicePoolRow *event = VOICE_ROW(data->sound);
            if ((char *)event->voice.moby != object || !event->voice.state)
                data->sound = PlayMobySound(0, 4, object);
        }
    }
    if (object->oclass == 0xD2C /* moby class 3372 */) {
        if (FastDecTimer(&data->timer)) {
            data->timer = 35;
            data->unk_8C = data->unk_8C == 0;
        }
        object->glow_color = FastTweenColor(object->glow_color, 0x50000046, 0.15f);
    }
    if (g_current_map_index == 13 && g_hero.motion.pos[2] > 89.0f)
        return;
    kind = object->oclass;
    switch (kind) {
    case 0x9B0 /* moby class 2480 */:
        distance = fast_vec_dist(g_camera_l02_position, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->unk_30, object, 0x40804040, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_40, object, 0x40804040, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_50, object, 0x40804040, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->unk_30, object, 0x20804040, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_40, object, 0x20804040, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_50, object, 0x20804040, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case MOBY_CLASS_SCENERY_SHIP:
        distance = fast_vec_dist(g_camera_l02_position, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->unk_30, object, 0x405696FF, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_40, object, 0x405696FF, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->unk_30, object, 0x205696FF, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_40, object, 0x205696FF, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case 0xB15 /* moby class 2837 */:
        distance = fast_vec_dist(g_camera_l02_position, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->unk_30, object, 0x405696FF, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_40, object, 0x405696FF, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->unk_30, object, 0x205696FF, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_40, object, 0x205696FF, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case 0x134B /* moby class 4939 */:
        distance = fast_vec_dist(g_camera_l02_position, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->unk_30, object, 0x40804040, -1, 0, data->unk_78 * 340200.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_40, object, 0x40804040, -1, 0, data->unk_78 * 340200.0f, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->unk_30, object, 0x20804040, -1, 1, data->unk_78 * 194250.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_40, object, 0x20804040, -1, 1, data->unk_78 * 194250.0f, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case 0xB13 /* moby class 2835 */:
        distance = fast_vec_dist(g_camera_l02_position, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->unk_30, object, 0x40804040, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_40, object, 0x40804040, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->unk_30, object, 0x20804040, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_40, object, 0x20804040, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case MOBY_CLASS_TRAIN_WITH_RAIL:
        distance = fast_vec_dist(g_camera_l02_position, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->unk_30, object, 0x40804040, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_40, object, 0x40804040, -1, 0, data->unk_78 * 756000.0f, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->unk_30, object, 0x20804040, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_40, object, 0x20804040, -1, 1, data->unk_78 * 777000.0f, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case 0x127D /* moby class 4733 */:
        distance = fast_vec_dist(g_camera_l02_position, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->unk_30, object, 0x40202080, -1, 0, data->unk_78 * 294000.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_40, object, 0x40202080, -1, 0, data->unk_78 * 294000.0f, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->unk_30, object, 0x205696FF, -1, 1, data->unk_78 * 231000.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_40, object, 0x205696FF, -1, 1, data->unk_78 * 231000.0f, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case 0x1290 /* moby class 4752 */:
        distance = fast_vec_dist(g_camera_l02_position, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->unk_30, object, 0x40804020, -1, 0, data->unk_78 * 210000.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_40, object, 0x40804020, -1, 0, data->unk_78 * 210000.0f, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->unk_50, object, 0x40804020, -1, 0, data->unk_78 * 210000.0f, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->unk_30, object, 0x20905010, -1, 1, data->unk_78 * 210000.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_40, object, 0x20905010, -1, 1, data->unk_78 * 210000.0f, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->unk_50, object, 0x20905010, -1, 1, data->unk_78 * 210000.0f, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    }
}
