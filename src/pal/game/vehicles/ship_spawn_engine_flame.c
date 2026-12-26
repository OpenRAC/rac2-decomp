#include "common.h"
#include "structs/effect_record.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "globals/scene_playback_state.h"

extern void part_draw_sprite_trail(void *, void *, int, float, float, float, unsigned int);
extern void part_update_effect_records(void *);
extern void part_add_effect_record(void *, void *);
extern float g_engine_flame_offsets __attribute__((sda));
extern float g_engine_flame_velocity[4];
extern ScenePlaybackState g_scene_playback_state;

/* Draws one engine flame of the ship and adds a smoky puff behind it. */
void ship_spawn_engine_flame_pal(void *object, int index, int alternate)
{
 float pos[4], step[4], matrix[12], first[4], second[4], combined[4];
 EffectRecord effect;
 char *ship = object;
 unsigned long long next;
 float strength, count, radius, small, start, end, inner, outer, width;
 float *entry;
 int count1, count2, low, high;
 unsigned int color1, color2;
#ifdef OPENRAC_HOSTGEN
 /* OpenRAC: the new record's colour and alpha now (+0x30, +0x38) are never set here: it is drawn once
    with what the stack held, before part_update_effect_records sets them. Retail's stack held 0x001A0000 and 0x001C0000
    there at every spawn of a New Game flight, an alpha byte of 0, so that draw changes no pixel; the host's
    held float bits, a puff of alpha up to 0xFD at the engine every tick. */
 effect.unknown = 0x001A0000;
 effect.unknown2 = 0x001C0000;
#endif
 next = *(unsigned long long *)(*(char **)(ship + 0x5c) + 0x10);
 vec_fast_helper_e(first, *(unsigned long long *)(*(char **)(ship + 0x58) + 0x10));
 vec_fast_helper_e(second, next);
 scale_vector(first, first, (1.0f - *(float *)(ship + 0x44)) * (1.0f / 32768.0f));
 scale_vector(second, second, *(float *)(ship + 0x44) * (1.0f / 32768.0f));
 vec_copy_helper_b(combined, first, second);
 quaternion_to_rotation_basis(combined, matrix);
 multiply_matrix3x3(matrix, ship + 0xc0, matrix);
 entry = &g_engine_flame_offsets + index * 4;
 matrix_mul_vec3(pos, entry, matrix);
 FastVecAdd(pos, pos, ship + 0x10);
 strength = (float)*(unsigned char *)(ship + 0x95) * (entry[3] * (1.0f / 128.0f));
 count = strength * 5.0f;
 radius = strength * 0.06f + 0.06f;
 small = strength * 0.04f + 0.04f;
 count1 = FloatToInt(count + 25.0f);
 count2 = FloatToInt(count + 15.0f);
 start = strength * 0.375f + 0.375f;
 end = strength * 0.09999999403953552f + 0.09999999403953552f;
 inner = strength * 0.02499999850988388f + 0.02499999850988388f;
 outer = strength * 0.024999991059303284f + 0.175f;
 width = strength * 0.07499999552965164f + 0.07499999552965164f;
 color1 = FastTweenColor(0x40204080, 0x40205080, strength);
 color2 = FastTweenColor(-1, -1, strength);
 FastVecScale(step, matrix, -radius);
 part_draw_sprite_trail(pos, step, count1, start, end, width, color1);
 if (index == 0) {
  FastVecScale(step, matrix, -small);
  part_draw_sprite_trail(pos, step, count2, outer, inner, 0.07499999552965164f, color2);
 }
 part_update_effect_records(object);
 effect.start_color = FastTweenColor(0x2f7f, 0x7f7f, math_random_float_range(0.0f, 1.0f));
 if (alternate) { low = 24; high = 40; }
 else { low = 31; high = 63; }
 effect.max_alpha = math_random_int_range(low, high);
 effect.size = math_random_float_range(1.0f, 2.0f);
 qcopy(effect.position, pos);
 effect.position[0] += math_random_float_range(-0.025f, 0.025f);
 effect.position[1] += math_random_float_range(-0.025f, 0.025f);
 effect.position[2] += math_random_float_range(-0.025f, 0.025f);
 vec_clear_128(effect.velocity);
 qcopy(effect.velocity, g_engine_flame_velocity);
 effect.angle = math_random_angle();
 effect.turn = math_random_float_range(90.0f, 180.0f) * 0.0003490659f;
 effect.timer = effect.life = ((s32)(math_random_int_range(70, 90)) * 5 + 2) / 6;
 effect.texture = 5;
 effect.flags = 1;
 if (!alternate) effect.flags = ((g_scene_playback_state.frame % 2 + 1) << 1) | 1;
 part_add_effect_record(object, &effect);
}
