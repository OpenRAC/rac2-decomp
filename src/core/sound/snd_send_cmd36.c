#include "include_asm.h"
#include "names.h"
#include "enums/snd_command.h"

typedef int s32;

extern s32 snd_StreamSafeCheckCDIdle(s32);

extern int snd_SendCommandSync(int, int, void *);

/* lot15 -- two twins of the first call-bearing body (same form, 32 bytes).
   The matched wrappers use a `nop` delay slot and return 1; the slot alone does not establish the callee parameter list. */
extern void snd_close_movie_sound();

extern s32 snd_UpdateMovieADPCM(s32, s32);

/* Asks the IOP's stream code whether the disc is free (assumed: BLOCK says whether to wait). */
int snd_StreamSafeCheckCDIdle(int block)
{
    int payload[4];
    payload[0] = block;
    return snd_SendCommandSync(SND_CMD_CHECK_CD_IDLE, 4, payload);
}

/* func_001334B8 is matched in src/core/sound/cd_start_read.c. */

/* func_00133580 is matched in src/core/sound/snd_check_load_in_progress.c. */


/* func_001336C0 is matched in its own unit, src/core/sound/snd_StreamSafeCdCallback.c (-O2 -G8 -ffunction-sections). */


extern void snd_SendIOPCommandNoWait(int, int, void *, int, int);

/* Reserves SPU memory for reverb TYPE on CORE (assumed). */
void snd_PreAllocReverbWorkArea(int core, int type) {
    int payload[4];
    payload[0] = core;
    payload[1] = type;
    snd_SendIOPCommandNoWait(SND_CMD_PREALLOC_REVERB, 8, payload, 0, 0);
}

extern void snd_SendIOPCommandNoWait(int, int, void *, int, int);

/* Turns on automatic reverb on CORE (assumed: depth, delay, channels). */
void snd_AutoReverb(int core, int depth, int delay, int channels) {
    int payload[4];
    payload[0] = core;
    payload[1] = depth;
    payload[2] = delay;
    payload[3] = channels;
    snd_SendIOPCommandNoWait(SND_CMD_AUTO_REVERB, 16, payload, 0, 0);
}




/* Resets the movie sound. */
int snd_ResetMovieSound(void) {
    return snd_SendCommandSync(SND_CMD_RESET_MOVIE_SOUND, 0, 0);
}


/* Closes the movie sound; returns what the IOP answers. */
void snd_close_movie_sound(void)
{
  snd_SendCommandSync(SND_CMD_CLOSE_MOVIE_SOUND, 0, 0);
}

/* Starts the sound of a movie from IOP_DATA, SIZE bytes, at RATE with CHANNELS. */
int snd_StartMovieSound(int iop_data, int size, int unk_2, int rate, int channels) {
    int payload[8];
    payload[0] = iop_data;
    payload[1] = size;
    payload[2] = unk_2;
    payload[3] = rate;
    payload[4] = channels;
    return snd_SendCommandSync(SND_CMD_START_MOVIE_SOUND, 20, payload);
}


/* Tells the IOP about SIZE new bytes of movie sound at PLACE; returns what the IOP answers. */
int snd_UpdateMovieADPCM(int size, int place)
{
    struct {
        unsigned int size;
        unsigned int place;
        unsigned int pad[2];
    } payload;
    payload.size = size;
    payload.place = place;
    return snd_SendCommandSync(SND_CMD_UPDATE_MOVIE_ADPCM, 8, &payload.size);
}

/* Asks the IOP where the movie sound is playing: NAX is the SPU's register for a voice's next address. */
int snd_GetMovieNAX(void) {
    return snd_SendCommandSync(SND_CMD_GET_MOVIE_NAX, 0, 0);
}
