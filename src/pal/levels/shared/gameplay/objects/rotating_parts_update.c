#include "common.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"


/* rotating_parts_update_pal, the PAL copy of rotating_parts_update: the same C at 50 Hz (rates scale
   by 6/5), where the entry count goes from 80 to 79 and the freed last slot, entries + 79 * 0x50,
   keeps the object's height, which replaces -1.0f as moby_bob's last argument. */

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
    float firstAngle;
    float firstVelocity;
    float secondAngle;
    float secondVelocity;
    float firstSpeed;
    float firstStep;
    float secondSpeed;
    float secondStep;
    char entries[0x4A];
    unsigned char present;
    char pad_8B[2];
    unsigned char update;
    char pad_8E[0x18F0 - 0x8E];
    float height;
} State;

/* Updates an object made of several parts that spin, and keeps its parts turning (PAL: 50 Hz rates). */
void rotating_parts_update_pal(Moby *self)
{
    float angles[4];
    char mat[48];
    State *vars = self->pvars;
    int i;
    int last;

    switch (self->state) {
    case 0:
        if (vars->id == -1)
            break;
        {
            /* An int, not a byte constant: reload would otherwise reuse the -1 still in $v0. */
            int alpha = 255;
            self->update_dist = alpha;
        }
        BuildObjectAttachmentTransforms(self, vars->entries, 79, *((int *)&vars->id + 1), vars->id, vars->flags, 7, 0);
        if (!vars->present) {
            DeleteMoby(self);
            break;
        }
        if (!vars->mode) {
            vars->update = 1;
            self->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
            euler_rotation_basis(self->rot_rows, self->rot);
        }
        vars->height = self->position[2];
        if (vars->firstAngle != 0.0f)
            vars->firstAngle *= DEG(1);
        vars->firstVelocity = FastSin(vars->firstAngle) * vars->firstSpeed;
        self->state = 1;
        break;
    case 1:
        if (g_level_chunks_l00.current != vars->level)
            break;
        if (vars->firstStep > 0.0f)
            moby_bob(self, &vars->firstAngle, &vars->firstVelocity, vars->firstSpeed,
                          vars->firstStep * PAL_SPEED(DEG_PER_SEC(1)), vars->height);
        if (vars->secondStep > 0.0f) {
            moby_wobble(self, vars->secondSpeed * DEG(1), &vars->secondAngle,
                          vars->secondStep * PAL_SPEED(DEG_PER_SEC(1)), &vars->secondVelocity, 0.0069813184f);
            if (vars->update)
                euler_rotation_basis(self->rot_rows, self->rot);
        }
        if (!vars->mode) {
            angles[0] = vars->angles[0] * PAL_SPEED(DEG_PER_SEC(1));
            angles[1] = vars->angles[1] * PAL_SPEED(DEG_PER_SEC(1));
            angles[2] = vars->angles[2] * PAL_SPEED(DEG_PER_SEC(1));
            euler_rotation_basis(mat, angles);
            multiply_matrix3x3(self->rot_rows, self->rot_rows, mat);
            if (vars->secondStep > 0.0f)
                mat_get_euler_angles(self->rot_rows, self->rot);
        } else {
            i = 0;
            do {
                angles[0] = vars->angles[0] * PAL_SPEED(DEG_PER_SEC(1));
                angles[1] = vars->angles[1] * PAL_SPEED(DEG_PER_SEC(1));
                angles[2] = vars->angles[2] * PAL_SPEED(DEG_PER_SEC(1));
                euler_rotation_basis(mat, angles);
                multiply_matrix3x3(vars->entries + i * 0x50, vars->entries + i * 0x50, mat);
                last = *(unsigned char *)(vars->entries + i * 0x50 + 0x4A);
                i++;
            } while (last != 1);
        }
        moby_update_attached_transforms(self, vars->entries);
        break;
    }
}
