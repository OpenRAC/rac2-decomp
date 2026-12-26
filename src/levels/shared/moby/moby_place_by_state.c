#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyComputeVars {
    /* 0x00 */ u8 pad_00[0x100];
    /* 0x100 */ f32 radius;
    /* 0x104 */ u8 pad_104[0xEC];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ u8 pad_200[0x118];
    /* 0x318 */ s32 path;
    /* 0x31C */ u8 pad_31C[0x18];
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ u8 pad_338[0x8];
    /* 0x340 */ f32 unk_340[4];
} MobyComputeVars;

/* The private data of the object, as far as this file uses it. */
typedef struct PortalVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x6];
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
} PortalVars;

extern void gfx_l00_draw_billboard_quad(void *, void *, float, float);

extern void *g_billboard_quad_texture __attribute__((sda));

extern float g_billboard_quad_size_a __attribute__((sda));

extern float g_billboard_quad_param_c __attribute__((sda));

extern float g_billboard_quad_size_b __attribute__((sda));

extern char *g_arena_challenge_table_2[1] __attribute__((sda));

extern float IntToFloat(int);

extern int FloatToInt(float);

extern int arena_get_challenge_save_index(int);

extern int flag_is_byte_set(void);

extern unsigned char g_game_flag_table[0x100];

/* Draws a billboard at the moby's position in states 2 and 3, with a different size for each
   state. */
void moby_place_by_state(char *object) {
    if (*(unsigned char *)(object + 0x20) == 3)
        gfx_l00_draw_billboard_quad(object + 0x10, g_billboard_quad_texture, g_billboard_quad_size_a, g_billboard_quad_param_c);
    else if (*(unsigned char *)(object + 0x20) == 2)
        gfx_l00_draw_billboard_quad(object + 0x10, g_billboard_quad_texture, g_billboard_quad_size_b, g_billboard_quad_param_c);
}

#ifndef RAC2_T_TI128_L02
#define RAC2_T_TI128_L02
typedef int TI128 __attribute__((mode(TI)));
#endif

extern float g_spark_direction_scale __attribute__((sda));

extern float g_spark_facing_threshold __attribute__((sda));

extern int g_spark_color_word __attribute__((sda));

extern float g_spark_fade_param_a __attribute__((sda));

extern float g_spark_fade_param_b __attribute__((sda));

extern char g_camera_l02_position[];

extern void FastVecScale(void *, void *, float);

extern void FastVecAdd(void *, void *, void *);

extern void FastVecSub(void *, void *, void *);

extern void vec_scale_to_length(void *, void *, float);

extern float FastVecDot(void *, void *);

/* The second declaration of the kind's helper in this unit: it takes the packed
   word where the call above takes a pointer. */
extern void func_L00_00325AE8_1(void *, int, float, float);

/* The 24-bit mask is written as 0xFFFFFF: the assembler expands `li` for 0xFF0000
   into `lui $v0,0xFF` and `ori $v0,$v0,0xFFFF`, so the register holds 0xFFFFFFFF. */
/* Spawns a fading spark from an object when the player is looking at it from far enough away. The spark color fades with distance. */
void part_spawn_fading_spark(void *owner)
{
    void *object = owner;
    void *direction = (char *)object + 0xE0;
    TI128 spawn_point;
    TI128 to_camera;
    float dot;
    int color_word;
    int alpha;

    FastVecScale(&spawn_point, direction, g_spark_direction_scale);
    FastVecAdd(&spawn_point, &spawn_point, (char *)object + 0x10);
    FastVecSub(&to_camera, g_camera_l02_position, (char *)object + 0x10);
    vec_scale_to_length(&to_camera, &to_camera, 1.0f);
    dot = FastVecDot(&to_camera, direction);
    if (g_spark_facing_threshold < dot) {
        color_word = g_spark_color_word;
        dot = dot * dot;
        alpha = (int)(dot * (float)(color_word >> 24));
        func_L00_00325AE8_1(&spawn_point, (color_word & 0xFFFFFF) | (alpha << 24), g_spark_fade_param_a,
                            g_spark_fade_param_b);
    }
}

/* func_L02_004013C0 is defined in L02_004013C0-g8.c. */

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
    if (flag_is_byte_set() != 0)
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

