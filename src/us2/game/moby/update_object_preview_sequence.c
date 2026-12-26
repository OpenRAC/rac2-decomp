#include "names.h"
/* UpdateObjectPreviewSequence_us2, the USA v2.00 copy of UpdateObjectPreviewSequence: the same C, where rename help_show_message_for_id becomes help_show_message_for_id_us2. */
#include "common.h"
#include "enums/game_mode.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/save.h"
#include "globals/object_preview_state.h"

/* The object preview's sequencer (UpdateObjectPreviewSequence_us2), in a unit of its own: it is
   built with -g, whose line label before each division keeps the two padding
   nops retail has in front of div.s, and its jump table is the unit's only
   .rodata. */

/* The camera (PreviewCameraPrefix in gfx_copy_image_to_gs_blocks.c). */

extern ObjectPreviewState g_object_preview_state __attribute__((sda));
extern CameraSystem g_active_camera;
extern int g_preview_music_flag SDATA(D_001AD7E4) __attribute__((sda));
extern int g_preview_timer SDATA(D_001AD7E8) __attribute__((sda));
extern int g_preview_frame_count SDATA(D_001AD7F8) __attribute__((sda));
extern int g_preview_start_frames_a SDATA(D_001AD7FC) __attribute__((sda));
extern int g_preview_start_frames_b SDATA(D_001AD800) __attribute__((sda));
extern int g_preview_start_frames_c SDATA(D_001AD804) __attribute__((sda));
extern float g_fov_tangent;

extern void gfx_register_final_draw_callback(void (*)(void), int);
extern void shop_draw_preview_fade_overlay(void);
extern void shop_draw_preview_dim_overlay(void);
extern void shop_setup_preview_object(void);
extern void PlaceObjectBeforeCamera(char *);
/* Retail passes the object in $a0; the matched body does not read it. */
extern void EmitParticlesBeforeCamera(char *);
extern char *part_spawn_mode_effect_object(char *);
extern void menu_advance_chain_entry(int);
extern void help_show_message_for_id_us2(int);

/* Steps the object preview through its eight states: wait for the subtitle
   owner (at most 181 frames), set up the camera and the object, show it,
   fade, release it and hand control back. */
void UpdateObjectPreviewSequence_us2(void)
{
    Moby *object;
    char *current;
    float angle, sine, tangent, zero;

    switch (g_object_preview_state.state) {
    case 0:
        if (FastDecTimer(&g_object_preview_state.frames)
            && !(g_preview_music_flag && (g_music_state.secondary.state != STREAM_READY || g_music_state.secondary.track >= 6000)
                 && g_preview_timer++ < 181)) {
            snd_resume_music_stream();
            g_active_camera.pos[0] = 25.0f;
            g_active_camera.pos[2] = 900.0f;
            g_active_camera.pos[1] = 25.0f;
            g_preview_music_flag = 0;
            g_preview_timer = 0;
            set_identity_rotation_rows(g_active_camera.matrix[0]);
            object = g_object_preview_state.object;
            zero = 0.0f;
            g_active_camera.rot[2] = zero;
            g_active_camera.rot[1] = zero;
            g_active_camera.rot[0] = zero;
            g_object_preview_state.state = 1;
            g_object_preview_state.frames = g_preview_start_frames_a;
            g_object_preview_state.s0_e = 0;
            qcopy(object->rot, g_active_camera.rot);
            if (g_object_preview_state.spin)
                object->rot[1] = FastAddRotations(object->rot[1], -1.5707964897155762f);
            angle = 0.5621705651283264f;
            sine = FastSin(angle);
            tangent = sine / FastCos(angle);
            g_fov_tangent = tangent;
            UpdateViewContext();
            object->flags &= ~0x41;
        } else {
            gfx_register_final_draw_callback(shop_draw_preview_fade_overlay, 0);
        }
        break;
    case 1:
        PlaceObjectBeforeCamera(g_object_preview_state.object);
        if (FastDecTimer(&g_object_preview_state.frames)) {
            g_object_preview_state.frames = g_preview_start_frames_b;
            g_object_preview_state.rate = 1.0f / IntToFloat(g_object_preview_state.frames);
            g_object_preview_state.state = 2;
            g_object_preview_state.phase = 0;
        }
        break;
    case 2:
        current = g_object_preview_state.object;
        PlaceObjectBeforeCamera(current);
        EmitParticlesBeforeCamera(current);
        if (FastDecTimer(&g_object_preview_state.frames)) {
            g_object_preview_state.frames = 2;
            g_object_preview_state.state = 3;
            g_object_preview_state.alpha = 128;
            gfx_register_final_draw_callback(shop_draw_preview_dim_overlay, 0);
        }
        break;
    case 3:
        current = g_object_preview_state.object;
        gfx_register_final_draw_callback(shop_draw_preview_dim_overlay, 0);
        if (FastDecTimer(&g_object_preview_state.frames)) {
            g_object_preview_state.frames = 12;
            g_object_preview_state.state = 4;
            g_object_preview_state.object = part_spawn_mode_effect_object(current);
        }
        break;
    case 4:
        if (g_object_preview_state.object)
            PlaceObjectBeforeCamera(g_object_preview_state.object);
        gfx_register_final_draw_callback(shop_draw_preview_dim_overlay, 0);
        g_object_preview_state.alpha = FloatToInt(IntToFloat(g_object_preview_state.frames) * (1.0f / 12.0f) * 128.0f);
        if (FastDecTimer(&g_object_preview_state.frames)) {
            g_object_preview_state.state = 5;
            g_object_preview_state.frames = g_preview_start_frames_c;
            g_object_preview_state.alpha = 0;
        }
        break;
    case 5:
        if (g_object_preview_state.object)
            PlaceObjectBeforeCamera(g_object_preview_state.object);
        if (FastDecTimer(&g_object_preview_state.frames)) {
            g_object_preview_state.frames = 3;
            g_object_preview_state.state = 6;
        }
        break;
    case 6:
        if (g_object_preview_state.object)
            PlaceObjectBeforeCamera(g_object_preview_state.object);
        gfx_register_final_draw_callback(shop_draw_preview_fade_overlay, 0);
        if (FastDecTimer(&g_object_preview_state.frames)) {
            g_object_preview_state.frames = 0;
            g_object_preview_state.rate = 1.0f / IntToFloat(g_preview_frame_count);
            g_object_preview_state.b0_d = g_object_preview_state.s0_e = 1;
            g_hero.move_lock_timer = g_preview_frame_count + 5;
            shop_setup_preview_object();
            g_object_preview_state.object = 0;
            menu_advance_chain_entry(g_object_preview_state.item);
            help_show_message_for_id_us2(g_object_preview_state.item);
            if (g_object_preview_state.spin)
                moby_handle_request_slot_state(g_object_preview_state.item);
            g_object_preview_state.state = 7;
        }
        break;
    case 7:
        if (g_object_preview_state.frames++ >= g_preview_frame_count)
            game_mode_begin(GAME_MODE_PLAY, GAME_MODE_STAYS, 0, 0, 0);
        else
            gfx_register_final_draw_callback(shop_draw_preview_fade_overlay, 0);
        break;
    }
}
