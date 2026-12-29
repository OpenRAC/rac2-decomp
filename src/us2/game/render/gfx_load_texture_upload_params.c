#include "common.h"
#include "game/gameplay.h"
/* gfx_load_texture_upload_params_us2, the USA v2.00 copy of gfx_load_texture_upload_params: the same C, where each entry's last two
   shorts become byte log2 dimensions and a pixel format (the layout mpeg_play_movie_by_id_us2 reads). A
   negative width marks a 4-bit texture (GS PSMT4, 0x14, against PSMT8, 0x13), and both dimensions
   then go through subtract_integer_with_clamp first. This unit has no strength reduction, as the template's. */
typedef struct {
    long long clear;
} Pad8;

typedef struct {
    Pad8 head;
    short image;
    short palette;
    unsigned char width;
    unsigned char height;
    short format;
} GfxTextureUploadEntry;

extern int g_gfx_entry_count __attribute__((sda));
extern GfxTextureUploadEntry g_texture_upload_params[];

void gfx_load_texture_upload_params_us2(int *records, int count) {
    for (g_gfx_entry_count = 0; g_gfx_entry_count < count; g_gfx_entry_count++) {
        int first_offset = *records++;
        int second_offset = *records++;
        int width = *records++;
        int height = *records++;
        g_texture_upload_params[g_gfx_entry_count].palette = first_offset >> 4;
        g_texture_upload_params[g_gfx_entry_count].image = second_offset >> 4;
        g_texture_upload_params[g_gfx_entry_count].format = 0x13;
        if (width < 0) {
            g_texture_upload_params[g_gfx_entry_count].format = 0x14;
            width = subtract_integer_with_clamp(width);
            height = subtract_integer_with_clamp(height);
        }
        g_texture_upload_params[g_gfx_entry_count].width = log2dim(width);
        g_texture_upload_params[g_gfx_entry_count].height = log2dim(height);
        g_texture_upload_params[g_gfx_entry_count].head.clear = 0;
    }
}
