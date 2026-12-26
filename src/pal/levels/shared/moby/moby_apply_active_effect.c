#include "include_asm.h"
#include "names.h"
#include "pvars/tracked.h"
typedef struct AnalysisOwner {
    unsigned char prefix_00[0x68];
    void *context_68;
} AnalysisOwner;
typedef struct AnalysisConditionalContext {
    unsigned char prefix_00[0x10];
    float vector_10[4];
    unsigned int field_20;
    unsigned int active_24;
} AnalysisConditionalContext;
extern void func_002FDBD8_2(float scale, AnalysisConditionalContext *context,
                                    float *vector, int mode);

/* When the context flag at offset 0x24 is nonzero, pass scale 1.0, the context, its vector at offset 0x10 and mode zero to the bound helper; original game role is unknown. */
void moby_apply_active_effect_pal(AnalysisOwner *owner)
{
    AnalysisConditionalContext *context = owner->context_68;
    if (context->active_24 != 0) {
        func_002FDBD8_2(1.0f, context, context->vector_10, 0);
    }
}

#include "common.h"
#include "structs/moby.h"
extern void BuildObjectAttachmentTransforms();
extern void moby_update_attached_transforms(unsigned char *, unsigned char *);
extern float FastAddRotations(float, float);

/* Per-frame update of an object that follows attached transforms and spins about one axis (PAL: 50 Hz rate). */
void tracked_state_update_pal(unsigned char *moby) {
    Moby *self = moby;
    TrackedVars *state = self->pvars;
    switch (self->state) {
    case 0:
        if (state->tie_group == -1) {
            break;
        }
        {
            unsigned char stamp = 0xFF;
            self->update_dist = stamp;
        }
        BuildObjectAttachmentTransforms(self, (unsigned char *)state + 0x30, 0x64, *(int *)((u8 *)state + 0x4), *(int *)&state->tie_group, -1, 7, 0);
        state->unk_C5A = 1;
        self->state = 1;
        break;
    case 1:
        self->rot[1] = FastAddRotations(
            self->rot[1], state->unk_008 * 0.0003490659f);
        moby_update_attached_transforms(self, (unsigned char *)state + 0x30);
        break;
    }
}
