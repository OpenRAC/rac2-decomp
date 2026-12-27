#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/moby.h"
#include "globals/hero_part_state.h"

extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);

extern ScenePlaybackState g_scene_playback_state_l26;
extern int g_current_map_index[] __attribute__((sda));
extern float g_part_offset_positions[][4] SDATA(D_L26_001A9450);
extern float g_part_acceleration_params[] __attribute__((sda));
extern float g_part_acceleration_params_gp SDATA(D_L26_001A9420);
extern unsigned int g_part_color_range[] __attribute__((sda));
extern unsigned int g_part_color_range_gp SDATA(D_L26_001A9428);
extern int g_part_kind_range[] __attribute__((sda));
extern int g_part_kind_range_gp SDATA(D_L26_001A9430);
extern int g_part_duration_range[] __attribute__((sda));
extern int g_part_size_range[] __attribute__((sda));
extern void UpdateEquipmentPieces_us2(void *);

/* hero_update_part_objects_us2, the USA v2.00 copy of hero_update_part_objects: the same C, where the id 4000 call
   to math_store_angle_update_result also requires g_current_map_index != 51, and UpdateEquipmentPieces becomes UpdateEquipmentPieces_us2. */
void hero_update_part_objects_us2(void) {
    Vec4 transform[4];
    Vec4 position;
    Vec4 velocity;
    Vec4 acceleration;
    ScenePlaybackState *hero;
    char **slot;
    char *object;
    Particle *effect;
    unsigned int color;
    int kind;
    int duration;
    int size;
    int i;
    int j;
    int flags = -1;
    anim_start_startup_animations();
    for (i = 0; i < g_scene_playback_state_l26.count; i++) {
        hero = &g_scene_playback_state_l26;
        slot = (char * *)&hero->objects[i];
        object = *slot;
        if (object && ((Moby *)object)->oclass == 0xE29) {
            ((Moby *)object)->flags |= 0x800;
        }
        if (((Moby *)object)->oclass == 0xD54) UpdateEquipmentPieces_us2(object);
        if (object && *(short *)(object + 0xAA) == MOBY_CLASS_TV_SCREENS && g_current_map_index[0] != 51 && *(char **)(object + 0x68))
            math_store_angle_update_result(object, (float *)(*(char **)(object + 0x68) + 0xC),
                              (int)0x80AAAAD2, (int)0x80396464, PER_SEC(DEG(210)));
    }
    if (g_current_map_index[0] == LEVEL_JAMMING_ARRAY && g_scene_playback_state_l26.selected == 0 && g_scene_playback_state_l26.frame < 260) {
        object = g_scene_playback_state_l26.objects[3];
        moby_transform_joint_point(object, 0, transform);
        object += 0x10;
        qcopy((transform + 3), object);
        for (j = 0; j < 8; j++) {
            transform_vector(&position, g_part_offset_positions[j & 1], transform);
            vec_scale_to_length(&velocity, transform, PER_SEC(4));
            velocity.f[3] = g_part_acceleration_params_gp;
            qzero_nc(&acceleration);
            acceleration.f[3] = g_part_acceleration_params[1];
            color = FastTweenColor(g_part_color_range_gp, g_part_color_range[1], math_random_float_range(0.0f, 1.0f));
            {
                unsigned int rgb = color & 0xFFFFFF;
                kind = math_random_int_range(g_part_kind_range_gp, g_part_kind_range[1]);
                duration = math_random_int_range(g_part_duration_range[0], g_part_duration_range[1]);
                size = math_random_int_range(g_part_size_range[0], g_part_size_range[1]);
                effect = part_spawn_trail(&position, &velocity, &acceleration, color, rgb,
                                       kind, duration, size, flags);
                if (effect) effect->draw_range = FloatToInt(2.0f) - 16;
            }
        }
    }
}
