/*
 * signal_gen.h
 *
 *  Created on: Dec 9, 2026
 *      Author: mapad
 */

#ifndef INC_SIGNAL_GEN_H_
#define INC_SIGNAL_GEN_H_


/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/
#include <stdint.h>
#include <stdbool.h>

/********************** macros ***********************************************/
#define SIG_GEN_DAC_MAX_COUNTS		(4095U)
#define SIG_GEN_DAC_MID_COUNTS		(2048U)
#define SIG_GEN_DAC_VREF_MV			(3300U)

#define SIG_GEN_DEFAULT_FREQ_HZ		(50U)
#define SIG_GEN_DEFAULT_AMP_COUNTS	(1500U)
#define SIG_GEN_DEFAULT_DUTY_PCT	(50U)

/********************** typedef **********************************************/
typedef enum {
	/* 1.1 Señales básicas */
	WAVE_SINE = 0,
	WAVE_SQUARE,
	WAVE_TRIANGLE,

	/* 1.2 Señales especiales */
	WAVE_EXPONENTIAL,
	WAVE_PULSE,
	WAVE_MULTI_SINE,
	WAVE_GAUSSIAN_NOISE,
	WAVE_HALF_RECT_SINE,
	WAVE_FULL_RECT_SINE,

	WAVE_QTY
} wave_type_t;

typedef struct {
	wave_type_t	type;
	uint32_t	freq_hz;		/* Frecuencia de salida en Hz */
	uint16_t	amp_counts;		/* Amplitud pico en cuentas DAC (0 .. 2047) */
	uint16_t	offset_counts;	/* Offset DC en cuentas DAC (0 .. 4095) */
	uint8_t		duty_percent;	/* Ciclo de trabajo para WAVE_PULSE (1 .. 99 %) */
} signal_config_t;

typedef struct {
	signal_config_t	cfg;
	uint32_t		sample_rate_hz;
	uint32_t		phase_acc;
	uint32_t		phase_inc;
	uint8_t			duty_threshold;
	uint32_t		prng_state;
} signal_gen_t;

/********************** external data declaration ****************************/

/********************** external functions declaration ***********************/
void		signal_gen_init(signal_gen_t *p_gen, uint32_t sample_rate_hz);
void		signal_gen_set_config(signal_gen_t *p_gen, const signal_config_t *p_cfg);
void		signal_gen_set_wave(signal_gen_t *p_gen, wave_type_t type);
void		signal_gen_set_freq(signal_gen_t *p_gen, uint32_t freq_hz);
void		signal_gen_set_amplitude_mv(signal_gen_t *p_gen, uint16_t amp_peak_mv);
void		signal_gen_set_offset_mv(signal_gen_t *p_gen, uint16_t offset_mv);
void		signal_gen_set_duty(signal_gen_t *p_gen, uint8_t duty_percent);
uint16_t	signal_gen_next_sample(signal_gen_t *p_gen);
const char *signal_gen_get_wave_name(wave_type_t type);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* INC_SIGNAL_GEN_H_ */
/********************** end of file ******************************************/


