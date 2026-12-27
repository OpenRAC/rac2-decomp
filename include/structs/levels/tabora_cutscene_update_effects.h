#ifndef STRUCTS_LEVELS_TABORA_CUTSCENE_UPDATE_EFFECTS_H
#define STRUCTS_LEVELS_TABORA_CUTSCENE_UPDATE_EFFECTS_H

#include "common.h"

typedef struct TaboraParticleData {
    int pad00;
    int kind;
    short pad08;
    unsigned char alpha;
    unsigned char lifetime;
} TaboraParticleData;

#endif
