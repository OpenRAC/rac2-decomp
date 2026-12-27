#ifndef STRUCTS_GAMEPLAY_LEVEL_RESTART_KEEP_PROGRESS_H
#define STRUCTS_GAMEPLAY_LEVEL_RESTART_KEEP_PROGRESS_H

#include "common.h"
#include "structs/vector.h"

typedef union WeaponRecord {
    VecQuad data[14];
    struct {
        char pad0[4];
        unsigned char kind;
        char pad5[0x67];
        int value;
        char pad70[0x1e];
        unsigned short cost;
    } f;
} WeaponRecord;

typedef struct PlayerProgressState {
    int bolts;
    int unk_04;
    int max_health;
    int item_slot;
    unsigned char holds_wrench;
    unsigned char has_thruster_pack;
    unsigned char challenge_mode_count;
    unsigned char has_double_bolts;
    int experience;
    int missed_experience, missed_bolts;
    short armor, crystals;
    int moonstones;
    char unk_28[0x12];
    unsigned char multiplier, multiplier_kills;
    int unk_3C;
} PlayerProgressState;

#endif
