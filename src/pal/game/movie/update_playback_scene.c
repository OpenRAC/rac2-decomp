/* update_playback_scene_pal, the PAL copy of UpdatePlaybackScene: the same C, where frame counts, the skip table
   and the offset thresholds take the 50 Hz scale, step sizes take its inverse, and the callees
   stub_empty_2/F788/F790 become their PAL neighbours stub_empty_3/F790/F798. */
#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "enums/game_mode.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "structs/pad.h"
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
#include "game/camera.h"
#include "game/ui.h"
#include "game/movie.h"
#include "globals/scene_playback_state.h"
#include "globals/view_params.h"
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
    int curve_index, camera_start, camera_end;
    float progress, speed, length, camera_blend, camera_velocity;
    char pad60[0xC];
    int fade_start;
    char pad70[0x20];
    float start_position[4], end_position[4], start_rotation[4], end_rotation[4];
} PlaybackState;
extern PlaybackState g_hero_moby_default;
extern ScenePlaybackState g_scene_playback_state;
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
extern void stub_empty_17(void *);
extern void gfx_register_world_draw_callback(void *,void *);
extern void gfx_draw_ground_shadow(void), part_draw_glow_quads(void);
extern int sceGsSyncV(int);
extern void part_spawn_object_sparks(void *,float), ship_spawn_exhaust_puffs(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} UpdatePlaybackSceneRotation;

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

