#include "names.h"
/* func_00312B70: func_002A0F48 takes the object alone (every caller passes one argument);
 * the three 16-byte copies are qcopy(), and the head stores are in the order whose
 * schedule loads the descriptor pointer after the flag stores, as retail does. */
#include "common.h"
#include "pvars/animated_point_light.h"
#include "structs/moby.h"


extern void func_002A0F48(char *);
extern void hero_copy_field_to_moby(char *);

/* Spawns object 0x27F at the given position and fills its descriptor from a template record. */
char *moby_spawn_template_effect(char *tmpl, void *pos, int value, void *origin)
{
    Moby *obj = CreateMoby(0x27F /* moby class 639 */);
    AnimatedPointLightVars *d;

    if (obj != 0) {
        obj->update_dist = 0xFF;
        obj->flags = obj->flags | MOBY_HIDDEN;
        obj->in_view = 1;
        d = obj->pvars;
        obj->state = 0;
        obj->command = 0;
        qcopy(obj->position, pos);
        if (origin != 0)
            qcopy(d, origin);
        else
            qcopy(d, tmpl);
        d->unk_20 = value;
        obj->draw_dist = *(unsigned char *)(tmpl + 0x3C);
        d->unk_24 = *(unsigned char *)(tmpl + 0x10);
        d->unk_25 = *(unsigned char *)(tmpl + 0x11);
        d->unk_26 = *(unsigned char *)(tmpl + 0x12);
        d->unk_27 = *(unsigned char *)(tmpl + 0x13);
        d->unk_28 = *(unsigned char *)(tmpl + 0x14);
        d->unk_29 = *(unsigned char *)(tmpl + 0x15);
        d->unk_68 = *(unsigned char *)(tmpl + 0x3D);
        d->unk_6C = *(unsigned short *)(tmpl + 0x40);
        d->unk_2A = *(unsigned char *)(tmpl + 0x16);
        d->unk_2B = *(unsigned char *)(tmpl + 0x17);
        d->unk_2C = *(unsigned char *)(tmpl + 0x18);
        d->unk_2D = *(unsigned char *)(tmpl + 0x19);
        d->unk_2E = *(unsigned char *)(tmpl + 0x1A);
        d->unk_69 = *(unsigned char *)(tmpl + 0x3E);
        d->unk_6E = *(unsigned short *)(tmpl + 0x42);
        d->unk_2F = *(unsigned char *)(tmpl + 0x1B);
        d->unk_30 = *(unsigned char *)(tmpl + 0x1C);
        d->unk_31 = *(unsigned char *)(tmpl + 0x1D);
        d->unk_32 = *(unsigned char *)(tmpl + 0x1E);
        d->unk_33 = *(unsigned char *)(tmpl + 0x1F);
        d->unk_6A = *(unsigned char *)(tmpl + 0x3F);
        d->unk_70 = *(unsigned short *)(tmpl + 0x44);
        d->unk_34 = *(float *)(tmpl + 0x20);
        d->unk_38 = *(float *)(tmpl + 0x24);
        d->unk_3C = *(float *)(tmpl + 0x28);
        d->unk_40 = *(float *)(tmpl + 0x2C);
        d->unk_44 = *(float *)(tmpl + 0x30);
        d->unk_6B = *(unsigned char *)(tmpl + 0x48);
        d->unk_72 = *(unsigned short *)(tmpl + 0x46);
        d->unk_48 = *(int *)(tmpl + 0x34);
        d->unk_4C = *(int *)(tmpl + 0x38);
        d->unk_1C = *(unsigned char *)(tmpl + 0x49);
        d->unk_64 = -1;
        func_002A0F48(obj);
        hero_copy_field_to_moby(obj);
    }
    return obj;
}
