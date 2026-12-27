#include "common.h"
#include "enums/message_mode.h"
#include "globals/subtitle_state.h"
#include "structs/usage_stat.h"
#include "structs/vector.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "pvars/aranos.h"
#include "pvars/particle_burst_emitter.h"
#include "pvars/tutorial_prompt_trigger.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "structs/particle.h"
#include "game/save.h"
#include "game/ui.h"
#include "structs/camera.h"
#include "globals/tutorial_probe_context.h"
#include "globals/tutorial_prompt_state.h"
#include "structs/checkpoint.h"
#include "structs/world_quad.h"

/* EE integer and floating-point argument banks retain their independent order. */
extern void *aranos_spark_spawn(void *, void *, int, float, int, int);

extern void gfx_init_large_sprite_packet_b(char *);
extern CameraSystem g_camera_l00;
/* Draws a two-layer glowing sprite stretched between a point and the hero, used for the tutorial aim marker. */
void tutorial_draw_aim_marker_sprite(int unused, float *pos, int color, int first, int second, float scale)
{
    WorldQuad sprite;
    float matrix[16];
    float rotation[4];
    float mid_offset[4];
    long long texture;
    float dx, dy;

    gfx_init_large_sprite_packet_b(&sprite);
    sprite.uv[0][0] = 0;
    sprite.uv[1][1] = 1.0f;
    sprite.uv[2][0] = 1.0f;
    sprite.uv[3][0] = 1.0f;
    sprite.uv[3][1] = 1.0f;
    sprite.uv[0][1] = 0;
    sprite.uv[1][0] = 0;
    sprite.uv[2][1] = 0;
    texture = GetEffectTextureDescriptor(11);
    sprite.clamp = 0;
    sprite.tex0 = texture;
    sprite.tex1 = GS_TEX1_SMOOTH;
    sprite.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    dx = g_camera_l00.pos[0] - pos[0];
    dy = g_camera_l00.pos[1] - pos[1];
    sprite.colors[3] = color + first;
    sprite.colors[2] = color + first;
    sprite.colors[1] = color + first;
    sprite.colors[0] = color + first;
    rotation[3] = 0;
    rotation[2] = fast_arc_tan(dx, dy);
    rotation[1] = -fast_arc_tan(vec_distance_xy(pos, g_camera_l00.pos),
                              g_camera_l00.pos[2] - pos[2]);
    rotation[0] = math_random_angle();
    euler_to_matrix(matrix, rotation);
    FastVecSub(mid_offset, g_camera_l00.pos, pos);
    vec_scale_to_length(mid_offset, mid_offset, 0.5f);
    matrix[12] = pos[0] + mid_offset[0];
    matrix[13] = pos[1] + mid_offset[1];
    matrix[14] = pos[2] + mid_offset[2];
    matrix[15] = 1.0f;
    FastVecScale(&sprite, &sprite, scale);
    FastVecScale(sprite.corners[1], sprite.corners[1], scale);
    FastVecScale(sprite.corners[2], sprite.corners[2], scale);
    FastVecScale(sprite.corners[3], sprite.corners[3], scale);
    draw_world_quad(&sprite, matrix, 0);
    sprite.colors[3] = color + second;
    sprite.colors[2] = color + second;
    sprite.colors[1] = color + second;
    sprite.colors[0] = color + second;
    FastVecScale(&sprite, &sprite, 0.5f);
    FastVecScale(sprite.corners[1], sprite.corners[1], 0.5f);
    FastVecScale(sprite.corners[2], sprite.corners[2], 0.5f);
    FastVecScale(sprite.corners[3], sprite.corners[3], 0.5f);
    draw_world_quad(&sprite, matrix, 0);
}

