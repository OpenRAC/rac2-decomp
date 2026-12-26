#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"
extern float FastAddRotations(float, float);
extern void BuildObjectAttachmentTransforms();
extern void moby_update_attached_transforms(unsigned char *, unsigned char *);

/* func_L09_003C0DF8 is defined in L09_002F8BA0-mover.c (its own MACRO_ADDR declarations). */

/* Two-state gate on the record's byte 0x20. In state 0, as long as the live
   word the sub-object opens with is not -1, the record is stamped 0xFF, the
   shared eight-argument starter is run on the sub-object's track block and the
   record flips to state 1. In state 1 the sub-object's first float is scaled by
   2*pi/21600 (a per-frame 1/100 s turn rate) and folded into the record's own
   angle before its track block is stepped again. */
void turn_record_update_pal(unsigned char *moby_in) {
    Moby *moby = moby_in;
    unsigned char *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        if (*(long long *)vars == -1) {
            break;
        }
        {
            unsigned char stamp = 0xFF;
            moby->update_dist = stamp;
        }
        BuildObjectAttachmentTransforms(moby, vars + 0x30, 0x64, *(int *)(vars + 4), *(int *)vars,
                          -1, 7, 0);
        vars[0xC5A] = 1;
        moby->state = 1;
        break;
    case 1:
        moby->rot[0] = FastAddRotations(
            moby->rot[0], *(float *)(vars + 8) * 0.0003490659f);
        moby_update_attached_transforms(moby, vars + 0x30);
        break;
    }
}

