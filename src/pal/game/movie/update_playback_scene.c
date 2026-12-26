/* func_PAL_002EA0B0, the PAL copy of func_002E9268: the same C, where frame counts, the skip table
   and the offset thresholds take the 50 Hz scale, step sizes take its inverse, and the callees
   func_0026F718/F788/F790 become their PAL neighbours func_0026F720/F790/F798. */
#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "structs/pad.h"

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
    int curve_index, camera_start, camera_end;
    float progress, speed, length, camera_blend, camera_velocity;
    char pad60[0xC];
    int fade_start;
    char pad70[0x20];
    float start_position[4], end_position[4], start_rotation[4], end_rotation[4];
} PlaybackState;
typedef struct {
    char pad00[0x30];
    int selected, frame, stream_frame, chunk;
    short end_frame, unused42, object_count;
    char pad46[0x22];
    char *keys;
    char pad6C[0x120];
    Moby *objects[0];
} PlaybackScene;
extern PlaybackState g_hero_moby_default;
extern PlaybackScene g_scene_playback_state;
extern PadState g_pad_state;
extern MusicStreamState g_music_state;
typedef struct { char pad[0xB0]; float field_of_view; } PlaybackScreen;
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
        (&g_scene_playback_state)->stream_frame++;
        (&g_scene_playback_state)->frame++;
        {
            int skip_index, advance, chunk_length;
            for (skip_index=0; *(int *)((u8 *)g_scene_skip_table + ((&g_scene_playback_state)->selected*32 + skip_index*8))>=0; skip_index++) {
                if ((&g_scene_playback_state)->frame==(*(int *)((u8 *)g_scene_skip_table + ((&g_scene_playback_state)->selected*32 + skip_index*8))*5+2)/6) {
                    advance=(*(int *)((u8 *)g_scene_skip_table + ((&g_scene_playback_state)->selected*32 + skip_index*8+4))*5+2)/6;
                    chunk_length=g_is_pal_video ? 80 : 96;
                    (&g_scene_playback_state)->frame+=advance;
                    (&g_scene_playback_state)->stream_frame+=advance;
                    if ((&g_scene_playback_state)->stream_frame>=chunk_length) {
                        (&g_scene_playback_state)->chunk=(&g_scene_playback_state)->frame/chunk_length;
                        load_select_segment_update_world((&g_scene_playback_state)->chunk);
                        (&g_scene_playback_state)->stream_frame=(&g_scene_playback_state)->frame%chunk_length;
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
        skip=(&g_hero_moby_default)->skip;
        if (((unsigned int)g_pad_state.pressed&(PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE | PAD_SELECT | PAD_START)) && (&g_scene_playback_state)->frame>=11 && g_screen_fade==0.0f && (&g_scene_playback_state)->frame<(&g_scene_playback_state)->end_frame-25) skip=1;
        if (skip) {
            if ((unsigned short)((unsigned short)g_music_state.secondary.state-6)>=2) g_music_state.secondary.state=STREAM_STOP;
            if ((&g_hero_moby_default)->mode==0) {
                (&g_scene_playback_state)->frame=(&g_scene_playback_state)->end_frame-25;
                (&g_scene_playback_state)->chunk=(&g_scene_playback_state)->frame/limit;
                load_select_segment_update_world((&g_scene_playback_state)->chunk);
                (&g_scene_playback_state)->stream_frame=(&g_scene_playback_state)->frame%limit;
                if ((&g_hero_moby_default)->skip) (&g_hero_moby_default)->skip=0;
                else FadeToBlack(4);
                g_screen_fade=1.0f;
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
            if (j==0) j=(&g_scene_playback_state)->end_frame-6;
            if ((&g_scene_playback_state)->frame>=j) {
                g_screen_fade=((&g_scene_playback_state)->frame-j)*0.2f;
                if (g_screen_fade>1.0f) (&g_scene_playback_state)->frame=(&g_scene_playback_state)->end_frame;
                if (g_screen_fade>1.0f) g_screen_fade=1.0f;
            }
        }
        if ((&g_scene_playback_state)->frame>=(&g_scene_playback_state)->end_frame) {
            if ((unsigned short)((unsigned short)g_music_state.secondary.state-6)>=2) g_music_state.secondary.state=STREAM_STOP;
            gfx_select_packet_buffer_setup();
            g_view_params.field_of_view=0.62f;
            UpdateViewContext();
            {
                int cleanup_index;
                for (cleanup_index=0;cleanup_index<(&g_scene_playback_state)->object_count;cleanup_index++) {
                    Moby *object=(&g_scene_playback_state)->objects[cleanup_index];
                    if (object) {
                        ((PlaybackClass *)object->pclass)->count--;
                        ((PlaybackClass *)object->pclass)->slots[((PlaybackClass *)object->pclass)->count]=0;
                        DeleteMoby(object);
                    }
                    if ((&g_hero_moby_default)->extra) DeleteMoby((&g_hero_moby_default)->extra);
                }
            }
            (&g_hero_moby_default)->object->flags&=0xFFFE;
            {
                int reset_index;
                for (reset_index=0;g_equipment_pieces[reset_index];reset_index++) if (g_equipment_pieces[reset_index]->metal_dist) g_equipment_pieces[reset_index]->metal_dist=8;
            }
            {
                char *p;
                for (p=g_moby_pool_end[0];*(unsigned char *)((u8 *)p + 0x20)!=255;p+=0x100) {
                    if (!(*(unsigned char *)((u8 *)p + 0x20)&0x80) && (*(short *)((u8 *)p + 0xAA)==0x4A || *(short *)((u8 *)p + 0xAA)==0xCB)) *(unsigned short *)((u8 *)p + 0x34)&=0xFF7F;
                }
            }
            if ((&g_hero_moby_default)->mode==0) {
                if (!request_begin_slot(3,1,4,0,0)) g_mode_change_flag=1;
            } else request_end_slot(0,0);
        } else {
            {
                int chunk_length=g_is_pal_video ? 80 : 96;
                if ((&g_scene_playback_state)->stream_frame>=chunk_length) {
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
            char *key, *rotation;
            int last, i;
            float angle;
            key=(&g_scene_playback_state)->keys+(&g_scene_playback_state)->stream_frame*32;
            last=*(unsigned char *)((u8 *)key + 0xC);
            rotation=key+0x10;
            g_view_params.field_of_view=*(float *)((u8 *)rotation + 0xC);
            UpdateViewContext();
            qcopy(g_active_camera.pos,key);
            transform_vector(g_active_camera.pos,g_active_camera.pos,matrix);
            FastVecAdd(g_active_camera.pos,g_active_camera.pos,point);
            angle=FastAddRotations(*(float *)((u8 *)rotation + 8),(&g_hero_moby_default)->object->rot[2]);
            func_00129178(temp);
            pad_vib_routine_f(temp,temp,*(float *)((u8 *)key + 0x10));
            pad_vib_routine_g(temp,temp,*(float *)((u8 *)rotation + 4));
            pad_vib_routine_e(temp,temp,angle);
            g_active_camera.matrix[0][0]=-temp[8]; g_active_camera.matrix[1][0]=-temp[0]; g_active_camera.matrix[2][0]=temp[4];
            g_active_camera.matrix[0][1]=-temp[9]; g_active_camera.matrix[1][1]=-temp[1]; g_active_camera.matrix[2][1]=temp[5];
            g_active_camera.matrix[0][2]=-temp[10]; g_active_camera.matrix[1][2]=-temp[2]; g_active_camera.matrix[2][2]=temp[6];
            {
                for (i=0;i<(&g_scene_playback_state)->object_count;i++) {
                    char *p;
                    Moby *object=(&g_scene_playback_state)->objects[i];
                    int half=(&g_scene_playback_state)->stream_frame>>1;
                    object->frame=half;
                    object->next_frame=half+1;
                    update_moby_animation_state(object);
                    object->anim_time=IntToFloat((&g_scene_playback_state)->stream_frame&1)*0.5f;
                    if (last && ((&g_scene_playback_state)->stream_frame&1)) object->anim_time=1.0f;
                    p=object->pvars;
                    FastVecScale(temp,p+object->frame*16,1.0f-object->anim_time);
                    FastVecScale(temp+4,p+object->next_frame*16,object->anim_time);
                    FastVecAdd(object->position,temp,temp+4);
                    transform_vector(object->position,object->position,matrix);
                    FastVecAdd(object->position,object->position,point);
                    object->rot[2]=(&g_hero_moby_default)->object->rot[2];
                    object->bounds_frame=255;
                    func_002A0F48(object);
                    if (object->oclass==0) {
                        object->shadow_range=0;
                        if ((&g_hero_moby_default)->mode==0) {
                            if ((&g_scene_playback_state)->frame<73) object->shadow_range=24;
                        } else {
                            if ((&g_scene_playback_state)->frame>=143) object->shadow_range=24;
                        }
                    } else if (object->oclass==10) {
                        object->shadow_range=0;
                        if ((&g_hero_moby_default)->mode==0) { if ((&g_scene_playback_state)->frame<279) object->shadow_range=24; }
                        else if ((&g_scene_playback_state)->frame>=174) object->shadow_range=24;
                    }
                    if (object->shadow_range) moby_run_ground_check(object);
                    if (object->oclass==10) stub_empty_17(object);
                    if (object->oclass==0) stub_empty_16(object,0);
                    if (object->oclass==0xD54) {
                        Moby *p;
                        int j, cast;
                        object->metal_dist=4;
                        UpdateEquipmentPieces(object);
                        if (!g_transition_effect_list || *(short *)((u8 *)g_transition_effect_list + 0xAA)==0xD54) gfx_register_overlay_draw_callback(render_environment_mapped_object,object);
                        gfx_register_world_draw_callback(gfx_draw_ground_shadow,object);
                        p=0;
                        j=*(short *)((u8 *)g_robot_part_ids_c + (((g_equipment_bits[0]>>3)&2)));
                        for(cast=0;g_equipment_pieces[cast];cast++) {
                            if(g_equipment_pieces[cast]->metal_dist>=5) g_equipment_pieces[cast]->metal_dist=4;
                            if(j==g_equipment_pieces[cast]->oclass) {p=g_equipment_pieces[cast];break;}
                        }
                        if(p) {
                            if((&g_hero_moby_default)->mode==0) {
                                int offset,color;
                                offset=g_hero.pack_disabled ? 144 : -18;
                                if((&g_scene_playback_state)->frame<((504-offset)*5+2)/6) {
                                    color=(int)(((&g_scene_playback_state)->frame-((360.0f-offset)*5.0f+2.0f)*0.16666667f)*1.8000001f);
                                    if(color>255) color=255;
                                    if(color<0) color=0;
                                    p->glow_color=color | (color<<8) | (color<<16);
                                    if((&g_scene_playback_state)->frame>((420-offset)*5+2)/6) {
                                        object->command=(int)(((&g_scene_playback_state)->frame-((420.0f-offset)*5.0f+2.0f)*0.16666667f)*1.44f);
                                        object->uid=0;
                                        gfx_register_world_draw_callback(part_draw_glow_quads,object);
                                    }
                                    if((&g_scene_playback_state)->frame>((464-offset)*5+2)/6) {
                                        g_screen_flash_alpha+=0.0324f;
                                        if(g_screen_flash_alpha>1.0f) g_screen_flash_alpha=1.0f;
                                    }
                                } else {
                                    p->glow_color=0xA0A0A0;
                                    g_screen_flash_alpha-=0.0324f;
                                    if(g_screen_flash_alpha<0.0f) g_screen_flash_alpha=0.0f;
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
                Hero *global;
                (&g_hero_moby_default)->hero=CreateMoby(0);
                global=&g_hero;
                (&g_hero_moby_default)->hero->draw_dist=0x1FF;
                (&g_hero_moby_default)->hero->lod_dist=255;
                (&g_hero_moby_default)->hero->collision=0;
                (&g_hero_moby_default)->hero->flags|=6;
                (&g_hero_moby_default)->hero->light=global->moby->light;
                if (*(unsigned char *)((u8 *)g_hero_class_slot_flags + 0)!=255 && global->pack_disabled==0) {
                    (&g_hero_moby_default)->companion=CreateMoby(10);
                    (&g_hero_moby_default)->companion->draw_dist=0x1FF;
                    (&g_hero_moby_default)->companion->lod_dist=255;
                    (&g_hero_moby_default)->companion->collision=0;
                    (&g_hero_moby_default)->companion->flags|=6;
                    (&g_hero_moby_default)->companion->light=global->moby->light;
                } else (&g_hero_moby_default)->companion=0;
            }
            SetCamera5Pose(g_active_camera.pos,g_active_camera.rot,1,0,0);
            (&g_hero_moby_default)->camera_blend=0;
            (&g_hero_moby_default)->camera_velocity=0;
            if ((&g_hero_moby_default)->curve_index>=0) {
                char *curve;
                float maximum, angle, factor;
                curve=(char *)g_path_table[(&g_hero_moby_default)->curve_index];
                maximum=(&g_hero_moby_default)->camera_blend;
                {
                    int path_index;
                    for (path_index=1;path_index<*(int *)((u8 *)curve + 0)-1;path_index++) {
                        char *point=curve+path_index*16;
                        {
                            char *previous=curve+(path_index-1)*16;
                            angle=fast_arc_tan(*(float *)((u8 *)point + 0x10)-*(float *)((u8 *)previous + 0x10),*(float *)((u8 *)point + 0x14)-*(float *)((u8 *)previous + 0x14));
                        }
                        {
                            char *next=curve+(path_index+1)*16;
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
                    int scale_index;
                    for(scale_index=0;scale_index<*(int *)((u8 *)curve + 0);scale_index++) *(float *)((u8 *)(curve+scale_index*16) + 0x1C)*=factor;
                }
                {
                    int ramp_index;
                    for(ramp_index=0;ramp_index<20;ramp_index++) *(float *)((u8 *)(curve+ramp_index*16) + 0x1C)=*(float *)((u8 *)(curve+ramp_index*16) + 0x1C)*0.05f*ramp_index;
                }
                (&g_hero_moby_default)->length=fast_vec_dist(curve+0x10,curve+0x20);
                (&g_hero_moby_default)->progress=0;
                (&g_hero_moby_default)->speed=0;
                /* These copies do not overlap the state pointer/length fields. */
                qcopy_nc((&g_hero_moby_default)->start_position,(&g_hero_moby_default)->object->position);
                qcopy_nc((&g_hero_moby_default)->end_position,curve+0x10);
                qcopy_nc((&g_hero_moby_default)->start_rotation,(&g_hero_moby_default)->object->rot);
                (&g_hero_moby_default)->end_rotation[0]=*(float *)((u8 *)curve + 0x1C);
                angle=vec_distance_xy(curve+0x20,curve+0x10);
                (&g_hero_moby_default)->end_rotation[1]=fast_arc_tan(angle,*(float *)((u8 *)curve + 0x18)-*(float *)((u8 *)curve + 0x28));
                (&g_hero_moby_default)->end_rotation[2]=fast_arc_tan(*(float *)((u8 *)curve + 0x20)-*(float *)((u8 *)curve + 0x10),*(float *)((u8 *)curve + 0x24)-*(float *)((u8 *)curve + 0x14));
            }
        }
        if ((&g_hero_moby_default)->camera_start>=0 && (&g_hero_moby_default)->camera_end>=0) {
            float angle;
            math_step_value_toward_target(&(&g_hero_moby_default)->camera_blend,&(&g_hero_moby_default)->camera_velocity,1.0f,0.00026640002f,0.00026640002f,0.010000001f);
            lerp_vector(matrix,g_vec_record_table[0]+(&g_hero_moby_default)->camera_start*128+0x30,g_vec_record_table[0]+(&g_hero_moby_default)->camera_end*128+0x30,(&g_hero_moby_default)->camera_blend);
            vec_clear_128(matrix+4);
            angle=fast_subtract_rotations(*(float *)((u8 *)(g_vec_record_table[0]+(&g_hero_moby_default)->camera_end*128) + 0x74),*(float *)((u8 *)(g_vec_record_table[0]+(&g_hero_moby_default)->camera_start*128) + 0x74));
            matrix[5]=angle*(&g_hero_moby_default)->camera_blend;
            matrix[5]=FastAddRotations(*(float *)((u8 *)(g_vec_record_table[0]+(&g_hero_moby_default)->camera_start*128) + 0x74),matrix[5]);
            angle=fast_subtract_rotations(*(float *)((u8 *)(g_vec_record_table[0]+(&g_hero_moby_default)->camera_end*128) + 0x78),*(float *)((u8 *)(g_vec_record_table[0]+(&g_hero_moby_default)->camera_start*128) + 0x78));
            matrix[6]=angle*(&g_hero_moby_default)->camera_blend;
            matrix[6]=FastAddRotations(*(float *)((u8 *)(g_vec_record_table[0]+(&g_hero_moby_default)->camera_start*128) + 0x78),matrix[6]);
            object_copy_vector_to_selected(matrix);
            cam_set_state_rotation(matrix+4);
        }
        if ((&g_hero_moby_default)->curve_index>=0) {
            char *p;
            PlaybackBones *bones;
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
                func_002A10E8((&g_hero_moby_default)->object);
                if(g_screen_fade>0.0f) {
                    g_screen_fade-=0.125f;
                    if(g_screen_fade<0.0f) g_screen_fade=0.0f;
                }
                (&g_hero_moby_default)->object->behavior=(unsigned short)(&g_hero_moby_default)->frame>>2;
                if(blend<1.0f) part_spawn_object_sparks((&g_hero_moby_default)->object,-0.075f);
            } else {
                PlaybackCurve *curve;
                float step;
                curve=g_path_table[(&g_hero_moby_default)->curve_index];
                (&g_hero_moby_default)->speed+=0.8f;
                if((&g_hero_moby_default)->speed>100.0f) (&g_hero_moby_default)->speed=100.0f;
                if(((unsigned int)g_pad_state.pressed&(PAD_TRIANGLE | PAD_CROSS)) && g_screen_fade<0.1f) g_screen_fade=0.1f;
                step=(&g_hero_moby_default)->speed*0.020000001f/(&g_hero_moby_default)->length;
                if((float)curve->count-step*12.0f<(&g_hero_moby_default)->progress && g_screen_fade<0.1f) g_screen_fade=0.1f;
                if(g_screen_fade>0.0f) {
                    g_screen_fade+=0.1f;
                    if(g_screen_fade>1.0f) g_screen_fade=1.0f;
                }
                if((&g_hero_moby_default)->object->behavior<160) (&g_hero_moby_default)->object->behavior+=8;
                (&g_hero_moby_default)->progress+=step;
                ship_spawn_exhaust_puffs((&g_hero_moby_default)->object);
                if((&g_hero_moby_default)->progress>(float)(curve->count-1) || g_screen_fade>=1.0f) g_frontend_done_flag=1;
                else {
                    path_sample_position(curve,1,(&g_hero_moby_default)->object->position,(&g_hero_moby_default)->object->rot,0,(&g_hero_moby_default)->progress);
                    (&g_hero_moby_default)->object->rot[0]=(&g_hero_moby_default)->object->rot[3];
                    euler_to_matrix(matrix,(&g_hero_moby_default)->object->rot);
                    copy_matrix3x4(((float *)&(&g_hero_moby_default)->object->rot_rows[0][0]),matrix);
                    func_002A10E8((&g_hero_moby_default)->object);
                }
            }
            qcopy_nc((&g_hero_moby_default)->hero->rot,(&g_hero_moby_default)->object->rot);
            matrix_mul_vec3((&g_hero_moby_default)->hero->position,g_hero_attach_offset,((float *)&(&g_hero_moby_default)->object->rot_rows[0][0]));
            FastVecAdd((&g_hero_moby_default)->hero->position,(&g_hero_moby_default)->hero->position,(&g_hero_moby_default)->object->position);
            func_002A0F48((&g_hero_moby_default)->hero);
            p=(&g_hero_moby_default)->hero->pclass;
            bones=(PlaybackBones *)*(char **)((u8 *)p + 0x48);
            table=&bones->a1C[bones->n10];
            func_002A1130(table+bones->n13,bones->a1C[0],g_hero_joint_buffer,*(unsigned char *)((u8 *)p + 8));
            (&g_hero_moby_default)->hero->cur_frame_data=g_hero_joint_buffer;
            (&g_hero_moby_default)->hero->next_frame_data=g_hero_joint_buffer;
            if((&g_hero_moby_default)->companion) {
                qcopy_nc((&g_hero_moby_default)->companion->rot,(&g_hero_moby_default)->object->rot);
                matrix_mul_vec3((&g_hero_moby_default)->companion->position,g_companion_attach_offset,((float *)&(&g_hero_moby_default)->object->rot_rows[0][0]));
                FastVecAdd((&g_hero_moby_default)->companion->position,(&g_hero_moby_default)->companion->position,(&g_hero_moby_default)->object->position);
                func_002A0F48((&g_hero_moby_default)->companion);
            }
        } else {
            g_frontend_done_flag=1;
            g_screen_fade=1.0f;
        }
        UpdateEquipmentPieces((&g_hero_moby_default)->object);
        gfx_register_overlay_draw_callback(ship_draw_engine_flames,(&g_hero_moby_default)->object);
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
