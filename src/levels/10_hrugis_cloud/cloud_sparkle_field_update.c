#include "common.h"
#include "pvars/cloud_sparkle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

typedef union { struct { float x,y,z,w; } v; VecQuad q; } CloudVec;
extern int g_cloud_sparkle_list_count[] MACRO_ADDR;
extern unsigned short **g_cloud_sparkle_lists MACRO_ADDR;
extern char *g_cloud_sparkle_prims MACRO_ADDR;
extern char *g_cloud_sparkle_transforms MACRO_ADDR;
extern char g_view_origin_vec[];
extern CloudVec g_cloud_sparkle_points[];
extern short g_sparkle_class_table[];
extern void *part_spawn_effect_record(void *, int, float);

/* Two-state update. State 0 builds three z rotations (0, 2pi/3, -2pi/3), eighteen local
   points, and for each entry of the object's g_cloud_sparkle_lists list transforms six of them
   (set chosen through the primitive's g_sparkle_class_table class) into g_cloud_sparkle_points. State 1
   advances a phase and, for each of the 1056 stored points in front of the view, draws a
   0x33AA00 glow whose alpha follows the angle to a wandering direction.
   This unit is built with -fno-rerun-loop-opt (config/cflags.txt): the second loop pass
   would hoist g_cloud_sparkle_points's high half out of the list loop, which retail recomputes.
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
        int index = vars->sparkle_list;
        if (index >= g_cloud_sparkle_list_count[0] || !g_cloud_sparkle_lists[index] || index == -1) {
            DeleteMoby(moby);
            return;
        }
        {
        float step = 0.0166666675f;
        float angle0 = 1.047197699546814f;
        float angle1 = 2.094395399093628f;
        float angle2;
        int alpha=255;
        vars->phase = 0.0f;
        vars->phase_speed = step;
        angle2=-2.094395399093628f;
        scratch.init.rotations[0].q=0; scratch.init.rotations[1].q=0; scratch.init.rotations[2].q=0;
        scratch.init.rotations[0].v.z=angle0;
        scratch.init.rotations[1].v.z=angle1;
        scratch.init.rotations[2].v.z=angle2;
        moby->update_dist = alpha;
        }
        euler_rotation_basis(scratch.init.m[0],scratch.init.rotations);
        euler_rotation_basis(scratch.init.m[1],scratch.init.rotations+1);
        euler_rotation_basis(scratch.init.m[2],scratch.init.rotations+2);
        { int j; for(j=17;j>=0;j--) points[j].v.w=0; }
        point_count=0;
        points[0].v.x=0; points[0].v.y=10; points[0].v.z=-4;
        matrix_mul_vec3(points+1,points,scratch.init.m[1]);
        matrix_mul_vec3(points+2,points,scratch.init.m[2]);
        points[3].v.x=0; points[3].v.y=30; points[3].v.z=-3.5f;
        matrix_mul_vec3(points+4,points+3,scratch.init.m[1]);
        matrix_mul_vec3(points+5,points+3,scratch.init.m[2]);
        points[6].v.x=3.5f; points[6].v.y=0; points[6].v.z=-2;
        matrix_mul_vec3(points+7,points+6,scratch.init.m[1]);
        matrix_mul_vec3(points+8,points+6,scratch.init.m[2]);
        matrix_mul_vec3(points+9,points+6,scratch.init.m[0]);
        matrix_mul_vec3(points+10,points+9,scratch.init.m[1]);
        matrix_mul_vec3(points+11,points+9,scratch.init.m[2]);
        points[12].v.x=15; points[12].v.y=30; points[12].v.z=2;
        points[13].v.x=15; points[13].v.y=15; points[13].v.z=2;
        points[14].v.x=15; points[14].v.y=0; points[14].v.z=2;
        points[15].v.x=30; points[15].v.y=15; points[15].v.z=2.5f;
        points[16].v.x=60; points[16].v.y=-15; points[16].v.z=8;
        points[17].v.x=60; points[17].v.y=-30; points[17].v.z=10;
        entry=g_cloud_sparkle_lists[vars->sparkle_list];
        while(entry) {
            if ((short)entry[-1]<0 && entry!=g_cloud_sparkle_lists[vars->sparkle_list]) break;
            transform=g_cloud_sparkle_transforms+(*entry&0x7fff)*64;
            if(!transform) break;
            prim=g_cloud_sparkle_prims+(*entry&0x7fff)*32;
            {
            unsigned short *next = entry + 1;
            for(i=0;i<6;i++) {
                k=g_sparkle_class_table[(unsigned char)prim[0x1d]];
                k=k==0xdf6 ? 0 : k==0xdf7 ? 6 : 12;
                matrix_mul_vec3(&temp,points+(i+k),transform);
                FastVecAdd(g_cloud_sparkle_points+point_count,transform+0x30,&temp);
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
        vars->phase+=vars->phase_speed;
        for(i=0;i<1056;i++) {
            qcopy(&scratch.update.temp,g_cloud_sparkle_points+i);
            vec_subtract_vec4(&scratch.update.visible,&scratch.update.temp,g_view_origin_vec);
            if(FastVecDot(g_view_origin_vec+0x230,&scratch.update.visible)<=0.0f) continue;
            {
            float one=1.0f, lower=1.396263599395752f, lowEnd, highStart, upper;
            weight=0.0f;
            lowEnd=1.466076731681824f;
            yaw=math_wrap_angle_to_pi(vars->phase*0.392699122f);
            highStart=1.65806293f;
            upper=2.26892829f;
            pitch=math_wrap_angle_to_pi(vars->phase*0.581194639f);
            cos_pitch=FastSin(pitch);
            scratch.update.direction.v.x=cos_pitch*FastCos(yaw);
            scratch.update.direction.v.y=cos_pitch*FastSin(yaw);
            scratch.update.direction.v.z=FastCos(pitch);
            vec_subtract_vec4(&scratch.update.position,&scratch.update.temp,moby->position);
            vec_scale_to_length(&scratch.update.position,&scratch.update.position,one);
            elevation=1.57079637f-FastArcSin(FastVecDot(&scratch.update.position,&scratch.update.direction));
            if(elevation>lower) {
                if(elevation<=lowEnd) weight=math_smooth_step((elevation-lower)/0.0698131323f);
                else if(elevation<=highStart) weight=one;
                else if(elevation<=upper) weight=one-math_smooth_step((elevation-highStart)/0.610865355f);
            }
            color=32;
            if(weight!=0) {
                if(weight!=1) color=(int)(weight*color);
                color <<= 24;
                color |= 0x33aa00;
                FastVecSub(&scratch.update.offset,g_view_origin_vec,&scratch.update.temp);
                vec_scale_to_length(&scratch.update.offset,&scratch.update.offset,4.0f);
                FastVecAdd(&scratch.update.temp,&scratch.update.temp,&scratch.update.offset);
                part_spawn_effect_record(&scratch.update.temp,color,2100000.0f);
            }
            }
        }
        break;
    }
    }
}
