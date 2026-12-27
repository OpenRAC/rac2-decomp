#include "names.h"
/*
 * tabora_cutscene_update_effects_pal, the PAL copy of tabora_cutscene_update_effects: the same C at 50 Hz, with a
 * test of g_current_map_index added to the first loop's last call.
 * Scripted level effects, one phase per g_scene_playback_state_l08.phase.
 * Built with -G64 and gcse left on: the per-phase lui of the scene is reload
 * rematerializing PRE's spilled reaching register for %hi(g_scene_playback_state_l08).
 * The unit adds -fcall-used-hi1 -fcall-used-lo1 -fcall-used-accum1 (the per-unit opt-out of
 * patch 0055): they restore loop.c's hoisting threshold from 61 to 64. Retail hoists the 0xFA0
 * compare in the first loop and the 20 of j*20 in the colour loop, which needs a threshold of
 * 63 to 65 (measured from this unit's -dL dump).
 */
#include "common.h"
#include "globals/scene_playback_state.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"
#include "structs/camera.h"
#include "globals/tabora_effect_entry.h"

typedef struct TaboraParticleData {
    int pad00;
    int kind;
    short pad08;
    unsigned char alpha;
    unsigned char lifetime;
} TaboraParticleData;
typedef struct TaboraParticle {
    char pad00[3];
    unsigned char kind;
    char pad04[6];
    short lifetime;
    char pad0C[0x14];
    TaboraParticleData data;
} TaboraParticle;
extern ScenePlaybackState g_scene_playback_state_l08;
extern CameraSystem g_camera_l08;
extern TaboraEffectEntry g_tabora_effect_entries[];
extern float g_cutscene_effect_offset[4] __attribute__((sda));
extern float g_cutscene_effect_directions[4][4] __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern int g_cutscene_effect_frame __attribute__((sda));
extern int g_level_frame_count_l08 MACRO_ADDR;
extern float g_tabora_rotation_angles[4] MACRO_ADDR;
extern float g_cutscene_rotation_speed_x __attribute__((sda));
extern float g_cutscene_rotation_speed_y, g_cutscene_rotation_speed_z, g_cutscene_rotation_speed_w;
extern void update_equipment_pieces_pal(void *);
extern void moby_copy_group_word_to_members(void);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, int, float, float);
extern TaboraParticle *part_spawn_spinning_spark_pal(void *, float, float, float, int, void *, int, float, int);
extern void part_spawn_glow_fade_effects_pal(int, void *, int, int, void *, int, int, float, float, float, float);
extern char *part_spawn_fading_drift(void *, void *, int, int, int, int, int, int, float, float, float);
extern void *part_spawn_hero_relative(void *, void *, int, int, int, int, float);
extern unsigned char *part_spawn_fading(void *, int, int, int, int, int, int, float);

