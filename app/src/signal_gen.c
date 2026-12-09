/*
 * signal_gen.c
 *
 *  Created on: Dec 9, 2026
 *      Author: mapad
 */

/********************** inclusions *******************************************/
#include "board.h"
#include "signal_gen.h"

/********************** macros and definitions *******************************/
#define SIG_GEN_LUT_SIZE		(256U)
#define SIG_GEN_Q15_MAX			(32767)
#define SIG_GEN_Q15_MIN			(-32767)
#define SIG_GEN_PRNG_SEED		(0x12345678UL)

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/
static uint32_t	signal_gen_xorshift32(uint32_t *p_state);
static int16_t	signal_gen_gaussian_q15(uint32_t *p_prng_state);
static void		signal_gen_update_phase_inc(signal_gen_t *p_gen);

/********************** internal data definition *****************************/
/* 1.1.1 LUT Senoidal de 256 puntos en Q15 [-32767, +32767] */
static const int16_t lut_sine[SIG_GEN_LUT_SIZE] = {
	     0,    804,   1608,   2410,   3212,   4011,   4808,   5602,
	  6393,   7179,   7962,   8739,   9512,  10278,  11039,  11793,
	 12539,  13279,  14010,  14732,  15446,  16151,  16846,  17530,
	 18204,  18868,  19519,  20159,  20787,  21403,  22005,  22594,
	 23170,  23731,  24279,  24811,  25329,  25832,  26319,  26790,
	 27245,  27683,  28105,  28510,  28898,  29268,  29621,  29956,
	 30273,  30571,  30852,  31113,  31356,  31580,  31785,  31971,
	 32137,  32285,  32412,  32521,  32609,  32678,  32728,  32757,
	 32767,  32757,  32728,  32678,  32609,  32521,  32412,  32285,
	 32137,  31971,  31785,  31580,  31356,  31113,  30852,  30571,
	 30273,  29956,  29621,  29268,  28898,  28510,  28105,  27683,
	 27245,  26790,  26319,  25832,  25329,  24811,  24279,  23731,
	 23170,  22594,  22005,  21403,  20787,  20159,  19519,  18868,
	 18204,  17530,  16846,  16151,  15446,  14732,  14010,  13279,
	 12539,  11793,  11039,  10278,   9512,   8739,   7962,   7179,
	  6393,   5602,   4808,   4011,   3212,   2410,   1608,    804,
	     0,   -804,  -1608,  -2410,  -3212,  -4011,  -4808,  -5602,
	 -6393,  -7179,  -7962,  -8739,  -9512, -10278, -11039, -11793,
	-12539, -13279, -14010, -14732, -15446, -16151, -16846, -17530,
	-18204, -18868, -19519, -20159, -20787, -21403, -22005, -22594,
	-23170, -23731, -24279, -24811, -25329, -25832, -26319, -26790,
	-27245, -27683, -28105, -28510, -28898, -29268, -29621, -29956,
	-30273, -30571, -30852, -31113, -31356, -31580, -31785, -31971,
	-32137, -32285, -32412, -32521, -32609, -32678, -32728, -32757,
	-32767, -32757, -32728, -32678, -32609, -32521, -32412, -32285,
	-32137, -31971, -31785, -31580, -31356, -31113, -30852, -30571,
	-30273, -29956, -29621, -29268, -28898, -28510, -28105, -27683,
	-27245, -26790, -26319, -25832, -25329, -24811, -24279, -23731,
	-23170, -22594, -22005, -21403, -20787, -20159, -19519, -18868,
	-18204, -17530, -16846, -16151, -15446, -14732, -14010, -13279,
	-12539, -11793, -11039, -10278,  -9512,  -8739,  -7962,  -7179,
	 -6393,  -5602,  -4808,  -4011,  -3212,  -2410,  -1608,   -804
};

