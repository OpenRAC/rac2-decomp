/* moby_init_instance_pal, the PAL copy of moby_init_instance: the same C, plus one arm. A
 * class of animation mode 1 whose first sequence has two or more frames and whose
 * moby has no update routine starts at animation speed 5/6, the 50 Hz scale.
 * Adapted from OpenRAC/rac1-decomp src/game/mobyfunc.c,
 * moby_init_instance, GPL-3.0, revision
 * 8bbc6b38d1136b66391241e660043c9136ebb518.
 * RAC2 has different animation/default-field offsets, a packed slot id, and
 * a fallback dispatch table when a class id is not the resident slot owner.
 */
#include "common.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/ui.h"

typedef struct {
    u8 prefix00[0x10];
    u8 frameCount;
    s8 flags;
    u8 triggerCount, unknown13;
    int unknown14, unknown18;
    void *frames[1];
} InitialSequence;


typedef void (*MobyUpdate)(char *);

/* The constructor clears a full pool slot. The first sequence/table entries
 * cover every read by 29F390: cleared frame/sequence indices are all zero.
 * Class/sequence types are prefix views of resident resource allocations. */
typedef char InitialMobyExtent[(sizeof(Moby) == 0x100) ? 1 : -1];
typedef char InitialClassPrefix[(sizeof(MobyClass) == 0x4C) ? 1 : -1];
typedef char InitialSequencePrefix[(sizeof(InitialSequence) == 0x20) ? 1 : -1];

extern u8 g_moby_class_slots[];
extern s16 g_moby_class_ids[];
extern MobyUpdate g_moby_class_updates[];
extern MobyUpdate g_moby_class_updates_second[];
extern MobyClass *g_moby_classes[];
extern u8 *g_moby_pool_start __attribute__((sda));

void moby_init_instance_pal(void *object, int classId)
{
    Moby *m = object;
    u8 slot;
    int index;
    MobyClass *resource;

    FastMemSet(m, 0, 0x100);
    slot = g_moby_class_slots[classId];
    m->alpha = 0x80;
    m->class_slot = slot;
    m->hit_slot = 0xFF;
    m->group = 0xFF;
    m->bounds_frame = 0xFF;
    m->lod_dist = 0xFF;
    m->oclass = classId;
    m->light = 0x40404000000000ULL;
    m->occlusion = 0x7F80;
    index = ((u8 *)m - g_moby_pool_start) >> 8;
    m->pose_key = index << 16;
    m->anim_trigger_count = 0;
    m->loop_sound = 0xFF;
    m->grid_bounds[0] = 0x7F;
    m->grid_bounds[2] = 0x80;
    m->sound_slot = 0xFF;
    m->grid_bounds[1] = 0x7F;
    m->grid_bounds[3] = 0x80;
    if (g_moby_class_ids[m->class_slot] != classId) {
        m->pclass = 0;
        m->flags |= MOBY_HIDDEN | MOBY_NO_BOUNDS;
        m->collision = 0;
        m->update = g_moby_class_updates_second[m->class_slot];
        if (m->update == 0)
            m->flags |= MOBY_NO_UPDATE;
        return;
    }
    m->update = g_moby_class_updates[m->class_slot];
    if (m->update == 0)
        m->flags |= MOBY_NO_UPDATE;
    resource = g_moby_classes[m->class_slot];
    m->pclass = resource;
    m->lod_dist = resource->lod_dist;
    m->flags |= resource->flags;
    m->collision = (int)resource->collision;
    m->scale = resource->scale;
    m->anim_speed = 1.0f;
    m->blend_rate = 1.0f;
    if ((void *)resource->glow_color != 0) {
        m->flags |= MOBY_GLOWS;
        m->glow_color = (void *)resource->glow_color;
    }
    if (m->pclass->has_shadow != 0) {
        m->shadow_range = 0x18;
        m->flags |= MOBY_HAS_SHADOW;
        m->height_min = 0;
        m->height_max = 0;
        m->shadow_light = 0;
    }
    if (m->pclass->metal_part_count != 0)
        m->metal_dist = 0x18;
    if (m->pclass->seqs[0] == 0)
        return;
    update_moby_animation_state(m);
    if (((InitialSequence *)m->pclass->seqs[0])->frameCount >= 2)
        m->flags &= ~MOBY_NO_UPDATE;
    {
        MobyClass *p = m->pclass;
        if (p->seq_count == 1) {
            if (((InitialSequence *)p->seqs[0])->frameCount < 2) {
                m->anim_speed = 0.0f;
                if (((InitialSequence *)p->seqs[0])->flags < 0)
                    m->flags |= MOBY_NO_ANIM;
            } else if (m->update == 0) {
                m->anim_speed = 0.8333334f;
            }
        }
    }
}
