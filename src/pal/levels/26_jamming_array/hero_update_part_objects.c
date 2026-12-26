#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/moby.h"

extern struct Particle *part_spawn_trail(void *position, void *start_velocity, void *end_velocity, int start_color,
    int end_color, int in_frames, int mid_frames, int out_frames, int texture);

typedef struct {
    char pad[0x30];
    int mode, timer;
    char gap38[0x44 - 0x38];
    short count;
    char gap46[0x18C - 0x46];
    char *parts[0];
} Hero;
extern Hero g_hero_part_state;
extern int g_current_map_index[] __attribute__((sda));
extern float g_part_offset_positions[][4] SDATA(D_L26_001A9450);
extern float g_part_acceleration_params[] __attribute__((sda));
extern float D_L26_001A9420_gp SDATA(D_L26_001A9420);
extern unsigned int g_part_color_range[] __attribute__((sda));
extern unsigned int D_L26_001A9428_gp SDATA(D_L26_001A9428);
extern int g_part_kind_range[] __attribute__((sda));
extern int D_L26_001A9430_gp SDATA(D_L26_001A9430);
extern void update_equipment_pieces_pal(void *);

/* hero_update_part_objects_pal, the PAL copy of hero_update_part_objects: the same C, where the id 4000 call also
   requires g_current_map_index != 51, its angle and the particle velocity scale by 6/5, the timer limit is 217
   and kind, duration and size take the 50 Hz scale. UpdateEquipmentPieces becomes update_equipment_pieces_pal. The
   bounds after the first three are read at offsets from g_part_kind_range and -1 is passed directly:
   the offset form keeps those absolute macro loads out of call delay slots, and a local for -1 moves
   the stack argument's store after the register moves. */
void hero_update_part_objects_pal(void) {
    Vec4 transform[4];
    Vec4 position;
    Vec4 velocity;
    Vec4 acceleration;
    Hero *hero;
    char **slot;
    char *object;
    Particle *effect;
    unsigned int color;
    int kind;
    int duration;
    int size;
    int i;
    int j;
    anim_start_startup_animations();
    for (i = 0; i < g_hero_part_state.count; i++) {
        hero = &g_hero_part_state;
        slot = &hero->parts[i];
        object = *slot;
        if (object && ((Moby *)object)->oclass == 0xE29) {
            ((Moby *)object)->flags |= 0x800;
        }
        if (((Moby *)object)->oclass == 0xD54) update_equipment_pieces_pal(object);
        if (object && *(short *)(object + 0xAA) == 4000 && g_current_map_index[0] != 51 && *(char **)(object + 0x68))
            math_store_angle_update_result(object, (float *)(*(char **)(object + 0x68) + 0xC),
                              (int)0x80AAAAD2, (int)0x80396464, 0.07330384f);
    }
    if (g_current_map_index[0] == 26 && g_hero_part_state.mode == 0 && g_hero_part_state.timer < 217) {
        object = g_hero_part_state.parts[3];
        moby_transform_joint_point(object, 0, (char *)transform);
        object += 0x10;
        qcopy((transform + 3), object);
        for (j = 0; j < 8; j++) {
            transform_vector(&position, g_part_offset_positions[j & 1], transform);
            vec_scale_to_length(&velocity, transform, 0.080000006f);
            velocity.f[3] = D_L26_001A9420_gp;
            qzero_nc(&acceleration);
            acceleration.f[3] = g_part_acceleration_params[1];
            color = FastTweenColor(D_L26_001A9428_gp, g_part_color_range[1], math_random_float_range(0.0f, 1.0f));
            {
                unsigned int rgb = color & 0xFFFFFF;
                kind = (math_random_int_range(D_L26_001A9430_gp, g_part_kind_range[1]) * 5 + 2) / 6;
                duration = (math_random_int_range(g_part_kind_range[2], g_part_kind_range[3]) * 5 + 2) / 6;
                size = (math_random_int_range(g_part_kind_range[4], g_part_kind_range[5]) * 5 + 2) / 6;
                effect = part_spawn_trail(&position, &velocity, &acceleration, color, rgb,
                                       kind, duration, size, -1);
                if (effect) effect->draw_range = FloatToInt(2.0f) - 16;
            }
        }
    }
}
