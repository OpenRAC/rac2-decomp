/* KEPT: built with -frac2-qcopy, because retail keeps the addresses of the 16-byte copies in registers. */
#include "structs/moby.h"
#include "names.h"

typedef int TI128 __attribute__((mode(TI)));

typedef struct {
    float x;
    float y;
    float z;
    float size;
    TI128 normal; /* of the ground */
} GroundShadow;

#define GROUND_SHADOW_COUNT 32

extern GroundShadow g_ground_shadows[];
extern TI128 g_coll_hit_normal;
extern int g_ground_shadow_count[] __attribute__((sda));
extern float coll_probe_ground_height_below(void *position, int unk_mode, float height);
extern int GetCollHitMaterial(void);
extern float math_fabs(float value);

/* Queues a shadow on the ground under a moby, up to 32 in a frame. The higher the moby is, the smaller the shadow, down
   to a quarter of scale. */
void part_queue_ground_shadow(Moby *moby, float scale)
{
    float ground;
    float size;

    /* 0x31: the moby was in view when it was last drawn (assumed). */
    if (moby->in_view == 0) {
        return;
    }
    if (g_ground_shadow_count[0] >= GROUND_SHADOW_COUNT) {
        return;
    }
    *(TI128 *)&g_ground_shadows[g_ground_shadow_count[0]] = *(TI128 *)moby->position;
    ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
    if (GetCollHitMaterial() == 0) {
        return;
    }
    g_ground_shadows[g_ground_shadow_count[0]].z = ground + 0.025f;
    g_ground_shadows[g_ground_shadow_count[0]].normal = g_coll_hit_normal;
    size = (8.0f - math_fabs(moby->position[2] - ground)) * 0.125f;
    if (size < 0.25f) {
        size = 0.25f;
    }
    g_ground_shadows[g_ground_shadow_count[0]].size = scale * size;
    g_ground_shadow_count[0]++;
}
