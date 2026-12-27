#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/save.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/camera.h"
#include "globals/scene_playback_state.h"
#include "globals/view_params.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "structs/pad.h"
#include "game/movie.h"
#include "globals/hero_moby_default.h"
#include "structs/movie/update_playback_scene.h"

typedef struct {
    Moby *object;
    char pad04[4];
    Moby *extra;
    char pad0C[4];
    Moby *hero;
    Moby *companion;
    char pad18[8];
    short mode, frame;
    short unused24, skip;
    char pad28[0x18];
    int curveIndex, cameraStart, cameraEnd;
    float progress, speed, length, cameraBlend, cameraVelocity;
    char pad60[0xC];
    int fadeStart;
    char pad70[0x20];
    float startPosition[4], endPosition[4], startRotation[4], endRotation[4];
} PlaybackState;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 unk_1C;
} UpdatePlaybackScenePoint;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ f32 unk_1C;
} UpdatePlaybackSceneLast;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 pad_0D[0x3];
    /* 0x10 */ f32 unk_10;
} UpdatePlaybackSceneKey;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} UpdatePlaybackScenePrevious;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} UpdatePlaybackSceneNext;

#define scene (&g_scene_playback_state)
#define state ((PlaybackState *)&g_hero_moby_default)
extern HeroMobyDefault g_hero_moby_default;
extern ScenePlaybackState g_scene_playback_state;
extern PlaybackStream g_music_state;
extern ViewParams g_view_params;
extern CameraSystem g_camera;
extern char g_hero_current_anim_buffer_alt[];
extern char g_scene_skip_table[], g_hero_class_slot_flags[];
extern char g_robot_part_ids_c[] __attribute__((sda));
extern Moby *g_moby_pool_end[] __attribute__((sda));
extern Moby *g_transition_effect_list;
extern Cuboid *g_cuboids[] __attribute__((sda));
extern Moby *g_ship_parts[];
extern LevelPath *g_paths[];
extern float g_black_fade __attribute__((sda));
extern float g_white_fade __attribute__((sda));
extern int g_is_pal_video __attribute__((sda));
extern int g_mode_change_flag __attribute__((sda));
extern int g_level_is_over __attribute__((sda));
extern int g_current_game_mode __attribute__((sda));
extern unsigned int g_ship_parts_shown[] __attribute__((sda));
extern float g_hero_attach_offset[] SDATA(D_001AC1B0);
extern float g_companion_attach_offset[] SDATA(D_001AC1C0);
extern void gfx_register_world_draw_callback(void *,void *);
extern void gfx_draw_ground_shadow(void), part_draw_glow_quads(void);
extern int sceGsSyncV(int);
extern void part_spawn_object_sparks(void *,float), ship_spawn_exhaust_puffs(void *);
extern int transition_update_scene_us2(void);

extern void ref_US2_002EA0C0_00(void);
extern void ref_US2_002EA0C0_01(void *), ship_update_parts_us2(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} UpdatePlaybackSceneRotation;

