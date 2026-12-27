#include "common.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "pvars/lamp_glow_effects.h"

/* The private data of the object, as far as this file uses it. */

/* Model-specific lamp glow rendering; calls retain all eight GPR inputs. */
extern int g_current_map_index __attribute__((sda));
extern CameraSystem g_camera_l02;
/* Retail consumes all eight GPR inputs, including the culling range in t3. */
extern void *part_spawn_object_following_effect(void *, void *, u32, float, int, int, float, int, int, int);

/* Draws the glow of lamp-style mobys and plays their hum sound. */
void UpdateLampGlowEffects(Moby *object) {
    LampGlowEffectsVars *data = object->pvars;
    short kind = object->oclass;
    float distance;
    if (kind == MOBY_CLASS_SCENERY_SHIP || kind == MOBY_CLASS_LAMP_CONTROLLER || kind == MOBY_CLASS_LAMP_CONTROLLER_4 || kind == MOBY_CLASS_TRAIN_WITH_RAIL) {
        if (g_current_map_index != LEVEL_BOLDAN) {
            VoicePoolRow *event = VOICE_ROW(data->sound);
            if ((char *)event->voice.moby != object || !event->voice.state)
                data->sound = PlayMobySound(0, 4, object);
        }
    }
    if (object->oclass == MOBY_CLASS_LAMP_CONTROLLER_4) {
        if (FastDecTimer(&data->timer)) {
            data->timer = 35;
            data->is_blinking = data->is_blinking == 0;
        }
        object->glow_color = FastTweenColor(object->glow_color, 0x50000046, 0.15f);
    }
    if (g_current_map_index == LEVEL_BOLDAN && g_hero.motion.pos[2] > 89.0f)
        return;
    kind = object->oclass;
    switch (kind) {
    case MOBY_CLASS_LAMP_CONTROLLER:
        distance = fast_vec_dist(g_camera_l02.pos, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x40804040, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x40804040, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_c, object, 0x40804040, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x20804040, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x20804040, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_c, object, 0x20804040, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case MOBY_CLASS_SCENERY_SHIP:
        distance = fast_vec_dist(g_camera_l02.pos, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x405696FF, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x405696FF, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x205696FF, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x205696FF, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case MOBY_CLASS_LAMP_CONTROLLER_3:
        distance = fast_vec_dist(g_camera_l02.pos, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x405696FF, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x405696FF, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x205696FF, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x205696FF, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case MOBY_CLASS_LAMP_CONTROLLER_9:
        distance = fast_vec_dist(g_camera_l02.pos, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x40804040, data->glow_size * 340200.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x40804040, data->glow_size * 340200.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x20804040, data->glow_size * 194250.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x20804040, data->glow_size * 194250.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case MOBY_CLASS_LAMP_CONTROLLER_2:
        distance = fast_vec_dist(g_camera_l02.pos, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x40804040, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x40804040, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x20804040, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x20804040, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case MOBY_CLASS_TRAIN_WITH_RAIL:
        distance = fast_vec_dist(g_camera_l02.pos, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x40804040, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x40804040, data->glow_size * 756000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x20804040, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x20804040, data->glow_size * 777000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case MOBY_CLASS_LAMP_CONTROLLER_5:
        distance = fast_vec_dist(g_camera_l02.pos, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x40202080, data->glow_size * 294000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x40202080, data->glow_size * 294000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x205696FF, data->glow_size * 231000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x205696FF, data->glow_size * 231000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    case MOBY_CLASS_LAMP_CONTROLLER_7:
        distance = fast_vec_dist(g_camera_l02.pos, object->position);
        if (distance < (float)data->to_camera_90) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x40804020, data->glow_size * 210000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x40804020, data->glow_size * 210000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
            part_spawn_object_following_effect(data->lamp_point_c, object, 0x40804020, data->glow_size * 210000.0f, -1, 0, 0.5f, 2, 0, data->to_camera_90);
        }
        if (distance < (float)data->to_camera_94) {
            part_spawn_object_following_effect(data->lamp_point_a, object, 0x20905010, data->glow_size * 210000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_b, object, 0x20905010, data->glow_size * 210000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
            part_spawn_object_following_effect(data->lamp_point_c, object, 0x20905010, data->glow_size * 210000.0f, -1, 1, 0.6f, 2, 0, data->to_camera_94);
        }
        break;
    }
}
