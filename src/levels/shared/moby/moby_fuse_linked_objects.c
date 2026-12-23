#include "names.h"
/* Fuse an object with up to three linked objects: record each link, its offset and
   relative angles in the inverse frame, then reset the object to the new pose.
   The object fields are written as expressions at each use. */
#include "common.h"

typedef int TI128 __attribute__((mode(TI)));
extern u8 *CreateMoby(int);
extern int moby_pack_handle(char *);
extern void matrix_from_basis_rows(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_pack_direction(float *, int *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void mat_get_euler_angles(float *, float *);
extern void euler_rotation_basis(void *, void *);

typedef struct {
    char pad00[0x10];
    u8 *owner[4];         /* 0x10: [0] the object, [1..3] the links */
    unsigned int flags[4];/* 0x20 */
    int handle[4];        /* 0x30 */
    int offset[3];        /* 0x40 */
    int angle[3];         /* 0x4C */
} FuseData;
/* Spawns a helper moby that remembers a moby and up to three linked ones, with each link's
   offset and angles relative to the first. It hides the links, moves the first to the new pose
   and hides it too. Returns 1, or 0 if the helper could not be spawned. */
int moby_fuse_linked_objects(u8 *moby, TI128 *position, TI128 *rotation, u8 **linked_mobys, int count) {
    float inverse_rotation[16] __attribute__((aligned(16)));
    float relative_offset[4] __attribute__((aligned(16)));
    /* The three-row product occupies rows 0..2; the angle output shares row 3.
     * The angle reader consumes all 64 bytes before writing its three results. */
    union {
        float full[16];
        struct { float rows[12]; float angles[4]; } view;
    } rotationWork __attribute__((aligned(16)));
    u8 *fuse_moby = CreateMoby(0x9BB /* moby class 2491 */);
    FuseData *fuse_data;
    u8 *originalMatrix;
    int i;
    if (fuse_moby) {
    *(u8 **)(fuse_moby + 0xB8) = moby;
    fuse_moby[0x30] = 0xFF;
    qcopy(fuse_moby + 0x10, position);
    fuse_data = *(FuseData **)(fuse_moby + 0x68);
    fuse_data->owner[0] = moby;
    fuse_data->flags[0] = *(u16 *)(moby + 0x34);
    fuse_data->handle[0] = moby_pack_handle((char *)moby);
    matrix_from_basis_rows(inverse_rotation, moby + 0xC0);
    for (i = 0; i < count && i < 3; i++) {
        if (linked_mobys[i]) {
            fuse_data->owner[i + 1] = linked_mobys[i];
            fuse_data->flags[i + 1] = *(u16 *)(linked_mobys[i] + 0x34);
            fuse_data->handle[i + 1] = moby_pack_handle((char *)linked_mobys[i]);
            FastVecSub(relative_offset, linked_mobys[i] + 0x10, (TI128 *)(moby + 0x10));
            matrix_mul_vec3(relative_offset, relative_offset, inverse_rotation);
            vec_pack_direction(relative_offset, &fuse_data->offset[i]);
            multiply_matrix3x3(rotationWork.full, inverse_rotation, linked_mobys[i] + 0xC0);
            mat_get_euler_angles(rotationWork.full, rotationWork.view.angles);
            vec_pack_direction(rotationWork.view.angles, &fuse_data->angle[i]);
            *(u16 *)(linked_mobys[i] + 0x34) |= 0x102;
            *(u16 *)(linked_mobys[i] + 0x34) |= 1;
            linked_mobys[i][0x31] = 0;
            *(int *)(linked_mobys[i] + 0x98) = 0;
        }
    }
    qcopy((TI128 *)(moby + 0x10), position);
    qcopy((TI128 *)(moby + 0xF0), rotation);
    euler_rotation_basis(moby + 0xC0, (TI128 *)(moby + 0xF0));
    *(int *)(moby + 0x98) = 0;
    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 0x103;
    return 1;
    }
    return 0;
}
