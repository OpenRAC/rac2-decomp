#include "common.h"
#include "globals/hero_moby_default.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "vector_math.h"

extern HeroMobyDefault g_hero_moby_default;
extern void stub_empty_9(int);

/* Ends the scene and starts the closing transition. */
void scene_end_playback_pal(void) {
    Hero *data;
    char *scene;
    float liftedPoint[4] __attribute__((aligned(16)));

    music_Unpause();
    data = &g_hero;
    data->hide_hero = 0;
    stub_empty_4();
    scene = (char *)&g_hero_moby_default;
    if (*(short *)(scene + 0x2A) != 0) {
        stub_empty_9(1);
        data->hide_hero = 0;
        stub_empty_4();
        stub_empty_18();
        cam_set_transition_frames(7.0f);
        pad_clear_port_state();
    } else {
        data = scene + 0x80;
        vec_copy(liftedPoint, data);
        liftedPoint[2] = FastAddRotations(liftedPoint[2], -2.3f);
        scene += 0x70;
        stub_empty_14(scene, liftedPoint, 0, 1);
        stub_empty_14(scene, data, 0, 0);
        cam_set_transition_frames(7.0f);
        pad_clear_port_state();
    }
}
