#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Manual C reconstruction from verified R5900 retail.
 * Complete vectors/records and observed mixed-bank call inputs are retained.
 */
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern float FastVecDot(void *,void *);
extern void FastVecCross(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);

/* Place the output on the selected side of the fixed horizontal axis. */
/* Finds a point 6.5 units to one side of the object, across a fixed line on the ground, depending on which side the object is on. */
void find_point_across_line(Moby *object,Vec4 *output)
{
    Vec4 origin,axis,difference,direction;
    origin.q=0;axis.q=0;
    origin.f[0]=604.7000122070312f;origin.f[1]=812.5f;origin.f[2]=327.95001220703125f;
    axis.f[0]=0.8644319772720337f;axis.f[1]=0.5027499794960022f;
    FastVecSub(&difference,object->position,&origin);
    difference.f[2]=0;
    vec_scale_to_length(&direction,&difference,1.0f);
    FastVecDot(&axis,&direction);
    output->f[2]=0;output->f[1]=axis.f[0];output->f[0]=-axis.f[1];
    FastVecCross(&difference,&direction,&axis);
    if(difference.f[2]>0.0f)FastVecScale(output,output,6.5f);
    else FastVecScale(output,output,-6.5f);
    FastVecAdd(output,output,object->position);
}