/* Tutorial prompts, interaction locks and traversal visibility. */
extern UsageStat g_subtitle_history[];
extern unsigned short g_tutorial_flag_third[],g_tutorial_flag_first[],g_tutorial_flag_second[];
extern int g_player_stats __attribute__((sda)),g_menu_choice_table __attribute__((sda));
extern unsigned char *g_moby_list_head_l00 __attribute__((sda));
extern SubtitleState g_subtitle_state_l00;
/* Shows tutorial help prompts when the hero reaches the matching trigger area, and locks interaction while a prompt is up. */
void tutorial_prompt_trigger_update(Moby *object) {
    TutorialPromptTriggerVars *zones=object->pvars;
    Moby *nearby;
    switch(object->state) {
    case 0:
        object->update_dist=255; object->state=1; break;
    case 1:
        if(!g_subtitle_history[6].count) {
            for(nearby=g_moby_list_head_l00;nearby;nearby=nearby->next) {
                if(nearby->oclass==MOBY_CLASS_NANOTECH_BALL && fast_vec_dist(nearby->position,g_hero.motion.pos)<10.0f && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[6].count && !moby_is_state_one(nearby)) {
                    if(g_hero.health.hp<g_player_stats) subtitle_request_voice_line(0x9af,6);
                    else if(fast_vec_dist(nearby->position,g_hero.motion.pos)<1.0f && !g_subtitle_history[62].count) subtitle_request_voice_line(0x9e7,0x3e);
                }
            }
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_00) && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[2].count) subtitle_request_voice_line(0x9ab,2);
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_04) && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[3].count && !g_subtitle_history[4].count) {
            if(g_menu_choice_table==30) subtitle_request_voice_line(0x9ac,3);
            else if(g_menu_choice_table==42) subtitle_request_voice_line(0x9ad,4);
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_0C) && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[7].count && !g_subtitle_history[8].count && !g_subtitle_history[9].count && moby_count_group_not_in_state(zones->watched_group,-1)) {
            if(g_menu_choice_table==42) subtitle_request_voice_line(0x9b0,7);
            else if(g_tutorial_flag_third[0]) subtitle_request_voice_line(0x9b1,8);
            else subtitle_request_voice_line(0x9b2,9);
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_08) && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1) {
            if(flag_is_byte_set() && !g_subtitle_history[120].count) {
                int first,second;
                g_subtitle_history[120].count=1;
                first=GetLocalizedString(0x112b);second=GetLocalizedString(0xa21);
                settings_store_four(first,0,second,1);menu_set_size_limits(0x40,0);game_mode_begin(GAME_MODE_MESSAGE, GAME_MODE_COMES_BACK,MESSAGE_NOTICE,0,0);
            } else if(!flag_is_byte_set() && !g_subtitle_history[5].count && !g_tutorial_flag_first[0]) subtitle_request_voice_line(0x9ae,5);
        }
        if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_10) && !g_tutorial_flag_second[0] && !g_subtitle_state_l00.state && g_subtitle_state_l00.pending==-1 && !g_subtitle_history[10].count) subtitle_request_voice_line(0x9b3,10);
        break;
    }
    g_hero.moby->unk_7E|=1;
    { Moby *scan_moby; for(scan_moby=g_moby_list_head_l00;scan_moby;scan_moby=scan_moby->next) if(scan_moby->oclass==0xac1) scan_moby->unk_7E|=1; }
    if(IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_18) || IsPointInCuboid(g_hero.motion.pos,zones->cuboid_index_1C)) g_hero.vent_updraft=1;
    else g_hero.vent_updraft=0;
}

