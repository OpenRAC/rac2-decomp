#include "names.h"
/* func_002BA8A0: the particle record's constructor. The source's field 8 is nudged up
 * by 0.2 before the 16-byte copy, which is qcopy() (retail copies the updated value and
 * keeps both addresses in registers), and the header stores are in retail's order. The
 * record's global byte and the float-to-int callee differ between the boot and the
 * levels, hence the two ref_ names. */
#include "common.h"

extern char *part_alloc(int size);

extern int ref_002BA8A0_01(float f);

/* The byte at the level's own global, whose address differs from program to program. */
extern unsigned char *g_part_tex_glow;


/* Spawns a glow particle (kind 1) with the given alpha at a position. The position passed in is
   itself raised by 0.2. */
void part_spawn_glow(void *position, int alpha)
{
    char *particle = (char *)part_alloc(1);
    unsigned char texture;
    int r;

    if (particle == 0)
        return;
    *(float *)((char *)position + 8) = *(float *)((char *)position + 8) + 0.2f;
    qcopy(particle + 0x10, position);
    *(int *)(particle + 4) = (alpha << 24) | 0x00907070;
    r = ref_002BA8A0_01(2.0f);
    *(char *)(particle + 9) = (char)(r + 0x40);
    *(char *)(particle + 3) = 0x44;
    *(char *)(particle + 1) = 0;
    texture = *g_part_tex_glow;
    *(int *)(particle + 0x20) = alpha;
    *(float *)(particle + 0xC) = 63000.00390625f;
    *(unsigned char *)(particle + 8) = 0xA0;
    *(short *)(particle + 0xA) = 0x1B;
    *(char *)(particle + 2) = texture;
}
