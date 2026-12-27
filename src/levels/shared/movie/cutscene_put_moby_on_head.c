#include "common.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/gameplay.h"

extern void PackPose(void *, void *, int, int, void *);

extern char g_record_pose_template[];

extern char g_record_pose_buffer[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x18];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 pad_48[0x10];
    /* 0x58 */ void *g_record_pose_buffer;
    /* 0x5C */ void *unk_5C;
} CutscenePutMobyOnHeadRecord;

/* Fills a 0x40 stack block through the engine, copies its last 16 bytes into the
   record at +0x10, hands the record's +0xC0 and then the record itself to two more
   setters, queues one five-argument request and stamps four resident words. */
/* Sets up a record from an object: copies its position, queues a level request and clears two fields. */
void cutscene_put_moby_on_head(char *object, CutscenePutMobyOnHeadRecord *record)
{
    char block[0x40];
    VecQuad *dst;
    VecQuad *src;

    moby_transform_joint_point(object, 4, block);
    dst = (VecQuad *)((u8 *)record + 0x10);
    src = (VecQuad *)(block + 0x30);
    *dst = *src;
    copy_matrix3x4((u8 *)record + 0xC0, block);
    refresh_moby_spatial_bounds_from_basis(record);
    PackPose(g_record_pose_template, g_record_pose_buffer,
                record->unk_24, 0, object);
    record->g_record_pose_buffer = g_record_pose_buffer;
    record->unk_5C = g_record_pose_buffer;
    record->unk_44 = 0;
    record->unk_40 = 0;
}
