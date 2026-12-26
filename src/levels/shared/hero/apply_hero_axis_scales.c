#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
typedef struct { Vec4 row[3]; } Matrix3;

/* Apply the pending axis scales to the player and its attached objects. */
void ApplyHeroAxisScales(void) {
    Matrix3 scale;
    Matrix3 transformed;
    Vec4 delta;
    Hero *player = &g_hero;
    int row, column;
    if (player->scale_sequence_step == 0) return;
    set_identity_rotation_rows(&scale);
    vec_scale_to_length(scale.row, scale.row, player->body_scale[0]);
    vec_scale_to_length(&scale.row[1], &scale.row[1], player->body_scale[1]);
    vec_scale_to_length(&scale.row[2], &scale.row[2], player->body_scale[2]);
    multiply_matrix3x3(&transformed, &scale, (Matrix3 *)player->inv_rot_matrix);
    multiply_matrix3x3(&transformed, (Matrix3 *)player, &transformed);
    {
        Moby *object = player->moby;
        multiply_matrix3x3((Matrix3 *)object->rot_rows[0], (Matrix3 *)object->rot_rows[0], &scale);
    }
    if (player->vehicle_mode == HERO_AS_RATCHET) {
        for (row = 0; row < 7; ++row) {
            for (column = 0; column < 3; ++column) {
                Hero *player = &g_hero;
                Moby *object = *(unsigned char **)((char *)(u8 *)player + row * 0x50 + 0x1220);
                if (column == 1) object = *(unsigned char **)((char *)(u8 *)player + row * 0x50 + 0x1224);
                else if (column == 2) object = *(unsigned char **)((char *)(u8 *)player + row * 0x50 + 0x1228);
                if (object) {
                    multiply_matrix3x3((Matrix3 *)object->rot_rows[0], &transformed, (Matrix3 *)object->rot_rows[0]);
                    FastVecSub(&delta, (Vec4 *)object->position, (Vec4 *)player->motion.pos);
                    matrix_mul_vec3(&delta, &delta, &transformed);
                    FastVecAdd((Vec4 *)object->position, &delta, (Vec4 *)player->motion.pos);
                }
            }
        }
    }
    if (g_hero.body_scale[0] == 1.0f &&
        g_hero.body_scale[1] == 1.0f &&
        g_hero.body_scale[2] == 1.0f)
        g_hero.scale_sequence_step = 0;
    g_hero.body_scale[0] = 1.0f;
    g_hero.body_scale[1] = 1.0f;
    g_hero.body_scale[2] = 1.0f;
}
