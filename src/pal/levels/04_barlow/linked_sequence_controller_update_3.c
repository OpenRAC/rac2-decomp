#include "common.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"

#include "structs/voice.h"
#include "structs/hero.h"
typedef struct {
    char pad[0x284];
    char *target;
    int timer;
} HeroD740;
extern char *g_moby_l04_pool __attribute__((sda));
extern char *g_linked_record_table[] __attribute__((sda));
extern HeroD740 g_camera_l04_state;
extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern int cam_is_trigger_ready(int);
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);


