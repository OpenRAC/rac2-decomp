#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef struct { float x,y,z,w; } Point;
extern int g_prompt_angle_a __attribute__((sda));
extern int g_prompt_angle_b __attribute__((sda));
extern int g_prompt_hidden_flag;
extern unsigned int g_pad_held_flags __attribute__((nosda));
extern void moby_set_state(unsigned char *, unsigned char, int);
extern void math_store_angle_update_result(char *, float *, int, int, float);
extern float vec_distance_xy(void *, void *);
extern float math_fabs(float);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern int TryClaimNotice(int, int, int);
extern int request_begin_slot(int, int, int, int, unsigned char *);
/* Interaction prompt moby: when the player stands close and faces it, a button press starts the action. */
void interact_prompt_update(Moby *moby)
{
    unsigned int permitted;
    int selected;
    float *pathState = moby->pvars;
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        permitted = 1;
        selected = 0;
        math_store_angle_update_result((char *)moby, pathState,
                          g_prompt_angle_a, g_prompt_angle_b, 0.043633237f);
        if (g_hero.state.control_mode && g_hero.state.current != HERO_STATE_STOP) {
            if (g_hero.state.control_mode != HERO_MODE_RUN) permitted = 0;
        }
        if (vec_distance_xy(moby->position, (Point *)g_hero.motion.pos) > 3.0f ||
            math_fabs(g_hero.motion.pos[2] - moby->position[2]) > 0.7f)
            permitted = 0;
        if (FastDiffRots(g_hero.motion.rot[2],
              fast_arc_tan(moby->position[0] - g_hero.motion.pos[0],
                            moby->position[1] - g_hero.motion.pos[1])) > 1.5707965f)
            permitted = 0;
        if (g_hero.state.current == HERO_STATE_VISIBOMB || g_hero.state.current == HERO_STATE_RIDE) permitted = 0;
        if (permitted) selected = TryClaimNotice(1, 0x2799, 1) != 0;
        if ((g_pad_held_flags & 0x10) && selected) {
            request_begin_slot(5, 1, (int)moby, 0, 0);
            moby->state = 2;
        }
        break;
    case 2:
        if (!g_prompt_hidden_flag) moby->state = 1;
        break;
    }
}
