#include "include_asm.h"
#include "names.h"

#ifndef RAC2_T_V4_F6A70B950
#define RAC2_T_V4_F6A70B950
typedef int Quadword __attribute__((mode(TI)));
#endif

extern void moby_transform_joint_point(char *, int, char *);

extern void copy_matrix3x4(void *, void *);

extern void func_002A10E8(void *);

extern void PackPose(void *, void *, int, int, void *);

extern char g_record_pose_template[];

extern char g_record_pose_buffer[];

/* Fills a 0x40 stack block through the engine, copies its last 16 bytes into the
   record at +0x10, hands the record's +0xC0 and then the record itself to two more
   setters, queues one five-argument request and stamps four resident words. */
/* Sets up a record from an object: copies its position, queues a level request and clears two fields. */
void level_init_record_from_object(char *object, char *record)
{
    char block[0x40];
    Quadword *dst;
    Quadword *src;

    moby_transform_joint_point(object, 4, block);
    dst = (Quadword *)(record + 0x10);
    src = (Quadword *)(block + 0x30);
    *dst = *src;
    copy_matrix3x4(record + 0xC0, block);
    func_002A10E8(record);
    PackPose(g_record_pose_template, g_record_pose_buffer,
                *(int *)(record + 0x24), 0, object);
    *(void **)(record + 0x58) = g_record_pose_buffer;
    *(void **)(record + 0x5C) = g_record_pose_buffer;
    *(int *)(record + 0x44) = 0;
    *(int *)(record + 0x40) = 0;
}
