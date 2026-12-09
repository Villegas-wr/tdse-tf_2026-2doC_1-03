/*
 * task_dac.c
 *
 *  Created on: Nov 20, 2026
 *      Author:
 */

/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"

/* Demo includes */
#include "logger.h"
#include "dwt.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_dac.h"

/********************** macros and definitions *******************************/

/********************** internal data declaration ****************************/
static task_dac_dta_t task_dac_dta;

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/
const char *p_task_dac		= "Task DAC (MCP4725 I2C Waveform Generator)";
const char *p_task_dac_		= "Non-Blocking Code";
const char *p_task_dac__	= "(Update by Time Code, period = 1mS)";

/********************** external data declaration ****************************/
extern I2C_HandleTypeDef hi2c1;

/********************** external functions definition ************************/
void task_dac_init(void *parameters)
{
	(void)parameters;

	/* Print out: Task Initialized */
	LOGGER_INFO(" ");
	LOGGER_INFO("  %s is running - Tick [mS] = %lu", GET_NAME(task_dac_init), HAL_GetTick());
	LOGGER_INFO("   %s is a %s", GET_NAME(task_dac), p_task_dac);
	LOGGER_INFO("   %s is a %s", GET_NAME(task_dac), p_task_dac_);
	LOGGER_INFO("   %s is a %s", GET_NAME(task_dac), p_task_dac__);

	signal_gen_init(&task_dac_dta.gen, DAC_SAMPLE_RATE_HZ);

	task_dac_dta.pending_cfg		= task_dac_dta.gen.cfg;
	task_dac_dta.cfg_dirty			= false;
	task_dac_dta.enabled			= true;
	task_dac_dta.i2c_tx_buf[0]		= ZERO;
	task_dac_dta.i2c_tx_buf[1]		= ZERO;
	task_dac_dta.overrun_cnt		= ZERO;

	LOGGER_INFO("   Wave = %s   Freq [Hz] = %lu   Fs [Hz] = %lu",
				signal_gen_get_wave_name(task_dac_dta.gen.cfg.type),
				task_dac_dta.gen.cfg.freq_hz,
				task_dac_dta.gen.sample_rate_hz);
}

void task_dac_update(void *parameters)
{
	(void)parameters;

	if (true == task_dac_dta.cfg_dirty)
	{
		/* Sección crítica mínima (< 1 us) para actualizar phase_inc sin tearing frente a ISR */
		__asm("CPSID i");
		signal_gen_set_config(&task_dac_dta.gen, &task_dac_dta.pending_cfg);
		task_dac_dta.cfg_dirty = false;
		__asm("CPSIE i");
	}
}

void task_dac_sample_isr(void)
{
	uint16_t code;

	if (false == task_dac_dta.enabled)
	{
		return;
	}

	/* Si la transferencia I2C anterior sigue en curso, descarta muestra sin bloquear */
	if (HAL_I2C_STATE_READY != HAL_I2C_GetState(&hi2c1))
	{
		task_dac_dta.overrun_cnt++;
		return;
	}

	code = signal_gen_next_sample(&task_dac_dta.gen);

	/* Fast Mode Write MCP4725: [00 PD1 PD0 D11..D8] [D7..D0] */
	task_dac_dta.i2c_tx_buf[0] = (uint8_t)((code >> 8) & 0x0FU);
	task_dac_dta.i2c_tx_buf[1] = (uint8_t)(code & 0xFFU);

	(void)HAL_I2C_Master_Transmit_IT(&hi2c1,
									 MCP4725_I2C_ADDR_DEFAULT,
									 task_dac_dta.i2c_tx_buf,
									 2U);
}

void task_dac_set_wave(wave_type_t type)
{
	if (WAVE_QTY > type)
	{
		task_dac_dta.pending_cfg.type = type;
		task_dac_dta.cfg_dirty = true;
	}
}

void task_dac_next_wave(void)
{
	wave_type_t next = (wave_type_t)((task_dac_dta.pending_cfg.type + 1U) % WAVE_QTY);
	task_dac_set_wave(next);
}

void task_dac_set_freq(uint32_t freq_hz)
{
	task_dac_dta.pending_cfg.freq_hz = (1U > freq_hz) ? 1U : freq_hz;
	task_dac_dta.cfg_dirty = true;
}

void task_dac_set_amplitude_mv(uint16_t amp_peak_mv)
{
	signal_gen_t temp = task_dac_dta.gen;

	signal_gen_set_amplitude_mv(&temp, amp_peak_mv);
	task_dac_dta.pending_cfg.amp_counts = temp.cfg.amp_counts;
	task_dac_dta.cfg_dirty = true;
}

void task_dac_set_offset_mv(uint16_t offset_mv)
{
	signal_gen_t temp = task_dac_dta.gen;

	signal_gen_set_offset_mv(&temp, offset_mv);
	task_dac_dta.pending_cfg.offset_counts = temp.cfg.offset_counts;
	task_dac_dta.cfg_dirty = true;
}

void task_dac_set_duty(uint8_t duty_percent)
{
	if (1U > duty_percent)
	{
		duty_percent = 1U;
	}
	else if (99U < duty_percent)
	{
		duty_percent = 99U;
	}

	task_dac_dta.pending_cfg.duty_percent = duty_percent;
	task_dac_dta.cfg_dirty = true;
}

void task_dac_set_enabled(bool enabled)
{
	task_dac_dta.enabled = enabled;
}

bool task_dac_is_enabled(void)
{
	return task_dac_dta.enabled;
}

signal_config_t task_dac_get_config(void)
{
	return task_dac_dta.pending_cfg;
}

/********************** end of file ******************************************/
