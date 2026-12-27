#include "common.h"
#include "pvars/swingshot_node.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/camera.h"
#include "globals/hero_state_block_data.h"

/* The private data of the object, as far as this file uses it. */

/* swingshot_node_update_l03_pal, the PAL copy of swingshot_node_update: the same C, where the turn rates
 * 0.0017453294f and 0.20943955f become 0.0025132746f and 0.25132746f, and the particle time
 * g_swingshot_particle_scale is read through the 50 Hz scale (x * 5 + 2) / 6 at both of its uses. */
extern Moby *g_moby_pool_start_l03 __attribute__((sda));
extern int g_level_frame_count_l03[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern unsigned char g_saved_mission_flags[] __attribute__((nosda));
extern float g_swingshot_particle_scale __attribute__((sda));
extern int g_swingshot_particle_type __attribute__((sda));
extern float g_swingshot_particle_size __attribute__((sda));
extern float g_swingshot_offset_scale __attribute__((sda));
extern void global_record_reset(void *);
extern float math_approach_target_with_direction_mode(void *, float, float, float, float, void *, int);
extern void *part_spawn_hero_relative(void *, void *, int, int, int, int, float);

/* Updates a Swingshot node moby: sets it up, aims it at the hero, shoots sparks, and re-arms it when its trigger turns on. (PAL: 50 Hz turn rates and spark times) */
void swingshot_node_update_l03_pal(Moby *object) {
    SwingshotNodeVars *state = object->pvars;
    Moby *related;
    Vec4f position;
    Vec4f velocity;
    float angle, direction;
    int color, random;
    unsigned short flags;
    float *angle_pointer;
    int frame;
    switch (object->state) {
    case 0:
        flags = object->flags | MOBY_IS_TARGET;
        object->flags = flags;
        if (state->needed_mission != -1 ||
            (state->linked_moby != -1 &&
             (related = &g_moby_pool_start_l03[state->linked_moby]) != 0 &&
             related->state != MOBY_FREE && related->state != MOBY_DELETED)) {
            object->update_dist = 0xFF;
            object->flags = flags | 0x41;
            object->state = SWINGSHOT_NODE_IS_HIDDEN;
        } else {
            set_moby_color(object, 0xC0, 0xC0, 0xC0);
            global_record_reset(object);
            object->state = SWINGSHOT_NODE_IS_READY;
        }
        break;
    case SWINGSHOT_NODE_IS_READY:
        if (object->oclass == MOBY_CLASS_SWINGSHOT_NODE_2) {
            angle_pointer = &object->rot[2];
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0],
                                  g_hero.motion.pos[1] - object->position[1]);
            math_approach_target_with_direction_mode(angle_pointer, angle, 0.0025132746f, 0.0025132746f, 0.25132746f, (unsigned char *)state + 0x38, 0);
            frame = g_level_frame_count_l03[0];
            if ((frame & 1) && object->in_view) {
                direction = 1.0f;
                if (frame & 4)
                    direction = -1.0f;
                vec_scale_to_length(&position, object->rot_rows[1], direction * g_swingshot_offset_scale);
                vec_scale_to_length(&velocity, &position, -2.0f / ((g_swingshot_particle_scale * 5.0f + 2.0f) * 0.16666667f));
                FastVecAdd(&position, &position, object->position);
                color = FloatToInt((g_swingshot_particle_scale * 5.0f + 2.0f) * 0.16666667f) & 0xFF;
                random = math_random_int_below(0xFF) & 0xFF;
                part_spawn_hero_relative(&position, &velocity, g_swingshot_particle_type, color, random, 0, g_swingshot_particle_size);
            }
        }
        if (g_hero.state.current != HERO_STATE_GRAPPLE_SWING)
            cam_update_aim_target_candidate(object);
        break;
    case SWINGSHOT_NODE_IS_HIDDEN:
        if (g_saved_mission_flags[state->needed_mission + g_current_map_index[0] * 16] == 0) {
            if (state->linked_moby == -1)
                return;
            related = &g_moby_pool_start_l03[state->linked_moby];
            if (related && related->state != MOBY_FREE && related->state != MOBY_DELETED)
                return;
        }
        object->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
        moby_fuse_linked_objects(object, object->position, object->rot, 0, 0);
        state->needed_mission = -1;
        object->state = 0;
        break;
    default:
        break;
    }
}
