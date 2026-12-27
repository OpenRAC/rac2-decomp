#include "common.h"
#include "structs/path.h"
#include "pvars/gorn_ship.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "structs/flight_motion.h"
#include "game/particles.h"
#include "structs/camera.h"
#include "structs/lightning_bolt.h"
#include "game/text.h"

extern void moby_set_record_callback(int, void *);

/* Measured prefixes with integer/float views of the same game records. */
typedef union { float f[0x80 / 4]; unsigned short h[0x80 / 2]; unsigned char b[0x80]; } GornOwnerFields;

/* ---- shared declarations ---- */

extern void moby_init_spawned_sub_object_pal(char *object, int flag);

extern void gorn_ship_init_pal(Moby *);

extern s32 g_gorn_ship_damage_joints[] SDATA(g_gorn_ship_damage_joints);
extern s32 g_gorn_ship_part_joints[] SDATA(g_gorn_ship_part_joints);
/* The particle helper has a different catalogue body in PAL. */

/* First-time setup of the Gorn ship: health, joint offsets and the eight manipulators on its parts. */
void gorn_ship_init_pal(Moby *moby)
{
    GornShipVars *state = moby->pvars;
    FlightMotion *motion_data;
    char *joint14_offset = &state->joint14_matrix[12];
    char *joint16_offset = &state->joint16_matrix[12];
    char *joint18_offset = &state->joint18_matrix[12];
    char *joint15_offset = &state->joint15_matrix[12];
    char *joint17_offset = &state->joint17_matrix[12];
    char *joint19_offset = &state->joint19_matrix[12];
    char *position = moby->position;
    motion_data = moby_get_motion_data((unsigned char *)moby);
    motion_data->max_health = FloatToInt(150.0f);
    moby_init_spawned_sub_object_pal(moby, 1);
    state->info.health = 150.0f;
    moby->state = 1;
    moby->update_dist = 255;
    moby->draw_dist = 0x1FF;
    moby->scale = 0.675f;
    moby->flags |= 0x100;
    moby->parts_left = 63;
    state->sound = -1;
    state->unk_268 = 1;
    state->parts_ready = 0;
    state->fall_speed = 0;
    state->is_silent = 0;
    state->has_crashed = 0;
    moby_transform_joint_point(moby, 14, state->joint14_matrix);
    moby_transform_joint_point(moby, 16, state->joint16_matrix);
    moby_transform_joint_point(moby, 18, state->joint18_matrix);
    moby_transform_joint_point(moby, 15, state->joint15_matrix);
    moby_transform_joint_point(moby, 17, state->joint17_matrix);
    moby_transform_joint_point(moby, 19, state->joint19_matrix);
    /* Joints 14, 16 and 18 are stored relative to the moby, joints 15, 17 and 19 relative to the
       joint before; all are divided by the moby's scale. */
    FastVecSub(joint14_offset, joint14_offset, position);
    FastVecSub(joint15_offset, joint15_offset, position);
    FastVecSub(joint15_offset, joint15_offset, joint14_offset);
    FastVecScale(joint14_offset, joint14_offset, 1.0f / moby->scale);
    FastVecScale(joint15_offset, joint15_offset, 1.0f / moby->scale);
    FastVecSub(joint16_offset, joint16_offset, position);
    FastVecSub(joint17_offset, joint17_offset, position);
    FastVecSub(joint17_offset, joint17_offset, joint16_offset);
    FastVecScale(joint16_offset, joint16_offset, 1.0f / moby->scale);
    FastVecScale(joint17_offset, joint17_offset, 1.0f / moby->scale);
    FastVecSub(joint18_offset, joint18_offset, position);
    FastVecSub(joint19_offset, joint19_offset, position);
    FastVecSub(joint19_offset, joint19_offset, joint18_offset);
    FastVecScale(joint18_offset, joint18_offset, 1.0f / moby->scale);
    FastVecScale(joint19_offset, joint19_offset, 1.0f / moby->scale);
    AttachManipulator((unsigned char *)moby, 12, (unsigned char *)(&state->joint12_part));
    AttachManipulator((unsigned char *)moby, 13, (unsigned char *)(&state->joint13_part));
    AttachManipulator((unsigned char *)moby, 14, (unsigned char *)(&state->joint14_part));
    AttachManipulator((unsigned char *)moby, 15, (unsigned char *)(&state->joint15_part));
    AttachManipulator((unsigned char *)moby, 16, (unsigned char *)(&state->joint16_part));
    AttachManipulator((unsigned char *)moby, 17, (unsigned char *)(&state->joint17_part));
    AttachManipulator((unsigned char *)moby, 18, (unsigned char *)(&state->joint18_part));
    AttachManipulator((unsigned char *)moby, 19, (unsigned char *)(&state->joint19_part));
    /* Copy each joint offset, times 1024, into the translation of that joint's manipulator. */
    state->joint14_part.offset.f[0] = state->joint14_matrix[12] * 1024.0f;
    state->joint14_part.offset.f[1] = state->joint14_matrix[13] * 1024.0f;
    state->joint14_part.offset.f[2] = state->joint14_matrix[14] * 1024.0f;
    state->joint15_part.offset.f[0] = state->joint15_matrix[12] * 1024.0f;
    state->joint15_part.offset.f[1] = state->joint15_matrix[13] * 1024.0f;
    state->joint15_part.offset.f[2] = state->joint15_matrix[14] * 1024.0f;
    state->joint16_part.offset.f[0] = state->joint16_matrix[12] * 1024.0f;
    state->joint16_part.offset.f[1] = state->joint16_matrix[13] * 1024.0f;
    state->joint16_part.offset.f[2] = state->joint16_matrix[14] * 1024.0f;
    state->joint17_part.offset.f[0] = state->joint17_matrix[12] * 1024.0f;
    state->joint17_part.offset.f[1] = state->joint17_matrix[13] * 1024.0f;
    state->joint14_part.absolute = 1;
    state->joint15_part.absolute = 1;
    state->joint16_part.absolute = 1;
    state->joint17_part.absolute = 1;
    state->joint14_part.blend = 1.0f;
    state->joint14_part.offset.f[3] = 1.0f;
    state->joint15_part.blend = 1.0f;
    state->joint15_part.offset.f[3] = 1.0f;
    state->joint16_part.blend = 1.0f;
    state->joint16_part.offset.f[3] = 1.0f;
    state->joint17_part.blend = 1.0f;
    state->joint17_part.offset.f[2] = state->joint17_matrix[14] * 1024.0f;
    state->joint17_part.offset.f[3] = 1.0f;
    state->joint18_part.absolute = 1;
    state->joint18_part.offset.f[0] = state->joint18_matrix[12] * 1024.0f;
    state->joint18_part.offset.f[1] = state->joint18_matrix[13] * 1024.0f;
    state->joint18_part.offset.f[2] = state->joint18_matrix[14] * 1024.0f;
    state->joint19_part.offset.f[0] = state->joint19_matrix[12] * 1024.0f;
    state->joint19_part.offset.f[1] = state->joint19_matrix[13] * 1024.0f;
    state->joint19_part.offset.f[2] = state->joint19_matrix[14] * 1024.0f;
    state->joint19_part.absolute = 1;
    state->joint18_part.blend = 1.0f;
    state->joint18_part.offset.f[3] = 1.0f;
    state->joint19_part.blend = 1.0f;
    state->joint19_part.offset.f[3] = 1.0f;
    state->timer_444 = 250;
    state->gun_side = 0;
    level_set_object_state_field((int)moby, 0xFFFF);
    moby_set_record_callback((int)moby, (void *)1);
}

/* The level's id lists: the number of groups, the table of the groups' lists (part_a pointer, read
   through $gp in part_a branch delay slot and as part_a bare lui/lw elsewhere: `sda` arrays of unknown size
   give that), the base of the 64-byte records of the first walk, the base of the 32-byte records
   of the second, and the table that maps part_a motion's byte at +0x1D to part_a class. */

