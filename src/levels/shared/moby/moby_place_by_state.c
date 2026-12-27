#include "common.h"
#include "enums/text_id.h"
#include "missions.h"
#include "enums/progress_flag.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "pvars/portal.h"
#include "pvars/ranged_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/particles.h"

extern void *g_billboard_quad_texture __attribute__((sda));

extern float g_billboard_quad_size_a __attribute__((sda));

extern float g_billboard_quad_param_c __attribute__((sda));

extern float g_billboard_quad_size_b __attribute__((sda));

extern char *g_arena_challenge_table_2[1] __attribute__((sda));

extern int arena_get_challenge_save_index(int);

extern unsigned char g_game_flag_table[0x100];

/* Draws a billboard at the moby's position in states 2 and 3, with a different size for each
   state. */
void moby_place_by_state(Moby *object) {
    if (object->state == 3)
        gfx_draw_billboard_quad_l00(object->position, g_billboard_quad_texture, g_billboard_quad_size_a, g_billboard_quad_param_c);
    else if (object->state == 2)
        gfx_draw_billboard_quad_l00(object->position, g_billboard_quad_texture, g_billboard_quad_size_b, g_billboard_quad_param_c);
}

extern float g_spark_direction_scale __attribute__((sda));

extern float g_spark_facing_threshold __attribute__((sda));

extern int g_spark_color_word __attribute__((sda));

extern float g_spark_fade_param_a __attribute__((sda));

extern float g_spark_fade_param_b __attribute__((sda));

extern CameraSystem g_camera_l02;

/* The second declaration of the kind's helper in this unit: it takes the packed
   word where the call above takes a pointer. */

/* The 24-bit mask is written as 0xFFFFFF: the assembler expands `li` for 0xFF0000
   into `lui $v0,0xFF` and `ori $v0,$v0,0xFFFF`, so the register holds 0xFFFFFFFF. */
/* Spawns a fading spark from an object when the player is looking at it from far enough away. The spark color fades with distance. */
void part_spawn_fading_spark(void *owner)
{
    Moby *object = owner;
    void *direction = object->rot_rows[2];
    VecQuad spawn_point;
    VecQuad to_camera;
    float dot;
    int color_word;
    int alpha;

    FastVecScale(&spawn_point, direction, g_spark_direction_scale);
    FastVecAdd(&spawn_point, &spawn_point, object->position);
    FastVecSub(&to_camera, g_camera_l02.pos, object->position);
    vec_scale_to_length(&to_camera, &to_camera, 1.0f);
    dot = FastVecDot(&to_camera, direction);
    if (g_spark_facing_threshold < dot) {
        color_word = g_spark_color_word;
        dot = dot * dot;
        alpha = (int)(dot * (float)(color_word >> 24));
        gfx_draw_billboard_quad_l00(&spawn_point, (color_word & 0xFFFFFF) | (alpha << 24), g_spark_fade_param_a,
                            g_spark_fade_param_b);
    }
}

/* The kind's table gives a count; the kind's own helper gives the kind's id. */

/* The byte table the count is read from, at its address in the boot's resident memory. */

/* Returns an arena challenge entry's value at 0xC, multiplied by 0.3 for each count in its save
   byte and kept between 500 and the base value; times 10 when the global byte flag is set.
   Probably the bolt prize. */
int moby_compute_scaled_entry_value(int entry) {
    float value;
    int i = 0;

    value = IntToFloat(*(int *)(g_arena_challenge_table_2[entry] + 0xC));
    while (i < g_game_flag_table[arena_get_challenge_save_index(entry)]) {
        value *= 0.3f;
        i++;
    }
    {
        float base_value = (float)*(int *)(g_arena_challenge_table_2[entry] + 0xC);

        if (base_value < value)
            value = base_value;
        else if (value < 500.0f)
            value = 500.0f;
    }
    if (is_challenge_mode() != 0)
        value *= 10.0f;
    return FloatToInt(value);
}

/* Returns an arena challenge entry's value at 0x10, multiplied by 0.33333 for each count in its
   save byte, kept between 5 and the base value, then times 32. */
int moby_compute_scaled_entry_value_shifted(int entry) {
    float value;
    int i = 0;

    value = IntToFloat(*(int *)(g_arena_challenge_table_2[entry] + 0x10));
    while (i < g_game_flag_table[arena_get_challenge_save_index(entry)]) {
        value *= 0.33333f;
        i++;
    }
    {
        float base_value = (float)*(int *)(g_arena_challenge_table_2[entry] + 0x10);

        if (base_value < value)
            value = base_value;
        else if (value < 5.0f)
            value = 5.0f;
    }
    return FloatToInt(value) << 5;
}

/* The level's 0x80-byte placement records, whose direction sits at +0x30. */
extern Cuboid *g_cuboids_l02;

/* Aligns the actor with the record its state names: the -1 case builds a direction from the
   +0x1F0 axis and the +0x340 vector and picks the 1.5-scaled or negated one by the sign of the
   dot product; the other case uses the 0x80-byte record from the boot table. The shared tail
   copies the +0x340 vector to the stack and hands it to the level's nine-place routine. */
