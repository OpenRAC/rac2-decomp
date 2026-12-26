#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/camera.h"
#include "vector_math.h"


extern unsigned char g_swingshot_peer_flag;

/* Updates the Swingshot hook. It copies the Swingshot's state into matching animations and removes itself when the Swingshot is gone (PAL build). */
void swingshot_hook_update_pal(Moby *self)
{
    Moby *peer;
    unsigned char *data;
    int state;

    if (self == 0)
        return;
    data = self->pvars;
    if (data == 0)
        return;
    peer = *(unsigned char **)data;
    if (peer == 0 || peer->oclass != MOBY_CLASS_SWINGSHOT || peer->state == MOBY_FREE ||
        peer->state == MOBY_DELETED || *(unsigned char **)(peer->pvars + 0x14) != self)
        goto destroy;
    if ((peer->flags & 1) || g_swingshot_peer_flag != 0)
        self->flags |= 0x41;
    else
        self->flags &= 0xFFBE;
    state = self->state;
    switch (state) {
    case 0:
            if (self->anim_flags & 2) {
                if (self->next_seq != 1)
                    anim_start_blended(self, 1, 0, 8);
                self->state = 1;
                self->anim_speed = 1.0f;
            }
            goto finish;
    case 1:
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
    case 2:
            if (!(self->anim_flags & 2))
                goto finish;
        destroy:
            DeleteMoby(self);
            return;
    case 3:
            if (self->anim_flags & 2) {
                if (self->next_seq != 4)
                    anim_start_blended(self, 4, 0, 8);
                self->state = 4;
            }
            goto finish;
    case 4:
            if ((unsigned int)((*(unsigned char **)data)[0x20] - 3) < 3) {
                if (self->next_seq != 5)
                    anim_start_blended(self, 5, 0, 8);
                self->state = 5;
            }
            goto finish;
    case 5:
            if (self->anim_flags & 2)
                self->anim_speed = 0.0f;
            if ((unsigned int)((*(unsigned char **)data)[0x20] - 6) < 2) {
                self->anim_speed = 1.0f;
                if (self->next_seq != 7)
                    anim_start_blended(self, 7, 0, 8);
                self->state = 7;
            }
            goto finish;
    case 7:
            if (!(self->anim_flags & 2))
                goto finish;
    default:
            if (self->next_seq != 1)
                anim_start_blended(self, 1, 0, 8);
            self->state = 1;
    case 6:
        finish:
            refresh_moby_spatial_bounds_from_basis(self);
    }
}

extern char *g_turret_target_moby __attribute__((sda));
extern float g_draw_frame_time_ratio[] __attribute__((sda));
extern void moby_carry_with_surface(char *, char *);

/* Waits to be hit or set off at random, then fades out and removes itself (PAL build). */
void moby_fade_out_update_pal(Moby *self)
{
    if (g_turret_target_moby != 0)
        moby_carry_with_surface((char *)self, g_turret_target_moby);
    switch (self->state) {
    case 0:
        if (cam_moby_update(self) != 0 ||
            (g_draw_frame_time_ratio[0] > 0.95f && math_random_int_below(10) == 0)) {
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
