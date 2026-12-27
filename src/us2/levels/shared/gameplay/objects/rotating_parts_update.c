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
} RotatingPartsState;

/* Spins a set of attached parts around one or two axes, driven by the tutorial point counter (US2: 79 parts). */
void rotating_parts_update_us2(Moby *self)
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
        BuildObjectAttachmentTransforms(self, st->entries, 0x4F, *((int *)&st->id + 1), st->id, st->flags, 7, 0);
        if (!st->present) {
            DeleteMoby(self);
            break;
        }
        if (!st->mode) {
            st->update = 1;
            self->flags |= MOBY_NO_BOUNDS | MOBY_OWN_MATRIX;
            euler_rotation_basis(self->rot_rows, self->rot);
        }
        st->start_z = self->position[2];
        if (st->first_angle != 0.0f)
            st->first_angle *= DEG(1);
        st->first_velocity = FastSin(st->first_angle) * st->first_speed;
        self->state = 1;
        break;
    case 1:
        if (g_level_chunks_l00.current != st->level)
            break;
        if (st->first_step > 0.0f)
            moby_bob(self, &st->first_angle, &st->first_velocity, st->first_speed,
                          st->first_step * DEG_PER_SEC(1), st->start_z);
        if (st->second_step > 0.0f) {
            moby_wobble(self, st->second_speed * DEG(1), &st->second_angle,
                          st->second_step * DEG_PER_SEC(1), &st->second_velocity, PER_SEC(DEG(20)));
            if (st->update)
                euler_rotation_basis(self->rot_rows, self->rot);
        }
        if (!st->mode) {
            angles[0] = st->angles[0] * DEG_PER_SEC(1);
            angles[1] = st->angles[1] * DEG_PER_SEC(1);
            angles[2] = st->angles[2] * DEG_PER_SEC(1);
            euler_rotation_basis(rotation, angles);
            multiply_matrix3x3(self->rot_rows, self->rot_rows, rotation);
            if (st->second_step > 0.0f)
                mat_get_euler_angles(self->rot_rows, self->rot);
        } else {
            i = 0;
            do {
                angles[0] = st->angles[0] * DEG_PER_SEC(1);
                angles[1] = st->angles[1] * DEG_PER_SEC(1);
                angles[2] = st->angles[2] * DEG_PER_SEC(1);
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