/* 1.2.1 LUT Exponencial periódica (carga 1 - e^(-5u), 256 puntos en Q15) */
static const int16_t lut_exp[SIG_GEN_LUT_SIZE] = {
	-32767, -31489, -30236, -29007, -27802, -26621, -25462, -24326,
	-23212, -22120, -21049, -19999, -18969, -17959, -16969, -15998,
	-15046, -14113, -13197, -12300, -11420, -10557,  -9711,  -8882,
	 -8069,  -7271,  -6489,  -5722,  -4971,  -4234,  -3511,  -2802,
	 -2107,  -1426,   -758,   -103,    539,   1169,   1786,   2391,
	  2984,   3566,   4137,   4696,   5244,   5782,   6309,   6826,
	  7333,   7830,   8317,   8795,   9263,   9722,  10172,  10614,
	 11047,  11471,  11887,  12295,  12695,  13087,  13472,  13849,
	 14219,  14581,  14937,  15285,  15627,  15962,  16290,  16612,
	 16928,  17238,  17541,  17839,  18130,  18416,  18697,  18972,
	 19242,  19506,  19765,  20019,  20269,  20513,  20753,  20988,
	 21218,  21444,  21665,  21882,  22095,  22304,  22509,  22710,
	 22907,  23100,  23289,  23474,  23656,  23834,  24009,  24181,
	 24349,  24514,  24675,  24834,  24989,  25142,  25291,  25438,
	 25581,  25722,  25861,  25996,  26129,  26260,  26387,  26513,
	 26636,  26756,  26875,  26991,  27104,  27216,  27325,  27433,
	 27538,  27641,  27742,  27841,  27939,  28034,  28128,  28220,
	 28310,  28398,  28485,  28570,  28653,  28735,  28815,  28894,
	 28971,  29047,  29121,  29194,  29265,  29335,  29404,  29471,
	 29537,  29602,  29666,  29728,  29789,  29849,  29908,  29966,
	 30022,  30078,  30132,  30186,  30238,  30289,  30340,  30389,
	 30438,  30485,  30532,  30578,  30623,  30667,  30710,  30752,
	 30794,  30835,  30875,  30914,  30952,  30990,  31027,  31063,
	 31099,  31134,  31168,  31201,  31234,  31267,  31298,  31329,
	 31360,  31390,  31419,  31448,  31476,  31504,  31531,  31557,
	 31583,  31609,  31634,  31659,  31683,  31707,  31730,  31753,
	 31775,  31797,  31819,  31840,  31861,  31881,  31901,  31921,
	 31940,  31959,  31978,  31996,  32014,  32032,  32049,  32066,
	 32083,  32099,  32115,  32131,  32146,  32161,  32176,  32191,
	 32205,  32219,  32233,  32247,  32260,  32273,  32286,  32299,
	 32311,  32323,  32335,  32347,  32358,  32370,  32381,  32391,
	 32402,  32413,  32423,  32433,  32443,  32453,  32462,  32472
};

static const char *p_wave_names[WAVE_QTY] = {
	"WAVE_SINE",
	"WAVE_SQUARE",
	"WAVE_TRIANGLE",
	"WAVE_EXPONENTIAL",
	"WAVE_PULSE",
	"WAVE_MULTI_SINE",
	"WAVE_GAUSSIAN_NOISE",
	"WAVE_HALF_RECT_SINE",
	"WAVE_FULL_RECT_SINE"
};

/********************** external data declaration ****************************/

/********************** internal functions definition ************************/
static uint32_t signal_gen_xorshift32(uint32_t *p_state)
{
	uint32_t x = *p_state;

	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	*p_state = x;

	return x;
}

