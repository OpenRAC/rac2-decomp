#include "names.h"
/* func_L07_003F8C38 (152 bytes): finds the controller's group member, takes the object's
   frame position, and hands both to func_L07_003F6C40 with the record's scale + 0.5. The
   record table pointer is read with the absolute macro (MACRO_ADDR), and func_002E5CF8
   returns a value. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusGroupSpawnVars {
    /* 0x00 */ u8 pad_00[0x174];
    /* 0x174 */ s32 unk_174;
    /* 0x178 */ u8 pad_178[0xC];
    /* 0x184 */ void *group;
} SiberiusGroupSpawnVars;

typedef struct { u8 pad38[0x38]; f32 f38; u8 rest[128 - 0x3C]; } SibRec128;
extern SibRec128 *g_shooter_mount_table MACRO_ADDR;
extern u8 *moby_find_active_in_group(u8 *a);
extern void homing_bomb_init(u8 *a, u8 *b, void *c, f32 d);
extern int PlayMobySound(int, int, char *);

/* Picks an active moby from the group at pvars +0x184 and, if there is one, plays sound 5 and
   launches it as a homing bomb from this moby's joint 0, using the mount record's value at +0x38
   plus 0.5 (probably its speed). */
void group_spawn_member_effect(Moby *moby)
{
    u8 *bomb;
    SiberiusGroupSpawnVars *pvars = moby->pvars;
    u8 launch_pos[16];

    bomb = moby_find_active_in_group(pvars->group);
    if (bomb == 0)
        return;
    moby_transform_joint_to_world(moby, 0, launch_pos);
    PlayMobySound(5, 0, (char *)moby);
    homing_bomb_init(bomb, moby, launch_pos, g_shooter_mount_table[pvars->unk_174].f38 + 0.5f);
}