int moby_compute_aligned_direction(Moby *object, char *output)
{
    RangedEnemyVars *pvars = object->pvars;
    VecQuad scratch, axis, side_offset, opposite_offset, from_pivot;
    int result;

    if (pvars->home_cuboid == -1) {
        FastVecSub((float *)&scratch, pvars->aim.position, pvars->target);
        set_vector_unit_z(&axis);
        FastVecCross(&side_offset, &scratch, &axis);
        vec_scale_to_length((char *)&side_offset, (char *)&side_offset, 1.5f);
        FastVecScale(&opposite_offset, &side_offset, -1.0f);
        FastVecSub((float *)&from_pivot, object->position, pvars->target);
        if (FastVecDot(&from_pivot, &side_offset) < 0.0f) {
            FastVecAdd(output, &side_offset, pvars->target);
            result = 1;
        } else {
            FastVecAdd(output, &opposite_offset, pvars->target);
            result = 0;
        }
    } else {
        FastVecSub((float *)&scratch, pvars->aim.position,
                      (float *)g_cuboids_l02[pvars->home_cuboid].position);
        result = 1;
        vec_set_length_xy((char *)&scratch, (char *)&scratch,
                      FastVecLength(&g_cuboids_l02[pvars->home_cuboid]));
        FastVecAdd(output, &scratch, g_cuboids_l02[pvars->home_cuboid].position);
        FastVecSub((float *)&axis, output, object->position);
        if (!(0.0f <= FastVecDot(&axis, object->rot_rows[1])))
            result = 0;
    }
    scratch = *(VecQuad *)pvars->target;
    path_clamp_move_to_area(&scratch, output, output, pvars->path, pvars->move.radius);
    return result;
}

extern Moby *g_moby_pool_start_l02 __attribute__((sda));

extern int g_current_map_index[] __attribute__((sda));
extern unsigned char g_saved_mission_flags[];
extern unsigned char g_game_flag_table[];
extern unsigned char g_map_visited_flags[] __attribute__((sda));
extern RequestQueue g_request_queue_l02;

/* Update for a portal moby. On the first frame it sets up its look and level link; later it sends the hero to the linked level when they step into it. */
void portal_update(Moby *obj) {
    PortalVars *vars = obj->pvars;
    float delta[4];
    int dest_level;

    switch (obj->state) {
    case 0: {
        int level_row;
        if (obj->next_seq != 2) anim_start_blended(obj, 2, 0, 1);
        moby_set_state(obj, 1, -1);
        obj->update_dist = 255;
        if (g_current_map_index[0] == LEVEL_JAMMING_ARRAY) obj->draw_dist = 255;
        qcopy(vars->start_position, obj->position);
        qcopy(vars->start_rotation, obj->rot);
        level_row = g_current_map_index[0] << 4;
        vars->is_done = g_saved_mission_flags[obj->mission + level_row] >> 7;
        if (g_saved_mission_flags[obj->mission + level_row] & 0x80) {
            if (vars->linked_moby) moby_switch(&g_moby_pool_start_l02[vars->linked_moby], 1);
        }
        if (g_current_map_index[0] == LEVEL_MAKTAR_NEBULA && g_game_flag_table[PROGRESS_SHIP_ARRIVAL_SCENE] == 26) {
            state_set_flag_one();
            g_game_flag_table[PROGRESS_SHIP_ARRIVAL_SCENE] = 1;
            part_start_record_effect_by_index(vars->first_record, vars->second_record);
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
            if (g_map_visited_flags[4] && !g_game_flag_table[PROGRESS_MAKTAR_LINE_PLAYED]) {
                g_game_flag_table[PROGRESS_MAKTAR_LINE_PLAYED] = 1;
                snd_play_indexed(4);
            }
        }
    }
    case 1:
        if (g_hero.ground_moby == obj && g_hero.grounded_frames) {
            FastVecSub(delta, g_hero.motion.pos, obj->position);
            vec_transform_by_object_or_given(obj, delta, delta, 0);
            if (delta[2] < -0.6f) {
                int currentLevel;
                currentLevel = g_current_map_index[0];
                g_hero.jump_lock_timer = 2;
                dest_level = 2;
                if (currentLevel == LEVEL_JAMMING_ARRAY) {
                    TryClaimNotice(8, TEXT_RETURN_TO_THE_MEGACORP_SPACE_CASINO, 1);
                } else {
                    TryClaimNotice(8, MISSION_IS_DONE_ON(currentLevel, obj->mission) ? TEXT_RETURN_TO_DISABLED_JAMMING_ARRAY : TEXT_SABOTAGE_THE_THUGS_4_LESS_JAMMING_ARRAY, 1);
                    dest_level = 26;
                }
                if (g_pad_state.pressed & PAD_TRIANGLE) {
                    level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
                    level_leave_for(dest_level, 1);
                    if (dest_level == 26) g_game_flag_table[PROGRESS_JAMMING_ARRAY_FOUND] = 1;
                }
            }
        }
        if (g_current_map_index[0] == LEVEL_JAMMING_ARRAY && (g_saved_mission_flags[0x1a0 + obj->mission] & 0x80)) {
            if (g_map_visited_flags[4]) return;
            if (req_push_queue(&g_request_queue_l02, 0xa7)) {
                req_push_queue(&g_request_queue_l02, 4);
                req_push_queue(&g_request_queue_l02, 0xa8);
                req_launch_queued(&g_request_queue_l02);
                cutscene_set_end_callback(moby_call_helper_two_one, obj);
                g_hero.vent_updraft = 0;
                moby_mark_flag_and_append_to_list(4);
                moby_set_state(obj, 3, -1);
            }
        }
        break;
    }
}