static int16_t signal_gen_gaussian_q15(uint32_t *p_prng_state)
{
	uint32_t index;
	int32_t sum = 0;

	/* Teorema Central del Límite con 8 muestras uniformes */
	for (index = 0U; 4U > index; index++)
	{
		uint32_t r = signal_gen_xorshift32(p_prng_state);
		int32_t u1 = (int32_t)(r & 0x1FFFU) - 4096;
		int32_t u2 = (int32_t)((r >> 16) & 0x1FFFU) - 4096;

		sum += u1 + u2;
	}

	if (SIG_GEN_Q15_MAX < sum)
	{
		sum = SIG_GEN_Q15_MAX;
	}
	else if (SIG_GEN_Q15_MIN > sum)
	{
		sum = SIG_GEN_Q15_MIN;
	}

	return (int16_t)sum;
}

static void signal_gen_update_phase_inc(signal_gen_t *p_gen)
{
	uint32_t max_freq;
	uint32_t freq;

	if (ZERO == p_gen->sample_rate_hz)
	{
		p_gen->phase_inc = ZERO;
		return;
	}

	max_freq = p_gen->sample_rate_hz / 2U;
	freq = (p_gen->cfg.freq_hz > max_freq) ? max_freq : p_gen->cfg.freq_hz;
	p_gen->phase_inc = (uint32_t)(((uint64_t)freq << 32) / p_gen->sample_rate_hz);
}

/********************** external functions definition ************************/
void signal_gen_init(signal_gen_t *p_gen, uint32_t sample_rate_hz)
{
	p_gen->sample_rate_hz		= sample_rate_hz;
	p_gen->phase_acc			= ZERO;
	p_gen->prng_state			= SIG_GEN_PRNG_SEED;
	p_gen->cfg.type				= WAVE_SINE;
	p_gen->cfg.freq_hz			= SIG_GEN_DEFAULT_FREQ_HZ;
	p_gen->cfg.amp_counts		= SIG_GEN_DEFAULT_AMP_COUNTS;
	p_gen->cfg.offset_counts	= SIG_GEN_DAC_MID_COUNTS;
	p_gen->cfg.duty_percent		= SIG_GEN_DEFAULT_DUTY_PCT;
	p_gen->duty_threshold		= 128U;

	signal_gen_update_phase_inc(p_gen);
}

void signal_gen_set_config(signal_gen_t *p_gen, const signal_config_t *p_cfg)
{
	p_gen->cfg = *p_cfg;

	if ((SIG_GEN_DAC_MAX_COUNTS / 2U) < p_gen->cfg.amp_counts)
	{
		p_gen->cfg.amp_counts = (uint16_t)(SIG_GEN_DAC_MAX_COUNTS / 2U);
	}

	if (SIG_GEN_DAC_MAX_COUNTS < p_gen->cfg.offset_counts)
	{
		p_gen->cfg.offset_counts = SIG_GEN_DAC_MAX_COUNTS;
	}

	signal_gen_set_duty(p_gen, p_gen->cfg.duty_percent);
	signal_gen_update_phase_inc(p_gen);
}

void signal_gen_set_wave(signal_gen_t *p_gen, wave_type_t type)
{
	if (WAVE_QTY > type)
	{
		p_gen->cfg.type = type;
	}
}

void signal_gen_set_freq(signal_gen_t *p_gen, uint32_t freq_hz)
{
	p_gen->cfg.freq_hz = (1U > freq_hz) ? 1U : freq_hz;
	signal_gen_update_phase_inc(p_gen);
}

void signal_gen_set_amplitude_mv(signal_gen_t *p_gen, uint16_t amp_peak_mv)
{
	uint16_t max_amp_mv = (uint16_t)(SIG_GEN_DAC_VREF_MV / 2U);

	if (max_amp_mv < amp_peak_mv)
	{
		amp_peak_mv = max_amp_mv;
	}

	p_gen->cfg.amp_counts = (uint16_t)(((uint32_t)amp_peak_mv * SIG_GEN_DAC_MAX_COUNTS) / SIG_GEN_DAC_VREF_MV);
}

