#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CloudSparkleVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} CloudSparkleVars;

typedef int CloudQuad __attribute__((mode(TI)));
typedef union { struct { float x,y,z,w; } v; CloudQuad q; } CloudVec;
extern int g_cloud_sparkle_list_count[] MACRO_ADDR;
extern unsigned short **g_cloud_sparkle_lists MACRO_ADDR;
extern char *g_cloud_sparkle_prims MACRO_ADDR;
extern char *g_cloud_sparkle_transforms MACRO_ADDR;
extern char g_view_origin_vec[];
extern CloudVec g_cloud_sparkle_points[];
extern short g_sparkle_class_table[];
extern void func_0032AF78(void *);
extern void func_00309390(void *, void *);
extern void func_00308FF0(void *, void *, void *);
extern void func_00308B30(void *, void *, void *);
extern void func_00308B78(void *, void *, void *);
extern void func_00308B60(void *, void *, void *);
extern void func_00308E10(void *, void *, float);
extern float func_00308C38(void *, void *);
extern float func_00339730(float);
extern float func_00309138(float);
extern float func_00309120(float);
extern float func_00309150(float);
extern float func_L10_0042BC78(float);
extern void func_003546B0(void *, int, float);

/* Two-state update. State 0 builds three z rotations (0, 2pi/3, -2pi/3), eighteen local
   points, and for each entry of the object's D_L10_001A9014 list transforms six of them
   (set chosen through the primitive's D_L10_002273C0 class) into D_L10_0026CEA0. State 1
   advances a phase and, for each of the 1056 stored points in front of the view, draws a
   0x33AA00 glow whose alpha follows the angle to a wandering direction.
   This unit is built with -fno-rerun-loop-opt (config/cflags.txt): the second loop pass
   would hoist D_L10_0026CEA0's high half out of the list loop, which retail recomputes.
   The initial values of k, entry, prim, transform and case 0's i only size gcse's
   expression table (185 buckets), which orders the matrix pointers' registers as retail. */
