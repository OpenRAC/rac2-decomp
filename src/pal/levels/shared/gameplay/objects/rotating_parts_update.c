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
} RotatingPartsState;

/* Updates an object made of several parts that spin, and keeps its parts turning (PAL: 50 Hz rates). */
void rotating_parts_update_pal(Moby *self)
{
    float angles[4];
    char rotation[48];
    RotatingPartsState *st = self->pvars;
    int i;
    int isLast;

    switch (self->state) {
    case 0:
        if (st->id == -1)
            break;
        {
            /* An int, not a byte constant: reload would otherwise reuse the -1 still in $v0. */
            int alpha = 255;
            self->update_dist = alpha;
        }
        BuildObjectAttachmentTransforms(self, st->entries, 79, *((int *)&st->id + 1), st->id, st->flags, 7, 0);
        if (!st->present) {
            DeleteMoby(self);
            break;
        }
        if (!st->mode) {
            st->update = 1;
            self->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
            euler_rotation_basis(self->rot_rows, self->rot);
        }
        st->height = self->position[2];
        if (st->firstAngle != 0.0f)
            st->firstAngle *= DEG(1);
        st->firstVelocity = FastSin(st->firstAngle) * st->firstSpeed;
        self->state = 1;
        break;
    case 1:
        if (g_level_chunks_l00.current != st->level)
            break;
        if (st->firstStep > 0.0f)
            moby_bob(self, &st->firstAngle, &st->firstVelocity, st->firstSpeed,
                          st->firstStep * PAL_SPEED(DEG_PER_SEC(1)), st->height);
        if (st->secondStep > 0.0f) {
            moby_wobble(self, st->secondSpeed * DEG(1), &st->secondAngle,
                          st->secondStep * PAL_SPEED(DEG_PER_SEC(1)), &st->secondVelocity, 0.0069813184f);
            if (st->update)
                euler_rotation_basis(self->rot_rows, self->rot);
        }
        if (!st->mode) {
            angles[0] = st->angles[0] * PAL_SPEED(DEG_PER_SEC(1));
            angles[1] = st->angles[1] * PAL_SPEED(DEG_PER_SEC(1));
            angles[2] = st->angles[2] * PAL_SPEED(DEG_PER_SEC(1));
            euler_rotation_basis(rotation, angles);
            multiply_matrix3x3(self->rot_rows, self->rot_rows, rotation);
            if (st->secondStep > 0.0f)
                mat_get_euler_angles(self->rot_rows, self->rot);
        } else {
            i = 0;
            do {
                angles[0] = st->angles[0] * PAL_SPEED(DEG_PER_SEC(1));
                angles[1] = st->angles[1] * PAL_SPEED(DEG_PER_SEC(1));
                angles[2] = st->angles[2] * PAL_SPEED(DEG_PER_SEC(1));
                euler_rotation_basis(rotation, angles);
                multiply_matrix3x3(st->entries + i * 0x50, st->entries + i * 0x50, rotation);
                isLast = *(unsigned char *)(st->entries + i * 0x50 + 0x4A);
                i++;
            } while (isLast != 1);
        }
        moby_update_attached_transforms(self, st->entries);
        break;
    }
}
