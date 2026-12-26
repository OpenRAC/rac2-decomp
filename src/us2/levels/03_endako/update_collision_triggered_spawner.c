#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateCollisionTriggeredSpawnerVars {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ s32 dialogue;
} UpdateCollisionTriggeredSpawnerVars;

typedef struct {
    u8 header[0x464];
    u8 entries[0];
} TriggerTable;
extern TriggerTable g_trigger_l03_flags;
extern u8 g_moby_nibble_table[];
extern char g_effect_descriptor_default[] __attribute__((sda));
extern float g_target_approach_speed __attribute__((sda));
extern float g_target_height_speed __attribute__((sda));
extern float g_target_l03_angle_degrees __attribute__((sda));
extern char g_vec4_offset_table[] SDATA(D_L03_001B0470);
extern int g_current_map_index MACRO_ADDR;
extern int g_frame_l03_counter;
extern char *moby_get_hit(char *, int, int);
extern void moby_set_state(char *, int, int);
extern void value_set_entry_by_index_us2(int, int);
extern int PlayMobySound(int, int, char *);
extern void set_vector_unit_z(void *);
extern void vec_set_length_xy(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void vec_set_direction_with_complement(void *, void *, float);
extern void cam_moby_init_tracking(char *, int, int, void *, void *, u8, float);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void mat_get_euler_angles(void *, void *);
extern void part_spawn_masked_debris(char *, int, void *, u8, float, float, float, float);
extern void vec_random_direction(void *, float, float);
extern void trash_can_debris_update(char *);
extern int math_random_int_below(int), cam_moby_update(char *);
extern char *cam_moby_create(char *, int, int, int, void *, void *, void *, u8, float, float);
extern float FastSin(float), FastVecDot(void *, void *), FastVecLength(void *);
extern float math_random_signed_float_range(float, float), math_random_float_range(float, float), math_random_angle(void);

/* Initializes the triggered motion, sheds debris while moving, and emits the
 * final twenty-object burst when the collision magnitude reaches its threshold. */
/* Per-frame update of moby class 2481 (Trash Can). */
void UpdateCollisionTriggeredSpawner_us2(Moby *moby)
{
    float target[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float temporary[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    UpdateCollisionTriggeredSpawnerVars *vars = moby->pvars;
    char *collision = moby_get_hit(moby, 0x10000, 0);
    int i, dialogue;
    float value;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (!collision && !(g_hero.state.current == HERO_STATE_PACK_LONG_JUMP && g_hero.coll_hit_moby == moby))
            break;
        dialogue = vars->dialogue;
        if (dialogue >= 0) {
            u16 id = (u16)moby->uid;
            if (!g_trigger_l03_flags.entries[(s16)id]) {
                int count = g_moby_nibble_table[((s16)id >> 1) + (g_current_map_index << 10)];
                if (!((id & 1) ? ((count >> 4) & 7) : (count & 7)))
                    value_set_entry_by_index_us2(dialogue + 0x2DE8, 0xB4);
            }
        }
        if ((u16)moby->uid & 1) {
            u8 *cell = g_moby_nibble_table +
                (((short)(u16)moby->uid >> 1) + (g_current_map_index << 10));
            if (((*cell >> 4) & 7) != 7)
                *cell += 16;
        } else {
            u8 *cell = g_moby_nibble_table +
                (((short)(u16)moby->uid >> 1) + (g_current_map_index << 10));
            if ((*cell & 7) != 7)
                ++*cell;
        }
        PlayMobySound(0, 0, moby);
        set_vector_unit_z(velocity);
        if (collision)
            vec_set_length_xy(target, collision + 0x10, g_target_approach_speed * 0.0166666675f);
        else
            vec_set_length_xy(target, (g_hero.rot_matrix), g_target_approach_speed * 0.0166666675f);
        target[2] = g_target_height_speed * 0.0166666675f;
        FastVecCross(position, velocity, target);
        value = FastSin(g_target_l03_angle_degrees * 0.000290888245f);
        vec_set_direction_with_complement(position, position, value * 0.5f);
        cam_moby_init_tracking(moby, 0, -1, target, position, 255, 15.0f);
        moby->collision = moby->pclass->collision;
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        set_vector_unit_z(target);
        value = FastVecDot(moby->rot_rows[2], target);
        if ((g_frame_l03_counter & 3) == (((int)moby >> 8) & 3) && value < 0.9f && value > 0.1f) {
            int kind;
            char *child;

            i = math_random_int_below(4);
            matrix_mul_vec3(position, g_vec4_offset_table + (i << 4), moby->rot_rows);
            FastVecAdd(position, position, moby->position);
            kind = 0x9D7;
            if (math_random_int_below(2))
                kind = 0x9D4;
            *(VecQuad *)temporary = 0;
            temporary[0] = math_random_signed_float_range(0, 2);
            temporary[1] = math_random_signed_float_range(0, 2);
            temporary[2] = math_random_float_range(4, 8);
            *(VecQuad *)velocity = *(VecQuad *)temporary;
            value = FastVecLength(velocity);
            vec_scale_to_length(velocity, velocity, value * 0.0166666675f);
            matrix_mul_vec3(velocity, velocity, moby->rot_rows);
            *(VecQuad *)angles = 0;
            angles[0] = math_random_angle();
            angles[1] = math_random_angle();
            angles[2] = math_random_angle();
            *(VecQuad *)temporary = *(VecQuad *)angles;
            child = cam_moby_create(moby, 0, kind, -1, position, temporary, velocity, 255,
                math_random_signed_float_range(45, 180) * 0.000290888245f, 20.0f);
            if (child) {
                *(void (**)(char *))(child + 0x64) = trash_can_debris_update;
                PlayMobySound(1, 0, moby);
            }
        }
        if (cam_moby_update(moby))
            moby_set_state(moby, 3, -1);
        break;
    case 3:
        break;
    case 4:
        return;
    }
    if (collision && *(float *)(collision + 0x2C) >= 3.0f) {
        moby_set_state(moby, 4, -1);
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & ~0x1000;
        mat_get_euler_angles(moby->rot_rows, moby->rot);
        part_spawn_masked_debris(moby, 0x1FF, g_effect_descriptor_default, 255, 3.0f, 5.0f, 5.0f, 10.0f);
        *(VecQuad *)target = 0;
        target[2] = 0.5f;
        matrix_mul_vec3(target, target, moby->rot_rows);
        FastVecAdd(target, target, moby->position);
        for (i = 0x13; i >= 0; --i) {
            int kind;
            char *child;

            vec_random_direction(position, 0, 0.5f);
            FastVecAdd(position, position, target);
            *(VecQuad *)temporary = 0;
            temporary[0] = math_random_signed_float_range(0, 2);
            temporary[1] = math_random_signed_float_range(0, 2);
            temporary[2] = math_random_float_range(5, 12);
            *(VecQuad *)velocity = *(VecQuad *)temporary;
            value = FastVecLength(velocity);
            vec_scale_to_length(velocity, velocity, value * 0.0166666675f);
            kind = 0x9D7;
            if (math_random_int_below(2))
                kind = 0x9D4;
            *(VecQuad *)angles = 0;
            angles[0] = math_random_angle();
            angles[1] = math_random_angle();
            angles[2] = math_random_angle();
            *(VecQuad *)temporary = *(VecQuad *)angles;
            child = cam_moby_create(moby, 0, kind, -1, position, temporary, velocity, 255,
                math_random_signed_float_range(45, 180) * 0.000290888245f, 20.0f);
            if (child)
                *(void (**)(char *))(child + 0x64) = trash_can_debris_update;
        }
    }
}