void cloud_sparkle_field_update(Moby *moby) {
    union {
        struct { float m[3][12]; CloudVec rotations[3]; } init;
        struct { CloudVec temp, visible, direction, position, offset; } update;
    } scratch;
    CloudVec points[18], temp;
    CloudSparkleVars *vars = moby->pvars;
    int point_count, k = 0;
    unsigned short *entry = 0;
    char *prim = 0, *transform = 0;
    float yaw,pitch,cos_pitch,elevation,weight;
    int color;
    switch ((unsigned char)(s8)moby->state) {
    case 0: {
        int i = 0;
        int index = *(int *)vars;
        if (index >= g_cloud_sparkle_list_count[0] || !g_cloud_sparkle_lists[index] || index == -1) {
            func_0032AF78(moby);
            return;
        }
        {
        float step = 0.0166666675f;
        float angle0 = 1.047197699546814f;
        float angle1 = 2.094395399093628f;
        float angle2;
        int alpha=255;
        vars->unk_04 = 0.0f;
        vars->unk_08 = step;
        angle2=-2.094395399093628f;
        scratch.init.rotations[0].q=0; scratch.init.rotations[1].q=0; scratch.init.rotations[2].q=0;
        scratch.init.rotations[0].v.z=angle0;
        scratch.init.rotations[1].v.z=angle1;
        scratch.init.rotations[2].v.z=angle2;
        moby->update_dist = alpha;
        }
        func_00309390(scratch.init.m[0],scratch.init.rotations);
        func_00309390(scratch.init.m[1],scratch.init.rotations+1);
        func_00309390(scratch.init.m[2],scratch.init.rotations+2);
        { int j; for(j=17;j>=0;j--) points[j].v.w=0; }
        point_count=0;
        points[0].v.x=0; points[0].v.y=10; points[0].v.z=-4;
        func_00308FF0(points+1,points,scratch.init.m[1]);
        func_00308FF0(points+2,points,scratch.init.m[2]);
        points[3].v.x=0; points[3].v.y=30; points[3].v.z=-3.5f;
        func_00308FF0(points+4,points+3,scratch.init.m[1]);
        func_00308FF0(points+5,points+3,scratch.init.m[2]);
        points[6].v.x=3.5f; points[6].v.y=0; points[6].v.z=-2;
        func_00308FF0(points+7,points+6,scratch.init.m[1]);
        func_00308FF0(points+8,points+6,scratch.init.m[2]);
        func_00308FF0(points+9,points+6,scratch.init.m[0]);
        func_00308FF0(points+10,points+9,scratch.init.m[1]);
        func_00308FF0(points+11,points+9,scratch.init.m[2]);
        points[12].v.x=15; points[12].v.y=30; points[12].v.z=2;
        points[13].v.x=15; points[13].v.y=15; points[13].v.z=2;
        points[14].v.x=15; points[14].v.y=0; points[14].v.z=2;
        points[15].v.x=30; points[15].v.y=15; points[15].v.z=2.5f;
        points[16].v.x=60; points[16].v.y=-15; points[16].v.z=8;
        points[17].v.x=60; points[17].v.y=-30; points[17].v.z=10;
        entry=g_cloud_sparkle_lists[*(int *)vars];
        while(entry) {
            if ((short)entry[-1]<0 && entry!=g_cloud_sparkle_lists[*(int *)vars]) break;
            transform=g_cloud_sparkle_transforms+(*entry&0x7fff)*64;
            if(!transform) break;
            prim=g_cloud_sparkle_prims+(*entry&0x7fff)*32;
            {
            unsigned short *next = entry + 1;
            for(i=0;i<6;i++) {
                k=g_sparkle_class_table[(unsigned char)prim[0x1d]];
                k=k==0xdf6 ? 0 : k==0xdf7 ? 6 : 12;
                func_00308FF0(&temp,points+(i+k),transform);
                func_00308B30(g_cloud_sparkle_points+point_count,transform+0x30,&temp);
                point_count++;
            }
            entry = next;
            }
        }
        moby->state=1;
        break;
    }
    case 1: {
        int i;
        vars->unk_04+=vars->unk_08;
        for(i=0;i<1056;i++) {
            qcopy(&scratch.update.temp,g_cloud_sparkle_points+i);
            func_00308B78(&scratch.update.visible,&scratch.update.temp,g_view_origin_vec);
            if(func_00308C38(g_view_origin_vec+0x230,&scratch.update.visible)<=0.0f) continue;
            {
            float one=1.0f, lower=1.396263599395752f, lowEnd, highStart, upper;
            weight=0.0f;
            lowEnd=1.466076731681824f;
            yaw=func_00339730(vars->unk_04*0.392699122f);
            highStart=1.65806293f;
            upper=2.26892829f;
            pitch=func_00339730(vars->unk_04*0.581194639f);
            cos_pitch=func_00309138(pitch);
            scratch.update.direction.v.x=cos_pitch*func_00309120(yaw);
            scratch.update.direction.v.y=cos_pitch*func_00309138(yaw);
            scratch.update.direction.v.z=func_00309120(pitch);
            func_00308B78(&scratch.update.position,&scratch.update.temp,moby->position);
            func_00308E10(&scratch.update.position,&scratch.update.position,one);
            elevation=1.57079637f-func_00309150(func_00308C38(&scratch.update.position,&scratch.update.direction));
            if(elevation>lower) {
                if(elevation<=lowEnd) weight=func_L10_0042BC78((elevation-lower)/0.0698131323f);
                else if(elevation<=highStart) weight=one;
                else if(elevation<=upper) weight=one-func_L10_0042BC78((elevation-highStart)/0.610865355f);
            }
            color=32;
            if(weight!=0) {
                if(weight!=1) color=(int)(weight*color);
                color <<= 24;
                color |= 0x33aa00;
                func_00308B60(&scratch.update.offset,g_view_origin_vec,&scratch.update.temp);
                func_00308E10(&scratch.update.offset,&scratch.update.offset,4.0f);
                func_00308B30(&scratch.update.temp,&scratch.update.temp,&scratch.update.offset);
                func_003546B0(&scratch.update.temp,color,2100000.0f);
            }
            }
        }
        break;
    }
    }
}