/* Emits bursts of small particles from the object, waiting a random time between bursts. */
void particle_burst_emitter_update(Moby *moby) {
    float velocity[4], pos[4];
    float first_size, secondRadius, z;
    ParticleBurstEmitterVars *vars = moby->pvars;
    unsigned char *origin;

    if (moby->state == 0) {
        moby->update_dist = 0x80;
        moby->state = 1;
        vars->spark_delay = 20;
        vars->burst_delay = 0;
    }
    if (moby->state == 1) {
        if (fast_dec_word_timer(vars)) {
            moby->state = 2;
            vars->burst_delay = math_random_int_range(50, 120);
        }
    }
    if (moby->state == 2) {
        if (fast_dec_word_timer(&vars->spark_delay)) {
            moby->state = 1;
            vars->spark_delay = math_random_int_range(10, 25);
        } else {
            velocity[0] = FastCos(moby->rot[2] - DEG(90))
                   * 0.4166667f;
            velocity[1] = FastSin(moby->rot[2] - DEG(90))
                   * 0.4166667f;
            velocity[2] = 0.0f;
            origin = moby->position;
            qcopy(pos, origin);
            z = velocity[2];
            pos[2] += math_random_signed_float_range(z, 0.5f);
            first_size = math_random_float_range(0.1f, 3.0f);
            aranos_spark_spawn(pos, velocity, 300, first_size,
                             FloatToInt(math_random_signed_float_range(1.0f, 4.0f)), 0x40808080);
            qcopy(pos, origin);
            pos[2] += math_random_signed_float_range(z, 0.5f);
            secondRadius = math_random_float_range(0.1f, 3.0f);
            aranos_spark_spawn(pos, velocity, 300, secondRadius,
                             FloatToInt(math_random_signed_float_range(1.0f, 4.0f)), 0x40808080);
        }
    }
}

extern float g_death_height __attribute__((sda));

/* Sets a global value to 30 when the hero is inside the area, otherwise to 95. */
void hero_proximity_value_update(Moby *moby) {
    int hero_inside = IsPointInCuboid(g_hero.motion.pos,
                               *(int *)(int)moby->pvars);
    if (hero_inside != 0) {
        g_death_height = 30.0f;
    } else {
        g_death_height = 95.0f;
    }
}

/* EE integer and floating-point argument banks retain their independent order. */
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, int, int);
/* Spawns three particle bursts at the object. The second burst updates the first
 * particle's header, as retail does. */
/* Spawns three particle bursts at the object. */
void part_spawn_three_bursts(unsigned char *moby)
{
    float velocity[4], pos[4];
    float one = 1.0f;
    int spin;
    Particle *first;
    Particle *second;
    Particle *third;
    unsigned char *particle1, *particle2, *particle3;

    velocity[0] = 0.0f;
    velocity[1] = -0.5f;
    velocity[2] = 0.0f;
    velocity[3] = one;
    spin = math_random_int_below(16);
    if (math_random_int_below(2)) {
        spin = -spin;
    }
    qcopy(pos, moby + 0x10);
    first = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, spin, velocity, 630000.0f, 0xDF204080, 0);
    if (first) {
        particle1 = first->data;
        first->timer = 25;
        first->draw_range = FloatToInt(4.0f) + 112;
        *(int *)(particle1 + 4) = 2;
        particle1[0xA] = 0xDF;
        particle1[0xB] = *(unsigned char *)&first->timer;
    }
    second = SpawnSpinningSparkParticle(pos, 0.1f, 1.0f, 0.9f, spin, velocity, 630000.0f, 0xDF204080, 0);
    if (second) {
        particle2 = second->data;
        first->timer = 25;
        first->draw_range = FloatToInt(4.0f) + 112;
        *(int *)(particle2 + 4) = 2;
        particle2[0xA] = 0xDF;
        particle2[0xB] = *(unsigned char *)&first->timer;
    }
    third = SpawnSpinningSparkParticle(pos, 0.05f, 1.0f, 0.97f, 16, velocity, 315000.0f, 0xDFFFFFFF, 0);
    if (third) {
        int v;
        particle3 = third->data;
        v = FloatToInt(4.0f);
        third->timer = 35;
        third->draw_range = v + 112;
        third->spin = math_random_int_below(255);
        *(int *)(particle3 + 4) = 2;
        particle3[0xA] = 0xDF;
        particle3[0xB] = *(unsigned char *)&first->timer;
    }
}

