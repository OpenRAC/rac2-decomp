#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"




extern int g_frame_counter_4;
/* The same resident word has absolute and GP reads in the transition block. */
extern int g_current_map_index __attribute__((section(".sdata")));
extern unsigned char g_pad_held_flags[];
extern float g_vendor_glow_phase __attribute__((sda));
extern float g_vendor_rotation_a __attribute__((sda));
extern float g_vendor_rotation_b __attribute__((sda));

extern float FastSin(float);
extern float math_fabs(float);
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);
extern void DeleteMoby(void *);
extern void AttachManipulator(void *, int, void *);
extern void func_002A0F48(void *);
extern int flag_is_byte_set(void);
extern void save_mark_matching_level_slots(void);
extern void level_set_bit_in_flag_table(int, int);
/* The callback dispatcher differs in Tabora, Dobbo and Grelbin. */
extern void ref_L01_003808C0_00(void *, void *);
extern void build_axis_rotation_quaternion(void *, int, float);
extern void DrawVendorEffects(void);
extern int TryClaimNotice(int, int, int);
extern int request_begin_slot(int, int, void *, int, char *);

/* Updates the Megacorp Vendor: pulses its glow, and when the hero stands close and presses the button, starts the vendor menu. */
void megacorp_vendor_update(Moby *moby) {
    unsigned char *vars=moby->pvars;
    unsigned char *hero, *nearHero, *child;
    int glow_color,logo_color;
    int i,canUse,show,accepted;
    float distance,height;
    float phase,amplitude;
    g_vendor_glow_phase+=0.05f;
    if(g_vendor_glow_phase>3.14f) g_vendor_glow_phase=-3.14f;
    glow_color=0x20100;logo_color=0x80F0F0B0;
    if(*(int *)(vars + 0x94)==2) {glow_color=0x101;logo_color=0x8080;}
    moby->glow_color=glow_color*((int)(FastSin(g_vendor_glow_phase)*24.0f)+96)|0x80000000;
    if(*(unsigned char **)(vars + 0xC)) *(int *)(*(unsigned char **)(vars + 0xC) + 0x78)=logo_color|0x80000000;
    if(*(int *)(vars + 0x94)==3) {
        moby->flags|=1;moby->in_view=0;moby->collision=0;
        if(*(unsigned char **)(vars + 0xC)) {*(unsigned short *)(*(unsigned char **)(vars + 0xC) + 0x34)|=1;(*(unsigned char **)(vars + 0xC))[0x31]=0;}
    }
    switch(moby->state) {
case 0:
        if(*(int *)(vars + 0x98) && !flag_is_byte_set()) {DeleteMoby(moby);return;}
        moby->state=1;*(int *)(vars + 0)=0;*(int *)(vars + 4)=0;
        *(unsigned char **)(vars + 0xC)=CreateMoby(MOBY_CLASS_MEGACORP_VENDOR_LOGO);
        *(unsigned short *)(*(unsigned char **)(vars + 0xC) + 0x34)|=2;
        *(short *)(*(unsigned char **)(vars + 0xC) + 0x32)=0x40;
        *(float *)(*(unsigned char **)(vars + 0xC) + 0x10)=moby->position[0];
        *(float *)(*(unsigned char **)(vars + 0xC) + 0x14)=moby->position[1];
        *(float *)(*(unsigned char **)(vars + 0xC) + 0x18)=moby->position[2]+1.95f;
        if(*(int *)(vars + 0x94)==3) *(float *)(*(unsigned char **)(vars + 0xC) + 0x18)-=30.0f;
        (*(unsigned char **)(vars + 0xC))[0x63]=0x20;*(float *)(vars + 0x90)=0;
        for(i=0;i<2;i++) AttachManipulator(*(unsigned char **)(vars + 0xC),i,vars+0x10+i*0x40);
        func_002A0F48(*(unsigned char **)(vars + 0xC));
        break;
case 1:
        if(*(float *)(vars + 0x90)>0) *(float *)(vars + 0x90)-=0.1f;
        if(*(float *)(vars + 0x90)<=0) *(unsigned short *)(*(unsigned char **)(vars + 0xC) + 0x34)|=1;
        if(!(g_frame_counter_4&7)) {
            hero=&g_hero.motion;
            if(vec_distance_xy(moby->position,hero)<=16.0f && math_fabs(moby->position[2]-*(float *)(hero + 8))<=8.0f) {
                moby->state=2;*(unsigned short *)(*(unsigned char **)(vars + 0xC) + 0x34)&=0xFFFE;
                if(*(int *)(vars + 0x94)==2) save_mark_matching_level_slots();
                level_set_bit_in_flag_table(g_current_map_index,*(int *)(vars + 0x94));
            }
        }
        if(*(int *)(vars + 0x94)==3) break;
        ref_L01_003808C0_00(DrawVendorEffects,moby);
        build_axis_rotation_quaternion(vars+0x20,2,g_vendor_rotation_a);
        build_axis_rotation_quaternion(vars+0x60,2,g_vendor_rotation_b);
        g_vendor_rotation_a=FastAddRotations(g_vendor_rotation_a,0.01f);
        phase=FastAddRotations(g_vendor_rotation_b,-0.02f);
        child=*(unsigned char **)(vars + 0xC);
        amplitude=*(float *)(vars + 0x90)**(float *)(*(unsigned char **)(child + 0x24) + 0x24)*2.5f;
        g_vendor_rotation_b=phase;
        *(float *)(child + 0x2C)=amplitude;
        func_002A0F48(*(unsigned char **)(vars + 0xC));
        break;
case 2:
        if(*(float *)(vars + 0x90)<1) *(float *)(vars + 0x90)+=0.1f;
        nearHero=&g_hero.motion;
        distance=vec_distance_xy(moby->position,nearHero);
        height=math_fabs(moby->position[2]-*(float *)(nearHero + 8));
        if(!(g_frame_counter_4&7) && (distance>18.0f || height>10.0f)) {moby->state=1;return;}
        if(*(int *)(vars + 0x94)!=3) {
            ref_L01_003808C0_00(DrawVendorEffects,moby);
            build_axis_rotation_quaternion(vars+0x20,2,g_vendor_rotation_a);
            build_axis_rotation_quaternion(vars+0x60,2,g_vendor_rotation_b);
            g_vendor_rotation_a=FastAddRotations(g_vendor_rotation_a,0.01f);
            phase=FastAddRotations(g_vendor_rotation_b,-0.02f);
            child=*(unsigned char **)(vars + 0xC);
            amplitude=*(float *)(vars + 0x90)**(float *)(*(unsigned char **)(child + 0x24) + 0x24)*2.5f;
            g_vendor_rotation_b=phase;
            *(float *)(child + 0x2C)=amplitude;
            func_002A0F48(*(unsigned char **)(vars + 0xC));
        }
        canUse=1;show=1;
        if(g_hero.state.control_mode!=HERO_MODE_IDLE && g_hero.state.current!=HERO_STATE_STOP && g_hero.state.control_mode!=HERO_MODE_RUN) {canUse=0;show=0;}
        if(g_hero.state.current==HERO_STATE_VISIBOMB || g_hero.state.current==HERO_STATE_RIDE) {canUse=0;show=0;}
        if(g_hero.vehicle_mode) {canUse=0;show=0;}
        if(distance>4.0f || height>2.0f) {canUse=0;show=0;}
        if(FastDiffRots(g_hero.motion.rot[2],fast_arc_tan(moby->position[0]-g_hero.motion.pos[0],moby->position[1]-g_hero.motion.pos[1]))>1.5707964f) {canUse=0;show=0;}
        accepted=0;
        if(show) {
            int text=0x2799;
            if(*(int *)(vars + 0x94)==2) text=0x27FE;
            else if(*(int *)(vars + 0x94)==4) text=0x27FF;
            accepted=TryClaimNotice(1,text,1)!=0;
        }
        if((*(int *)(g_pad_held_flags + 0)&16) && canUse && accepted) moby->state=4;
        break;
case 3:
        break;
case 4:
        if(*(float *)(vars + 0x90)>0) *(float *)(vars + 0x90)-=0.1f;
        if(*(float *)(vars + 0x90)<=0) {
            *(unsigned short *)(*(unsigned char **)(vars + 0xC) + 0x34)|=1;request_begin_slot(5,1,moby,0,0);moby->state=3;break;
        }
        if(*(int *)(vars + 0x94)==3) break;
        ref_L01_003808C0_00(DrawVendorEffects,moby);
        build_axis_rotation_quaternion(vars+0x20,2,g_vendor_rotation_a);
        build_axis_rotation_quaternion(vars+0x60,2,g_vendor_rotation_b);
        g_vendor_rotation_a=FastAddRotations(g_vendor_rotation_a,0.01f);
        phase=FastAddRotations(g_vendor_rotation_b,-0.02f);
        child=*(unsigned char **)(vars + 0xC);
        amplitude=*(float *)(vars + 0x90)**(float *)(*(unsigned char **)(child + 0x24) + 0x24)*2.5f;
        g_vendor_rotation_b=phase;
        *(float *)(child + 0x2C)=amplitude;
        func_002A0F48(*(unsigned char **)(vars + 0xC));
        break;
    }
}
