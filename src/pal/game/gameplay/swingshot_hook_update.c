#include "common.h"
#include "structs/moby.h"


extern unsigned char g_swingshot_peer_flag;
extern int D_L00_002A27F0[];
extern void anim_start_blended(void *, int, int, int);
extern void DeleteMoby(void *);
extern void func_002A10E8(void *);
extern void DeleteMoby(void *);

/* Updates the Swingshot hook. It copies the Swingshot's state into matching animations and removes itself when the Swingshot is gone (PAL build). */
void swingshot_hook_update_pal(Moby *self)
{
    static void *cases[8] = {&&c0, &&c1, &&c2, &&c3, &&c4, &&c5, &&c6, &&c7};
    Moby *peer;
    unsigned char *data;
    int state;

    if (self == 0)
        return;
    data = self->pvars;
    if (data == 0)
        return;
    peer = *(unsigned char **)data;
    if (peer == 0 || peer->oclass != 0xD0 || peer->state == 0xFE ||
        peer->state == 0xFD || *(unsigned char **)(peer->pvars + 0x14) != self)
        goto destroy;
    if ((peer->flags & 1) || g_swingshot_peer_flag != 0)
        self->flags |= 0x41;
    else
        self->flags &= 0xFFBE;
    state = self->state;
    if ((unsigned int)state < 8)
        goto *D_L00_002A27F0[state];
    goto activate_one;
c0:
    if (self->anim_flags & 2) {
        if (self->next_seq != 1)
            anim_start_blended(self, 1, 0, 8);
        self->state = 1;
        self->anim_speed = 1.0f;
    }
    goto finish;
c1:
    if ((*(unsigned char **)data)[0x20] == 2) {
        if (self->next_seq != 3)
            anim_start_blended(self, 3, 0, 8);
        self->state = 3;
        self->anim_speed = 1.0f;
    } else if ((*(unsigned char **)data)[0x20] == 8) {
        if (self->next_seq != 2)
            anim_start_blended(self, 2, 0, 8);
        self->state = 2;
        self->anim_speed = 1.0f;
    }
    goto finish;
c2:
    if (!(self->anim_flags & 2))
        goto finish;
destroy:
    DeleteMoby(self);
    return;
c3:
    if (self->anim_flags & 2) {
        if (self->next_seq != 4)
            anim_start_blended(self, 4, 0, 8);
        self->state = 4;
    }
    goto finish;
c4:
    if ((unsigned int)((*(unsigned char **)data)[0x20] - 3) < 3) {
        if (self->next_seq != 5)
            anim_start_blended(self, 5, 0, 8);
        self->state = 5;
    }
    goto finish;
c5:
    if (self->anim_flags & 2)
        self->anim_speed = 0.0f;
    if ((unsigned int)((*(unsigned char **)data)[0x20] - 6) < 2) {
        self->anim_speed = 1.0f;
        if (self->next_seq != 7)
            anim_start_blended(self, 7, 0, 8);
        self->state = 7;
    }
    goto finish;
c7:
    if (!(self->anim_flags & 2))
        goto finish;
activate_one:
    if (self->next_seq != 1)
        anim_start_blended(self, 1, 0, 8);
    self->state = 1;
c6:
finish:
    func_002A10E8(self);
}

extern char *g_turret_target_moby __attribute__((sda));
extern float g_tick_time_scale[] __attribute__((sda));
extern void moby_carry_with_surface(char *, char *);
extern int cam_moby_update(unsigned char *);
extern int math_random_int_below(int);
extern void moby_set_state(unsigned char *, unsigned char, int);

/* Waits to be hit or set off at random, then fades out and removes itself (PAL build). */
void moby_fade_out_update_pal(Moby *self)
{
    if (g_turret_target_moby != 0)
        moby_carry_with_surface((char *)self, g_turret_target_moby);
    switch (self->state) {
    case 0:
        if (cam_moby_update(self) != 0 ||
            (g_tick_time_scale[0] > 0.949999988079071044921875f && math_random_int_below(10) == 0)) {
            moby_set_state(self, 1, -1);
            self->flags |= 0x2800;
        }
        break;
    case 1:
        cam_moby_update(self);
        if (self->alpha < 2)
            DeleteMoby(self);
        else
            self->alpha -= 2;
        break;
    }
}

