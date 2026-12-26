#include "common.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"

extern int g_current_map_index;
extern float vec_spring_to_target(void *, void *, void *, float, float, float);
extern void slot_add_value_clamped(int, int);
extern void resident_msg_box_init_localized_pal(int, int, int);
extern int g_glow_ring_follow_moby __attribute__((sda));
extern void glow_l05_ring_draw_pal(char *);


