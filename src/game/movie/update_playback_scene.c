#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "structs/pad.h"

#define scene (&D_001B8840)
#define state (&D_00152C00)
typedef struct {
    char pad00[0xC];
    unsigned char count;
    char pad0D[0x3B];
    int slots[1];
} PlaybackClass;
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
    char pad00[0x30];
    int selected, frame, streamFrame, chunk;
    short endFrame, unused42, objectCount;
    char pad46[0x22];
    char *keys;
    char pad6C[0x120];
    Moby *objects[0];
} PlaybackScene;
extern PlaybackState g_hero_moby_default;
extern PlaybackScene g_scene_playback_state;
extern PadState g_pad_state;
typedef struct {
    char pad00[0x24];
    int requestedFrame, requestFlags;
    char pad2C[0x40];
    short streamPosition;
    char pad6E[4];
    short mode;
} PlaybackStream;
extern PlaybackStream g_music_state;
typedef struct { char pad[0xB0]; float fieldOfView; } PlaybackScreen;
extern PlaybackScreen g_view_params;
extern CameraSystem g_active_camera;
extern char g_hero_joint_buffer[];
extern char g_scene_skip_table[], g_hero_class_slot_flags[];
extern char g_robot_part_ids_c[] __attribute__((sda));
extern char *g_moby_pool_end[] __attribute__((sda));
extern char *g_transition_effect_list;
extern char *g_vec_record_table[] __attribute__((sda));
extern Moby *g_equipment_pieces[];
typedef struct { int count; char pad04[0xC]; Vec4f points[1]; } PlaybackCurve;
typedef struct { char pad00[0x10]; unsigned char n10; char pad11[2]; unsigned char n13; char pad14[8]; int a1C[1]; } PlaybackBones;
extern PlaybackCurve *g_path_table[];
extern float g_screen_fade __attribute__((sda));
extern float g_screen_flash_alpha __attribute__((sda));
extern int g_is_pal_video __attribute__((sda));
extern int g_mode_change_flag __attribute__((sda));
extern int g_frontend_done_flag __attribute__((sda));
extern int g_current_game_mode __attribute__((sda));
extern unsigned int g_equipment_bits[] __attribute__((sda));
extern float g_hero_attach_offset[] SDATA(D_001AC1B0);
extern float g_companion_attach_offset[] SDATA(D_001AC1C0);
extern void game_reset_frame_counters(void), moby_update_visible_objects(void), snd_run_callbacks(void);
extern void stub_empty_2(void), part_update_all(void), gfx_select_packet_buffer_setup(void);
extern void load_select_segment_update_world(int), FadeToBlack(int), UpdateViewContext(void);
extern void DeleteMoby(void *), update_moby_animation_state(void *), func_002A0F48(void *);
extern int request_begin_slot(int,int,int,int,int);
extern int request_end_slot(int,int);
extern void mat_get_euler_angles(void *,void *), euler_to_matrix(void *,void *);
extern float coll_probe_ground_height_below(void *,int,float);
extern void transform_vector(void *,void *,void *), FastVecAdd(void *,void *,void *);
extern float FastAddRotations(float,float), IntToFloat(int), fast_subtract_rotations(float,float);
extern void func_00129178(void *), pad_vib_routine_f(void *,void *,float);
extern void pad_vib_routine_g(void *,void *,float), pad_vib_routine_e(void *,void *,float);
extern void FastVecScale(void *,void *,float), moby_run_ground_check(void *);
extern void stub_empty_17(void *), stub_empty_16(void *,int), UpdateEquipmentPieces(void *);
extern void gfx_register_overlay_draw_callback(void *,void *), gfx_register_world_draw_callback(void *,void *);
extern void render_environment_mapped_object(void), gfx_draw_ground_shadow(void), part_draw_glow_quads(void);
extern float FastCos(float);
extern void music_Pause(int);
extern s32 UpdateSoundVoices(void);
extern short snd_pump_music_and_disc_read(int);
extern int sceGsSyncV(int);
extern s32 snd_resume_music_stream(void);
extern void SetCamera5Pose(void *,void *,int,int,int);
extern float fast_arc_tan(float,float), math_fabs(float);
extern float fast_vec_dist(void *,void *), vec_distance_xy(void *,void *);
extern float math_step_value_toward_target(void *,void *,float,float,float,float);
extern void lerp_vector(void *,void *,void *,float), vec_clear_128(void *);
extern void object_copy_vector_to_selected(void *), cam_set_state_rotation(void *);
extern void copy_matrix3x4(void *,void *), func_002A10E8(void *);
extern void part_spawn_object_sparks(void *,float), ship_spawn_exhaust_puffs(void *);
extern void path_sample_position(void *,int,void *,void *,int,float);
extern void matrix_mul_vec3(void *,void *,void *);
extern void func_002A1130(void *,int,void *,int);
extern void ship_draw_engine_flames(void *), cam_update_state(void), UpdateLightingEnvironment(void);
extern void gfx_compute_light_direction(void), game_update_idle_frame_counters(void);
extern int transition_update_scene(void);

