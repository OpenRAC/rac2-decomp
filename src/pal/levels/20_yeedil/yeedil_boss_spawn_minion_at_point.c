#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"


#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_boss.h"
#include "structs/vector.h"
#include "structs/camera.h"
extern LevelPath *g_paths_l20[];
extern CameraSystem g_camera_l20;
extern int g_yeedil_force_minion_spawn __attribute__((sda));
extern float coll_probe_ground_height_below(void *,int,float);
extern int coll_test_point(void *,float,int,int);
extern char *moby_activate_linked_child_pal(char *,void *);
extern char *yeedil_boss_place_group_member_pal(char *,void *);

/* Picks a spawn point on the arena edge that is in front of the camera and not too close to the hero or the enemy, then launches a helper there. (PAL) */
char *yeedil_boss_spawn_minion_at_point_pal(Moby *moby) {
    Vec4 pos;
    YeedilBossVars *state=moby->pvars;
    LevelPath *points=g_paths_l20[state->area_path];
    int i,best=-1;
    float angle,limit=PI;
    for(i=0;i<6;i++) {
        Vec4A *point=&points->points[i];
        if (state->stage==0 && i!=0 && i!=3) continue;
        if (state->stage==1 && (i==0 || i==3)) continue;
        if (vec_distance_xy(point,g_hero.motion.pos)>3.0f && vec_distance_xy(point,moby->position)>6.0f) {
            angle=fast_arc_tan(point->x-g_camera_l20.pos[0],point->y-g_camera_l20.pos[1]);
            angle=FastDiffRots(g_camera_l20.rot[2],angle);
            if (angle<limit) {
                qcopy(&pos,point);
                pos.f[2]=coll_probe_ground_height_below(&pos,0,0.5f)+0.6f;
                if (!coll_test_point(&pos,0.5f,0,0)) {limit=angle;best=i;}
            }
        }
    }
    if(best==-1) return 0;
    qcopy(&pos,&points->points[best]);
    pos.f[2]=coll_probe_ground_height_below(&pos,0,0.5f);
    if(g_yeedil_force_minion_spawn || (state->stage!=0 && math_random_int_below(2))) return moby_activate_linked_child_pal(moby,&pos);
    return yeedil_boss_place_group_member_pal(moby,&pos);
}
