#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilTrooperPalVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x152];
    /* 0x178 */ u16 unk_178;
    /* 0x17A */ u8 pad_17A[0xDA];
    /* 0x254 */ void *child_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0x1C];
    /* 0x27C */ s32 unk_27C;
} YeedilTrooperPalVars;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Args;
extern void moby_set_state(char *, int, int);
extern void anim_start_immediate(char *, int, int);
extern int math_random_int_range(int, int);
extern void func_002A0F48(void *);
extern int trooper_spawn_parts_pal(char *, int);
extern void trooper_destroy_parts(char *);
extern int moby_fuse_linked_objects(void *, void *, void *, Args, int);

/* Sets up a spawned object at pos/rot; if it finds its slot it passes the three link words on. */
int trooper_init_spawned_pal(Moby *obj, char *pos, char *rot)
{
    YeedilTrooperPalVars *vars = obj->pvars;
    u8 *bytes = (u8 *)((char *)vars + 0x270);
    s32 i;
    Args arg;
    Args st;
    int ret;

    obj->flags = (obj->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    obj->collision = obj->pclass->collision;
    moby_set_state(obj, 2, 0);
    anim_start_immediate(obj, 2, 0);
    obj->unk_7F = 0;
    obj->anim_speed = 1.0f;
    for (i = 0; i < 12; i++)
        bytes[i] = math_random_int_range(0x40, 0xFE);
    vars->unk_27C = 0;
    qcopy(obj->position, pos);
    qcopy(obj->rot, rot);
    obj->parts_left = 0xF;
    func_002A0F48(obj);
    if (trooper_spawn_parts_pal(obj, 1) == 0) {
        trooper_destroy_parts(obj);
        ret = 0;
    } else {
        vars->unk_20 = vars->unk_24;
        vars->unk_178 = 0;
        anim_start_immediate(vars->child_254, 2, 0);
        st.a = (s32)vars->child_254;
        st.b = vars->unk_258;
        st.c = vars->unk_25C;
        arg = st;
        moby_fuse_linked_objects(obj, pos, rot, arg, 3);
        ret = 1;
    }
    return ret;
}

