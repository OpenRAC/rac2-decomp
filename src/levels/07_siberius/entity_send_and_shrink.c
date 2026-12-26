#include "common.h"
#include "structs/moby.h"

extern void moby_set_state(unsigned char *, int, int);

extern void FastVecSub(void *, void *, void *);

extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

extern void vec_scale_to_length(void *, void *, float);

/* Sends an idle entity to a new spot and shrinks it to a tenth of its size, ready to be
   launched. */
void entity_send_and_shrink(Moby *entity, char *new_pos, char *home_pos, char *platform)
{
    char *ptr;
    unsigned short flags;
    int rows_left;

    if (entity->state != 8)
        return;

    ptr = entity->pvars;
    entity->flags = (entity->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    entity->collision = 0;
    moby_set_state((unsigned char *)entity, 9, 4);

    qcopy(entity->position, new_pos);
    qcopy(ptr + 0x230, home_pos);
    *(int *)(ptr + 0x260) = (int)platform;
    entity->unk_7F = 0;

    if (platform != 0) {
        FastVecSub(ptr + 0x220, home_pos, platform + 0x10);
        vec_transform_by_object_or_given(platform, ptr + 0x220, ptr + 0x220, 0);
    }
    flags = entity->flags;
    ptr = entity->rot_rows;
    rows_left = 2;
    entity->flags = flags | 0x100;
    do {
        vec_scale_to_length(ptr, ptr, 0.1f);
        ptr += 0x10;
        rows_left--;
    } while (rows_left >= 0);
}
