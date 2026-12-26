#include "include_asm.h"

#include "common.h"
#include "pvars/barrier_pieces.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern int g_barrier_tie_group_count;
extern u16 **g_barrier_tie_group_table;
extern int g_barrier_shrub_group_count;
extern u16 **g_barrier_shrub_group_table;
extern u8 *g_barrier_tie_matrix_table;
extern u8 *g_barrier_tie_table;
extern u8 *g_barrier_shrub_table;
extern s16 g_barrier_tie_class_ids[];
extern u8 *g_barrier_tie_records MACRO_ADDR;
extern int g_barrier_seen_class_count __attribute__((sda));
extern int g_barrier_seen_classes[];
extern u8 ref_L22_003F45D8_11[] __attribute__((sda));
extern u8 *g_barrier_moby_array_base;
extern int g_current_map_index;
extern float vec_distance_xy(void *,void *), fast_vec_dist(void *,void *);
extern int FloatToInt(float), fast_dec_word_timer(void *);
extern u8 *moby_get_hit(void *,int,int);
extern void DeleteMoby(void *),euler_rotation_basis(void *,void *);
extern void vec_add_transformed_point(void *,void *,float,float,float);
extern void FastVecScale(void *,void *,float),func_002A0F48(void *);
extern void BuildObjectAttachmentTransforms(void *,void *,int,int,int,int,int,int);
extern void moby_init_child_from_parent(void *,void *);
extern float ApproachValue(float *,float,float);
extern void sway_start_pal(void *),sway_update_decaying_pal(void *),moby_toggle_linked_by_distance(void *);
extern void multiply_matrix3x3(void *,void *,void *),moby_update_attached_transforms(void *,void *);
extern void part_spray_height(void *), part_emit_column_pal(void *,int);
extern int snd_start_in_slot(int,int,int);
extern void SpawnRandomKindAt(void *,int),ref_L22_003F45D8_13(void *,int);
typedef struct {
    VecQuad basis;
    int group;
    s16 count, second_group;
    u8 *children[14];
    u8 *converted[14];
} ControllerPrefix;

