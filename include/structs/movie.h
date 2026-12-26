#ifndef STRUCTS_MOVIE_H
#define STRUCTS_MOVIE_H

#include "common.h"

/* From rac1-decomp (include/structs/movie.h, GPL-3.0). RAC2 has the same. */

/*
 * How a movie plays: the file goes from the disc to a ring (ReadBuf). From there sce_mpeg_demux_pss_ring_buffer hands
 * the picture to one ring (ViBuf), which the DMA sends to the IPU, and the sound to another one (AudioDec), which goes
 * to the IOP. A thread of its own makes pictures of it, for a ring of two (VoBuf). Every second vertical blank
 * shows the next one.
 */

/* A ring of bytes: what comes from the disc. */
#define READ_BUF_SIZE 0x50000
typedef struct ReadBufState {
    int put; /* where the next byte goes */
    int count;
    int size;
} ReadBufState;

typedef struct ReadBuf {
    char data[READ_BUF_SIZE];
    ReadBufState state;
} ReadBuf;

/* When a part of the picture must be shown, and where in the ring that part is. */
typedef struct TimeStamp {
    long pts; /* to show it, -1 none */
    long dts; /* to unpack it */
    int pos;
    int len;
} TimeStamp;

/* The ring for the IPU: slots of 2048 bytes, with a DMA tag for each and one more that goes back to the start. */
#define VI_SLOT_LOG2 11
#define VI_SLOT_SIZE 2048
#define VI_SLOTS 256
typedef struct ViBuf {
    unsigned int data; /* 0x00 */
    unsigned char *tags; /* 0x04 not through the cache */
    int slot_count; /* 0x08 */
    int first_slot; /* 0x0C the oldest one that waits */
    int used_slots; /* 0x10 */
    int new_bytes; /* 0x14 behind the used slots, with no tag yet */
    int size; /* 0x18 */
    unsigned int to_ipu_address; /* 0x1C the registers while the DMA is stopped */
    unsigned int to_ipu_tag;
    unsigned int to_ipu_count;
    unsigned int to_ipu_control;
    unsigned int from_ipu_address; /* 0x2C */
    unsigned int from_ipu_count;
    unsigned int from_ipu_control;
    unsigned int ipu_position; /* 0x38 */
    unsigned int ipu_control;
    int sema; /* 0x40 */
    int is_active; /* 0x44 */
    long total_bytes; /* 0x48 */
    TimeStamp *stamps; /* 0x50 a ring too */
    int stamp_count; /* 0x54 */
    int used_stamps;
    int next_stamp; /* 0x5C */
} ViBuf;

/* The header of the sound in the file. */
typedef struct SoundStreamHeader {
    int id; /* 0x00 "SShd" */
    int size;
    int type; /* 0x08 */
    int rate; /* 0x0C */
    int channels;
    int interleave; /* 0x14 bytes of one channel before the next one comes */
    int loop_start;
    int loop_end;
    int body_id; /* 0x20 "SSbd" */
    int body_size;
} SoundStreamHeader;

enum AudioDecState { AUDIO_WAITS_FOR_HEADER = 0, AUDIO_FILLS = 1, AUDIO_PLAYS = 2, AUDIO_STOPPED = 3 };
#define AUDIO_HAS_NO_HEADER 4 /* AudioDec.mode */

#define AUDIO_BLOCK 1024 /* what one transfer to the IOP has */
#define AUDIO_IOP_SIZE 4096 /* for each channel */

typedef struct AudioDec {
    int state; /* 0x00 */
    int mode; /* 0x04 */
    SoundStreamHeader header; /* 0x08 */
    int header_bytes; /* 0x30 that are there */
    unsigned char *data; /* 0x34 a ring */
    int put; /* 0x38 */
    int count; /* 0x3C */
    int size; /* 0x40 */
    int total_bytes; /* 0x44 */
    int iop_data; /* 0x48 the buffer in the memory of the IOP */
    int iop_size; /* 0x4C */
    int sent_bytes; /* 0x50 to the IOP, for each channel */
    int pad_54; /* 0x54 */
    int unk_58; /* 0x58 only set to 0 */
    int unk_5C; /* 0x5C the third argument of snd_StartMovieSound, always 0 */
    int iop_put; /* 0x60 */
} AudioDec;

/* A picture on its way to the screen. The packet that sends it to the GS comes after 64 bytes. */
#define VO_FRAMES 2
#define VO_FRAME_SIZE (512 * 416 * 4)
#define VO_BLOCKS 832 /* 16 by 16 pixels each */
#define VO_PACKET_SIZE (64 + 64 + VO_BLOCKS * 96 + 64)
#define VO_PACKET(buf, i) ((buf)->packets + (i) * VO_PACKET_SIZE)
#define VO_FRAME_READY 2 /* the first word of a packet; 1 after the first half picture, 0 when the picture was shown */

typedef struct VoBuf {
    char *frames; /* 0x00 */
    char *packets; /* 0x04 */
    volatile int put; /* 0x08 the thread and the interrupt change them */
    volatile int count; /* 0x0C */
    int size; /* 0x10 */
} VoBuf;

enum VideoDecState { VIDEO_RUNS = 0, VIDEO_ABORT = 1, VIDEO_ENDS = 2, VIDEO_DONE = 3 };

typedef struct VideoDec {
    int width; /* 0x00 sceMpeg */
    int height;
    int frame_count; /* 0x08 */
    char pad0C[60];
    ViBuf input; /* 0x48 */
    int state; /* 0xA8 VIDEO_... */
} VideoDec;

/* decode_mode: whether the player may skip a movie. With MOVIE_START_BUTTON Start does it, but only in challenge mode,
   on level 0 and before the first level, or with all four shoulder buttons held. With MOVIE_START_ALWAYS, for the
   movies that the menu starts, Start is enough. */
enum MovieSkip { MOVIE_NO_SKIP = -1, MOVIE_START_BUTTON = 0, MOVIE_START_ALWAYS = 1, MOVIE_ANY_BUTTON = 2 };

/* The file of the movie. */
typedef struct StrFile {
    int size;
    int sector; /* the next one to read */
} StrFile;

/* Everything for a movie (decoder_state). */
typedef struct MovieState {
    ReadBuf read; /* 0x00000 */
    char pad5000C[52];
    unsigned char audio_data[8192]; /* 0x50040 */
    unsigned char video_data[VI_SLOTS * VI_SLOT_SIZE]; /* 0x52040 */
    unsigned char stack[16384]; /* 0xD2040 of the thread */
    TimeStamp stamps[512]; /* 0xD6040 */
    StrFile file; /* 0xD9040 */
    VideoDec video; /* 0xD9048 */
    int dmac_handler_id; /* 0xD90F8 */
    int intc_handler_id;
    AudioDec audio; /* 0xD9100 */
    int padD9164;
    VoBuf output; /* 0xD9168 */
} MovieState;

#endif /* STRUCTS_MOVIE_H */
