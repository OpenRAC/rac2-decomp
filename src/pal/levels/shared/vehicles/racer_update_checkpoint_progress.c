#include "common.h"
#include "structs/moby.h"
#include "units.h"
#include "game/math.h"
#include "game/animation.h"
typedef struct {
    unsigned char pad0[0x84];
    int f84;
    int f88;
    char *f8c;
    unsigned char pad1[0x15C - 0x90];
    int f15c;
    int f160;
    unsigned char *f164;
    unsigned char pad2[0x1A0 - 0x168];
    int f1a0;
    unsigned char pad3[0x1B0 - 0x1A4];
    float f1b0;
    unsigned char pad3b[4];
    int f1b8;
    unsigned char pad4[0x2D0 - 0x1BC];
    float f2d0;
} RacerCheckpointProgressRecord;
extern int g_is_pal_video __attribute__((sda));
extern int g_race_time_ticks;

/* Updates the record's flag from the two point tests, prints the message when the
   record has one and its counter runs, then advances the counter and the value. */
void racer_update_checkpoint_progress_pal(Moby *racer, RacerCheckpointProgressRecord *record)
{
    char *racerPos = (char *)racer->position;
    int counter;

    if (IsPointInCuboid(racerPos, record->f88)) {
        record->f15c = 1;
    }
    if (!IsPointInCuboid(racerPos, record->f84)) {
        return;
    }
    if (record->f15c == 0) {
        return;
    }
    counter = record->f160;
    if (record->f8c && counter > 0) {
        anim_start_blended(record->f8c, 9, 0, 0xA);
        counter = record->f160;
    }
    if (counter < 4) {
        float frames = (float)record->f1b8;
        float seconds;
        float newValue;

        if (g_is_pal_video != 0) {
            seconds = frames * 0.02f;
        } else {
            seconds = frames * PER_SEC(1);
        }
        newValue = record->f2d0 + record->f1b0 - seconds;
        record->f2d0 = newValue;
        if (newValue < 0.0f) {
            record->f2d0 = 0.0f;
        }
        record->f1b8 = 0;
        record->f15c = 0;
        record->f160 = record->f160 + 1;
        if (record->f160 != 3) {
            return;
        }
        if (*(unsigned char *)(record->f164 + 0x20) == 2) {
            record->f1a0 = g_race_time_ticks;
        }
    }
}
