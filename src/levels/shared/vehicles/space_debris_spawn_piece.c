#include "common.h"
#include "structs/moby.h"
extern void moby_randomize_reach_and_angles(char *);
extern int moby_class_id_to_table_index(int);
extern float g_shot_reach_table[] SDATA(D_L05_001AFB68);

/* Spawns one flying piece of a given kind at a position, sized to match its owner. */
char *space_debris_spawn_piece(char *owner,void *position,int kind)
{
    Moby *object=CreateMoby(kind);
    if (object) {
        char *state=object->pvars;
        int index;
        qcopy(object->position,position);
        qzero(state+0x10);
        object->in_view=1;
        moby_randomize_reach_and_angles(object);
        object->state=1;
        object->light=*(u64 *)(owner+0x38);
        index=moby_class_id_to_table_index(object->oclass);
        object->scale *= g_shot_reach_table[index];
    }
    return object;
}