/* Runs the Tabora cutscene effects each frame: explosions, falling dust and the final swirling particles around the hero, by scene phase. */
void tabora_cutscene_update_effects_pal(void) {
    float v[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    /* Adjacent in the frame: euler_rotation_basis fills all three as rows of one matrix. */
    float matrix[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float forward[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    anim_start_startup_animations();
    {
        int j = 0;
        Moby *p;
        for (; j < g_scene_playback_state_l08.count; ++j) {
            p = (Moby *)g_scene_playback_state_l08.objects[j];
            if (p && p->oclass==0xE29) p->flags |= 0x800;
            if (p->oclass==0xD54) update_equipment_pieces_pal(p);
            if (p && p->oclass==MOBY_CLASS_TV_SCREENS && g_current_map_index!=0x33 && p->pvars)
                math_store_angle_update_result(p,(p->pvars)+12,0x80AAAAD2,0x80396464,0.07330384f);
        }
    }
    if (g_current_map_index != LEVEL_TABORA) return;
    {
        if (g_scene_playback_state_l08.selected==0) {
            int j;
            moby_copy_group_word_to_members();
            for (j=0;j<4;++j) {
                TaboraEffectEntry *entry=&g_tabora_effect_entries[j];
                if (g_scene_playback_state_l08.frame==PAL_FRAMES(entry->frame)) {
                    vec_copy(v, entry->position);
                    FastVecAdd(v,v,g_cutscene_effect_offset);
                    SpawnExplosion_pal(v,0,25,20,20,20,45,1,1,1,0,0,entry->radius,20.0f);
                    if (entry->shake>0.0f) {
                        g_camera_l08.shake[0].frames=46;
                        g_camera_l08.shake[2].frames=58;
                        g_camera_l08.shake[0].frames_max=0;
                        g_camera_l08.shake[2].amplitude=g_camera_l08.shake[0].amplitude=entry->shake*0.08f;
                    }
                }
            }
        }
    }
    {
        if (g_scene_playback_state_l08.selected==1) moby_copy_group_word_to_members();
        if (g_scene_playback_state_l08.selected==2) {
            Moby *p;
            int n;
            int i;
            int colour, life, alpha, spin, packed;
            TaboraParticle *r;
            float scale, size, angle, frame_step;
            p=0;
            moby_copy_group_word_to_members();
            n=0;
            scale=1.0f;
            if (g_scene_playback_state_l08.frame==44) {p=(Moby *)g_scene_playback_state_l08.objects[1];scale=0.7f;n=30;}
            else if (g_scene_playback_state_l08.frame==48) {p=(Moby *)g_scene_playback_state_l08.objects[0];n=50;}
            if (p) {
                *(VecQuad *)v = 0;
                v[2]=0.01f;
                v[3]=1.0f;
                frame_step=PAL_SPEED(PER_SEC_SQ(30));
                for (i=0;i<n;++i) {
                    life=math_random_int_range(75,97);
                    qzero(w);
                    vec_add_random_offset(w,scale*0.7f);
                    w[2]*=0.3f;
                    FastVecAdd(w,w,p->position);
                    alpha=math_random_int_range(64,112);
                    colour=math_random_int_range(64,127);
                    packed=(alpha<<24)|(FloatToInt((float)colour*0.3f)<<16);
                    packed|=colour<<8;
                    colour|=packed;
                    angle=math_random_float_range(1.0f,1.013f);
                    spin=math_random_int_range(-2,2);
                    size=math_random_float_range(0.1f,0.3f);
                    v[0]=math_random_signed_float_range(0.0f,0.014f);
                    v[1]=math_random_signed_float_range(0.0f,0.014f);
                    v[2]=math_random_float_range(frame_step*0.1f,PAL_SPEED(PER_SEC_SQ(30)));
                    FastVecScale(v,v,scale);
                    r=part_spawn_spinning_spark_pal(w,0.1f,1.0f,angle,spin,v,colour,size*210000.0f,0);
                    if (r) {
                        TaboraParticleData *particle_data=&r->data;
                        if (math_random_int_below(2)) r->kind=0x44;
                        r->lifetime=life;
                        {
                            particle_data->kind=2;
                            particle_data->alpha=alpha;
                            particle_data->lifetime=life;
                        }
                    }
                }
            }
        }
    }
    if (g_scene_playback_state_l08.selected==3 && g_scene_playback_state_l08.frame==PAL_FRAMES(g_cutscene_effect_frame)) {
        Moby *first=(Moby *)g_scene_playback_state_l08.objects[1];
        Moby *second=(Moby *)g_scene_playback_state_l08.objects[2];
        qcopy(v,second->position);
        v[2]+=0.8f;
        FastVecSub(w,first->position,second->position);
        vec_scale_to_length(w,w,0.042f);
        w[2]=PAL_SPEED(PER_SEC(2.5f));
        part_spawn_glow_fade_effects_pal(0,v,40,0,w,0x39969696,0,0.75f,1.3f,0.2f,0.37f);
        g_camera_l08.shake[2].amplitude=0.047f;
        g_camera_l08.shake[2].frames=29;
        g_camera_l08.shake[0].amplitude=0.037f;
        g_camera_l08.shake[0].frames=25;
        g_camera_l08.shake[1].amplitude=0.04f;
        g_camera_l08.shake[1].frames=17;
        g_camera_l08.shake[0].frames_max=0;
    }
    if (g_scene_playback_state_l08.selected==5) {
        ((Moby *)g_scene_playback_state_l08.objects[2])->flags&=0xFBFF;
        ((Moby *)g_scene_playback_state_l08.objects[3])->flags&=0xFBFF;
    }
    if (g_scene_playback_state_l08.selected!=7) return;
    if (g_scene_playback_state_l08.frame==0) {
        g_tabora_rotation_angles[0]=0;
        g_tabora_rotation_angles[1]=0;
        g_tabora_rotation_angles[2]=0;
    }
    if ((unsigned)(g_scene_playback_state_l08.frame-351)>=147) return;
    vec_copy(v, ((Moby *)g_scene_playback_state_l08.objects[3])->position);
    v[2]+=0.5f;
    if (g_scene_playback_state_l08.frame<473) {
        int j;
        int spin;
        float size;
        g_tabora_rotation_angles[0]=FastAddRotations(g_tabora_rotation_angles[0],g_cutscene_rotation_speed_x*PAL_SPEED(DEG_PER_SEC(1)));
        g_tabora_rotation_angles[1]=FastAddRotations(g_tabora_rotation_angles[1],g_cutscene_rotation_speed_y*PAL_SPEED(DEG_PER_SEC(1)));
        g_tabora_rotation_angles[2]=FastAddRotations(g_tabora_rotation_angles[2],g_cutscene_rotation_speed_z*PAL_SPEED(DEG_PER_SEC(1)));
        g_tabora_rotation_angles[3]=FastAddRotations(g_tabora_rotation_angles[3],g_cutscene_rotation_speed_w*PAL_SPEED(DEG_PER_SEC(1)));
        euler_rotation_basis(matrix,g_tabora_rotation_angles);
        for(j=0;j<4;++j) {
            FastVecSub(start,g_camera_l08.pos,v);
            vec_scale_to_length(start,start,5.0f);
            FastVecAdd(end,start,v);
            end[2]+=0.5f;
            spin=FloatToInt(math_random_signed_float_range(2.0f,5.0f));
            matrix_mul_vec3(direction,g_cutscene_effect_directions[j],matrix);
            vec_scale_to_length(direction,direction,3.5f);
            FastVecAdd(direction,direction,end);
            FastVecSub(w,end,direction);
            vec_scale_to_length(w,w,PAL_SPEED(PER_SEC(3.5f)));
            size=math_random_float_range(0.2f,0.32f);
            part_spawn_fading_drift(direction,w,50,0x804080,spin,0,63,6,size*210000.0f,147000.0f,0.0f);
        }
    }
    if (g_scene_playback_state_l08.frame<=400) return;
    {
        float amount=6.0f;
        float rate=0.0f;
        float frame_step, time_scale, t, scale;
        float size;
        int alpha;
        int j;
        int duration, life_step;
        vec_copy(w, v);
        w[2]+=1.0f;
        if (math_random_int_below(4)==0) {
            FastVecSub(forward,g_camera_l08.pos,w);
            time_scale=PAL_SPEED(PER_SEC(1));
            frame_step=PAL_SPEED(PER_SEC_SQ(30));
            vec_scale_to_length(forward,forward,5.0f);
            FastVecAdd(w,forward,w);
            vec_random_direction(matrix,rate,rate);
            size=(g_scene_playback_state_l08.frame-480);
            size*=PAL_SPEED(PER_SEC(4));
            alpha=math_random_int_below(255)&255;
            duration=60;
            life_step=0;
            part_spawn_hero_relative(w,matrix,0x50804080,duration,alpha,0,size);
            for (j=0;j<1;++j) {
                t=rate*time_scale;
                vec_random_direction(offset,t,t);
                FastVecAdd(matrix,matrix,offset);
                t=0.0f; /* Second set in the loop: keeps rate*time_scale from being hoisted and folded. */
                scale=amount*frame_step*(g_scene_playback_state_l08.frame-480);
                alpha=math_random_int_below(255)&255;
                part_spawn_hero_relative(w,matrix,0x40804080,duration,alpha,0,scale);
                duration+=life_step;
            }
        }
    }
    vec_scale_to_length(direction,forward,0.1f);
    {
        int j, alpha, colour, value;
        float size;
        j=0;
        for (;j<=0;++j) {
            size=IntToFloat(212-PAL_FRAMES((g_level_frame_count_l08+j*20)&255));
            size=math_fabs(0.5f-size*0.004716981f);
            colour=FastTweenColor(0x40FF40FF,0x10FF40FF,size);
            alpha=(unsigned char)g_level_frame_count_l08;
            if(j&2) alpha<<=1;
            if(j&1) alpha=255-alpha;
            value=alpha&255;
            size=(IntToFloat(j)+5.0f)*PAL_SPEED(PER_SEC_SQ(30));
            size*=(g_scene_playback_state_l08.frame-480);
            part_spawn_fading(forward,colour,value,53,1,2,0,size);
            FastVecAdd(forward,forward,direction);
        }
    }
}