/* Updates the playback scene (the intro flight and the cutscenes that follow) by one frame: moves the objects and camera, handles skipping and fades, and starts the closing transition when it is over (PAL: 50 Hz frame counts). */
int update_playback_scene_pal(void)
{
    float matrix[16] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float temp[16] __attribute__((aligned(16)));

    int result = 0;

    (&g_hero_moby_default)->frame++;
    switch ((&g_hero_moby_default)->mode) {
    case 0:
    case 3:
        game_reset_frame_counters();
        moby_update_visible_objects();
        snd_run_callbacks();
        stub_empty_2();
        part_update_all();
        (&g_scene_playback_state)->tick++;
        (&g_scene_playback_state)->frame++;
        {
            int skip_index, advance, chunk_length;
            for (skip_index=0; *(int *)((u8 *)g_scene_skip_table + ((&g_scene_playback_state)->selected*32 + skip_index*8))>=0; skip_index++) {
                if ((&g_scene_playback_state)->frame==PAL_FRAMES(*(int *)((u8 *)g_scene_skip_table + ((&g_scene_playback_state)->selected*32 + skip_index*8)))) {
                    advance=PAL_FRAMES(*(int *)((u8 *)g_scene_skip_table + ((&g_scene_playback_state)->selected*32 + skip_index*8+4)));
                    chunk_length=g_is_pal_video ? 80 : 96;
                    (&g_scene_playback_state)->frame+=advance;
                    (&g_scene_playback_state)->tick+=advance;
                    if ((&g_scene_playback_state)->tick>=chunk_length) {
                        (&g_scene_playback_state)->chunk=(&g_scene_playback_state)->frame/chunk_length;
                        load_select_segment_update_world((&g_scene_playback_state)->chunk);
                        (&g_scene_playback_state)->tick=(&g_scene_playback_state)->frame%chunk_length;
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
        skip=(&g_hero_moby_default)->skip;
        if (((unsigned int)g_pad_state.pressed&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE | PAD_SELECT | PAD_START)) && (&g_scene_playback_state)->frame>=11 && g_black_fade==0.0f && (&g_scene_playback_state)->frame<(&g_scene_playback_state)->end-25) skip=1;
        if (skip) {
            if ((unsigned short)((unsigned short)g_music_state.secondary.state-6)>=2) g_music_state.secondary.state=STREAM_STOP;
            if ((&g_hero_moby_default)->mode==0) {
                (&g_scene_playback_state)->frame=(&g_scene_playback_state)->end-25;
                (&g_scene_playback_state)->chunk=(&g_scene_playback_state)->frame/limit;
                load_select_segment_update_world((&g_scene_playback_state)->chunk);
                (&g_scene_playback_state)->tick=(&g_scene_playback_state)->frame%limit;
                if ((&g_hero_moby_default)->skip) (&g_hero_moby_default)->skip=0;
                else FadeToBlack(4);
                g_black_fade=1.0f;
            } else {
                if ((&g_hero_moby_default)->skip) (&g_hero_moby_default)->skip=0;
                if ((&g_scene_playback_state)->frame<5) (&g_hero_moby_default)->fade_start=-5;
                else (&g_hero_moby_default)->fade_start=(&g_scene_playback_state)->frame-1;
            }
        }
        }
        if ((&g_hero_moby_default)->mode==3) {
            int j;
            j=(&g_hero_moby_default)->fade_start;
            if (j==0) j=(&g_scene_playback_state)->end-6;
            if ((&g_scene_playback_state)->frame>=j) {
                g_black_fade=((&g_scene_playback_state)->frame-j)*0.2f;
                if (g_black_fade>1.0f) (&g_scene_playback_state)->frame=(&g_scene_playback_state)->end;
                if (g_black_fade>1.0f) g_black_fade=1.0f;
            }
        }
        if ((&g_scene_playback_state)->frame>=(&g_scene_playback_state)->end) {
            if ((unsigned short)((unsigned short)g_music_state.secondary.state-6)>=2) g_music_state.secondary.state=STREAM_STOP;
            gfx_select_packet_buffer_setup();
            g_view_params.fov=0.62f;
            UpdateViewContext();
            {
                int cleanup_index;
                for (cleanup_index=0;cleanup_index<(&g_scene_playback_state)->count;cleanup_index++) {
                    Moby *object=(&g_scene_playback_state)->objects[cleanup_index];
                    if (object) {
                        ((MobyClass *)object->pclass)->seq_count--;
                        ((MobyClass *)object->pclass)->seqs[((MobyClass *)object->pclass)->seq_count]=0;
                        DeleteMoby(object);
                    }
                    if ((&g_hero_moby_default)->extra) DeleteMoby((&g_hero_moby_default)->extra);
                }
            }
            (&g_hero_moby_default)->object->flags&=0xFFFE;
            {
                int reset_index;
                for (reset_index=0;g_ship_parts[reset_index];reset_index++) if (g_ship_parts[reset_index]->metal_dist) g_ship_parts[reset_index]->metal_dist=8;
            }
            {
                char *p;
                for (p=g_moby_pool_end[0];((Moby *)p)->state!=255;p+=0x100) {
                    if (!(((Moby *)p)->state&0x80) && (((Moby *)p)->oclass==MOBY_CLASS_MINE || ((Moby *)p)->oclass==MOBY_CLASS_DECOY)) ((Moby *)p)->flags&=0xFF7F;
                }
            }
            if ((&g_hero_moby_default)->mode==0) {
                if (!game_mode_begin(GAME_MODE_MENU, GAME_MODE_COMES_BACK,4,0,0)) g_mode_change_flag=1;
            } else game_mode_end(0,0);
        } else {
            {
                int chunk_length=g_is_pal_video ? 80 : 96;
                if ((&g_scene_playback_state)->tick>=chunk_length) {
                    (&g_scene_playback_state)->chunk++;
                    load_select_segment_update_world((&g_scene_playback_state)->chunk);
                }
            }
            mat_get_euler_angles(((float *)&(&g_hero_moby_default)->object->rot_rows[0][0]),(&g_hero_moby_default)->object->rot);
            (&g_hero_moby_default)->object->rot[0]=0;
            (&g_hero_moby_default)->object->rot[1]=0;
            euler_to_matrix(matrix,(&g_hero_moby_default)->object->rot);
            qcopy(point,(&g_hero_moby_default)->object->position);
            point[2]=coll_probe_ground_height_below(point,0,0.5f);
            {
            UpdatePlaybackSceneRotation *rotation;
            char *key;
            int last, i;
            float angle;
            key=(&g_scene_playback_state)->keys+(&g_scene_playback_state)->tick*32;
            last=*(unsigned char *)((u8 *)key + 0xC);
            rotation=key+0x10;
            g_view_params.fov=rotation->unk_0C;
            UpdateViewContext();
            qcopy(g_camera.pos,key);
            transform_vector(g_camera.pos,g_camera.pos,matrix);
            FastVecAdd(g_camera.pos,g_camera.pos,point);
            angle=FastAddRotations(rotation->unk_08,(&g_hero_moby_default)->object->rot[2]);
            sceVu0UnitMatrix(temp);
            pad_vib_routine_f(temp,temp,*(float *)((u8 *)key + 0x10));
            pad_vib_routine_g(temp,temp,rotation->unk_04);
            pad_vib_routine_e(temp,temp,angle);
            g_camera.matrix[0][0]=-temp[8]; g_camera.matrix[1][0]=-temp[0]; g_camera.matrix[2][0]=temp[4];
            g_camera.matrix[0][1]=-temp[9]; g_camera.matrix[1][1]=-temp[1]; g_camera.matrix[2][1]=temp[5];
            g_camera.matrix[0][2]=-temp[10]; g_camera.matrix[1][2]=-temp[2]; g_camera.matrix[2][2]=temp[6];
            for (i=0;i<(&g_scene_playback_state)->count;i++) {
                char *p;
                Moby *object=(&g_scene_playback_state)->objects[i];
                int half=(&g_scene_playback_state)->tick>>1;
                object->frame=half;
                object->next_frame=half+1;
                update_moby_animation_state(object);
                object->anim_time=IntToFloat((&g_scene_playback_state)->tick&1)*0.5f;
                if (last && ((&g_scene_playback_state)->tick&1)) object->anim_time=1.0f;
                p=object->pvars;
                FastVecScale(temp,p+object->frame*16,1.0f-object->anim_time);
                FastVecScale(temp+4,p+object->next_frame*16,object->anim_time);
                FastVecAdd(object->position,temp,temp+4);
                transform_vector(object->position,object->position,matrix);
                FastVecAdd(object->position,object->position,point);
                object->rot[2]=(&g_hero_moby_default)->object->rot[2];
                object->bounds_frame=255;
                refresh_moby_spatial_bounds(object);
                if (object->oclass==MOBY_CLASS_RATCHET) {
                    object->shadow_range=0;
                    if ((&g_hero_moby_default)->mode==0) {
                        if ((&g_scene_playback_state)->frame<73) object->shadow_range=24;
                    } else {
                        if ((&g_scene_playback_state)->frame>=143) object->shadow_range=24;
                    }
                } else if (object->oclass==MOBY_CLASS_CLANK_2) {
                    object->shadow_range=0;
                    if ((&g_hero_moby_default)->mode==0) { if ((&g_scene_playback_state)->frame<279) object->shadow_range=24; }
                    else if ((&g_scene_playback_state)->frame>=174) object->shadow_range=24;
                }
                if (object->shadow_range) moby_run_ground_check(object);
                if (object->oclass==MOBY_CLASS_CLANK_2) stub_empty_17(object);
                if (object->oclass==MOBY_CLASS_RATCHET) stub_empty_16(object,0);
                if (object->oclass==MOBY_CLASS_PLAYER_SHIP) {
                    Moby *p;
                    int j, cast;
                    object->metal_dist=4;
                    ship_update_parts(object);
                    if (!g_transition_effect_list || g_transition_effect_list->oclass==MOBY_CLASS_PLAYER_SHIP) gfx_register_overlay_draw_callback(render_environment_mapped_object,object);
                    gfx_register_world_draw_callback(gfx_draw_ground_shadow,object);
                    p=0;
                    j=*(short *)((u8 *)g_robot_part_ids_c + (((g_ship_parts_shown[0]>>3)&2)));
                    for(cast=0;g_ship_parts[cast];cast++) {
                        if(g_ship_parts[cast]->metal_dist>=5) g_ship_parts[cast]->metal_dist=4;
                        if(j==g_ship_parts[cast]->oclass) {p=g_ship_parts[cast];break;}
                    }
                    if(p) {
                        if((&g_hero_moby_default)->mode==0) {
                            int offset,color;
                            offset=g_hero.pack_disabled ? 144 : -18;
                            if((&g_scene_playback_state)->frame<PAL_FRAMES(504-offset)) {
                                color=(int)(((&g_scene_playback_state)->frame-((360.0f-offset)*5.0f+2.0f)*0.16666667f)*1.8000001f);
                                if(color>255) color=255;
                                if(color<0) color=0;
                                p->glow_color=color | (color<<8) | (color<<16);
                                if((&g_scene_playback_state)->frame>PAL_FRAMES(420-offset)) {
                                    object->command=(int)(((&g_scene_playback_state)->frame-((420.0f-offset)*5.0f+2.0f)*0.16666667f)*1.44f);
                                    object->uid=0;
                                    gfx_register_world_draw_callback(part_draw_glow_quads,object);
                                }
                                if((&g_scene_playback_state)->frame>PAL_FRAMES(464-offset)) {
                                    g_white_fade+=0.0324f;
                                    if(g_white_fade>1.0f) g_white_fade=1.0f;
                                }
                            } else {
                                p->glow_color=0xA0A0A0;
                                g_white_fade-=0.0324f;
                                if(g_white_fade<0.0f) g_white_fade=0.0f;
                            }
                        } else {
                            if((&g_scene_playback_state)->frame<125) {
                                int color=((125-(&g_scene_playback_state)->frame)*255)/125;
                                p->glow_color=color|(color<<8)|(color<<16);
                            } else {
                                int color=(int)(FastCos(IntToFloat(((&g_scene_playback_state)->frame&63)-32)*0.09817477f)*80.0f)+120;
                                p->glow_color=color|(color<<8)|(color<<16);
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
        stub_empty_2();
        part_update_all();
        if ((&g_hero_moby_default)->frame==0) {
            music_Pause(0);
            snd_pump_music_and_disc_read(0);
            g_music_state.queued_secondary_track=0x138E;
            g_music_state.queued_volume=0;
            while (g_music_state.secondary.state!=STREAM_READY || g_music_state.secondary.track>=6000) {
                UpdateSoundVoices();
                sceGsSyncV(0);
            }
            snd_resume_music_stream();
            (&g_hero_moby_default)->object->lod_dist=255;
            (&g_hero_moby_default)->object->collision=0;
            if ((&g_hero_moby_default)->curve_index>=0) {
                (&g_hero_moby_default)->hero=CreateMoby(MOBY_CLASS_RATCHET);
                (&g_hero_moby_default)->hero->draw_dist=0x1FF;
                (&g_hero_moby_default)->hero->lod_dist=255;
                (&g_hero_moby_default)->hero->collision=0;
                (&g_hero_moby_default)->hero->flags|=6;
                (&g_hero_moby_default)->hero->light=g_hero.moby->light;
                if (*(unsigned char *)(g_hero_class_slot_flags)!=255 && g_hero.pack_disabled==0) {
                    (&g_hero_moby_default)->companion=CreateMoby(MOBY_CLASS_CLANK_2);
                    (&g_hero_moby_default)->companion->draw_dist=0x1FF;
                    (&g_hero_moby_default)->companion->lod_dist=255;
                    (&g_hero_moby_default)->companion->collision=0;
                    (&g_hero_moby_default)->companion->flags|=6;
                    (&g_hero_moby_default)->companion->light=g_hero.moby->light;
                } else (&g_hero_moby_default)->companion=0;
            }
            SetCamera5Pose(g_camera.pos,g_camera.rot,1,0,0);
            (&g_hero_moby_default)->camera_blend=0;
            (&g_hero_moby_default)->camera_velocity=0;
            if ((&g_hero_moby_default)->curve_index>=0) {
                LevelPath *curve;
                float maximum, angle, factor;
                curve=(char *)g_paths[(&g_hero_moby_default)->curve_index];
                maximum=(&g_hero_moby_default)->camera_blend;
                {
                    int path_index;
                    for (path_index=1;path_index<curve->count-1;path_index++) {
                        UpdatePlaybackScenePoint *point=(char *)((u8 *)curve + (path_index) * 16);
                        {
                            char *previous=(char *)((u8 *)curve + ((path_index-1)) * 16);
                            angle=fast_arc_tan(point->unk_10-*(float *)((u8 *)previous + 0x10),point->unk_14-*(float *)((u8 *)previous + 0x14));
                        }
                        {
                            char *next=(char *)((u8 *)curve + ((path_index+1)) * 16);
                            factor=fast_arc_tan(*(float *)((u8 *)next + 0x10)-point->unk_10,*(float *)((u8 *)next + 0x14)-point->unk_14);
                        }
                        point->unk_1C=fast_subtract_rotations(angle,factor);
                        if(maximum<math_fabs(point->unk_1C)) maximum=math_fabs(point->unk_1C);
                    }
                }
                curve->points[0].w=curve->points[1].w;
                {
                    char *last=(char *)((u8 *)curve + ((curve->count-1)) * 16);
                    char *previous=(char *)((u8 *)curve + ((curve->count-2)) * 16);
                    angle=fast_arc_tan(((UpdatePlaybackSceneLast *)last)->unk_10-*(float *)((u8 *)previous + 0x10),((UpdatePlaybackSceneLast *)last)->unk_14-*(float *)((u8 *)previous + 0x14));
                }
                {
                    char *last=(char *)((u8 *)curve + ((curve->count-1)) * 16);
                    factor=fast_arc_tan(curve->points[0].x-((UpdatePlaybackSceneLast *)last)->unk_10,curve->points[0].y-((UpdatePlaybackSceneLast *)last)->unk_14);
                }
                angle=fast_subtract_rotations(factor,angle);
                factor=0.22689283f/maximum;
                {
                    char *last=(char *)((u8 *)curve + ((curve->count-1)) * 16);
                    ((UpdatePlaybackSceneLast *)last)->unk_1C=angle;
                }
                {
                    int scale_index;
                    for(scale_index=0;scale_index<curve->count;scale_index++) curve->points[scale_index].w*=factor;
                }
                {
                    int ramp_index;
                    for(ramp_index=0;ramp_index<20;ramp_index++) curve->points[ramp_index].w=curve->points[ramp_index].w*0.05f*ramp_index;
                }
                (&g_hero_moby_default)->length=fast_vec_dist(curve->points,&curve->points[1]);
                (&g_hero_moby_default)->progress=0;
                (&g_hero_moby_default)->speed=0;
                /* These copies do not overlap the state pointer/length fields. */
                qcopy_nc((&g_hero_moby_default)->start_position,(&g_hero_moby_default)->object->position);
                qcopy_nc((&g_hero_moby_default)->end_position,curve->points);
                qcopy_nc((&g_hero_moby_default)->start_rotation,(&g_hero_moby_default)->object->rot);
                (&g_hero_moby_default)->end_rotation[0]=curve->points[0].w;
                angle=vec_distance_xy(&curve->points[1],curve->points);
                (&g_hero_moby_default)->end_rotation[1]=fast_arc_tan(angle,curve->points[0].z-curve->points[1].z);
                (&g_hero_moby_default)->end_rotation[2]=fast_arc_tan(curve->points[1].x-curve->points[0].x,curve->points[1].y-curve->points[0].y);
            }
        }
        if ((&g_hero_moby_default)->camera_start>=0 && (&g_hero_moby_default)->camera_end>=0) {
            float angle;
            math_step_value_toward_target(&(&g_hero_moby_default)->camera_blend,&(&g_hero_moby_default)->camera_velocity,1.0f,0.00026640002f,0.00026640002f,0.010000001f);
            lerp_vector(matrix,g_cuboids[0][(&g_hero_moby_default)->camera_start].position,g_cuboids[0][(&g_hero_moby_default)->camera_end].position,(&g_hero_moby_default)->camera_blend);
            vec_clear_128(matrix+4);
            angle=fast_subtract_rotations(g_cuboids[0][(&g_hero_moby_default)->camera_end].rotation[1],g_cuboids[0][(&g_hero_moby_default)->camera_start].rotation[1]);
            matrix[5]=angle*(&g_hero_moby_default)->camera_blend;
            matrix[5]=FastAddRotations(g_cuboids[0][(&g_hero_moby_default)->camera_start].rotation[1],matrix[5]);
            angle=fast_subtract_rotations(g_cuboids[0][(&g_hero_moby_default)->camera_end].rotation[2],g_cuboids[0][(&g_hero_moby_default)->camera_start].rotation[2]);
            matrix[6]=angle*(&g_hero_moby_default)->camera_blend;
            matrix[6]=FastAddRotations(g_cuboids[0][(&g_hero_moby_default)->camera_start].rotation[2],matrix[6]);
            cam_set_pose_position(matrix);
            cam_set_pose_rotation(matrix+4);
        }
        if ((&g_hero_moby_default)->curve_index>=0) {
            MobyClass *p;
            AnimSeq *bones;
            int *table;
            if ((&g_hero_moby_default)->frame<100) {
                float angle, factor, blend;
                angle=IntToFloat((&g_hero_moby_default)->frame);
                factor=IntToFloat(75);
                blend=(1.0f-FastCos(angle*(3.1415927f/factor)))*0.5f;
                if((&g_hero_moby_default)->frame>=75) blend=1.0f;
                lerp_vector((&g_hero_moby_default)->object->position,(&g_hero_moby_default)->start_position,(&g_hero_moby_default)->end_position,blend);
                (&g_hero_moby_default)->object->rot[0]=(&g_hero_moby_default)->end_rotation[0]*blend;
                angle=fast_subtract_rotations((&g_hero_moby_default)->end_rotation[1],(&g_hero_moby_default)->start_rotation[1]);
                (&g_hero_moby_default)->object->rot[1]=FastAddRotations((&g_hero_moby_default)->start_rotation[1],angle*blend);
                angle=fast_subtract_rotations((&g_hero_moby_default)->end_rotation[2],(&g_hero_moby_default)->start_rotation[2]);
                (&g_hero_moby_default)->object->rot[2]=FastAddRotations((&g_hero_moby_default)->start_rotation[2],angle*blend);
                euler_to_matrix(matrix,(&g_hero_moby_default)->object->rot);
                copy_matrix3x4(((float *)&(&g_hero_moby_default)->object->rot_rows[0][0]),matrix);
                refresh_moby_spatial_bounds_from_basis((&g_hero_moby_default)->object);
                if(g_black_fade>0.0f) {
                    g_black_fade-=0.125f;
                    if(g_black_fade<0.0f) g_black_fade=0.0f;
                }
                (&g_hero_moby_default)->object->behavior=(unsigned short)(&g_hero_moby_default)->frame>>2;
                if(blend<1.0f) part_spawn_object_sparks((&g_hero_moby_default)->object,-0.075f);
            } else {
                LevelPath *curve;
                float step;
                curve=(PlaybackCurve *)g_paths[(&g_hero_moby_default)->curve_index];
                (&g_hero_moby_default)->speed+=0.8f;
                if((&g_hero_moby_default)->speed>100.0f) (&g_hero_moby_default)->speed=100.0f;
                if(((unsigned int)g_pad_state.pressed&(PAD_TRIANGLE | PAD_CROSS)) && g_black_fade<0.1f) g_black_fade=0.1f;
                step=(&g_hero_moby_default)->speed*0.020000001f/(&g_hero_moby_default)->length;
                if((float)curve->count-step*12.0f<(&g_hero_moby_default)->progress && g_black_fade<0.1f) g_black_fade=0.1f;
                if(g_black_fade>0.0f) {
                    g_black_fade+=0.1f;
                    if(g_black_fade>1.0f) g_black_fade=1.0f;
                }
                if((&g_hero_moby_default)->object->behavior<160) (&g_hero_moby_default)->object->behavior+=8;
                (&g_hero_moby_default)->progress+=step;
                ship_spawn_exhaust_puffs((&g_hero_moby_default)->object);
                if((&g_hero_moby_default)->progress>(float)(curve->count-1) || g_black_fade>=1.0f) g_level_is_over=1;
                else {
                    path_sample_position(curve,1,(&g_hero_moby_default)->object->position,(&g_hero_moby_default)->object->rot,0,(&g_hero_moby_default)->progress);
                    (&g_hero_moby_default)->object->rot[0]=(&g_hero_moby_default)->object->rot[3];
                    euler_to_matrix(matrix,(&g_hero_moby_default)->object->rot);
                    copy_matrix3x4(((float *)&(&g_hero_moby_default)->object->rot_rows[0][0]),matrix);
                    refresh_moby_spatial_bounds_from_basis((&g_hero_moby_default)->object);
                }
            }
            qcopy_nc((&g_hero_moby_default)->hero->rot,(&g_hero_moby_default)->object->rot);
            matrix_mul_vec3((&g_hero_moby_default)->hero->position,g_hero_attach_offset,((float *)&(&g_hero_moby_default)->object->rot_rows[0][0]));
            FastVecAdd((&g_hero_moby_default)->hero->position,(&g_hero_moby_default)->hero->position,(&g_hero_moby_default)->object->position);
            refresh_moby_spatial_bounds((&g_hero_moby_default)->hero);
            p=(&g_hero_moby_default)->hero->pclass;
            bones=(PlaybackBones *)(char *)p->seqs[0];
            table=(int *)&bones->frames[bones->nframes];
            evaluate_moby_anim_pose(table+bones->unk_13,(int)bones->frames[0],g_hero_current_anim_buffer_alt,p->joint_count);
            (&g_hero_moby_default)->hero->cur_frame_data=g_hero_current_anim_buffer_alt;
            (&g_hero_moby_default)->hero->next_frame_data=g_hero_current_anim_buffer_alt;
            if((&g_hero_moby_default)->companion) {
                qcopy_nc((&g_hero_moby_default)->companion->rot,(&g_hero_moby_default)->object->rot);
                matrix_mul_vec3((&g_hero_moby_default)->companion->position,g_companion_attach_offset,((float *)&(&g_hero_moby_default)->object->rot_rows[0][0]));
                FastVecAdd((&g_hero_moby_default)->companion->position,(&g_hero_moby_default)->companion->position,(&g_hero_moby_default)->object->position);
                refresh_moby_spatial_bounds((&g_hero_moby_default)->companion);
            }
        } else {
            g_level_is_over=1;
            g_black_fade=1.0f;
        }
        ship_update_parts((&g_hero_moby_default)->object);
        gfx_register_overlay_draw_callback(ship_draw_engine_flames,(&g_hero_moby_default)->object);
        cam_update_state();
        UpdateSoundVoices();
        UpdateLightingEnvironment();
        shadow_update_direction();
        game_update_idle_frame_counters();
        break;
    case 2:
        g_current_game_mode=GAME_MODE_SPACE;
        result=transition_update_scene();
        break;
    }
    return result;
}