/* Runs one frame of a story cutscene: moves the camera and every actor along their paths, handles skipping and fades, and ends the scene (USA v2.00). */
int UpdatePlaybackScene_us2(void)
{
    float matrix[16] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float temp[16] __attribute__((aligned(16)));

    int result = 0;

    state->frame++;
    switch (state->mode) {
    case 0:
    case 3:
        game_reset_frame_counters();
        moby_update_visible_objects();
        snd_run_callbacks();
        ref_US2_002EA0C0_00();
        part_update_all();
        scene->tick++;
        scene->frame++;
        {
            int skipIndex, advance, chunkLength;
            for (skipIndex=0; *(int *)((u8 *)g_scene_skip_table + (scene->selected*32 + skipIndex*8))>=0; skipIndex++) {
                if (scene->frame==*(int *)((u8 *)g_scene_skip_table + (scene->selected*32 + skipIndex*8))) {
                    advance=*(int *)((u8 *)g_scene_skip_table + (scene->selected*32 + skipIndex*8+4));
                    chunkLength=g_is_pal_video ? 80 : 96;
                    scene->frame+=advance;
                    scene->tick+=advance;
                    if (scene->tick>=chunkLength) {
                        scene->chunk=scene->frame/chunkLength;
                        load_select_segment_update_world(scene->chunk);
                        scene->tick=scene->frame%chunkLength;
                    }
                    break;
                }
            }
        }
        g_black_fade-=0.125f;
        if (g_black_fade<0.0f) g_black_fade=0.0f;
        {
        int limit, skip;
        limit=g_is_pal_video ? 80 : 96;
        skip=state->skip;
        if (((unsigned int)g_pad_state.pressed&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE | PAD_SELECT | PAD_START)) && scene->frame>=13 && g_black_fade==0.0f && scene->frame<scene->end-30) skip=1;
        if (skip) {
            if ((unsigned short)((unsigned short)g_music_state.mode-6)>=2) g_music_state.mode=5;
            if (state->mode==0) {
                scene->frame=scene->end-30;
                scene->chunk=scene->frame/limit;
                load_select_segment_update_world(scene->chunk);
                scene->tick=scene->frame%limit;
                if (state->skip) state->skip=0;
                else FadeToBlack(4);
                g_black_fade=1.0f;
            } else {
                if (state->skip) state->skip=0;
                if (scene->frame<5) state->fadeStart=-5;
                else state->fadeStart=scene->frame-1;
            }
        }
        }
        if (state->mode==3) {
            int j;
            j=state->fadeStart;
            if (j==0) j=scene->end-6;
            if (scene->frame>=j) {
                g_black_fade=(scene->frame-j)*0.2f;
                if (g_black_fade>1.0f) scene->frame=scene->end;
                if (g_black_fade>1.0f) g_black_fade=1.0f;
            }
        }
        if (scene->frame>=scene->end) {
            if ((unsigned short)((unsigned short)g_music_state.mode-6)>=2) g_music_state.mode=5;
            gfx_select_packet_buffer_setup();
            g_view_params.fov=0.62f;
            UpdateViewContext();
            {
                int cleanupIndex;
                for (cleanupIndex=0;cleanupIndex<scene->count;cleanupIndex++) {
                    Moby *object=scene->objects[cleanupIndex];
                    if (object) {
                        ((MobyClass *)object->pclass)->seq_count--;
                        ((MobyClass *)object->pclass)->seqs[((MobyClass *)object->pclass)->seq_count]=0;
                        DeleteMoby(object);
                    }
                    if (state->extra) DeleteMoby(state->extra);
                }
            }
            state->object->flags&=0xFFFE;
            {
                int resetIndex;
                for (resetIndex=0;g_ship_parts[resetIndex];resetIndex++) if (g_ship_parts[resetIndex]->metal_dist) g_ship_parts[resetIndex]->metal_dist=8;
            }
            {
                char *scan_moby;
                for (scan_moby=g_moby_pool_end[0];*(unsigned char *)((u8 *)scan_moby + 0x20)!=255;scan_moby+=0x100) {
                    if (!(scan_moby[32]&0x80) && (((Moby *)scan_moby)->oclass==MOBY_CLASS_MINE || ((Moby *)scan_moby)->oclass==MOBY_CLASS_DECOY)) ((Moby *)scan_moby)->flags&=0xFF7F;
                }
            }
            if (state->mode==0) {
                if (!game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK,4,0,0)) g_mode_change_flag=1;
            } else game_mode_end(0,0);
        } else {
            {
                int chunkLength=g_is_pal_video ? 80 : 96;
                if (scene->tick>=chunkLength) {
                    scene->chunk++;
                    load_select_segment_update_world(scene->chunk);
                }
            }
            mat_get_euler_angles(((float *)state->object->rot_rows[0]),state->object->rot);
            state->object->rot[0]=0;
            state->object->rot[1]=0;
            euler_to_matrix(matrix,state->object->rot);
            qcopy(point,state->object->position);
            point[2]=coll_probe_ground_height_below(point,0,0.5f);
            {
            f32 *rotation;
            UpdatePlaybackSceneKey *key;
            int last, i;
            float angle;
            key=scene->keys+scene->tick*32;
            last=key->unk_0C;
            rotation=&key->unk_10;
            g_view_params.fov=rotation[3];
            UpdateViewContext();
            qcopy(g_camera.pos,key);
            transform_vector(g_camera.pos,g_camera.pos,matrix);
            FastVecAdd(g_camera.pos,g_camera.pos,point);
            angle=FastAddRotations(rotation[2],state->object->rot[2]);
            sceVu0UnitMatrix(temp);
            pad_vib_routine_f(temp,temp,key->unk_10);
            pad_vib_routine_g(temp,temp,rotation[1]);
            pad_vib_routine_e(temp,temp,angle);
            g_camera.matrix[0][0]=-temp[8]; g_camera.matrix[1][0]=-temp[0]; g_camera.matrix[2][0]=temp[4];
            g_camera.matrix[0][1]=-temp[9]; g_camera.matrix[1][1]=-temp[1]; g_camera.matrix[2][1]=temp[5];
            g_camera.matrix[0][2]=-temp[10]; g_camera.matrix[1][2]=-temp[2]; g_camera.matrix[2][2]=temp[6];
            for (i=0;i<scene->count;i++) {
                char *key_table;
                Moby *object=scene->objects[i];
                int half=scene->tick>>1;
                object->frame=half;
                object->next_frame=half+1;
                update_moby_animation_state(object);
                object->anim_time=IntToFloat(scene->tick&1)*0.5f;
                if (last && (scene->tick&1)) object->anim_time=1.0f;
                key_table=object->pvars;
                FastVecScale(temp,key_table+object->frame*16,1.0f-object->anim_time);
                FastVecScale(temp+4,key_table+object->next_frame*16,object->anim_time);
                FastVecAdd(object->position,temp,temp+4);
                transform_vector(object->position,object->position,matrix);
                FastVecAdd(object->position,object->position,point);
                object->rot[2]=state->object->rot[2];
                object->bounds_frame=255;
                refresh_moby_spatial_bounds(object);
                if (object->oclass==MOBY_CLASS_RATCHET) {
                    object->shadow_range=0;
                    if (state->mode==0) {
                        if (scene->frame<87) object->shadow_range=24;
                    } else {
                        if (scene->frame>=171) object->shadow_range=24;
                    }
                } else if (object->oclass==MOBY_CLASS_CLANK_2) {
                    object->shadow_range=0;
                    if (state->mode==0) { if (scene->frame<335) object->shadow_range=24; }
                    else if (scene->frame>=209) object->shadow_range=24;
                }
                if (object->shadow_range) moby_run_ground_check(object);
                if (object->oclass==MOBY_CLASS_CLANK_2) ref_US2_002EA0C0_01(object);
                if (object->oclass==MOBY_CLASS_RATCHET) stub_empty_16(object,0);
                if (object->oclass==MOBY_CLASS_PLAYER_SHIP) {
                    Moby *cast_moby;
                    int j, cast;
                    object->metal_dist=4;
                    ship_update_parts_us2(object);
                    if (!g_transition_effect_list || g_transition_effect_list->oclass==MOBY_CLASS_PLAYER_SHIP) gfx_register_overlay_draw_callback(render_environment_mapped_object,object);
                    gfx_register_world_draw_callback(gfx_draw_ground_shadow,object);
                    cast_moby=0;
                    j=*(short *)((u8 *)g_robot_part_ids_c + (((g_ship_parts_shown[0]>>3)&2)));
                    for(cast=0;g_ship_parts[cast];cast++) {
                        if(g_ship_parts[cast]->metal_dist>=5) g_ship_parts[cast]->metal_dist=4;
                        if(j==g_ship_parts[cast]->oclass) {cast_moby=g_ship_parts[cast];break;}
                    }
                    if(cast_moby) {
                        if(state->mode==0) {
                            int offset,color;
                            offset=g_hero.pack_disabled ? 144 : -18;
                            if(scene->frame<504-offset) {
                                color=(int)((scene->frame-(360.0f-offset))*1.5f);
                                if(color>255) color=255;
                                if(color<0) color=0;
                                cast_moby->glow_color=color | (color<<8) | (color<<16);
                                if(scene->frame>420-offset) {
                                    object->command=(int)((scene->frame-(420.0f-offset))*1.2f);
                                    object->uid=0;
                                    gfx_register_world_draw_callback(part_draw_glow_quads,object);
                                }
                                if(scene->frame>464-offset) {
                                    g_white_fade+=0.027f;
                                    if(g_white_fade>1.0f) g_white_fade=1.0f;
                                }
                            } else {
                                cast_moby->glow_color=0xA0A0A0;
                                g_white_fade-=0.027f;
                                if(g_white_fade<0.0f) g_white_fade=0.0f;
                            }
                        } else {
                            if(scene->frame<150) {
                                int color=((150-scene->frame)*255)/150;
                                cast_moby->glow_color=color|(color<<8)|(color<<16);
                            } else {
                                int color=(int)(FastCos(IntToFloat((scene->frame&63)-32)*0.09817477f)*80.0f)+120;
                                cast_moby->glow_color=color|(color<<8)|(color<<16);
                            }
                        }
                    }
                }
            }
            }
            UpdateSoundVoices();
            UpdateLightingEnvironment();
            shadow_update_direction();
            game_update_idle_frame_counters();
        }
        break;
    case 1:
        game_reset_frame_counters();
        moby_update_visible_objects();
        snd_run_callbacks();
        ref_US2_002EA0C0_00();
        part_update_all();
        if (state->frame==0) {
            music_Pause(0);
            snd_pump_music_and_disc_read(0);
            g_music_state.requestedFrame=0x138E;
            g_music_state.requestFlags=0;
            while (g_music_state.mode!=3 || g_music_state.streamPosition>=6000) {
                UpdateSoundVoices();
                sceGsSyncV(0);
            }
            snd_resume_music_stream();
            state->object->lod_dist=255;
            state->object->collision=0;
            if (state->curveIndex>=0) {
                state->hero=CreateMoby(MOBY_CLASS_RATCHET);
                state->hero->draw_dist=0x1FF;
                state->hero->lod_dist=255;
                state->hero->collision=0;
                state->hero->flags|=6;
                state->hero->light=g_hero.moby->light;
                if (*(unsigned char *)(g_hero_class_slot_flags)!=255 && g_hero.pack_disabled==0) {
                    state->companion=CreateMoby(MOBY_CLASS_CLANK_2);
                    state->companion->draw_dist=0x1FF;
                    state->companion->lod_dist=255;
                    state->companion->collision=0;
                    state->companion->flags|=6;
                    state->companion->light=g_hero.moby->light;
                } else state->companion=0;
            }
            SetCamera5Pose(g_camera.pos,g_camera.rot,1,0,0);
            state->cameraBlend=0;
            state->cameraVelocity=0;
            if (state->curveIndex>=0) {
                LevelPath *curve;
                float maximum, angle, factor;
                curve=(char *)g_paths[state->curveIndex];
                maximum=state->cameraBlend;
                {
                    int pathIndex;
                    for (pathIndex=1;pathIndex<curve->count-1;pathIndex++) {
                        UpdatePlaybackScenePoint *point=(char *)((u8 *)curve + (pathIndex) * 16);
                        {
                            char *previous=(char *)((u8 *)curve + ((pathIndex-1)) * 16);
                            angle=fast_arc_tan(point->unk_10-((UpdatePlaybackScenePrevious *)previous)->unk_10,point->unk_14-((UpdatePlaybackScenePrevious *)previous)->unk_14);
                        }
                        {
                            UpdatePlaybackSceneNext *next=(char *)((u8 *)curve + ((pathIndex+1)) * 16);
                            factor=fast_arc_tan(next->unk_10-point->unk_10,next->unk_14-point->unk_14);
                        }
                        point->unk_1C=fast_subtract_rotations(angle,factor);
                        if(maximum<math_fabs(point->unk_1C)) maximum=math_fabs(point->unk_1C);
                    }
                }
                curve->points[0].w=curve->points[1].w;
                {
                    char *last=(char *)((u8 *)curve + ((curve->count-1)) * 16);
                    char *previous=(char *)((u8 *)curve + ((curve->count-2)) * 16);
                    angle=fast_arc_tan(((UpdatePlaybackSceneLast *)last)->unk_10-((UpdatePlaybackScenePrevious *)previous)->unk_10,((UpdatePlaybackSceneLast *)last)->unk_14-((UpdatePlaybackScenePrevious *)previous)->unk_14);
                }
                {
                    char *last=(char *)((u8 *)curve + ((curve->count-1)) * 16);
                    factor=fast_arc_tan(curve->points[0].x-((UpdatePlaybackSceneLast *)last)->unk_10,curve->points[0].y-((UpdatePlaybackSceneLast *)last)->unk_14);
                }
                angle=fast_subtract_rotations(factor,angle);
                factor=DEG(13)/maximum;
                {
                    char *last=(char *)((u8 *)curve + ((curve->count-1)) * 16);
                    ((UpdatePlaybackSceneLast *)last)->unk_1C=angle;
                }
                {
                    int scaleIndex;
                    for(scaleIndex=0;scaleIndex<curve->count;scaleIndex++) curve->points[scaleIndex].w*=factor;
                }
                {
                    int rampIndex;
                    for(rampIndex=0;rampIndex<20;rampIndex++) curve->points[rampIndex].w=curve->points[rampIndex].w*0.05f*rampIndex;
                }
                state->length=fast_vec_dist(curve->points,&curve->points[1]);
                state->progress=0;
                state->speed=0;
                /* These copies do not overlap the state pointer/length fields. */
                qcopy_nc(state->startPosition,state->object->position);
                qcopy_nc(state->endPosition,curve->points);
                qcopy_nc(state->startRotation,state->object->rot);
                state->endRotation[0]=curve->points[0].w;
                angle=vec_distance_xy(&curve->points[1],curve->points);
                state->endRotation[1]=fast_arc_tan(angle,curve->points[0].z-curve->points[1].z);
                state->endRotation[2]=fast_arc_tan(curve->points[1].x-curve->points[0].x,curve->points[1].y-curve->points[0].y);
            }
        }
        if (state->cameraStart>=0 && state->cameraEnd>=0) {
            float angle;
            math_step_value_toward_target(&state->cameraBlend,&state->cameraVelocity,1.0f,0.00018500001f,0.00018500001f,PER_SEC_SQ(30));
            lerp_vector(matrix,g_cuboids[0][state->cameraStart].position,g_cuboids[0][state->cameraEnd].position,state->cameraBlend);
            vec_clear_128(matrix+4);
            angle=fast_subtract_rotations(g_cuboids[0][state->cameraEnd].rotation[1],g_cuboids[0][state->cameraStart].rotation[1]);
            matrix[5]=angle*state->cameraBlend;
            matrix[5]=FastAddRotations(g_cuboids[0][state->cameraStart].rotation[1],matrix[5]);
            angle=fast_subtract_rotations(g_cuboids[0][state->cameraEnd].rotation[2],g_cuboids[0][state->cameraStart].rotation[2]);
            matrix[6]=angle*state->cameraBlend;
            matrix[6]=FastAddRotations(g_cuboids[0][state->cameraStart].rotation[2],matrix[6]);
            cam_set_pose_position(matrix);
            cam_set_pose_rotation(matrix+4);
        }
        if (state->curveIndex>=0) {
            MobyClass *classData;
            AnimSeq *bones;
            int *table;
            if (state->frame<120) {
                float angle, factor, blend;
                angle=IntToFloat(state->frame);
                factor=IntToFloat(90);
                blend=(1.0f-FastCos(angle*(PI/factor)))*0.5f;
                if(state->frame>=90) blend=1.0f;
                lerp_vector(state->object->position,state->startPosition,state->endPosition,blend);
                state->object->rot[0]=state->endRotation[0]*blend;
                angle=fast_subtract_rotations(state->endRotation[1],state->startRotation[1]);
                state->object->rot[1]=FastAddRotations(state->startRotation[1],angle*blend);
                angle=fast_subtract_rotations(state->endRotation[2],state->startRotation[2]);
                state->object->rot[2]=FastAddRotations(state->startRotation[2],angle*blend);
                euler_to_matrix(matrix,state->object->rot);
                copy_matrix3x4(((float *)state->object->rot_rows[0]),matrix);
                refresh_moby_spatial_bounds_from_basis(state->object);
                if(g_black_fade>0.0f) {
                    g_black_fade-=0.125f;
                    if(g_black_fade<0.0f) g_black_fade=0.0f;
                }
                state->object->behavior=(unsigned short)state->frame>>2;
                if(blend<1.0f) part_spawn_object_sparks(state->object,-0.0625f);
            } else {
                LevelPath *curve;
                float step;
                curve=(PlaybackCurve *)g_paths[state->curveIndex];
                state->speed+=0.8f;
                if(state->speed>100.0f) state->speed=100.0f;
                if(((unsigned int)g_pad_state.pressed&(PAD_TRIANGLE | PAD_CROSS)) && g_black_fade<0.1f) g_black_fade=0.1f;
                step=state->speed*(1.0f/60.0f)/state->length;
                if((float)curve->count-step*12.0f<state->progress && g_black_fade<0.1f) g_black_fade=0.1f;
                if(g_black_fade>0.0f) {
                    g_black_fade+=0.1f;
                    if(g_black_fade>1.0f) g_black_fade=1.0f;
                }
                if(state->object->behavior<160) state->object->behavior+=8;
                state->progress+=step;
                ship_spawn_exhaust_puffs(state->object);
                if(state->progress>(float)(curve->count-1) || g_black_fade>=1.0f) g_level_is_over=1;
                else {
                    path_sample_position(curve,1,state->object->position,state->object->rot,0,state->progress);
                    state->object->rot[0]=state->object->rot[3];
                    euler_to_matrix(matrix,state->object->rot);
                    copy_matrix3x4(((float *)state->object->rot_rows[0]),matrix);
                    refresh_moby_spatial_bounds_from_basis(state->object);
                }
            }
            qcopy_nc(state->hero->rot,state->object->rot);
            matrix_mul_vec3(state->hero->position,g_hero_attach_offset,((float *)state->object->rot_rows[0]));
            FastVecAdd(state->hero->position,state->hero->position,state->object->position);
            refresh_moby_spatial_bounds(state->hero);
            classData=state->hero->pclass;
            bones=(PlaybackBones *)classData->seqs[0];
            table=(int *)&bones->frames[bones->nframes];
            evaluate_moby_anim_pose(table+bones->unk_13,(int)bones->frames[0],g_hero_current_anim_buffer_alt,classData->joint_count);
            state->hero->cur_frame_data=g_hero_current_anim_buffer_alt;
            state->hero->next_frame_data=g_hero_current_anim_buffer_alt;
            if(state->companion) {
                qcopy_nc(state->companion->rot,state->object->rot);
                matrix_mul_vec3(state->companion->position,g_companion_attach_offset,((float *)state->object->rot_rows[0]));
                FastVecAdd(state->companion->position,state->companion->position,state->object->position);
                refresh_moby_spatial_bounds(state->companion);
            }
        } else {
            g_level_is_over=1;
            g_black_fade=1.0f;
        }
        ship_update_parts_us2(state->object);
        gfx_register_overlay_draw_callback(ship_draw_engine_flames,state->object);
        cam_update_state_us2();
        UpdateSoundVoices();
        UpdateLightingEnvironment();
        shadow_update_direction();
        game_update_idle_frame_counters();
        break;
    case 2:
        g_current_game_mode=GAME_MODE_SPACE;
        result=transition_update_scene_us2();
        break;
    }
    return result;
}