extern void set_vector_unit_z(void *);
extern void FastVecCross(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_set_length_xy(void *, void *, float);
extern void path_clamp_move_to_area(void *, char *, char *, int, float);

/* The level's 0x80-byte placement records, whose direction sits at +0x30. */
extern char *g_matrix_l02_record_table;

/* Aligns the actor with the record its state names: the -1 case builds a direction from the
   +0x1F0 axis and the +0x340 vector and picks the 1.5-scaled or negated one by the sign of the
   dot product; the other case uses the 0x80-byte record from the boot table. The shared tail
   copies the +0x340 vector to the stack and hands it to the level's nine-place routine. */
int moby_compute_aligned_direction(Moby *object, char *output)
{
    MobyComputeVars *pvars = object->pvars;
    TI128 scratch, axis, side_offset, opposite_offset, from_pivot;
    int result;

    if (pvars->unk_334 == -1) {
        FastVecSub((float *)&scratch, pvars->unk_1F0, pvars->unk_340);
        set_vector_unit_z(&axis);
        FastVecCross(&side_offset, &scratch, &axis);
        vec_scale_to_length((char *)&side_offset, (char *)&side_offset, 1.5f);
        FastVecScale(&opposite_offset, &side_offset, -1.0f);
        FastVecSub((float *)&from_pivot, object->position, pvars->unk_340);
        if (FastVecDot(&from_pivot, &side_offset) < 0.0f) {
            FastVecAdd(output, &side_offset, pvars->unk_340);
            result = 1;
        } else {
            FastVecAdd(output, &opposite_offset, pvars->unk_340);
            result = 0;
        }
    } else {
        FastVecSub((float *)&scratch, pvars->unk_1F0,
                      (float *)(g_matrix_l02_record_table + (pvars->unk_334 << 7) + 0x30));
        result = 1;
        vec_set_length_xy((char *)&scratch, (char *)&scratch,
                      FastVecLength(g_matrix_l02_record_table + (pvars->unk_334 << 7)));
        FastVecAdd(output, &scratch, g_matrix_l02_record_table + (pvars->unk_334 << 7) + 0x30);
        FastVecSub((float *)&axis, output, object->position);
        if (!(0.0f <= FastVecDot(&axis, object->rot_rows[1])))
            result = 0;
    }
    scratch = *(TI128 *)pvars->unk_340;
    path_clamp_move_to_area(&scratch, output, output, pvars->path, pvars->radius);
    return result;
}


extern char *g_moby_l02_pool __attribute__((sda));

extern int g_current_map_index[] __attribute__((sda));
extern unsigned char g_moby_group_flags[];
extern unsigned char g_game_flag_table[];
extern unsigned char g_map_visited_flags[] __attribute__((sda));
extern unsigned int g_pad_held_flags __attribute__((nosda));
extern unsigned char g_message_queue[];
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void moby_set_flag_bit(void *, int);
extern void state_set_flag_one(void);
extern void part_start_record_effect_by_index(int, int);
extern void level_capture_checkpoint_state(void *, void *);
extern void snd_play_indexed(int);
extern void vec_transform_by_object_or_given(void *, void *, void *, int);
extern int TryClaimNotice(int, int, int);
extern void data_set_small_value_and_refresh(int, int);
extern int req_push_queue(void *, int);
extern int req_launch_queued(void *);
extern void moby_call_helper_two_one(void);
extern void game_set_stored_value_pair(void (*)(void), void *);
extern void moby_mark_flag_and_append_to_list(int);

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
        if (g_current_map_index[0] == 26) obj->draw_dist = 255;
        qcopy(vars->unk_20, obj->position);
        qcopy(vars->unk_30, obj->rot);
        level_row = g_current_map_index[0] << 4;
        vars->unk_1E = g_moby_group_flags[obj->mission + level_row] >> 7;
        if (g_moby_group_flags[obj->mission + level_row] & 0x80) {
            if (vars->unk_04) moby_set_flag_bit(g_moby_l02_pool + (vars->unk_04 << 8), 1);
        }
        if (g_current_map_index[0] == 2 && g_game_flag_table[0x71] == 26) {
            state_set_flag_one();
            g_game_flag_table[0x71] = 1;
            part_start_record_effect_by_index(vars->unk_14, vars->unk_10);
            level_capture_checkpoint_state(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x10);
            if (g_map_visited_flags[4] && !g_game_flag_table[0xa5]) {
                g_game_flag_table[0xa5] = 1;
                snd_play_indexed(4);
            }
        }
    }
    case 1:
        if (g_hero.ground_moby == obj && g_hero.grounded_frames) {
            FastVecSub(delta, (&g_hero.motion), obj->position);
            vec_transform_by_object_or_given(obj, delta, delta, 0);
            if (delta[2] < -0.6f) {
                int currentLevel;
                currentLevel = g_current_map_index[0];
                g_hero.jump_lock_timer = 2;
                dest_level = 2;
                if (currentLevel == 26) {
                    TryClaimNotice(8, 0x27b1, 1);
                } else {
                    TryClaimNotice(8, g_moby_group_flags[obj->mission + (currentLevel << 4)] & 0x80 ? 0x27cd : 0x27b0, 1);
                    dest_level = 26;
                }
                if (g_pad_held_flags & 0x10) {
                    level_capture_checkpoint_state(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x10);
                    data_set_small_value_and_refresh(dest_level, 1);
                    if (dest_level == 26) g_game_flag_table[1] = 1;
                }
            }
        }
        if (g_current_map_index[0] == 26 && (g_moby_group_flags[0x1a0 + obj->mission] & 0x80)) {
            if (g_map_visited_flags[4]) return;
            if (req_push_queue(g_message_queue, 0xa7)) {
                req_push_queue(g_message_queue, 4);
                req_push_queue(g_message_queue, 0xa8);
                req_launch_queued(g_message_queue);
                game_set_stored_value_pair(moby_call_helper_two_one, obj);
                g_hero.vent_updraft = 0;
                moby_mark_flag_and_append_to_list(4);
                moby_set_state(obj, 3, -1);
            }
        }
        break;
    }
}
