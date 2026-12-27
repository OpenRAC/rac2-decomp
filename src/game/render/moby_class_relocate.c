#include "common.h"
#include "structs/vector.h"
#include "structs/moby_class_file.h"
#include "game/math.h"
#include "game/render.h"

/* Makes a moby class from the disc ready for use. */

extern void STUB_printf(const char *, ...);
extern const char g_str_class_compact[];
extern u8 g_class_reloc_slots[];
extern int g_class_reloc_sizes[];
extern VecQuad g_class_saved_maps[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u8 pad_10[0x8];
    /* 0x18 */ u16 unk_18;
} MobyClassRelocateData;

/* Turns the offsets inside a class into addresses: the mesh parts and their data, the tables and the
   animations. Texture numbers become those of class_textures. When the vertex data is still wide it
   first packs it. For a class id from 0 on it also keeps the first 16 texture numbers, then writes
   the texture registers of the parts. */
void moby_class_relocate(MobyClassFile *file, void *textures, u8 *class_textures, int class_id)
{
    int is_wide = file->has_wide_vertices != 0;
    int count;
    if (is_wide) {
        int size;
        STUB_printf(g_str_class_compact, class_id);
        size = *(int *)&file->extra_parts;
        if (size > 0x3FC00) size = 0x3FC00;
        file->has_wide_vertices = 0;
        file->extra_parts = 0;
        file->pad_2E = 0;
        file->size_kb = size >> 10;
        g_class_reloc_sizes[g_class_reloc_slots[class_id]] = size;
    }
    count = file->near_count + file->far_count + file->metal_part_count;
    if (file->extra_parts) {
        u8 *extra_parts = (u8 *)file + file->extra_parts * 16;
        count += extra_parts[1];
    }
    if (file->parts) {
        int i;
        ClassMeshPart *part;
        file->parts = (int)file + file->parts;
        i = 0;
        part = (ClassMeshPart *)file->parts;
        for (; i < count; ++i, part++) {
            MobyClassRelocateData *data = (u8 *)(part->data + (int)file);
            int near_and_far, all_three;
            part->data = (int)data;
            part->packet += (int)file;
            near_and_far = file->near_count + file->far_count;
            all_three = near_and_far + file->metal_part_count;
            if (is_wide && (i < near_and_far || i >= all_three)) {
                int j;
                for (j = 0; j < 8; j++)
                    ((u16 *)data)[j] = ((u16 *)data)[j * 2];
                data->unk_0E = 0;
                data->unk_0C = data->unk_18 - 16;
                FastMemCopy((u16 *)data + j, (u8 *)data + 32, (part->data_size - 2) * 16);
            }
        }
    }
    if (file->collision) file->collision = (int)file + file->collision;
    if (file->joints) file->joints = (int)file + file->joints;
    if (file->joint_places) file->joint_places = (int)file + file->joint_places;
    if (file->retarget_table) {
        int n, i;
        file->retarget_table = (int)file + file->retarget_table;
        n = *(int *)file->retarget_table;
        for (i = 0; i < n; ++i)
            ((int *)file->retarget_table)[i + 1] += (int)file;
    }
    if (file->gifs) {
        ClassTextureRun *run;
        file->gifs = (int)file + file->gifs;
        run = (ClassTextureRun *)file->gifs;
        do {
            u8 *texture = run->textures;
            run->target += (int)file;
            if (*texture != 255) {
                do {
                    *texture = class_textures[*texture];
                    ++texture;
                } while (*texture != 255);
            }
            if (run->target < 0) break;
            run++;
        } while (1);
    }
    if (file->sounds) file->sounds = (int)file + file->sounds;
    {
        int i;
        for (i = 0; i < file->seq_count; i++) {
            if (file->seqs[i]) {
                AnimSeqFile *seq = (AnimSeqFile *)((u8 *)file + file->seqs[i]);
                int j;
                file->seqs[i] = (int)seq;
                if (seq->triggers) seq->triggers = (int)seq + seq->triggers;
                for (j = 0; j < seq->nframes; ++j) {
                    seq->frames[j] = (int)file + seq->frames[j];
                }
            }
        }
    }
    if (class_id >= 0) qcopy(&g_class_saved_maps[g_class_reloc_slots[class_id]], class_textures);
    if (file->parts)
        tex_draw_batches((void *)file->parts, textures, class_textures, count);
}
