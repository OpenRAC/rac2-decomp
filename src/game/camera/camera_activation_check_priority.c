/* Camera activation priority check; corresponds to RAC1 Camera_ActivationCheckPriority. */
#include "common.h"
typedef struct {
    int (*entry[5])(char *, char *);
}
Dispatch70838;
extern Dispatch70838 g_object_dispatch_table[];
typedef struct {
    char pad[12];
    int clip;
    char rest[20];
    int index;
}
CameraInfo;
typedef struct {
    char pad[28];
    CameraInfo *info;
}
CameraDefinition;
extern CameraDefinition *g_camera_definition_table __attribute__((section(".sdata")));
extern char *g_camera_group_table __attribute__((section(".sdata")));
extern char g_hero_state[], g_hero_position[];
extern int IsPointInCuboid(void *, int);
/* Returns 1 if camera record `camera` may take over from `active_camera` (which may be null),
   else 0. A per-class check can decide first; otherwise the activation type, priority and, for
   some types, the hero's position or requested camera decide. */
int Camera_ActivationCheckPriority(unsigned char *camera, unsigned char *active_camera) {
    unsigned char *activation = (unsigned char *)camera+0x74;
    if ((unsigned char)camera[0x7c]==0) return 0;
    {
        int (*custom_check)(char *, char *) = g_object_dispatch_table[*(short *)(camera+0x8c)].entry[1];
        if (custom_check) {
            switch (custom_check(camera, active_camera)){
                case -1:return 0;
                case 1:return 1;
            }
        }
    }
    /* The byte at activation + 8 is the priority; a priority of 0 was already rejected above. */
    switch (*(int *)activation) {
        case 1:case 2:
        if (activation[9]==0) return 0;
        case 0:
        if (!active_camera) return 1;
        if (*(short *)(active_camera+0x7e)!=0) return 1;
        if (activation[8]>(unsigned char)active_camera[0x7c]) return 1;
        break;
        case 4: {
            CameraInfo *info = g_camera_definition_table[*(short *)(camera+0x84)].info;
            if (active_camera && *(short *)(active_camera+0x7e)==0 && !(activation[8]>(unsigned char)active_camera[0x7c])) return 0;
            if (IsPointInCuboid(g_hero_position, info->clip)) return 1;
            break;
        }
        case 7: {
            char *hero = g_hero_state;
            short camera_id = *(short *)(camera+0x86);
            if (camera_id!=*(int *)(hero+0x24a0)) return 0;
            if (*(short *)(active_camera+0x7e)==0 && !(activation[8]>(unsigned char)active_camera[0x7c])) return 0;
            if (camera_id!=3) return 1;
            {
                CameraDefinition *definition = &g_camera_definition_table[*(short *)(camera+0x84)];
                int group_index = definition->info->index;
                if (group_index<0 || (*(int *)(hero+0x630)==*(int *)(g_camera_group_table+group_index*32+0x10) && *(int *)(hero+0x640)==0)) return 1;
            }
            break;
        }
    }
    return 0;
}
