#include "common.h"
#include "structs/cuboid.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "structs/vector.h"


extern int g_counter_list_head;
extern int g_counter_list_count_a __attribute__((sda));
extern int g_counter_list_alt_head;
extern int g_counter_list_count_b __attribute__((sda));

/* Clears a list of five counters and a related value. */
void level_l00_clear_counter_list(void) {
    int count = 4;
    int *cursor = &g_counter_list_head;

    do {
        *cursor = 0;
        --cursor;
        --count;
    } while (count >= 0);
    g_counter_list_count_a = 0;
}

/* Clears a second list of five counters and a related value. */
void level_l00_clear_counter_list_2(void) {
    int count = 4;
    int *cursor = &g_counter_list_alt_head;

    do {
        *cursor = 0;
        --cursor;
        --count;
    } while (count >= 0);
    g_counter_list_count_b = 0;
}

extern int g_notice_owner_l00;
extern int D_L00_001A8FB4_1 __attribute__((sda));
extern int g_notice_style_l00;
extern int g_hit_streak_hud_slot;
extern int D_L00_001B2084_1 __attribute__((sda));
extern void level_l00_call_module_handler_9(void);

/* If the value matches the current one, resets that state and releases the resource, returning 1. */
int level_release_matching_resource(int value) {
    if (g_notice_owner_l00 != value)
        return 0;
    if (g_hit_streak_hud_slot == -1)
        return 0;

    g_notice_style_l00 = 0;
    D_L00_001A8FB4_1 = 0;
    level_l00_call_module_handler_9();
    hud_close_element_by_key(D_L00_001B2084_1);
    g_hit_streak_hud_slot = -1;
    return 1;
}

extern Cuboid *g_cylinders;


/* A box of the level (level_cuboids), or a place with a direction. */
typedef struct LevelCuboid {
    Vec4 axis[3]; /* 0x00 half of each side */
    Vec4 pos; /* 0x30 of its middle */
    u8 inverse[48]; /* 0x40 from a place in the level to one in the box */
    Vec4 rot; /* 0x70 */
} LevelCuboid;

/* Screens the 128-byte record the index picks out of the resident object table: runs the
   caller's transform through the record's two matrices and accepts only when the remaining
   length is under 1 and the record's own z direction stays inside [-1, 1]. */
/* rac1-decomp src/overlays/shared/moby_ground_collision.c: is_point_in_cylinder() */
int coll_point_inside_record_volume(void *pos, int number) {
    Vec4A offset;
    Vec4A in_shape;
    LevelCuboid *shape;
    if (number < 0) {
        return 0;
    }
    shape = (u8 *)g_cylinders + number * sizeof(LevelCuboid);
    FastVecSub(&offset, pos, &shape->pos);
    offset.w = 0;
    matrix_mul_vec3(&in_shape, &offset, shape->inverse);
    if (vec_length_xy(&in_shape) < 1.0f) {
        if (-1.0f <= in_shape.z && in_shape.z <= 1.0f) {
            return 1;
        }
    }
    return 0;
}