extern CheckpointState g_level_checkpoint_l00;
extern unsigned char g_moby_nibble_table[];
extern int g_current_map_index __attribute__((sda));
extern int g_current_game_mode_l00 __attribute__((sda));
extern Moby *g_moby_pool_start_l00 __attribute__((sda));
extern Vec4 g_zero_vector_l00 __attribute__((sda));
extern char g_str_aranos_debug_message[];
extern ScenePlaybackState g_scene_playback_state_l00;
extern void enemy_attach_turn_child_parts(float, int, void *, int, void *);
extern void STUB_printf(void *);
/* Updates the Aranos controller object, which runs the two scripted camera and object sequences. */
void aranos_controller_update(Moby *object)
{
    AranosVars *vars = object->pvars;
    unsigned char *counter;

    switch (object->state) {
    case 0:
        vars->first_part = 0;
        vars->first_part_2 = 0;
        vars->second_part = 0;
        vars->second_part_2 = 0;
        object->update_dist = 255;
        object->state = 1;
        if (!g_level_checkpoint_l00.mobys.gone[(short)(u16)object->uid]) {
            int count_byte = g_moby_nibble_table[((short)(u16)object->uid >> 1) + (g_current_map_index << 10)];
            /* One 3-bit count per nibble; the low bit of the number picks the nibble. */
            if (!(((u16)object->uid & 1) ? (count_byte >> 4) & 7 : count_byte & 7)) {
                return;
            }
        }
        if (vars->extra_moby_2 != -1) {
            DeleteMoby(&g_moby_pool_start_l00[vars->extra_moby_2]);
        }
        if (vars->extra_moby != -1) {
            DeleteMoby(&g_moby_pool_start_l00[vars->extra_moby]);
        }
        break;
    case 1:
        if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE && vars->second_moby != -1) {
            Moby *other = &g_moby_pool_start_l00[vars->second_moby];
            other->flags = (other->flags & 0xffbe) | 0x1000;
            other->collision = other->pclass->collision;
        }
        if (g_scene_playback_state_l00.selected == 1 && g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            if (g_scene_playback_state_l00.frame == 0) {
                Moby *other = &g_moby_pool_start_l00[vars->second_moby];
                other->collision = 0;
                other->flags = (other->flags | 0x41) & 0xefff;
                if (vars->extra_moby_2 != -1) {
                    DeleteMoby(&g_moby_pool_start_l00[vars->extra_moby_2]);
                }
                if (vars->extra_moby != -1) {
                    DeleteMoby(&g_moby_pool_start_l00[vars->extra_moby]);
                }
                if ((u16)object->uid & 1) {
                    counter = g_moby_nibble_table + (((short)(u16)object->uid >> 1) + (g_current_map_index << 10));
                    if (((*counter >> 4) & 7) != 7) {
                        *counter += 16;
                    }
                } else {
                    counter = g_moby_nibble_table + (((short)(u16)object->uid >> 1) + (g_current_map_index << 10));
                    if ((*counter & 7) != 7) {
                        ++*counter;
                    }
                }
                enemy_spawn_child_parts(g_scene_playback_state_l00.objects[2], &vars->first_part, 0, 2);
            } else {
                int first = g_scene_playback_state_l00.objects[2];
                if (g_scene_playback_state_l00.frame >= 1976) {
                    vars->first_angle = FastAddRotations(vars->first_angle, DEG(25));
                    enemy_attach_turn_child_parts(vars->first_angle, first, &vars->first_part, 1, &g_zero_vector_l00);
                } else {
                    enemy_attach_turn_child_parts(vars->first_angle, first, &vars->first_part, 0, &g_zero_vector_l00);
                }
            }
            if (g_scene_playback_state_l00.frame == 223) {
                int i;
                for (i = 0; i < 2; i++) {
                    Moby *other = &g_moby_pool_start_l00[((int *)vars)[i]];
                    if (other && other->state != MOBY_FREE && other->state != MOBY_DELETED) {
                        PlayMobySound(0, 0, other);
                        other->state = 1;
                    }
                }
            }
            if (g_scene_playback_state_l00.frame == 226) {
                STUB_printf(g_str_aranos_debug_message);
            }
        }
        if (g_current_game_mode_l00 != GAME_MODE_CUTSCENE) {
            if (vars->first_part) {
                DeleteMoby((void *)vars->first_part);
                DeleteMoby((void *)vars->first_part_2);
                vars->first_part = 0;
                vars->first_part_2 = 0;
            }
            if (vars->second_part) {
                DeleteMoby((void *)vars->second_part);
                DeleteMoby((void *)vars->second_part_2);
                vars->second_part = 0;
                vars->second_part_2 = 0;
            }
        }
        if (g_scene_playback_state_l00.selected == 2 && g_current_game_mode_l00 == GAME_MODE_CUTSCENE) {
            if (g_scene_playback_state_l00.frame == 0) {
                Moby *other = &g_moby_pool_start_l00[vars->first_moby];
                other->collision = 0;
                other->flags = (other->flags | 0x41) & 0xefff;
                {
                    int i;
                    for (i = 0; i < 3; i++) {
                        Moby *other = &g_moby_pool_start_l00[((int *)vars)[5 + i]];
                        other->collision = 0;
                        other->flags = (other->flags | 0x41) & 0xefff;
                    }
                }
                enemy_spawn_child_parts(g_scene_playback_state_l00.objects[2], &vars->first_part, 0, 2);
                enemy_spawn_child_parts(g_scene_playback_state_l00.objects[3], &vars->second_part, 0, 2);
            } else {
                int first = (s32)g_scene_playback_state_l00.objects[2], second = g_scene_playback_state_l00.objects[3];
                if (g_scene_playback_state_l00.frame < 780) {
                    vars->first_angle = FastAddRotations(vars->first_angle, DEG_PER_SEC(900));
                    vars->second_angle = FastAddRotations(vars->second_angle, DEG_PER_SEC(900));
                    enemy_attach_turn_child_parts(vars->first_angle, first, &vars->first_part, 1, &g_zero_vector_l00);
                    enemy_attach_turn_child_parts(vars->second_angle, second, &vars->second_part, 1, &g_zero_vector_l00);
                } else {
                    vars->first_angle = FastAddRotations(vars->first_angle, DEG(5));
                    vars->second_angle = FastAddRotations(vars->second_angle, DEG(5));
                    enemy_attach_turn_child_parts(vars->first_angle, first, &vars->first_part, 0, &g_zero_vector_l00);
                    enemy_attach_turn_child_parts(vars->second_angle, second, &vars->second_part, 0, &g_zero_vector_l00);
                }
            }
        }
        break;
    }
}

