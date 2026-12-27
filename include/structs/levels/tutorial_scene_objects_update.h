#ifndef STRUCTS_LEVELS_TUTORIAL_SCENE_OBJECTS_UPDATE_H
#define STRUCTS_LEVELS_TUTORIAL_SCENE_OBJECTS_UPDATE_H

#include "common.h"

typedef struct {
    char pad0[0x30]; int state, timer; char pad38[12]; short count; char pad46[10]; char *out; char pad54[0x138]; struct StateObject { char pad[0x95]; unsigned char alpha; } *objects[1];
} TutorialSceneObjectsContext;

#endif
