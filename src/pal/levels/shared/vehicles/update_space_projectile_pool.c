#include "names.h"
/* UpdateSpaceProjectilePool_pal, the PAL copy of UpdateSpaceProjectilePool: the same C, where 30 becomes 25;
   hero_apply_damage becomes hero_apply_damage_pal; EmitParticlePairBurst becomes
   emit_particle_pair_burst_pal. */
#include "common.h"
#include "structs/space_mission.h"
#include "structs/vector.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "enums/game_mode.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/flight_motion.h"
#include "game/collision.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "globals/projectile_entry.h"
extern ProjectileEntry g_projectile_table[];
extern SpaceMissionState g_space_mission_state_l05;
extern void *g_space_enemy_kinds[];
extern void (*g_space_enemy_kind_on_update[])(void *);
extern int g_current_game_mode_l05;
extern int g_marker_sound_handle __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern CameraSystem g_camera_l05;
extern CollisionHit g_collision_hit_l05;
extern Vec4 g_zero_vector_l05 MACRO_ADDR;
extern void hero_apply_damage_pal(float);
extern void emit_particle_pair_burst_pal(void *,int,int,int);
extern void gfx_draw_glowing_strip(void *,void *,u32,int,float);
/* Update active object callbacks, then advance and resolve the projectile pool. */
void UpdateSpaceProjectilePool_pal(void *unused)
{
    float step[4],check[4];
    float scale,speed,angle;
    FlightMotion *state;
    Moby *target;
    VoicePoolRow *sound;
    ProjectileEntry *record; float *pos;
    int i,j;
    (void)unused;
    if (g_current_game_mode_l05 == GAME_MODE_CUTSCENE) return;
    for (i=0;i<level_get_saved_value();i++) {
        if (g_space_enemy_kind_on_update[i]) g_space_enemy_kind_on_update[i](g_space_enemy_kinds[i]);
    }
    for (j=0;j<128;j++) {
        unsigned int base = (unsigned int)g_projectile_table;
        unsigned int offset = j * sizeof(ProjectileEntry);
        record = (ProjectileEntry *)(base + offset);
        if (!record->object) continue;
        pos = record->position;
        state = moby_get_motion_data(record->object);
        if (g_space_mission_state_l05.cease_fire == 1 || state->is_active == 0 || record->distance >= 350.0f) {
            record->object = 0;
            continue;
        }
        scale = math_random_float_range(1.1f,0.6f);
        speed = record->life;
        vec_scale_to_length(step,record->velocity,scale*speed);
        FastVecAdd(record->position,record->position,step);
        FastVecAdd(record->previous,record->previous,step);
        record->distance += scale*speed;
        if (record->flags == 0 && record->mode && fast_vec_dist(record->position,*(u8 **)(&state->target)+0x10) < record->rate) {
            g_camera_l05.shake[0].frames = 25;
            g_camera_l05.shake[0].amplitude = 0.05f;
            g_camera_l05.shake[0].frames_max = 0;
            if (math_random_int_below(6) && (target=*(u8 **)(&state->target)) && target->oclass == MOBY_CLASS_EQUIPMENT_HOLDER) {
                sound = VOICE_ROW(g_marker_sound_handle);
                if (((u8 *)sound->voice.moby != target || !sound->voice.state) && g_current_map_index != LEVEL_HRUGIS_CLOUD)
                    g_marker_sound_handle = snd_play_from_class_bank(14,0,target,0xFBF);
            }
            hero_apply_damage_pal(1.0f);
            record->flags = 1;
            record->object = 0;
        }
        if (record->effect && *(u8 **)(&state->target) && fast_vec_dist(record->position,*(u8 **)(&state->target)+0x10) < 32.0f) {
            qcopy(check, pos);
            check[3] = 1.0f;
            if (fast_bsphere_check(check,256.0f) != -1 && CollLine(record->previous,record->position,0,0,0)) {
                emit_particle_pair_burst_pal(g_collision_hit_l05.point.f,20,record->color,60);
                if ((Moby *)g_collision_hit_l05.moby)
                    moby_queue_hit(*(u8 **)(&state->target),record->object,0x10000,g_collision_hit_l05.point.f,&g_zero_vector_l05,0.25f);
                record->object = 0;
            }
        }
        angle = math_random_angle();
        gfx_draw_billboard_quad(record->position,0x31,record->color,1,0.35f,0.0f,angle);
        gfx_draw_glowing_strip(record->position,record->previous,0x807F7F7F,14,record->spin*0.05f);
        gfx_draw_glowing_strip(record->position,record->previous,record->color,14,record->spin*0.1f);
    }
}
