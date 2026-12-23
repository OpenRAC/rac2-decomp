#include "common.h"

typedef struct { float x,y,z,w; } GridVec;
extern int g_museum_water_front_buffer __attribute__((sda));
extern float g_museum_water_ratio_numerator __attribute__((sda)), g_museum_water_ratio_denominator __attribute__((sda)), g_museum_water_depth_offset __attribute__((sda)), g_museum_water_vector_length __attribute__((sda));
extern float g_museum_water_uv_scale __attribute__((sda)), g_museum_water_brightness_scale __attribute__((sda)), g_museum_water_brightness_min __attribute__((sda)), g_museum_water_brightness_max __attribute__((sda));
extern float g_museum_water_heights[][24][24];
extern float g_museum_water_grid_points[24][24][2];
extern float g_museum_water_refract_uv[24][24][2];
extern float g_museum_water_reflect_uv[24][24][2];
extern unsigned char g_museum_water_brightness[24][24];
extern GridVec g_camera_l30_position;
extern void FastVecCross(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern void FastVecSub(void *,void *,void *);
extern float FastVecDot(void *,void *);
extern float square_root(float);
extern void FastVecScale(void *,void *,float);
extern void vec_fast_normalize(void *,void *,void *);
extern float FastVecLength(void *);

/* Recomputes the 24-by-24 water grid's per-point rendering data: a surface normal from
   neighboring heights, then refraction and reflection texture coordinates and a brightness byte
   (stored inverted) based on the direction to the camera. `origin` is added to each grid point
   to give its world position. */
void UpdateMuseumWaterGridOptics(GridVec *origin)
{
    GridVec point, edge_a, edge_b, normal, to_camera, ray, view_dir, back_normal;
    float quarter=0.25f;
    float origin_x=origin->x, origin_y=origin->y;
    int i,j;
    for(i=0;i<24;i++) {
        for(j=0;j<24;j++) {
            float normal_dot,ratio,normal_dot_sq,t,brightness,max_brightness,min_brightness;
            point.x=g_museum_water_grid_points[i][j][0];
            point.y=g_museum_water_grid_points[i][j][1];
            point.z=g_museum_water_heights[g_museum_water_front_buffer][i][j];
            point.w=1.0f;
            if(!(i<23 && j<23)) { normal.x=0; normal.y=0; normal.z=1; } else {
                edge_a.x=point.x-g_museum_water_grid_points[i][j+1][0];
                edge_a.y=point.y-g_museum_water_grid_points[i][j+1][1];
                edge_a.z=point.z-g_museum_water_heights[g_museum_water_front_buffer][i][j+1];
                edge_b.x=g_museum_water_grid_points[i][j+1][0]-g_museum_water_grid_points[i+1][j][0];
                edge_b.y=g_museum_water_grid_points[i][j+1][1]-g_museum_water_grid_points[i+1][j][1];
                edge_b.z=g_museum_water_heights[g_museum_water_front_buffer][i][j+1]-g_museum_water_heights[g_museum_water_front_buffer][i+1][j];
                edge_a.w=1; edge_b.w=1;
                FastVecCross(&normal,&edge_a,&edge_b);
                vec_scale_to_length(&normal,&normal,1.0f);
            }
            normal.w=1; FastVecAdd(&point,&point,origin);
            FastVecSub(&to_camera,&g_camera_l30_position,&point); to_camera.w=1;
            vec_scale_to_length(&view_dir,&to_camera,g_museum_water_vector_length);
            normal_dot=FastVecDot(&normal,&to_camera);
            normal_dot_sq=normal_dot*normal_dot;
            ratio=g_museum_water_ratio_numerator / -g_museum_water_ratio_denominator;
            t=square_root(1.0f-ratio*ratio*(1.0f-normal_dot_sq));
            FastVecScale(&ray,&normal,ratio*normal_dot-t);
            FastVecScale(&view_dir,&view_dir,ratio);
            FastVecSub(&ray,&ray,&view_dir);
            t=(g_museum_water_depth_offset+g_museum_water_heights[g_museum_water_front_buffer][i][j])/ray.z;
            g_museum_water_refract_uv[i][j][0]=(point.x+ray.x*t-origin_x)*quarter+0.5f;
            g_museum_water_refract_uv[i][j][1]=(point.y+ray.y*t-origin_y)*quarter+0.5f;
            if(g_museum_water_refract_uv[i][j][0]>4.0f) g_museum_water_refract_uv[i][j][0]=4.0f;
            else if(g_museum_water_refract_uv[i][j][0]<-4.0f) g_museum_water_refract_uv[i][j][0]=-4.0f;
            if(g_museum_water_refract_uv[i][j][1]>4.0f) g_museum_water_refract_uv[i][j][1]=4.0f;
            else if(g_museum_water_refract_uv[i][j][1]<-4.0f) g_museum_water_refract_uv[i][j][1]=-4.0f;
            vec_scale_to_length(&to_camera,&to_camera,g_museum_water_vector_length);
            FastVecScale(&back_normal,&normal,-1.0f);
            vec_fast_normalize(&ray,&to_camera,&back_normal);
            t=1.0f/(FastVecLength(&ray)*2.0f);
            g_museum_water_reflect_uv[i][j][0]=ray.x*g_museum_water_uv_scale*t+0.5f;
            g_museum_water_reflect_uv[i][j][1]=ray.y*g_museum_water_uv_scale*t+0.5f;
            normal_dot=FastVecDot(&to_camera,&normal);
            normal_dot_sq=normal_dot*normal_dot;
            t=FastVecDot(&to_camera,&to_camera);
            /* Keep the complete brightness update on one debug source line:
               address arithmetic for the final store is interleaved with the
               bounds loads, and retail has no division label between them. */
            min_brightness=g_museum_water_brightness_min; max_brightness=g_museum_water_brightness_max; brightness=g_museum_water_brightness_scale*normal_dot_sq/t; brightness=max_brightness<brightness?max_brightness:brightness; brightness=min_brightness>brightness?min_brightness:brightness; g_museum_water_brightness[i][j]=~(int)brightness;
        }
    }
}
