#include "common.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"


/* rotating_parts_update_us2, the USA v2.00 copy of rotating_parts_update: the same C, where the entry
   count drops from 80 to 79 and the freed slot (0x40 + 79 * 0x50 = 0x18F0) keeps the z read at
   init, which replaces the -1.0f passed to moby_bob. */

extern LevelChunks g_level_chunks_l00;

extern void BuildObjectAttachmentTransforms(char *, void *, int, int, int, int, int, int);

extern void DeleteMoby(char *);


extern void moby_bob(char *, void *, void *, float, float, float);

extern void moby_wobble(char *, float, void *, float, void *, float);


extern void moby_update_attached_transforms(char *, void *);

typedef struct {
    long long id;
    int flags;
    int level;
    float angles[3];
    int mode;
    float first_angle;
    float first_velocity;
    float second_angle;
    float second_velocity;
    float first_speed;
    float first_step;
    float second_speed;
    float second_step;
    char entries[0x4A];
    unsigned char present;
    char pad_8B[2];
    unsigned char update;
    char pad_8E[0x1862];
    float start_z;
} State;

/* Spins a set of attached parts around one or two axes, driven by the tutorial point counter (US2: 79 parts). */
void rotating_parts_update_us2(Moby *moby)
{
    float angles[4];
    char matrix[48];
    State *vars = moby->pvars;
    int i;
    int last_flag;

    switch (moby->state) {
    case 0:
        if (vars->id == -1)
            break;
        {
            /* An int, not a byte constant: reload would otherwise reuse the -1 still in $v0. */
            int alpha = 255;
            moby->update_dist = alpha;
        }
        BuildObjectAttachmentTransforms(moby, vars->entries, 0x4F, *((int *)&vars->id + 1), vars->id, vars->flags, 7, 0);
        if (!vars->present) {
            DeleteMoby(moby);
            break;
        }
        if (!vars->mode) {
            vars->update = 1;
            moby->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
            euler_rotation_basis(moby->rot_rows, moby->rot);
        }
        vars->start_z = moby->position[2];
        if (vars->first_angle != 0.0f)
            vars->first_angle *= DEG(1);
        vars->first_velocity = FastSin(vars->first_angle) * vars->first_speed;
        moby->state = 1;
        break;
    case 1:
        if (g_level_chunks_l00.current != vars->level)
            break;
        if (vars->first_step > 0.0f)
            moby_bob(moby, &vars->first_angle, &vars->first_velocity, vars->first_speed,
                          vars->first_step * DEG_PER_SEC(1), vars->start_z);
        if (vars->second_step > 0.0f) {
            moby_wobble(moby, vars->second_speed * DEG(1), &vars->second_angle,
                          vars->second_step * DEG_PER_SEC(1), &vars->second_velocity, PER_SEC(DEG(20)));
            if (vars->update)
                euler_rotation_basis(moby->rot_rows, moby->rot);
        }
        if (!vars->mode) {
            angles[0] = vars->angles[0] * DEG_PER_SEC(1);
            angles[1] = vars->angles[1] * DEG_PER_SEC(1);
            angles[2] = vars->angles[2] * DEG_PER_SEC(1);
            euler_rotation_basis(matrix, angles);
            multiply_matrix3x3(moby->rot_rows, moby->rot_rows, matrix);
            if (vars->second_step > 0.0f)
                mat_get_euler_angles(moby->rot_rows, moby->rot);
        } else {
            i = 0;
            do {
                angles[0] = vars->angles[0] * DEG_PER_SEC(1);
                angles[1] = vars->angles[1] * DEG_PER_SEC(1);
                angles[2] = vars->angles[2] * DEG_PER_SEC(1);
                euler_rotation_basis(matrix, angles);
                multiply_matrix3x3(vars->entries + i * 0x50, vars->entries + i * 0x50, matrix);
                last_flag = *(unsigned char *)(vars->entries + i * 0x50 + 0x4A);
                i++;
            } while (last_flag != 1);
        }
        moby_update_attached_transforms(moby, vars->entries);
        break;
    }
}
