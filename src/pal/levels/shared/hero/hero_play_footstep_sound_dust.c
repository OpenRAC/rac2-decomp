#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
extern int g_current_map_index MACRO_ADDR;
extern int FloatToInt(float);
extern int snd_start_from_weights(int, int, int, int, int, int);
extern void moby_transform_joint_to_world(char *, int, char *);
extern float FastCos(float);
extern float FastSin(float);
extern float coll_probe_ground_height_below(void *, int, float);
extern float FastAddRotations(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
typedef struct Obj_L00_0033BA68 Obj_L00_0033BA68;
extern Obj_L00_0033BA68 *part_spawn_glow_effect_pal(char *, int, float);

/* Plays a footstep sound for one foot and, on some ground, spawns a dust puff at that foot (PAL). */
void hero_play_footstep_sound_dust_pal(int kind, int side, int play_sound, int duration) {
    float point[4];
    float offset[4];
    float heading;
    int special;
    int ticks;
    if (play_sound) {
        special = 0;
        if ((int)g_hero.items[1].moby) {
            int mode = g_hero.items[1].item_id;
            if ((unsigned int)(mode - 19) < 2 || mode == 54)
                special = 1;
        }
        ticks = FloatToInt((float)((duration << 10) / 30));
        snd_start_from_weights(kind, side, special, 0, (int)g_hero.moby, ticks);
    }
    if (g_current_map_index == 7) {
        if (g_hero.ground_sound_class == 0) goto effect;
    }
    if (g_current_map_index != 19) return;
    if (g_hero.ground_sound_class != 2) return;
effect:
    moby_transform_joint_to_world(g_hero.moby, side + 22, (char *)point);
    point[0] += FastCos(g_hero.motion.rot[2]) * 0.05f;
    point[1] += FastSin(g_hero.motion.rot[2]) * 0.05f;
    point[2] = coll_probe_ground_height_below(point, 0, 0.5f) + 0.057f;
    heading = g_hero.motion.rot[2];
    if (g_hero.state.current == HERO_STATE_IDLE || g_hero.state.control_mode == HERO_MODE_JUMP) {
        if (side == 0) {
            heading = FastAddRotations(heading, 0.436332345f);
            vec_scale_to_length(offset, (&g_hero.rot_matrix[4]), 0.037f);
            FastVecAdd(point, point, offset);
        } else {
            heading = FastAddRotations(heading, -0.436332345f);
            vec_scale_to_length(offset, (&g_hero.rot_matrix[4]), -0.037f);
            FastVecAdd(point, point, offset);
        }
    }
    part_spawn_glow_effect_pal((char *)point, !side, heading);
}