/* Marks the object as ready on its first frame by setting a flag. */
void moby_init_on_first_frame_a(void *moby) {
    Moby *moby_bytes = moby;
    if (moby_bytes->state == 0) {
        moby_bytes->state = 1;
        moby_bytes->flags |= 0x800;
    }
}

/* Marks the object as ready on its first frame by setting a flag. */
void moby_init_on_first_frame_b(void *moby) {
    Moby *moby_bytes = moby;
    if (moby_bytes->state == 0) {
        moby_bytes->state = 1;
        moby_bytes->flags |= 0x800;
    }
}

/* Marks the object as ready on its first frame by setting a flag. */
void moby_init_on_first_frame_c(void *moby) {
    Moby *moby_bytes = moby;
    if (moby_bytes->state == 0) {
        moby_bytes->state = 1;
        moby_bytes->flags |= 0x800;
    }
}

/* Marks the object as ready on its first frame by setting a flag. */
void moby_init_on_first_frame_d(void *moby) {
    Moby *moby_bytes = moby;
    if (moby_bytes->state == 0) {
        moby_bytes->state = 1;
        moby_bytes->flags |= 0x800;
    }
}

/* Marks the object as ready on its first frame by setting a flag. */
void moby_init_on_first_frame_e(void *moby) {
    Moby *moby_bytes = moby;
    if (moby_bytes->state == 0) {
        moby_bytes->state = 1;
        moby_bytes->flags |= 0x800;
    }
}

/* Marks the object as ready on its first frame by setting a flag. */
void moby_init_on_first_frame_f(void *moby) {
    Moby *moby_bytes = moby;
    if (moby_bytes->state == 0) {
        moby_bytes->state = 1;
        moby_bytes->flags |= 0x800;
    }
}

/* Marks the object as ready on its first frame by setting a flag. */
void moby_init_on_first_frame_g(void *moby) {
    Moby *moby_bytes = moby;
    if (moby_bytes->state == 0) {
        moby_bytes->state = 1;
        moby_bytes->flags |= 0x800;
    }
}
