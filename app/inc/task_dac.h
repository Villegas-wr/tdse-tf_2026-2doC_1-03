/*
 * task_dac.h
 *
 *  Created on: Nov 20, 2026
 *      Author:
 */

#ifndef INC_TASK_DAC_H_
#define INC_TASK_DAC_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/
#include <stdint.h>
#include <stdbool.h>
#include "signal_gen.h"

/********************** macros ***********************************************/
#define MCP4725_I2C_ADDR_DEFAULT	(0x60U << 1)
#define DAC_SAMPLE_RATE_HZ			(5000U)

/********************** typedef **********************************************/
typedef struct {
	signal_gen_t	gen;
	signal_config_t	pending_cfg;
	bool			cfg_dirty;
	bool			enabled;
	uint8_t			i2c_tx_buf[2];
	uint32_t		overrun_cnt;
} task_dac_dta_t;

/********************** external data declaration ****************************/

/********************** external functions declaration ***********************/
void			task_dac_init(void *parameters);
void			task_dac_update(void *parameters);

/* Callback llamado desde la interrupción periódica del Timer (TIM2 / TIM1) */
void			task_dac_sample_isr(void);

/* Interfaz de control no bloqueante desde task_system / Bluetooth / Menú */
void			task_dac_set_wave(wave_type_t type);
void			task_dac_next_wave(void);
void			task_dac_set_freq(uint32_t freq_hz);
void			task_dac_set_amplitude_mv(uint16_t amp_peak_mv);
void			task_dac_set_offset_mv(uint16_t offset_mv);
void			task_dac_set_duty(uint8_t duty_percent);
void			task_dac_set_enabled(bool enabled);
bool			task_dac_is_enabled(void);
signal_config_t	task_dac_get_config(void);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_DAC_H_ */

/********************** end of file ******************************************/
