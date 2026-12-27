#include "common.h"
#include "vector_math.h"
#include "game/math.h"

/* Fuse an object with up to three linked objects: record each link, its offset and
   relative angles in the inverse frame, then reset the object to the new pose.
   The object fields are written as expressions at each use. */
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int moby_pack_handle(char *);

typedef struct {
    char pad00[0x10];
    Moby *owner[4];         /* 0x10: [0] the object, [1..3] the links */
    unsigned int flags[4];/* 0x20 */
    int handle[4];        /* 0x30 */
    int offset[3];        /* 0x40 */
    int angle[3];         /* 0x4C */
} FuseData;
/* Spawns a helper moby that remembers a moby and up to three linked ones, with each link's
   offset and angles relative to the first. It hides the links, moves the first to the new pose
   and hides it too. Returns 1, or 0 if the helper could not be spawned. */
int moby_fuse_linked_objects(Moby *moby, VecQuad *position, VecQuad *rotation, u8 **linked_mobys, int count) {
    float inverse_rotation[16] __attribute__((aligned(16)));
    float relative_offset[4] __attribute__((aligned(16)));
    /* The three-row product occupies rows 0..2; the angle output shares row 3.
     * The angle reader consumes all 64 bytes before writing its three results. */
    union {
        float full[16];
        struct { float rows[12]; float angles[4]; } view;
    } rotationWork __attribute__((aligned(16)));
    Moby *fuse_moby = CreateMoby(MOBY_CLASS_TIMED_CHILD_EFFECTS);
    FuseData *fuse_data;
    u8 *originalMatrix;
    int i;
    if (fuse_moby) {
    fuse_moby->parent = moby;
    fuse_moby->update_dist = 0xFF;
    qcopy(fuse_moby->position, position);
    fuse_data = fuse_moby->pvars;
    fuse_data->owner[0] = moby;
    fuse_data->flags[0] = moby->flags;
    fuse_data->handle[0] = moby_pack_handle((char *)moby);
    matrix_from_basis_rows(inverse_rotation, moby->rot_rows);
    for (i = 0; i < count && i < 3; i++) {
        if (linked_mobys[i]) {
            fuse_data->owner[i + 1] = linked_mobys[i];
            fuse_data->flags[i + 1] = ((Moby *)linked_mobys[i])->flags;
            fuse_data->handle[i + 1] = moby_pack_handle(linked_mobys[i]);
            FastVecSub(relative_offset, linked_mobys[i] + 0x10, (VecQuad *)moby->position);
            matrix_mul_vec3(relative_offset, relative_offset, inverse_rotation);
            vec_pack_to_word(relative_offset, &fuse_data->offset[i]);
            multiply_matrix3x3(rotationWork.full, inverse_rotation, linked_mobys[i] + 0xC0);
            mat_get_euler_angles(rotationWork.full, rotationWork.view.angles);
            vec_pack_to_word(rotationWork.view.angles, &fuse_data->angle[i]);
            ((Moby *)linked_mobys[i])->flags |= MOBY_NO_UPDATE | MOBY_OWN_MATRIX;
            ((Moby *)linked_mobys[i])->flags |= MOBY_HIDDEN;
            linked_mobys[i][0x31] = 0;
            ((Moby *)linked_mobys[i])->collision = 0;
        }
    }
    qcopy((VecQuad *)moby->position, position);
    qcopy((VecQuad *)moby->rot, rotation);
    euler_rotation_basis(moby->rot_rows, (VecQuad *)moby->rot);
    moby->collision = 0;
    moby->in_view = 0;
    moby->flags |= MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_OWN_MATRIX;
    return 1;
    }
    return 0;
}
