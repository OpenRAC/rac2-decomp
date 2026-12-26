#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"

extern void moby_zero_five_words(char *p);
extern void vec_copy5_blend_first(char *dst, char *src, f32 x);
extern void cam_l00_init_blend_values_2(char *p);


/* Installs two aligned control vectors, raises the first Z component and
 * copies it into the saved state before clearing and refreshing the blend. */
void cam_init_control_vectors(Camera *camera)
{
    char *state;
    char *blend_vec;
    char *camera_alias = camera;
    {
        char *initial = camera->state_buf;
        char *block = initial + 0xB0;
        qcopy(block, g_hero.motion.pos);
        *(f32 *)(block + 8) += 2.0f;
        qcopy(initial + 0xC0, ((char *)&g_hero + 0x80) + 0x10);
        state = camera->state_buf;
        qcopy(state + 0x80, block);
    }
    blend_vec = state + 0x14;
    moby_zero_five_words(blend_vec);
    *(f32 *)(state + 0x1C) = 4.64f;
    vec_copy5_blend_first(camera_alias + 0x50, blend_vec, 0.0f);
    cam_l00_init_blend_values_2(camera_alias);
}
