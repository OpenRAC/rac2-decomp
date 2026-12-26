/* KEPT: built with -G64 (config/cflags.txt): retail reaches the joints and offsets as small data, which is why the
   arrays have sizes, and the table of 80 bytes and g_entity_id_lists by their address. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


#define GLOW_SIZE_IN_W 3 /* w of an offset is the size of the glow */

extern int g_object_group_count __attribute__((sda));
extern Moby *g_moby_record_base MACRO_ADDR; /* the mobys of the level */
extern unsigned short *g_entity_id_lists[]; /* each entry: the number of a moby, the last one with the top bit set */

extern void moby_transform_joint_point(char *moby, int joint, char *matrix);
extern void transform_vector(void *out, void *vector, void *matrix);
extern void gfx_l00_draw_billboard_quad(void *position, int color, float size, float to_camera);

extern int g_attachment_bone_ids_a[6] __attribute__((sda));
extern int g_attachment_bone_ids_b[4] __attribute__((sda));
extern int g_attachment_bone_ids_c[4] __attribute__((sda));
extern int g_attachment_bone_ids_d[6] __attribute__((sda));
extern VecQuad g_attachment_offsets_a[3] __attribute__((sda));
extern VecQuad g_attachment_offsets_b[3] __attribute__((sda));
extern VecQuad g_attachment_offsets_c[3] __attribute__((sda));
extern VecQuad g_attachment_point_offsets[5];

/* Draws the glows of every moby in this one's group that is in view, in its glow colour: each class has them at its own
   joints. */
void part_spawn_at_attachment_points(Moby *moby)
{
    unsigned short *id_list;
    Moby *member;
    int *joints;
    VecQuad *offsets;
    int count;
    int j;
    float size;
    float matrix[16] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));

    /* The first entry has none before it to look at. */
    for (id_list = g_entity_id_lists[moby->group];
         (moby->group != MOBY_NO_GROUP) && (moby->group <= g_object_group_count) && (id_list != 0) &&
         (((id_list != 0) && ((short)id_list[-1] >= 0)) || (id_list == g_entity_id_lists[moby->group]));
         id_list++) {
        member = g_moby_record_base + (*id_list & 0x7FFF);
        if (member == 0) {
            break;
        }
        if (member->in_view == 0) {
            continue;
        }
        if (member->state == MOBY_FREE) {
            continue;
        }
        if (member->state == MOBY_DELETED) {
            continue;
        }
        switch (member->oclass) {
        case MOBY_CLASS_BRIDGEBOT:
            joints = g_attachment_bone_ids_c;
            offsets = g_attachment_offsets_b;
            count = 3;
            break;
        case 0x93C: /* moby class 2364 */
            joints = g_attachment_bone_ids_b;
            offsets = g_attachment_offsets_a;
            count = 3;
            break;
        case MOBY_CLASS_GADGEBOT:
            joints = g_attachment_bone_ids_a;
            offsets = g_attachment_point_offsets;
            count = 5;
            break;
        default:
            joints = g_attachment_bone_ids_d;
            offsets = g_attachment_offsets_c;
            count = 3;
            break;
        }
        for (j = 0; j < count; j++) {
            moby_transform_joint_point((char *)member, joints[j], (char *)matrix);
            qcopy(point, &offsets[j]);
            size = point[GLOW_SIZE_IN_W];
            point[3] = 1.0f;
            transform_vector(point, point, matrix);
            gfx_l00_draw_billboard_quad(point, member->glow_color, size, 0.08f);
        }
    }
}