/* Per-frame update for moby class 3389: finds the nearby group of level pieces, spawns layered copies of it, swaps pieces for solid objects when they are hit, and cleans up at the end. */
void barrier_pieces_update_pal(Moby *obj) {
    BarrierPiecesVars *vars=obj->pvars;
    float matrix[12] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    switch(obj->state) {
        case 0:
        {
            int i,known,layer,nearest,kind;
            u16 *list;
            float best_dist,max_dist,dist,scale,offset;
            Moby *created;
            nearest=-1;
            best_dist=9999.0f;
            max_dist=0.0f;
            kind=-1;
            for(i=0;i<g_barrier_tie_group_count;i++) {
                for(list=g_barrier_tie_group_table[i]; list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[i]); list++) {
                    int index,type;
                    u8 *entity,*inst;
                    index=*list&0x7fff;
                    entity=g_barrier_tie_matrix_table+index*64;
                    if(!entity) break;
                    inst=g_barrier_tie_records+index*32;
                    type=g_barrier_tie_class_ids[*(u8 *)((u8 *)inst + 0x1d)];
                    dist=vec_distance_xy(entity+0x30,obj->position);
                    if(dist<best_dist) {
                        kind=type;
                        best_dist=dist;
                        nearest=i;
                    }
                }
            }
            if(nearest==-1 || best_dist>2.0f) {
                DeleteMoby(obj);
                return;
            }
            vars->nearest=nearest;
            vars->kind=kind;
            euler_rotation_basis(obj->rot_rows,obj->rot);
            {
                u16 group=*(u16 *)&vars->nearest;
                int count=g_barrier_shrub_group_count;
                vars->group=group;
                if((s16)group>=count) vars->group=-1;
            }
            for(known=0;known<g_barrier_seen_class_count;known++) if(g_barrier_seen_classes[known]==kind) break;
            if(known==g_barrier_seen_class_count) {
                g_barrier_seen_class_count=known+1;
                g_barrier_seen_classes[known]=kind;
            }
            for(list=g_barrier_tie_group_table[vars->nearest];list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[vars->nearest]);list++) {
                int index,type;
                u8 *entity,*inst;
                index=*list&0x7fff;
                entity=g_barrier_tie_matrix_table+index*64;
                if(!entity) break;
                inst=g_barrier_tie_records+index*32;
                type=g_barrier_tie_class_ids[*(u8 *)((u8 *)inst + 0x1d)];
                if(type!=0xca4 && type!=0xca5 && type!=0xca7) {
                    dist=fast_vec_dist(entity+0x30,ref_L22_003F45D8_11);
                    if(max_dist<dist) max_dist=dist;
                }
            }
            vars->piece_count=FloatToInt((max_dist-fast_vec_dist(obj->position,ref_L22_003F45D8_11)+4.5f)*0.25f);
            vars->height=vars->piece_count*4.0f;
            qcopy_nc(vars,obj->rot_rows[2]);
            scale=1.0f;
            offset=0.0f;
            for(layer=0;layer<vars->piece_count;layer++) {
                if(kind==0xc4c) created=CreateMoby(0xdcb);
                else created=CreateMoby(0xdcc);
                if(created) {
                    qcopy(created->position,obj->position);
                    qcopy(created->rot,obj->rot);
                    *(VecQuad *)created->rot_rows=*(VecQuad *)obj->rot_rows;
                    *(VecQuad *)created->rot_rows[1]=*(VecQuad *)obj->rot_rows[1];
                    *(VecQuad *)created->rot_rows[2]=*(VecQuad *)obj->rot_rows[2];
                    vec_add_transformed_point(obj,created->position,0.0f,0.0f,offset);
                    offset+=4.0f;
                    FastVecScale(created->rot_rows,created->rot_rows,scale);
                    FastVecScale(created->rot_rows[1],created->rot_rows[1],scale);
                    created->flags|=0x4100;
                    func_002A0F48(created);
                    *(u8 **)((u8 *)vars + (0x18+layer*4))=created;
                }
                scale*=1.08f;
            }
            BuildObjectAttachmentTransforms(obj,(u8 *)vars+0xd0,90,-1,vars->nearest,vars->group,7,0);
            vars->unk_11D=1;
            vars->hits_left=50.0f;
            obj->update_dist=255;
            obj->state=1;
            break;
        }
        case 1:
        {
            int j,i,index,type,second,first,active;
            u16 *list;
            u8 *entity,*inst;
            Moby *created;
            u8 *hit,*scan,*rec,*found,*end;
            hit=0;
            for(i=0;i<vars->piece_count;i++) {
                if(!((ControllerPrefix *)vars)->children[i]) continue;
                found=moby_get_hit(((ControllerPrefix *)vars)->children[i],0x80000,0);
                if(!found) continue;
                hit=found;
                if(vars->timer || !(*(float *)((u8 *)hit + 0x2c)<vars->hits_left)) continue;
                for(list=g_barrier_tie_group_table[vars->nearest];list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[vars->nearest]);list++) {
                    index=*list&0x7fff;
                    entity=g_barrier_tie_matrix_table+index*64;
                    if(!entity) break;
                    inst=g_barrier_tie_records+index*32;
                    type=g_barrier_tie_class_ids[*(u8 *)((u8 *)inst + 0x1d)];
                    if(type!=0xc4a && type!=0xc4c && type!=0xc4f && type!=0xc50 && type!=0xf5f && type!=0xc55) continue;
                    if(fast_vec_dist(entity+0x30,((ControllerPrefix *)vars)->children[i]+0x10)>2.0f) continue;
                    first=0xdc2;
                    second=0xdc3;
                    switch(type) {
                        case 0xc4c:
                        first=0xdc4;
                        second=0xdc5;
                        break;
                        case 0xc4f:
                        first=0xdc6;
                        second=0xdc7;
                        break;
                        case 0xc50:
                        second=first=0xdc8;
                        break;
                        case 0xc51:
                        second=first=0xdc9;
                        break;
                        case 0xc55:
                        second=first=0xdca;
                        break;
                        case 0xf5f:
                        second=first=0x1217;
                        break;
                        case 0xf61:
                        second=first=0x1218;
                        break;
                        case 0xf83:
                        second=first=0x1219;
                        break;
                        case 0xf84:
                        second=first=0x121a;
                        break;
                        case 0xf8a:
                        second=first=0x121b;
                        break;
                        case 0xf8b:
                        second=first=0x121c;
                        break;
                        case 0xf9a:
                        second=first=0x121d;
                        break;
                        case 0xf9b:
                        second=first=0x121e;
                        break;
                        case 0xfff:
                        second=first=0x121f;
                        break;
                        case 0x1000:
                        second=first=0x1220;
                        break;
                        case 0xffd:
                        second=first=0x1221;
                        break;
                        case 0xffe:
                        second=first=0x1222;
                        break;
                        case 0xf8d:
                        second=first=0x1223;
                        break;
                    }
                    created=0;
                    if(((ControllerPrefix *)vars)->converted[i]) {
                        if(*(s16 *)((u8 *)(((ControllerPrefix *)vars)->converted[i]) + 0xaa)!=second) {
                            created=CreateMoby(second);
                            if(!created) break;
                            DeleteMoby(((ControllerPrefix *)vars)->converted[i]);
                            rec=vars;
                            do {
                                if(!*(u8 *)((u8 *)rec + 0x11c) && ((ControllerPrefix *)vars)->converted[i]==g_barrier_moby_array_base+*(s16 *)((u8 *)rec + 0x118)*256) *(s16 *)((u8 *)rec + 0x118)=((u8 *)created-g_barrier_moby_array_base)>>8;
                                rec+=0x50;
                            } while((int)rec<(int)((u8 *)vars+0x1c20));
                            ((ControllerPrefix *)vars)->converted[i]=created;
                        }
                    } else created=CreateMoby(first);
                    if(created) {
                        end=(u8 *)vars+0x1c20;
                        active=1;
                        for(scan=vars;(int)scan<(int)end;scan+=0x50) {
                            if(*(u8 *)((u8 *)scan + 0x11c)==active && *(s16 *)((u8 *)scan + 0x118)==index) {
                                *(u8 *)((u8 *)scan + 0x11c)=0;
                                *(s16 *)((u8 *)scan + 0x118)=((u8 *)created-g_barrier_moby_array_base)>>8;
                                break;
                            }
                        }
                        moby_init_child_from_parent(created,((ControllerPrefix *)vars)->children[i]);
                        ((ControllerPrefix *)vars)->converted[i]=created;
                        *(VecQuad *)created->rot_rows=*(VecQuad *)(entity);
                        *(VecQuad *)created->rot_rows[1]=*(VecQuad *)(entity+0x10);
                        *(VecQuad *)created->rot_rows[2]=*(VecQuad *)(entity+0x20);
                        created->flags|=0x100;
                        *(u8 *)((u8 *)inst + 0x1e)|=4;
                    }
                    break;
                }
            }
            if(fast_dec_word_timer(&vars->timer) && hit) {
                ApproachValue(&vars->hits_left,0.0f,*(float *)((u8 *)hit + 0x2c));
                if(vars->hits_left==0.0f) {
                    obj->state=2;
                    break;
                }
                sway_start_pal(obj);
                vars->timer=33;
            }
            for(j=0;j<vars->piece_count;j++) *(u8 *)((u8 *)(((ControllerPrefix *)vars)->children[j]) + 0xa8)=255;
            sway_update_decaying_pal(obj);
            if(vars->is_moving) {
                qzero_nc(rotation);
                rotation[2]=0.010471977f;
                euler_rotation_basis(matrix,rotation);
                multiply_matrix3x3(obj->rot_rows,obj->rot_rows,matrix);
            }
            moby_toggle_linked_by_distance(obj);
            if(vars->amplitude!=0.0f || vars->is_moving) moby_update_attached_transforms(obj,(u8 *)vars+0xd0);
            break;
        }
        case 2:
        {
            int i,j;
            u16 *list;
            u8 *inst;
            snd_start_in_slot(16,0,0);
            part_spray_height(obj);
            part_emit_column_pal(obj,1);
            if(g_current_map_index==22) SpawnRandomKindAt(obj->position,0);
            else if(g_current_map_index==23) ref_L22_003F45D8_13(obj->position,0);
            for(i=0;i<vars->piece_count;i++) if(((ControllerPrefix *)vars)->children[i]) DeleteMoby(((ControllerPrefix *)vars)->children[i]);
            for(j=0;j<vars->piece_count;j++) if(((ControllerPrefix *)vars)->converted[j]) DeleteMoby(((ControllerPrefix *)vars)->converted[j]);
            if(vars->nearest>=0) {
                for(list=g_barrier_tie_group_table[vars->nearest];list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[vars->nearest]);list++) {
                    inst=g_barrier_tie_table+(*list&0x7fff)*32;
                    if(!inst)break;
                    *(u8 *)((u8 *)inst + 0x1e)|=4;
                }
            }
            if(vars->group>=0) {
                for(list=g_barrier_shrub_group_table[vars->group];list && ((s16)list[-1]>=0 || list==g_barrier_shrub_group_table[vars->group]);list++) {
                    inst=g_barrier_shrub_table+(*list&0x7fff)*32;
                    if(!inst)break;
                    *(u8 *)((u8 *)inst + 0x16)|=1;
                }
            }
            obj->state=3;
            break;
        }
    }
}
