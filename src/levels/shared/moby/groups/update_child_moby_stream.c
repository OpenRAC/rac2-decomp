#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"

/* Built with -g: retail has the two-nop floor that the line label before the division
   gives (docs/build/compiler-notes.md, "Division/root scheduling and padding"). */


/* The instance data of the stream's owner. */
typedef struct {
    u8 pad00[0x04];
    Moby *children[5];          /* 0x04 */
    float offsets[5];           /* 0x18: each child's distance along the forward axis */
} StreamVars;


/* Keeps five child mobies (class 0xF10 for an owner of class 0xCEF, 0xF0F otherwise)
   streaming along the owner's forward axis, spawning them on the first call: each call
   moves every child 1/12 unit on, wrapping from the end back to the start, and as a child
   travels it shrinks, fades in over the first quarter of the way and out over the last,
   and turns from yellow (252 + 2g, 224g, 6g with g = (1 - t)^4) to red. */
void UpdateChildMobyStream(Moby *moby)
{
    StreamVars *vars = moby->pvars;
    Moby **children;
    float *offsets;
    Moby *child;
    float first;
    float spacing;
    float start;
    float end;
    float minScale;
    float maxScale = 0.24f;
    float length;
    float scaleRange;
    float offset;
    float t;
    float alpha;
    int id;
    int i;
    VecQuad shift;

    if (moby->oclass == MOBY_CLASS_CHILD_MOBY_STREAM) {
        first = -2;
        spacing = 0.85f;
        start = -2;
        end = 1.4f;
        minScale = 0.14f;
        id = 0xF10 /* moby class 3856 */;
    } else {
        first = -1.5f;
        id = 0xF0F /* moby class 3855 */;
        maxScale = 0.21f;
        spacing = 0.75f;
        start = -1.5f;
        end = 1.5f;
        minScale = 0.114f;
    }
    children = vars->children;
    offsets = vars->offsets;
    length = end - first;
    scaleRange = maxScale - minScale;

    if (moby->state == 0) {
        for (i = 0; i < 5; i++) {
            child = CreateMoby(id);
            if (child) {
                moby_init_child_from_parent(child, 0);
                (*(VecQuad *)child->rot) = (*(VecQuad *)moby->rot);
                children[i] = child;
                offsets[i] = first;
            } else {
                children[i] = 0;
            }
            first += spacing;
        }
        moby->state = 1;
    }

    for (i = 0; i < 5; i++) {
        offset = offsets[i];
        offset += PER_SEC(5);
        if (offset > end)
            offset = start;
        offsets[i] = offset;

        FastVecScale(&shift, moby->rot_rows, offset);
        FastVecAdd(children[i]->position, moby->position, &shift);
        FastVecScale(&shift, moby->rot_rows[2], 0.15f);
        FastVecAdd(children[i]->position, children[i]->position, &shift);

        t = (offset - start) / length;
        children[i]->scale = children[i]->pclass->scale * (minScale + (1 - t) * scaleRange);
        if (t < 0.25f)
            alpha = t * 4;
        else if (t > 0.75f)
            alpha = 1 - (t - 0.75f) * 4;
        else
            alpha = 1;
        children[i]->alpha = (int)(alpha * 128);

        alpha = 1 - t;              /* now the colour fade g */
        alpha *= alpha;
        alpha *= alpha;
        set_moby_color(children[i], 252 + (int)(alpha * 2), (int)(alpha * 224), (int)(alpha * 6));
    }
}
