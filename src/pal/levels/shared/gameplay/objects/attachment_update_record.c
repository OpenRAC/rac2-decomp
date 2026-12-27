#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
/* attachment_update_record_pal, the PAL copy of hero_ease_update in its own unit (flags in config/cflags.txt): the same C, where the speed and acceleration arguments of math_approach_with_velocity are scaled by 1.44f (1.2f squared, 60/50 Hz). */


typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ VecQuad unk_30;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 pad_4C[0x14];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 pad_7C[0x14];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u8 pad_9C[0x4];
    /* 0xA0 */ s16 unk_A0;
    /* 0xA2 */ s16 kind;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
} AttachmentUpdateRecordNode;

/* Update an active attachment's orientation/position and link or retire its record. */
void attachment_update_record_pal(AttachmentUpdateRecordNode *node)
{
    u8 *owner = attachment_get_owner_by_kind(node->kind);
    float *angles;
    VecQuad *position;

    if (owner == 0)
        return;
    if (g_hero.vehicle_mode == HERO_AS_RATCHET) {
        int kind = node->kind;
        if (kind == 4 || kind == 2 || kind == 5 || kind == 3)
            return;
    } else if (node->kind == 0) {
        return;
    }
    if (node->unk_60 == 0.0f &&
        node->unk_64 == 0.0f &&
        node->unk_68 == 0.0f &&
        node->unk_90 == 0.0f &&
        node->unk_94 == 0.0f &&
        node->unk_98 == 0.0f &&
        math_fabs(node->unk_70) < 0.003f &&
        math_fabs(node->unk_74) < 0.003f &&
        math_fabs(node->unk_78) < 0.003f &&
        node->unk_AC == 1.0f &&
        math_fabs(node->unk_40) < 0.005f &&
        math_fabs(node->unk_44) < 0.005f &&
        math_fabs(node->unk_48) < 0.005f) {
        if (((u8 *)node)[1] != 0)
            moby_detach_manipulator(owner, node);
    } else {
        angles = &node->unk_40;
        position = (VecQuad *)(&node->unk_70);
        math_approach_with_velocity(angles, node->unk_60, (float *)((u8 *)node + 0x50),
                     node->unk_A4 * 1.44f, node->unk_A8 * 1.44f, 0.0f, 2);
        math_approach_with_velocity(&node->unk_44, node->unk_64, (float *)((u8 *)node + 0x54),
                     node->unk_A4 * 1.44f, node->unk_A8 * 1.44f, 0.0f, 2);
        math_approach_with_velocity(&node->unk_48, node->unk_68, (float *)((u8 *)node + 0x58),
                     node->unk_A4 * 1.44f, node->unk_A8 * 1.44f, 0.0f, 2);
        math_spring_float_to_goal((float *)position, (float *)((u8 *)node + 0x80),
                     node->unk_90, node->unk_A4, node->unk_A8, 0.0f);
        math_spring_float_to_goal(&node->unk_74, (float *)((u8 *)node + 0x84),
                     node->unk_94, node->unk_A4, node->unk_A8, 0.0f);
        math_spring_float_to_goal(&node->unk_78, (float *)((u8 *)node + 0x88),
                     node->unk_98, node->unk_A4, node->unk_A8, 0.0f);
        if (((u8 *)node)[1] == 0)
            AttachManipulator(owner, node->unk_A0, node);
        mat_build_rotation_from_angles((u8 *)node + 0x10, angles);
        *(VecQuad *)(&node->unk_30) = *position;
        node->unk_20 = node->unk_AC;
        node->unk_24 = node->unk_AC;
        node->unk_28 = node->unk_AC;
    }
    vec_clear_128((VecQuad *)(&node->unk_90));
    vec_clear_128((VecQuad *)(&node->unk_60));
    node->unk_AC = 1.0f;
}