/* Runs one frame of a story cutscene: moves the camera and every actor along their paths, handles skipping and fades, and ends the scene. */
int UpdatePlaybackScene(void)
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
        stub_empty_2();
        part_update_all();
        scene->streamFrame++;
        scene->frame++;
        {
            int skipIndex, advance, chunkLength;
            for (skipIndex=0; *(int *)((u8 *)g_scene_skip_table + (scene->selected*32 + skipIndex*8))>=0; skipIndex++) {
                if (scene->frame==*(int *)((u8 *)g_scene_skip_table + (scene->selected*32 + skipIndex*8))) {
                    advance=*(int *)((u8 *)g_scene_skip_table + (scene->selected*32 + skipIndex*8+4));
                    chunkLength=g_is_pal_video ? 80 : 96;
                    scene->frame+=advance;
                    scene->streamFrame+=advance;
                    if (scene->streamFrame>=chunkLength) {
                        scene->chunk=scene->frame/chunkLength;
                        load_select_segment_update_world(scene->chunk);
                        scene->streamFrame=scene->frame%chunkLength;
                    }
                    break;
                }
            }
        }
        g_screen_fade-=0.125f;
        if (g_screen_fade<0.0f) g_screen_fade=0.0f;
        {
        int limit, skip;
        limit=g_is_pal_video ? 80 : 96;
        skip=state->skip;
        if (((unsigned int)g_pad_state.pressed&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE | PAD_SELECT | PAD_START)) && scene->frame>=13 && g_screen_fade==0.0f && scene->frame<scene->endFrame-30) skip=1;
        if (skip) {
            if ((unsigned short)((unsigned short)g_music_state.mode-6)>=2) g_music_state.mode=5;
            if (state->mode==0) {
                scene->frame=scene->endFrame-30;
                scene->chunk=scene->frame/limit;
                load_select_segment_update_world(scene->chunk);
                scene->streamFrame=scene->frame%limit;
                if (state->skip) state->skip=0;
                else FadeToBlack(4);
                g_screen_fade=1.0f;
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
            if (j==0) j=scene->endFrame-6;
            if (scene->frame>=j) {
                g_screen_fade=(scene->frame-j)*0.2f;
                if (g_screen_fade>1.0f) scene->frame=scene->endFrame;
                if (g_screen_fade>1.0f) g_screen_fade=1.0f;
            }
        }
        if (scene->frame>=scene->endFrame) {
            if ((unsigned short)((unsigned short)g_music_state.mode-6)>=2) g_music_state.mode=5;
            gfx_select_packet_buffer_setup();
            g_view_params.fieldOfView=0.62f;
            UpdateViewContext();
            {
                int cleanupIndex;
                for (cleanupIndex=0;cleanupIndex<scene->objectCount;cleanupIndex++) {
                    Moby *object=scene->objects[cleanupIndex];
                    if (object) {
                        ((PlaybackClass *)object->pclass)->count--;
                        ((PlaybackClass *)object->pclass)->slots[((PlaybackClass *)object->pclass)->count]=0;
                        DeleteMoby(object);
                    }
                    if (state->extra) DeleteMoby(state->extra);
                }
            }
            state->object->flags&=0xFFFE;
            {
                int resetIndex;
                for (resetIndex=0;g_equipment_pieces[resetIndex];resetIndex++) if (g_equipment_pieces[resetIndex]->metal_dist) g_equipment_pieces[resetIndex]->metal_dist=8;
            }
            {
                char *scan_moby;
                for (scan_moby=g_moby_pool_end[0];*(unsigned char *)((u8 *)scan_moby + 0x20)!=255;scan_moby+=0x100) {
                    if (!(*(unsigned char *)((u8 *)scan_moby + 0x20)&0x80) && (*(short *)((u8 *)scan_moby + 0xAA)==0x4A /* moby class 74 */ || *(short *)((u8 *)scan_moby + 0xAA)==MOBY_CLASS_DECOY)) *(unsigned short *)((u8 *)scan_moby + 0x34)&=0xFF7F;
                }
            }
            if (state->mode==0) {
                if (!request_begin_slot(3,1,4,0,0)) g_mode_change_flag=1;
            } else request_end_slot(0,0);
        } else {
            {
                int chunkLength=g_is_pal_video ? 80 : 96;
                if (scene->streamFrame>=chunkLength) {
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
            char *key, *rotation;
            int last, i;
            float angle;
            key=scene->keys+scene->streamFrame*32;
            last=*(unsigned char *)((u8 *)key + 0xC);
            rotation=key+0x10;
            g_view_params.fieldOfView=*(float *)((u8 *)rotation + 0xC);
            UpdateViewContext();
            qcopy(g_active_camera.pos,key);
            transform_vector(g_active_camera.pos,g_active_camera.pos,matrix);
            FastVecAdd(g_active_camera.pos,g_active_camera.pos,point);
            angle=FastAddRotations(*(float *)((u8 *)rotation + 8),state->object->rot[2]);
            func_00129178(temp);
            pad_vib_routine_f(temp,temp,*(float *)((u8 *)key + 0x10));
            pad_vib_routine_g(temp,temp,*(float *)((u8 *)rotation + 4));
            pad_vib_routine_e(temp,temp,angle);
            g_active_camera.matrix[0][0]=-temp[8]; g_active_camera.matrix[1][0]=-temp[0]; g_active_camera.matrix[2][0]=temp[4];
            g_active_camera.matrix[0][1]=-temp[9]; g_active_camera.matrix[1][1]=-temp[1]; g_active_camera.matrix[2][1]=temp[5];
            g_active_camera.matrix[0][2]=-temp[10]; g_active_camera.matrix[1][2]=-temp[2]; g_active_camera.matrix[2][2]=temp[6];
            {
                for (i=0;i<scene->objectCount;i++) {
                    char *key_table;
                    Moby *object=scene->objects[i];
                    int half=scene->streamFrame>>1;
                    object->frame=half;
                    object->next_frame=half+1;
                    update_moby_animation_state(object);
                    object->anim_time=IntToFloat(scene->streamFrame&1)*0.5f;
                    if (last && (scene->streamFrame&1)) object->anim_time=1.0f;
                    key_table=object->pvars;
                    FastVecScale(temp,key_table+object->frame*16,1.0f-object->anim_time);
                    FastVecScale(temp+4,key_table+object->next_frame*16,object->anim_time);
                    FastVecAdd(object->position,temp,temp+4);
                    transform_vector(object->position,object->position,matrix);
                    FastVecAdd(object->position,object->position,point);
                    object->rot[2]=state->object->rot[2];
                    object->bounds_frame=255;
                    func_002A0F48(object);
                    if (object->oclass==0) {
                        object->shadow_range=0;
                        if (state->mode==0) {
                            if (scene->frame<87) object->shadow_range=24;
                        } else {
                            if (scene->frame>=171) object->shadow_range=24;
                        }
                    } else if (object->oclass==10) {
                        object->shadow_range=0;
                        if (state->mode==0) { if (scene->frame<335) object->shadow_range=24; }
                        else if (scene->frame>=209) object->shadow_range=24;
                    }
                    if (object->shadow_range) moby_run_ground_check(object);
                    if (object->oclass==10) stub_empty_17(object);
                    if (object->oclass==0) stub_empty_16(object,0);
                    if (object->oclass==0xD54 /* moby class 3412 */) {
                        Moby *cast_moby;
                        int j, cast;
                        object->metal_dist=4;
                        UpdateEquipmentPieces(object);
                        if (!g_transition_effect_list || *(short *)((u8 *)g_transition_effect_list + 0xAA)==0xD54 /* moby class 3412 */) gfx_register_overlay_draw_callback(render_environment_mapped_object,object);
                        gfx_register_world_draw_callback(gfx_draw_ground_shadow,object);
                        cast_moby=0;
                        j=*(short *)((u8 *)g_robot_part_ids_c + (((g_equipment_bits[0]>>3)&2)));
                        for(cast=0;g_equipment_pieces[cast];cast++) {
                            if(g_equipment_pieces[cast]->metal_dist>=5) g_equipment_pieces[cast]->metal_dist=4;
                            if(j==g_equipment_pieces[cast]->oclass) {cast_moby=g_equipment_pieces[cast];break;}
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
                                        object->unk_BC=(int)((scene->frame-(420.0f-offset))*1.2f);
                                        object->uid=0;
                                        gfx_register_world_draw_callback(part_draw_glow_quads,object);
                                    }
                                    if(scene->frame>464-offset) {
                                        g_screen_flash_alpha+=0.027f;
                                        if(g_screen_flash_alpha>1.0f) g_screen_flash_alpha=1.0f;
                                    }
                                } else {
                                    cast_moby->glow_color=0xA0A0A0;
                                    g_screen_flash_alpha-=0.027f;
                                    if(g_screen_flash_alpha<0.0f) g_screen_flash_alpha=0.0f;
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
            }
            UpdateSoundVoices();
            UpdateLightingEnvironment();
            gfx_compute_light_direction();
            game_update_idle_frame_counters();
        }
        break;
    case 1:
        game_reset_frame_counters();
        moby_update_visible_objects();
        snd_run_callbacks();
        stub_empty_2();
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
                Hero *global;
                state->hero=CreateMoby(0);
                global=&g_hero;
                state->hero->draw_dist=0x1FF;
                state->hero->lod_dist=255;
                state->hero->collision=0;
                state->hero->flags|=6;
                state->hero->light=global->moby->light;
                if (*(unsigned char *)((u8 *)g_hero_class_slot_flags + 0)!=255 && global->pack_disabled==0) {
                    state->companion=CreateMoby(10);
                    state->companion->draw_dist=0x1FF;
                    state->companion->lod_dist=255;
                    state->companion->collision=0;
                    state->companion->flags|=6;
                    state->companion->light=global->moby->light;
                } else state->companion=0;
            }
            SetCamera5Pose(g_active_camera.pos,g_active_camera.rot,1,0,0);
            state->cameraBlend=0;
            state->cameraVelocity=0;
            if (state->curveIndex>=0) {
                char *curve;
                float maximum, angle, factor;
                curve=(char *)g_path_table[state->curveIndex];
                maximum=state->cameraBlend;
                {
                    int pathIndex;
                    for (pathIndex=1;pathIndex<*(int *)((u8 *)curve + 0)-1;pathIndex++) {
                        char *point=curve+pathIndex*16;
                        {
                            char *previous=curve+(pathIndex-1)*16;
                            angle=fast_arc_tan(*(float *)((u8 *)point + 0x10)-*(float *)((u8 *)previous + 0x10),*(float *)((u8 *)point + 0x14)-*(float *)((u8 *)previous + 0x14));
                        }
                        {
                            char *next=curve+(pathIndex+1)*16;
                            factor=fast_arc_tan(*(float *)((u8 *)next + 0x10)-*(float *)((u8 *)point + 0x10),*(float *)((u8 *)next + 0x14)-*(float *)((u8 *)point + 0x14));
                        }
                        *(float *)((u8 *)point + 0x1C)=fast_subtract_rotations(angle,factor);
                        if(maximum<math_fabs(*(float *)((u8 *)point + 0x1C))) maximum=math_fabs(*(float *)((u8 *)point + 0x1C));
                    }
                }
                *(float *)((u8 *)curve + 0x1C)=*(float *)((u8 *)curve + 0x2C);
                {
                    char *last=curve+(*(int *)((u8 *)curve + 0)-1)*16;
                    char *previous=curve+(*(int *)((u8 *)curve + 0)-2)*16;
                    angle=fast_arc_tan(*(float *)((u8 *)last + 0x10)-*(float *)((u8 *)previous + 0x10),*(float *)((u8 *)last + 0x14)-*(float *)((u8 *)previous + 0x14));
                }
                {
                    char *last=curve+(*(int *)((u8 *)curve + 0)-1)*16;
                    factor=fast_arc_tan(*(float *)((u8 *)curve + 0x10)-*(float *)((u8 *)last + 0x10),*(float *)((u8 *)curve + 0x14)-*(float *)((u8 *)last + 0x14));
                }
                angle=fast_subtract_rotations(factor,angle);
                factor=0.22689283f/maximum;
                {
                    char *last=curve+(*(int *)((u8 *)curve + 0)-1)*16;
                    *(float *)((u8 *)last + 0x1C)=angle;
                }
                {
                    int scaleIndex;
                    for(scaleIndex=0;scaleIndex<*(int *)((u8 *)curve + 0);scaleIndex++) *(float *)((u8 *)(curve+scaleIndex*16) + 0x1C)*=factor;
                }
                {
                    int rampIndex;
                    for(rampIndex=0;rampIndex<20;rampIndex++) *(float *)((u8 *)(curve+rampIndex*16) + 0x1C)=*(float *)((u8 *)(curve+rampIndex*16) + 0x1C)*0.05f*rampIndex;
                }
                state->length=fast_vec_dist(curve+0x10,curve+0x20);
                state->progress=0;
                state->speed=0;
                /* These copies do not overlap the state pointer/length fields. */
                qcopy_nc(state->startPosition,state->object->position);
                qcopy_nc(state->endPosition,curve+0x10);
                qcopy_nc(state->startRotation,state->object->rot);
                state->endRotation[0]=*(float *)((u8 *)curve + 0x1C);
                angle=vec_distance_xy(curve+0x20,curve+0x10);
                state->endRotation[1]=fast_arc_tan(angle,*(float *)((u8 *)curve + 0x18)-*(float *)((u8 *)curve + 0x28));
                state->endRotation[2]=fast_arc_tan(*(float *)((u8 *)curve + 0x20)-*(float *)((u8 *)curve + 0x10),*(float *)((u8 *)curve + 0x24)-*(float *)((u8 *)curve + 0x14));
            }
        }
        if (state->cameraStart>=0 && state->cameraEnd>=0) {
            float angle;
            math_step_value_toward_target(&state->cameraBlend,&state->cameraVelocity,1.0f,0.00018500001f,0.00018500001f,0.008333334f);
            lerp_vector(matrix,g_vec_record_table[0]+state->cameraStart*128+0x30,g_vec_record_table[0]+state->cameraEnd*128+0x30,state->cameraBlend);
            vec_clear_128(matrix+4);
            angle=fast_subtract_rotations(*(float *)((u8 *)(g_vec_record_table[0]+state->cameraEnd*128) + 0x74),*(float *)((u8 *)(g_vec_record_table[0]+state->cameraStart*128) + 0x74));
            matrix[5]=angle*state->cameraBlend;
            matrix[5]=FastAddRotations(*(float *)((u8 *)(g_vec_record_table[0]+state->cameraStart*128) + 0x74),matrix[5]);
            angle=fast_subtract_rotations(*(float *)((u8 *)(g_vec_record_table[0]+state->cameraEnd*128) + 0x78),*(float *)((u8 *)(g_vec_record_table[0]+state->cameraStart*128) + 0x78));
            matrix[6]=angle*state->cameraBlend;
            matrix[6]=FastAddRotations(*(float *)((u8 *)(g_vec_record_table[0]+state->cameraStart*128) + 0x78),matrix[6]);
            object_copy_vector_to_selected(matrix);
            cam_set_state_rotation(matrix+4);
        }
        if (state->curveIndex>=0) {
            char *classData;
            PlaybackBones *bones;
            int *table;
            if (state->frame<120) {
                float angle, factor, blend;
                angle=IntToFloat(state->frame);
                factor=IntToFloat(90);
                blend=(1.0f-FastCos(angle*(3.1415927f/factor)))*0.5f;
                if(state->frame>=90) blend=1.0f;
                lerp_vector(state->object->position,state->startPosition,state->endPosition,blend);
                state->object->rot[0]=state->endRotation[0]*blend;
                angle=fast_subtract_rotations(state->endRotation[1],state->startRotation[1]);
                state->object->rot[1]=FastAddRotations(state->startRotation[1],angle*blend);
                angle=fast_subtract_rotations(state->endRotation[2],state->startRotation[2]);
                state->object->rot[2]=FastAddRotations(state->startRotation[2],angle*blend);
                euler_to_matrix(matrix,state->object->rot);
                copy_matrix3x4(((float *)state->object->rot_rows[0]),matrix);
                func_002A10E8(state->object);
                if(g_screen_fade>0.0f) {
                    g_screen_fade-=0.125f;
                    if(g_screen_fade<0.0f) g_screen_fade=0.0f;
                }
                state->object->behavior=(unsigned short)state->frame>>2;
                if(blend<1.0f) part_spawn_object_sparks(state->object,-0.0625f);
            } else {
                PlaybackCurve *curve;
                float step;
                curve=g_path_table[state->curveIndex];
                state->speed+=0.8f;
                if(state->speed>100.0f) state->speed=100.0f;
                if(((unsigned int)g_pad_state.pressed&(PAD_TRIANGLE | PAD_CROSS)) && g_screen_fade<0.1f) g_screen_fade=0.1f;
                step=state->speed*(1.0f/60.0f)/state->length;
                if((float)curve->count-step*12.0f<state->progress && g_screen_fade<0.1f) g_screen_fade=0.1f;
                if(g_screen_fade>0.0f) {
                    g_screen_fade+=0.1f;
                    if(g_screen_fade>1.0f) g_screen_fade=1.0f;
                }
                if(state->object->behavior<160) state->object->behavior+=8;
                state->progress+=step;
                ship_spawn_exhaust_puffs(state->object);
                if(state->progress>(float)(curve->count-1) || g_screen_fade>=1.0f) g_frontend_done_flag=1;
                else {
                    path_sample_position(curve,1,state->object->position,state->object->rot,0,state->progress);
                    state->object->rot[0]=state->object->rot[3];
                    euler_to_matrix(matrix,state->object->rot);
                    copy_matrix3x4(((float *)state->object->rot_rows[0]),matrix);
                    func_002A10E8(state->object);
                }
            }
            qcopy_nc(state->hero->rot,state->object->rot);
            matrix_mul_vec3(state->hero->position,g_hero_attach_offset,((float *)state->object->rot_rows[0]));
            FastVecAdd(state->hero->position,state->hero->position,state->object->position);
            func_002A0F48(state->hero);
            classData=state->hero->pclass;
            bones=(PlaybackBones *)*(char **)((u8 *)classData + 0x48);
            table=&bones->a1C[bones->n10];
            func_002A1130(table+bones->n13,bones->a1C[0],g_hero_joint_buffer,*(unsigned char *)((u8 *)classData + 8));
            state->hero->cur_frame_data=g_hero_joint_buffer;
            state->hero->next_frame_data=g_hero_joint_buffer;
            if(state->companion) {
                qcopy_nc(state->companion->rot,state->object->rot);
                matrix_mul_vec3(state->companion->position,g_companion_attach_offset,((float *)state->object->rot_rows[0]));
                FastVecAdd(state->companion->position,state->companion->position,state->object->position);
                func_002A0F48(state->companion);
            }
        } else {
            g_frontend_done_flag=1;
            g_screen_fade=1.0f;
        }
        UpdateEquipmentPieces(state->object);
        gfx_register_overlay_draw_callback(ship_draw_engine_flames,state->object);
        cam_update_state();
        UpdateSoundVoices();
        UpdateLightingEnvironment();
        gfx_compute_light_direction();
        game_update_idle_frame_counters();
        break;
    case 2:
        g_current_game_mode=6;
        result=transition_update_scene();
        break;
    }
    return result;
}
