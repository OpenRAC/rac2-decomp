#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MiniNuke2Vars {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s32 unk_28;
} MiniNuke2Vars;



extern int save_is_record_value(short id, int mode);
extern int fast_bsphere_check(Vec4f *v, float scale);
extern void blast_clear_state(void);
extern void DeleteMoby(char *object);
extern void blast_draw_ring_mesh_large(char *object);
extern void blast_draw_ring_mesh_small(char *object);
extern void blast_draw_screen_flash(char *object);
extern void blast_draw_shell_mesh(char *object);
extern void blast_draw_ripple_mesh(char *object);
extern void blast_draw_records(char *object);

/* Draws the Mini-Nuke blast when it is close to the camera, or removes it if its data is gone. */
void mini_nuke_blast_draw(Moby *object)
{
    MiniNuke2Vars *data;
    Vec4f local;
    int result;

    data = object->pvars;
    if (save_is_record_value(object->oclass, data->unk_28) == 0) {
        blast_clear_state();
        DeleteMoby(object);
        return;
    }
    *(VecQuad *)&local = *(VecQuad *)object->position;
    local.w = 2.0f;
    result = fast_bsphere_check(&local, 100.0f);
    if (result != -1) {
        if (object->state != 6) {
            blast_draw_ring_mesh_large(object);
            blast_draw_ring_mesh_small(object);
            blast_draw_screen_flash(object);
        }
        blast_draw_shell_mesh(object);
        blast_draw_ripple_mesh(object);
        blast_draw_records(object);
    }
}
