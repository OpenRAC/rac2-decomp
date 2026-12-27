#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/render.h"

#include "structs/moby.h"
#include "structs/vector.h"
#include "game/gameplay.h"
extern int g_ribbon_core_color_l14 __attribute__((sda));
extern int g_ribbon_halo_color_l14 __attribute__((sda));
typedef struct {
    VecQuad pos;           
    VecQuad next;          
    float height;        
    int handle;          
    int pad28;           
    int count;           
    int mode;            
    int shape;           
    int row;             
    int dirty;           
    float f40;           
    float f44;           
    int coreColor;       
    int haloColor;       
} RibbonOwnerState;
extern void part_rebuild_lightning_bolt(void *self);
extern void gfx_draw_ribbon_pair_pal(char *object);
extern int gfx_add_point_light(float *position, float range, float radius, int color);
extern int g_lightning_point_count_l14 __attribute__((sda));
extern float g_ribbon_core_width_l14 __attribute__((sda));
extern float g_ribbon_halo_width_l14 __attribute__((sda));
extern LevelPath *g_paths_l14[];
extern char g_ribbon_row_table_l14[][0x280];

/* Moves the ribbon's head to the object's position, eases its height and adds it to the
   head; when the state is dirty, refreshes the newest four points of the ribbon's row from
   the shape table and queues the draw callback. On the first update it resets the state. */
void ribbon_update_pal(Moby *self)
{
    RibbonOwnerState *st = self->pvars;
    float v[4] __attribute__((aligned(16)));
    LevelPath *src;
    int count;
    int i;

    qcopy(&st->pos, self->position);
    qcopy(&st->next, &st->pos);
    st->height += (6.0f - st->height) * PAL_SPEED(0.07f) + 12.0f;
    v[0] = 0;
    v[1] = st->height;
    v[2] = 0;
    FastVecAdd(&st->next, &st->pos, v);
    /* The new head is copied back into up as well; up is not used again. */
    qcopy(v, &st->next);
    g_lightning_point_count_l14 = 20;
    ResetBoltPointsToLine(self);

    if (st->dirty != 0) {
        part_rebuild_lightning_bolt(self);
        count = g_lightning_point_count_l14;
        src = g_paths_l14[st->shape];
        for (i = count - 4; i < count; i++) {
            qcopy_nc(&g_ribbon_row_table_l14[st->row][i * 16], &src->points[i]);
        }
        gfx_add_draw_callback_third(gfx_draw_ribbon_pair_pal, self);
    }

    if (self->state == 0) {
        st->dirty = 0;
        st->handle = gfx_add_point_light((float *)&st->pos, 0.0f, 0.0f, 0);
        self->state = 1;
        st->count = g_lightning_point_count_l14;
        st->coreColor = g_ribbon_core_color_l14;
        st->haloColor = g_ribbon_halo_color_l14;
        st->f40 = g_ribbon_core_width_l14;
        st->f44 = g_ribbon_halo_width_l14;
        st->mode = -1;
    }
}
