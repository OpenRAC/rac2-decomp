#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "pvars/targeted_hero_launcher.h"


/* Retail index arithmetic establishes the 256/128-byte pool strides and
   the position offsets. The remaining bytes retain their real storage. */
typedef struct { char prefix[0x10]; VecQuad position; char rest[0xE0]; } ObjectPoolRecord256;
extern ObjectPoolRecord256 *g_moby_pool_start_l16 __attribute__((sda));
typedef struct { char prefix[0x30]; VecQuad position; char rest[0x40]; } PointPoolRecord128;
extern PointPoolRecord128 *g_cuboids_l16 __attribute__((nosda));
/* Looks up the position of the launch target, either a point or an object, and copies it out. */
void moby_get_launch_target_pos(Moby *object, Vec4 *destination) {
    TargetedHeroLauncherVars *choice=object->pvars;
    int index=choice->object_index;
    if (index==-1)
        destination->q=g_cuboids_l16[choice->target_index].position;
    else
        destination->q=g_moby_pool_start_l16[index].position;
}
