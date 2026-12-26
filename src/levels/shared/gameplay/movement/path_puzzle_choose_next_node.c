#include "common.h"
#include "pvars/timed_path_puzzle.h"
#include "structs/moby.h"

extern float g_puzzle_node_directions[][4], g_path_puzzle_stick_axes[][4];
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastVecDot(void *, void *), fast_arc_tan(float,float), fast_subtract_rotations(float,float);
/* Picks which node the puzzle moves to next from the nodes that are open, preferring the one that turns furthest around. */
void path_puzzle_choose_next_node(Moby *moby) {
 float v[4];
 TimedPathPuzzleVars *vars=moby->pvars;
 int count=0, i, j, best;
 u8 *list=(u8 *)&vars->choices;
 float x,y,angle,score;
 for(j=0;j<8;j++) { if(list[j]==255)break; count++; }
 switch(count) {
 case 0: vars->selected=*(u16 *)&vars->start_index; break;
 case 1: vars->selected=vars->choices;break;
 default: {
 matrix_mul_vec3(v,g_puzzle_node_directions[vars->selected],moby->rot_rows);
 score=-10.0f;
 x=FastVecDot(v,g_path_puzzle_stick_axes[0]);
 best=-1;
 y=FastVecDot(v,g_path_puzzle_stick_axes[1]);
 angle=fast_arc_tan(x,y);
 for(i=0;i<count;i++) {
 if(*((u8 *)vars+i+0x40)==vars->selected)continue;
 if(*((u8 *)vars+i+0x40)==255)break;
 {u8 *base=(u8 *)&vars->choices; u8 *entry=base+i; float delta;
 matrix_mul_vec3(v,g_puzzle_node_directions[*entry],moby->rot_rows);
 x=FastVecDot(v,g_path_puzzle_stick_axes[0]);
 y=FastVecDot(v,g_path_puzzle_stick_axes[1]);
 delta=fast_subtract_rotations(fast_arc_tan(x,y),angle);
 if(delta>0.0f)delta-=6.2831854820251465f;
 if(delta>score){score=delta;best=*entry;}
 }
 }
 if(best!=-1)vars->selected=best;
 }
 }
}

