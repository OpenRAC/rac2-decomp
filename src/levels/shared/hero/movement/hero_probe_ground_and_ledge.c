/* func_L00_002C2DE8 (708 bytes, 27 places), in its own -G8 unit: the frame counter
 * D_L00_001B19C8 is one .sdata word, read as a lui/lw macro in ordinary flow and through $gp
 * in a delay slot (the reload after the % 3 guard, docs/build/compiler-notes.md, "a division guard
 * ends the redundant-insn search"). */
#include "common.h"
#include "structs/hero.h"
typedef struct {
    unsigned char pad0[0x18]; void *object;
    unsigned char pad1[4]; float hit_position[4];
    unsigned char pad2[0x10]; float direction[4];
} SceneProbeState;
extern SceneProbeState g_collision_result;

extern int g_frame_l00_counter MACRO_ADDR;
extern void ref_L00_002C2DE8_00(void);
extern int hero_test_reach_blend(float *, float, float);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float, float);
extern int moby_is_in_special_class_range(void *);
extern void hero_build_relative_point(float *, float, float, int, float);
extern int CollLine(void *, void *, int, void *, int);
extern float fast_vec_dist(void *, void *);
extern int coll_test_point(void *, int, void *, float);

/* Every few frames, checks the ground and ledges around the hero and records what it finds,
 * such as a nearby target and whether there is room to step forward. */
void hero_probe_ground_and_ledge(void)
{
    float first[4], second[4], probe[4];
    if (g_hero.tilt_disabled != 0) return;
    ref_L00_002C2DE8_00();
    if (g_frame_l00_counter % 3 == 0) {
        g_hero.wall_probe_distance = 4.0f;
        g_hero.wall_is_crate = 0;
        g_hero.wall_is_moby = 0;
        if (hero_test_reach_blend(&g_hero.wall_probe_distance, 0.7f, 4.0f)) {
            g_hero.wall_normal_pitch = fast_arc_tan(g_collision_result.direction[2], vec_length_xy(g_collision_result.direction));
            if (g_collision_result.object) {
                g_hero.wall_is_moby = 1;
                if (moby_is_in_special_class_range(g_collision_result.object)) g_hero.wall_is_crate = 1;
            }
        }
    }
    if (g_frame_l00_counter % 5 == 0) {
        int hit;
        float distance, offset;
        g_hero.edge_ahead = 0;
        g_hero.edge_drop_depth = 0.0f;
        if (g_hero.grounded_frames == 0) return;
        hero_build_relative_point(first, 1.1f, 0.0f, 1, 1.0f);
        hero_build_relative_point(second, 1.1f, 0.0f, 1, -20.0f);
        if (second[2] < 0.5f) second[2] = 0.5f;
        distance = 20.0f;
        hit = CollLine(first, second, 2, g_hero.moby, 0);
        if (hit) distance = fast_vec_dist(first, g_collision_result.hit_position);
        if (!hit || 3.0f < distance) {
            offset = -0.4f;
            do {
                hero_build_relative_point(probe, offset + 1.1f, 0.0f, 1, 0.0f);
                if (!coll_test_point(probe, 2, 0, g_hero.capsule_radius)) {
                    g_hero.edge_ahead = 1;
                    if (!hit) g_hero.edge_drop_depth = 20.0f;
                    else g_hero.edge_drop_depth = distance;
                    g_hero.edge_probe_offset = g_hero.capsule_radius + offset;
                    if (g_hero.edge_probe_offset < 0.0f) g_hero.edge_probe_offset = 0.0f;
                    return;
                }
                offset += 0.1f;
            } while (offset < 0.5f);
        }
    }
}
