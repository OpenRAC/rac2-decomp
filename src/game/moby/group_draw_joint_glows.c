#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void moby_transform_joint_point(char *,int,float *);
extern void transform_vector(float *,float *,float *);
/* Integer and FP arguments retain their order in the separate EE banks. */
extern void gfx_draw_camera_facing_flash_b(int, char *, float, int, int, int);
extern short *g_moby_group_lists[];
extern char *g_moby_pool_start;
extern int g_moby_group_count __attribute__((sda));

/* Draws glowing effects at three joints of the object and of the other members of its group. */
void group_draw_joint_glows(Moby *self)
{
    float pos[4] __attribute__((aligned(16)));
    float other[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    short *list;
    Moby *object;
    if ((unsigned char)self->group == MOBY_NO_GROUP) {
        if ((unsigned char)self->in_view) {
            *(VecQuad *)offset = 0;
            offset[0] = 0.25f; offset[3] = 1.0f;
            moby_transform_joint_to_world(self,4,pos);
            moby_transform_joint_to_world(self,5,other);
            moby_transform_joint_point(self,6,matrix);
            transform_vector(offset,offset,matrix);
            gfx_draw_camera_facing_flash_b((int)self,(char *)pos,0.125f,0x36F6,0x20000000,0x20000000);
            gfx_draw_camera_facing_flash_b((int)self,(char *)other,0.15f,0xFF3E00,0x30000000,0x20000000);
            gfx_draw_camera_facing_flash_b((int)self,(char *)offset,0.15f,0xFF3E00,0x10000000,0x30000000);
        }
    } else {
        list = g_moby_group_lists[(unsigned char)self->group];
        while ((unsigned char)self->group != MOBY_NO_GROUP && (unsigned char)self->group <= g_moby_group_count && list && ((list && list[-1] >= 0) || list == g_moby_group_lists[(unsigned char)self->group])) {
            object = g_moby_pool_start + ((unsigned short)*list & 0x7FFF) * 256;
            if (!object) break;
            if (object->state != MOBY_FREE) {
                if (object->state != MOBY_DELETED) {
                    if ((unsigned char)object->in_view && object->oclass == self->oclass) {
                        *(VecQuad *)offset = 0;
                        offset[0] = 0.25f; offset[3] = 1.0f;
                        moby_transform_joint_to_world(object,4,pos);
                        moby_transform_joint_to_world(object,5,other);
                        moby_transform_joint_point(object,6,matrix);
                        transform_vector(offset,offset,matrix);
                        gfx_draw_camera_facing_flash_b((int)object,(char *)pos,0.125f,0x36F6,0x20000000,0x20000000);
                        gfx_draw_camera_facing_flash_b((int)object,(char *)other,0.15f,0xFF3E00,0x30000000,0x20000000);
                        gfx_draw_camera_facing_flash_b((int)object,(char *)offset,0.15f,0xFF3E00,0x10000000,0x30000000);
                    }
                }
            }
            list++;
        }
    }
}
