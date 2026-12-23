#include "include_asm.h"
#include "names.h"

/* Scratch-array layout and pointer updates follow RAC1 actuator_CalcPower,
 * src/game/actuator.c (OpenRAC/Lombyte, GPL-3.0). */
extern float IntToFloat(int), math_fast_sin_or_cos_a(float);
extern int FloatToInt(float);
typedef struct {
    unsigned char kind, permanent, output, multiply;
    short delay, duration, frame, rise, fall;
    unsigned char amplitude, bias;
} WaveChannel;
extern WaveChannel g_wave_channels[8];

/* Adds up all active wave channels into two output values and returns how many channels are active. */
int ActuatorCalcPower(int *power)
{
    int scratch[3][4];
    int *add_count;
    int *multiply_count;
    int i, active = 0;

    multiply_count = scratch[1];
    add_count = scratch[2];
    for (i = 0; i < 2; i++) {
        power[i] = 0;
        scratch[0][i] = 0;
        scratch[1][i] = 0;
        scratch[2][i] = 0;
    }
    for (i = 0; i < 8; i++) {
        WaveChannel *channel;
        int phase, value;

        if (!g_wave_channels[i].kind)
            continue;
        active++;
        if (!g_wave_channels[i].permanent) {
            if (g_wave_channels[i].duration-- <= 0)
                g_wave_channels[i].kind = 0;
        }
        if (g_wave_channels[i].delay) {
            g_wave_channels[i].delay--;
            continue;
        }
        channel = &g_wave_channels[i];
        g_wave_channels[i].frame++;
        value = 0;
        phase = channel->frame % (channel->rise + channel->fall);
        /* Wave shapes: 1 square, 2 triangle, 3 rising ramp, 4 falling ramp, 5 cosine. */
        switch (channel->kind) {
        case 0:
            break;
        case 1:
            if (phase < channel->rise)
                value = channel->amplitude + channel->bias;
            else
                value = channel->bias;
            break;
        case 2:
            if (phase < channel->rise)
                value = channel->amplitude * phase / channel->rise;
            else
                value = channel->amplitude * (channel->fall + channel->rise - phase) / channel->fall;
            value += channel->bias;
            break;
        case 3:
            if (phase < channel->rise)
                value = channel->amplitude * phase / channel->rise + channel->bias;
            break;
        case 4:
            if (phase >= channel->rise)
                value = channel->amplitude * (channel->fall + channel->rise - phase) / channel->fall + channel->bias;
            break;
        case 5: {
            float angle;

            if (phase < channel->fall)
                angle = IntToFloat(phase) * 3.1415927f / IntToFloat(channel->fall);
            else
                angle = 3.1415927f - IntToFloat(phase - channel->fall) * 3.1415927f / IntToFloat(channel->rise);
            angle = math_fast_sin_or_cos_a(angle);
            {
                float amplitude = IntToFloat(channel->amplitude);
                value = FloatToInt((angle * amplitude + amplitude) * 0.5f) + channel->bias;
            }
            if (value > 255)
                value = 255;
            break;
        }
        }
        if (channel->multiply) {
            scratch[0][channel->output] += value;
            {
                int *counter = multiply_count + channel->output;
                *counter = *counter + 1;
            }
        } else {
            power[channel->output] += value;
            {
                int *counter = add_count + channel->output;
                *counter = *counter + 1;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        int j = i;

        if (add_count[j])
            power[j] /= add_count[j];
        if (multiply_count[j]) {
            scratch[0][j] /= multiply_count[j];
            power[j] = power[j] * scratch[0][j] / 255;
        }
    }
    return active;
}