void signal_gen_set_offset_mv(signal_gen_t *p_gen, uint16_t offset_mv)
{
	if (SIG_GEN_DAC_VREF_MV < offset_mv)
	{
		offset_mv = SIG_GEN_DAC_VREF_MV;
	}

	p_gen->cfg.offset_counts = (uint16_t)(((uint32_t)offset_mv * SIG_GEN_DAC_MAX_COUNTS) / SIG_GEN_DAC_VREF_MV);
}

void signal_gen_set_duty(signal_gen_t *p_gen, uint8_t duty_percent)
{
	if (1U > duty_percent)
	{
		duty_percent = 1U;
	}
	else if (99U < duty_percent)
	{
		duty_percent = 99U;
	}

	p_gen->cfg.duty_percent = duty_percent;
	p_gen->duty_threshold   = (uint8_t)(((uint16_t)duty_percent * SIG_GEN_LUT_SIZE) / 100U);
}

uint16_t signal_gen_next_sample(signal_gen_t *p_gen)
{
	uint8_t idx = (uint8_t)(p_gen->phase_acc >> 24);
	int32_t sample_q15 = 0;
	int32_t dac_val;

	p_gen->phase_acc += p_gen->phase_inc;

	switch (p_gen->cfg.type)
	{
		case WAVE_SINE:
			sample_q15 = lut_sine[idx];
			break;

		case WAVE_SQUARE:
			sample_q15 = (128U > idx) ? SIG_GEN_Q15_MAX : SIG_GEN_Q15_MIN;
			break;

		case WAVE_TRIANGLE:
			if (128U > idx)
			{
				sample_q15 = SIG_GEN_Q15_MIN + ((int32_t)idx * 512);
			}
			else
			{
				sample_q15 = SIG_GEN_Q15_MAX - ((int32_t)(idx - 128U) * 512);
			}
			break;

		case WAVE_EXPONENTIAL:
			sample_q15 = lut_exp[idx];
			break;

		case WAVE_PULSE:
			sample_q15 = (p_gen->duty_threshold > idx) ? SIG_GEN_Q15_MAX : SIG_GEN_Q15_MIN;
			break;

		case WAVE_MULTI_SINE:
		{
			int32_t h1 = lut_sine[idx];
			int32_t h2 = lut_sine[(uint8_t)(idx * 2U)] >> 1;
			int32_t h3 = lut_sine[(uint8_t)(idx * 3U)] / 3;

			sample_q15 = ((h1 + h2 + h3) * 21000) >> 15;
			break;
		}

		case WAVE_GAUSSIAN_NOISE:
			sample_q15 = signal_gen_gaussian_q15(&p_gen->prng_state);
			break;

		case WAVE_HALF_RECT_SINE:
		{
			int32_t s = lut_sine[idx];

			sample_q15 = (0 < s) ? ((2 * s) + SIG_GEN_Q15_MIN) : SIG_GEN_Q15_MIN;
			break;
		}

		case WAVE_FULL_RECT_SINE:
		{
			int32_t s = lut_sine[idx];

			if (0 > s)
			{
				s = -s;
			}
			sample_q15 = (2 * s) + SIG_GEN_Q15_MIN;
			break;
		}

		default:
			sample_q15 = 0;
			break;
	}

	dac_val = (int32_t)p_gen->cfg.offset_counts +
			  ((sample_q15 * (int32_t)p_gen->cfg.amp_counts) >> 15);

	if (0 > dac_val)
	{
		dac_val = 0;
	}
	else if ((int32_t)SIG_GEN_DAC_MAX_COUNTS < dac_val)
	{
		dac_val = (int32_t)SIG_GEN_DAC_MAX_COUNTS;
	}

	return (uint16_t)dac_val;
}

const char *signal_gen_get_wave_name(wave_type_t type)
{
	if (WAVE_QTY > type)
	{
		return p_wave_names[type];
	}

	return "WAVE_UNKNOWN";
}

/********************** end of file ******************************************/