extern void moby_transform_joint_point(void *, int, void *);
extern Moby *g_moby_pool_start_l00;
extern char *g_tie_matrix_table_l00;
extern char *g_shrub_matrix_table;
typedef struct {
    char transform[48];
    float position[4];
    void *offset;
    void *attachment;
    short index;
    unsigned char end, joint, type, copy_matrix, period, phase;
} AttachedTransformEntry;
extern void refresh_moby_spatial_bounds(void *);
extern int g_level_frame_count_l00 __attribute__((sda));
extern char *g_shrub_table;
extern char *g_shrub_l00_class_table[];
/* Moves linked objects, lights and similar items to follow an object using a list of attachment entries. */
void moby_update_attached_transforms(Moby *parent, AttachedTransformEntry *entries)
{
    char matrix[64] __attribute__((aligned(16)));
    char temp[64] __attribute__((aligned(16)));
    char rotation[64] __attribute__((aligned(16)));
    unsigned int i;
    float width_scale, height_scale;
    int packed_width, packed_height, active;
    if (!entries->end) return;
    if (entries->copy_matrix) FastMemCopy(matrix, parent->rot_rows, 48);
    else euler_rotation_basis(matrix, parent->rot);
    qcopy_nc(matrix + 48, parent->position);
    *(int *)(matrix + 0x3C) = 0;
    i = 0;
    do {
        if (entries[i].attachment) {
            moby_transform_joint_point(entries[i].attachment, entries[i].joint, temp);
            copy_matrix3x4(matrix, temp);
        }
        switch (entries[i].type) {
        case 0:
            matrix_mul_vec3(temp, entries[i].position, matrix);
            FastVecAdd(g_moby_pool_start_l00[entries[i].index].position, matrix + 48, temp);
            if (entries[i].offset) FastVecAdd(g_moby_pool_start_l00[entries[i].index].position, g_moby_pool_start_l00[entries[i].index].position, (char *)entries[i].offset + 0x10);
            break;
        case 1:
            matrix_mul_vec3(temp, entries[i].position, matrix);
            vec_copy_helper_b(g_tie_matrix_table_l00 + entries[i].index * 64 + 0x30, matrix + 48, temp);
            break;
        case 2:
            matrix_mul_vec3(temp, entries[i].position, matrix);
            vec_copy_helper_b(g_shrub_matrix_table + entries[i].index * 64 + 0x30, matrix + 48, temp);
            break;
        }
        switch (entries[i].type) {
        case 0: {
            Moby *item;
            item = &g_moby_pool_start_l00[entries[i].index];
            if (!(int)item->pclass) euler_rotation_basis(item->rot_rows[0], item->rot);
            multiply_matrix3x3(item->rot_rows[0], matrix, &entries[i]);
            if (entries[i].offset) {
                euler_rotation_basis(temp + 16, entries[i].offset);
                multiply_matrix3x3(item->rot_rows[0], item->rot_rows[0], temp + 16);
            }
            if (!(int)item->pclass) {
                copy_matrix_rotation(rotation, item->rot_rows[0]);
                mat_get_euler_angles(rotation, item->rot);
            }
            break;
        }
        case 1: {
            char *item;
            item = g_tie_matrix_table_l00 + entries[i].index * 64;
            multiply_matrix3x3(item, matrix, &entries[i]);
            if (entries[i].offset) {
                euler_rotation_basis(temp + 16, entries[i].offset);
                multiply_matrix3x3(item, item, temp + 16);
            }
            break;
        }
        case 2:
            multiply_matrix3x3(g_shrub_matrix_table + entries[i].index * 64, matrix, &entries[i]);
            break;
        }
        switch (entries[i].type) {
        case 0: {
            typedef struct { char p[0x24]; int f; char q[256-0x28]; } M;
            if (((M *)g_moby_pool_start_l00)[entries[i].index].f) refresh_moby_spatial_bounds(&((M *)g_moby_pool_start_l00)[entries[i].index]);
            break;
        }
        case 1:
            active = 0;
            if (entries[i].period == 0) active = 1;
            /* A period of 0 is always active and 255 never; otherwise the tie is active on one
               frame out of each period. */
            else if (entries[i].period != 255) {
                if (g_level_frame_count_l00 % entries[i].period == entries[i].phase) active = 1;
            }
            gfx_setup_scale_record(entries[i].index, active);
            break;
        case 2: {
            char *item, *data;
            item = g_shrub_matrix_table + entries[i].index * 64;
            data = g_shrub_table + entries[i].index * 32;
            width_scale = FastVecLength(item);
            width_scale += FastVecLength(item + 0x10);
            width_scale *= 0.5f;
            height_scale = FastVecLength(item + 0x20);
            packed_width = FloatToInt(width_scale * 4096.0f);
            packed_height = FloatToInt(height_scale * 4096.0f);
            packed_height = packed_height <= 65536 ? packed_height : 65536;
            packed_height <<= 16;
            if (packed_width > 65536) packed_width = 65536;
            *(int *)(item + 0x2C) = packed_width | packed_height;
            matrix_mul_vec3(data, g_shrub_l00_class_table[(unsigned char)data[0x1A]], item);
            scale_vector(data, data, *(float *)(item + 0x3C));
            FastVecAdd(data, data, item + 0x30);
            break;
        }
        }
    } while (entries[i++].end != 1);
}
