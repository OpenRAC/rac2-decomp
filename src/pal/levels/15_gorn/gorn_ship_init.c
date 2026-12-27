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

extern void moby_set_record_callback(int, void *);

/* Measured prefixes with integer/float views of the same game records. */
typedef union { float f[0x80 / 4]; unsigned short h[0x80 / 2]; unsigned char b[0x80]; } GornOwnerFields;

/* ---- shared declarations ---- */

extern void moby_init_spawned_sub_object_pal(char *object, int flag);
extern void level_set_object_state_field(int arg0, int value);

extern void gorn_ship_init_pal(Moby *);

extern s32 g_gorn_ship_damage_joints[] SDATA(g_gorn_ship_damage_joints);
extern s32 g_gorn_ship_part_joints[] SDATA(g_gorn_ship_part_joints);
/* The particle helper has a different catalogue body in PAL. */

/* First-time setup of the Gorn ship: health, joint offsets and the eight manipulators on its parts. */
void gorn_ship_init_pal(Moby *object)
{
    Moby *fields = (GornOwnerFields *)object;
    GornShipVars *state = object->pvars;
    FlightMotion *motion;
    char *part_a = &state->joint14_matrix[12];
    char *part_b = &state->joint16_matrix[12];
    char *part_c = &state->joint18_matrix[12];
    char *part_d = &state->joint15_matrix[12];
    char *part_e = &state->joint17_matrix[12];
    char *part_f = &state->joint19_matrix[12];
    char *position = object->position;
    motion = moby_get_motion_data((unsigned char *)object);
    motion->max_health = FloatToInt(150.0f);
    moby_init_spawned_sub_object_pal(object, 1);
    state->info.health = 150.0f;
    object->state = 1;
    object->update_dist = 255;
    object->draw_dist = 0x1FF;
    object->scale = 0.675f;
    object->flags |= MOBY_OWN_MATRIX;
    object->parts_left = 63;
    state->sound = -1;
    state->unk_268 = 1;
    state->parts_ready = 0;
    state->fall_speed = 0;
    state->is_silent = 0;
    state->has_crashed = 0;
    moby_transform_joint_point(object, 14, state->joint14_matrix);
    moby_transform_joint_point(object, 16, state->joint16_matrix);
    moby_transform_joint_point(object, 18, state->joint18_matrix);
    moby_transform_joint_point(object, 15, state->joint15_matrix);
    moby_transform_joint_point(object, 17, state->joint17_matrix);
    moby_transform_joint_point(object, 19, state->joint19_matrix);
    FastVecSub(part_a, part_a, position);
    FastVecSub(part_d, part_d, position);
    FastVecSub(part_d, part_d, part_a);
    FastVecScale(part_a, part_a, 1.0f / fields->scale);
    FastVecScale(part_d, part_d, 1.0f / fields->scale);
    FastVecSub(part_b, part_b, position);
    FastVecSub(part_e, part_e, position);
    FastVecSub(part_e, part_e, part_b);
    FastVecScale(part_b, part_b, 1.0f / fields->scale);
    FastVecScale(part_e, part_e, 1.0f / fields->scale);
    FastVecSub(part_c, part_c, position);
    FastVecSub(part_f, part_f, position);
    FastVecSub(part_f, part_f, part_c);
    FastVecScale(part_c, part_c, 1.0f / fields->scale);
    FastVecScale(part_f, part_f, 1.0f / fields->scale);
    AttachManipulator((unsigned char *)object, 12, (unsigned char *)(&state->joint12_part));
    AttachManipulator((unsigned char *)object, 13, (unsigned char *)(&state->joint13_part));
    AttachManipulator((unsigned char *)object, 14, (unsigned char *)(&state->joint14_part));
    AttachManipulator((unsigned char *)object, 15, (unsigned char *)(&state->joint15_part));
    AttachManipulator((unsigned char *)object, 16, (unsigned char *)(&state->joint16_part));
    AttachManipulator((unsigned char *)object, 17, (unsigned char *)(&state->joint17_part));
    AttachManipulator((unsigned char *)object, 18, (unsigned char *)(&state->joint18_part));
    AttachManipulator((unsigned char *)object, 19, (unsigned char *)(&state->joint19_part));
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
    level_set_object_state_field((int)object, 0xFFFF);
    moby_set_record_callback((int)object, (void *)1);
}

/* The level's id lists: the number of groups, the table of the groups' lists (part_a pointer, read
   through $gp in part_a branch delay slot and as part_a bare lui/lw elsewhere: `sda` arrays of unknown size
   give that), the base of the 64-byte records of the first walk, the base of the 32-byte records
   of the second, and the table that maps part_a motion's byte at +0x1D to part_a class. */

