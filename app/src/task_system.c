/*
 * Copyright (c) 2026 Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * @author : Juan Manuel Cruz <jcruz@fi.uba.ar> <jcruz@frba.utn.edu.ar>
 */

/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"
#include <stdio.h>
#include <string.h>

/* Demo includes */
#include "logger.h"
#include "dwt.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"

#include "task_actuator_attribute.h"
#include "task_actuator_interface.h"
#include "task_display_attribute.h"
#include "task_display_interface.h"
#include "task_system_attribute.h"
#include "task_system_interface.h"
#include "task_dac.h"

/********************** macros and definitions *******************************/
#define DEL_SYS_MIN			0ul
#define DEL_SYS_MED			250ul
#define DEL_SYS_MAX			500ul

/* Modes to excite Task System */
typedef enum task_system_mode {NORMAL, SETUP, MODE_QTY} task_system_mode_t;

#define SYSTEM_DTA_QTY	MODE_QTY

/********************** internal data declaration ****************************/
task_system_dta_t task_system_dta_list[SYSTEM_DTA_QTY];

/********************** internal functions declaration ***********************/
void		task_system_normal_statechart(void);
void		task_system_setup_statechart(void);
void		task_system_menu_display(const task_system_dta_t *p_dta);
void		task_system_set_mode(task_system_mode_t);
static void	task_system_sync_dac(const signal_cfg_t *p_sig);

/********************** internal data definition *****************************/
const char *p_task_system 		= "Task System (System Statechart)";
const char *p_task_system_ 		= "Non-Blocking Code";
const char *p_task_system__ 	= "(Update by Time Code, period = 1mS)";

/********************** external data declaration ****************************/
task_system_mode_t g_task_system_mode;

/********************** internal functions definition ************************/
static void task_system_sync_dac(const signal_cfg_t *p_sig)
{
	int32_t dac_offset_mv;

	if (NULL == p_sig)
	{
		return;
	}

	switch (p_sig->waveform)
	{
		case MENU_WAVE_SIN:
			task_dac_set_wave(WAVE_SINE);
			task_dac_set_freq(p_sig->freq_hz);
			task_dac_set_amplitude_mv(p_sig->amplitude_mv);
			task_dac_set_duty(50U);
			break;

		case MENU_WAVE_SQUARE:
			task_dac_set_wave(WAVE_SQUARE);
			task_dac_set_freq(p_sig->freq_hz);
			task_dac_set_amplitude_mv(p_sig->amplitude_mv);
			task_dac_set_duty(50U);
			break;

		case MENU_WAVE_SAWTOOTH:
			task_dac_set_wave(WAVE_TRIANGLE);
			task_dac_set_freq(p_sig->freq_hz);
			task_dac_set_amplitude_mv(p_sig->amplitude_mv);
			task_dac_set_duty(99U);
			break;

		case MENU_WAVE_EXP:
			task_dac_set_wave(WAVE_EXPONENTIAL);
			task_dac_set_freq(p_sig->freq_hz);
			task_dac_set_amplitude_mv(p_sig->amplitude_mv);
			task_dac_set_duty(50U);
			break;

		case MENU_WAVE_PULSE:
		{
			uint32_t freq_hz = (0U < p_sig->pulse_period_us) ? (1000000UL / p_sig->pulse_period_us) : 1U;

			task_dac_set_wave(WAVE_PULSE);
			task_dac_set_freq(freq_hz);
			task_dac_set_amplitude_mv(p_sig->amplitude_mv);
			task_dac_set_duty(p_sig->pulse_duty_pct);
			break;
		}

		case MENU_WAVE_GAUSS:
			task_dac_set_wave(WAVE_GAUSSIAN_NOISE);
			task_dac_set_amplitude_mv(p_sig->gauss_rms_mv);
			break;

		case MENU_WAVE_RECT:
			if (RECT_MODE_HALF == p_sig->rect_mode)
			{
				task_dac_set_wave(WAVE_HALF_RECT_SINE);
			}
			else
			{
				task_dac_set_wave(WAVE_FULL_RECT_SINE);
			}
			task_dac_set_freq(p_sig->freq_hz);
			task_dac_set_amplitude_mv(p_sig->amplitude_mv);
			task_dac_set_duty(50U);
			break;

		default:
			task_dac_set_wave(WAVE_SINE);
			break;
	}

	/* Desplaza el offset AC con signo alrededor del punto medio unipolar del DAC (1650 mV) */
	dac_offset_mv = (int32_t)(SIG_GEN_DAC_VREF_MV / 2U) + (int32_t)p_sig->offset_mv;
	if (0 > dac_offset_mv)
	{
		dac_offset_mv = 0;
	}
	else if ((int32_t)SIG_GEN_DAC_VREF_MV < dac_offset_mv)
	{
		dac_offset_mv = (int32_t)SIG_GEN_DAC_VREF_MV;
	}
	task_dac_set_offset_mv((uint16_t)dac_offset_mv);
}

/********************** external functions definition ************************/
void task_system_init(void *parameters)
{
	uint32_t index;
	task_system_dta_t 	*p_task_system_dta;
	task_system_st_t	state;
	task_system_ev_t	event;
	bool b_event;

	/* Print out: Task Initialized */
	LOGGER_INFO(" ");
	LOGGER_INFO("  %s is running - Tick [mS] = %lu", GET_NAME(task_system_init), HAL_GetTick());
	LOGGER_INFO("   %s is a %s", GET_NAME(task_system), p_task_system);
	LOGGER_INFO("   %s is a %s", GET_NAME(task_system), p_task_system_);
	LOGGER_INFO("   %s is a %s", GET_NAME(task_system), p_task_system__);

	init_event_task_system();

	for (index = 0; SYSTEM_DTA_QTY > index; index++)
	{
		/* Update Task System Data Pointer */
		p_task_system_dta = &task_system_dta_list[index];

		/* Init & Print out: Task execution FSM */
		state = ST_SYS_IDLE;
		p_task_system_dta->state = state;

		event = EV_SYS_IDLE;
		p_task_system_dta->event = event;

		b_event = false;
		p_task_system_dta->flag = b_event;

		LOGGER_INFO(" ");
		LOGGER_INFO("   %s = %lu   %s = %lu   %s = %s",
					GET_NAME(state), (uint32_t)state,
					GET_NAME(event), (uint32_t)event,
					GET_NAME(b_event), (b_event ? "true" : "false"));
	}

	put_event_task_display(0, 0, "task_system_mode");
	put_event_task_display(0, 1, " NORMAL         ");

	/* Inicialización de datos del generador en espacio SETUP */
	p_task_system_dta = &task_system_dta_list[SETUP];
	memset(p_task_system_dta, 0, sizeof(task_system_dta_t));

	p_task_system_dta->state = ST_MENU_MAIN;
	p_task_system_dta->return_state = ST_MENU_MAIN;
	p_task_system_dta->active_signal.waveform = MENU_WAVE_SIN;
	p_task_system_dta->active_signal.amplitude_mv = 1000;
	p_task_system_dta->active_signal.freq_hz = 1000;
	p_task_system_dta->active_signal.offset_mv = 0;
	p_task_system_dta->active_signal.exp_alpha = 100;
	p_task_system_dta->active_signal.exp_dir = EXP_RISE;
	p_task_system_dta->active_signal.pulse_period_us = 1000;
	p_task_system_dta->active_signal.pulse_duty_pct = 50;
	p_task_system_dta->active_signal.gauss_rms_mv = 500;
	p_task_system_dta->active_signal.gauss_range_mv = 1000;
	p_task_system_dta->active_signal.rect_polarity = RECT_POL_POS;
	p_task_system_dta->active_signal.rect_mode = RECT_MODE_FULL;
	p_task_system_dta->active_signal.valid = true;

	/* Sincroniza la señal inicial con el DAC y habilita la salida */
	task_system_sync_dac(&p_task_system_dta->active_signal);
	task_dac_set_enabled(true);

	task_system_set_mode(NORMAL);
}

void task_system_update(void *parameters)
{
	/* Run Task Statechart */
	switch (g_task_system_mode)
	{
		case NORMAL:
			task_system_normal_statechart();
			break;

		case SETUP:
			task_system_setup_statechart();
			break;

		default:
			task_system_set_mode(NORMAL);
			break;
	}
}

void task_system_normal_statechart(void)
{
	task_system_dta_t *p_task_system_dta;

	/* Update Task System Data Pointer */
	p_task_system_dta = &task_system_dta_list[NORMAL];

	if (true == any_event_task_system())
	{
		p_task_system_dta->flag = true;
		p_task_system_dta->event = get_event_task_system();
	}

	switch (p_task_system_dta->state)
	{
		case ST_SYS_IDLE:

			if ((true == p_task_system_dta->flag) && (EV_SYS_BTN_A == p_task_system_dta->event))
			{
				p_task_system_dta->flag = false;
				put_event_task_actuator(EV_LED_ACTIVE, ID_LED_A);
				p_task_system_dta->state = ST_SYS_ACTIVE;

				task_system_dta_list[SETUP].state = ST_MENU_MAIN;
				task_system_menu_display(&task_system_dta_list[SETUP]);

				task_system_set_mode(SETUP);
			}
			else if ((true == p_task_system_dta->flag) && (EV_SYS_ACTIVE == p_task_system_dta->event))
			{
				p_task_system_dta->flag = false;
				put_event_task_actuator(EV_LED_ACTIVE, ID_LED_A);
				task_dac_set_enabled(true);
				p_task_system_dta->state = ST_SYS_ACTIVE;
			}
			break;

		case ST_SYS_ACTIVE:

			if ((true == p_task_system_dta->flag) && (EV_SYS_IDLE == p_task_system_dta->event))
			{
				p_task_system_dta->flag = false;
				put_event_task_actuator(EV_LED_IDLE, ID_LED_A);
				task_dac_set_enabled(false);
				p_task_system_dta->state = ST_SYS_IDLE;
			}
			break;

		default:

			p_task_system_dta->tick  = DEL_SYS_MIN;
			p_task_system_dta->state = ST_SYS_IDLE;
			p_task_system_dta->event = EV_SYS_IDLE;
			p_task_system_dta->flag = false;
			break;
	}
}

void task_system_setup_statechart(void)
{
	task_system_dta_t *p_dta = &task_system_dta_list[SETUP];
	signal_cfg_t prev_signal;

	/* Lectura de evento desde la cola del sistema */
	if (true == any_event_task_system())
	{
		p_dta->flag = true;
		p_dta->event = get_event_task_system();
	}

	if (false == p_dta->flag)
	{
		return;
	}

	p_dta->flag = false;
	task_system_ev_t event = p_dta->event;
	prev_signal = p_dta->active_signal;

	switch (p_dta->state)
	{
		/* ---------------- NIVEL 0: MAIN ---------------- */
		case ST_MENU_MAIN:
			if (EV_SYS_ENTER == event) {
				p_dta->state = ST_MENU_WAVEFORM;
			} else if (EV_SYS_ESCAPE == event) {
				put_event_task_actuator(EV_LED_IDLE, ID_LED_A);
				put_event_task_display(0, 0, "task_system_mode");
				put_event_task_display(0, 1, " NORMAL         ");
				task_system_dta_list[NORMAL].state = ST_SYS_IDLE;
				task_system_set_mode(NORMAL);
				return;
			}
			break;

		/* ---------------- NIVEL 1: PRINCIPAL ---------------- */
		case ST_MENU_WAVEFORM:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_LOAD_SIG;
			} else if (EV_SYS_ENTER == event) {
				p_dta->state = ST_MENU_CLASSIC;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_MAIN;
			}
			break;

		case ST_MENU_LOAD_SIG:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_BLUETOOTH;
			} else if (EV_SYS_ENTER == event) {
				p_dta->load_slot_idx = 0;
				p_dta->state = ST_MENU_LOAD_SLOT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_MAIN;
			}
			break;

		case ST_MENU_BLUETOOTH:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_WAVEFORM;
			} else if (EV_SYS_ENTER == event) {
				p_dta->bluetooth_on = !p_dta->bluetooth_on;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_MAIN;
			}
			break;

		/* ---------------- NIVEL 2: LOAD (1..15) ---------------- */
		case ST_MENU_LOAD_SLOT:
			if (EV_SYS_NEXT == event) {
				p_dta->load_slot_idx = (p_dta->load_slot_idx + 1) % SAVED_SLOTS_QTY;
			} else if (EV_SYS_ENTER == event) {
				if (true == p_dta->saved_signals[p_dta->load_slot_idx].valid) {
					p_dta->active_signal = p_dta->saved_signals[p_dta->load_slot_idx];
				}
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_LOAD_SIG;
			}
			break;

		/* ---------------- NIVEL 2: SAVE (1..15) ---------------- */
		case ST_MENU_SAVE_SLOT:
			if (EV_SYS_NEXT == event) {
				p_dta->save_slot_idx = (p_dta->save_slot_idx + 1) % SAVED_SLOTS_QTY;
			} else if (EV_SYS_ENTER == event) {
				p_dta->active_signal.valid = true;
				p_dta->saved_signals[p_dta->save_slot_idx] = p_dta->active_signal;
				p_dta->state = p_dta->return_state;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = p_dta->return_state;
			}
			break;

		/* ---------------- NIVEL 2: WAVE FORM ---------------- */
		case ST_MENU_CLASSIC:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SPECIAL;
			} else if (EV_SYS_ENTER == event) {
				p_dta->state = ST_MENU_SIN;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_WAVEFORM;
			}
			break;

		case ST_MENU_SPECIAL:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_CLASSIC;
			} else if (EV_SYS_ENTER == event) {
				p_dta->state = ST_MENU_EXP;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_WAVEFORM;
			}
			break;

		/* ---------------- NIVEL 3: CLASSIC ---------------- */
		case ST_MENU_SIN:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SQUARE;
			} else if (EV_SYS_ENTER == event) {
				p_dta->active_signal.waveform = MENU_WAVE_SIN;
				p_dta->state = ST_MENU_SIN_AMP;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_CLASSIC;
			}
			break;

		case ST_MENU_SQUARE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SAWTOOTH;
			} else if (EV_SYS_ENTER == event) {
				p_dta->active_signal.waveform = MENU_WAVE_SQUARE;
				p_dta->state = ST_MENU_SQR_AMP;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_CLASSIC;
			}
			break;

		case ST_MENU_SAWTOOTH:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SIN;
			} else if (EV_SYS_ENTER == event) {
				p_dta->active_signal.waveform = MENU_WAVE_SAWTOOTH;
				p_dta->state = ST_MENU_SWT_AMP;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_CLASSIC;
			}
			break;

		/* ---------------- NIVEL 3: SPECIAL ---------------- */
		case ST_MENU_EXP:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_PULSE;
			} else if (EV_SYS_ENTER == event) {
				p_dta->active_signal.waveform = MENU_WAVE_EXP;
				p_dta->state = ST_MENU_EXP_AMP;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SPECIAL;
			}
			break;

		case ST_MENU_PULSE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_GAUSS;
			} else if (EV_SYS_ENTER == event) {
				p_dta->active_signal.waveform = MENU_WAVE_PULSE;
				p_dta->state = ST_MENU_PULSE_AMP;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SPECIAL;
			}
			break;

		case ST_MENU_GAUSS:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_RECT;
			} else if (EV_SYS_ENTER == event) {
				p_dta->active_signal.waveform = MENU_WAVE_GAUSS;
				p_dta->state = ST_MENU_GAUSS_RMS;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SPECIAL;
			}
			break;

		case ST_MENU_RECT:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_EXP;
			} else if (EV_SYS_ENTER == event) {
				p_dta->active_signal.waveform = MENU_WAVE_RECT;
				p_dta->state = ST_MENU_RECT_AMP;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SPECIAL;
			}
			break;

		/* ---------------- NIVEL 4: PARÁMETROS SIN ---------------- */
		case ST_MENU_SIN_AMP:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SIN_FREQ;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SIN;
			}
			break;

		case ST_MENU_SIN_FREQ:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SIN_OFFSET;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SIN;
			}
			break;

		case ST_MENU_SIN_OFFSET:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SIN_SAVE;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SIN;
			}
			break;

		case ST_MENU_SIN_SAVE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SIN_AMP;
			} else if (EV_SYS_ENTER == event) {
				p_dta->return_state = ST_MENU_SIN_SAVE;
				p_dta->state = ST_MENU_SAVE_SLOT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SIN;
			}
			break;

		/* ---------------- NIVEL 4: PARÁMETROS SQUARE ---------------- */
		case ST_MENU_SQR_AMP:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SQR_FREQ;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SQUARE;
			}
			break;

		case ST_MENU_SQR_FREQ:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SQR_OFFSET;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SQUARE;
			}
			break;

		case ST_MENU_SQR_OFFSET:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SQR_SAVE;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SQUARE;
			}
			break;

		case ST_MENU_SQR_SAVE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SQR_AMP;
			} else if (EV_SYS_ENTER == event) {
				p_dta->return_state = ST_MENU_SQR_SAVE;
				p_dta->state = ST_MENU_SAVE_SLOT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SQUARE;
			}
			break;

		/* ---------------- NIVEL 4: PARÁMETROS SAWTOOTH ---------------- */
		case ST_MENU_SWT_AMP:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SWT_FREQ;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SAWTOOTH;
			}
			break;

		case ST_MENU_SWT_FREQ:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SWT_OFFSET;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SAWTOOTH;
			}
			break;

		case ST_MENU_SWT_OFFSET:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SWT_SAVE;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SAWTOOTH;
			}
			break;

		case ST_MENU_SWT_SAVE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_SWT_AMP;
			} else if (EV_SYS_ENTER == event) {
				p_dta->return_state = ST_MENU_SWT_SAVE;
				p_dta->state = ST_MENU_SAVE_SLOT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_SAWTOOTH;
			}
			break;

		/* ---------------- NIVEL 4: PARÁMETROS EXP ---------------- */
		case ST_MENU_EXP_AMP:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_EXP_ALPHA;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_EXP;
			}
			break;

		case ST_MENU_EXP_ALPHA:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_EXP_RISE_FALL;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_EXP;
			}
			break;

		case ST_MENU_EXP_RISE_FALL:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_EXP_SAVE;
			} else if (EV_SYS_ENTER == event) {
				p_dta->state = ST_MENU_EXP_RISE_FALL_EDIT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_EXP;
			}
			break;

		case ST_MENU_EXP_RISE_FALL_EDIT:
			if (EV_SYS_NEXT == event) {
				p_dta->active_signal.exp_dir = (EXP_RISE == p_dta->active_signal.exp_dir) ? EXP_FALL : EXP_RISE;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_EXP_RISE_FALL;
			}
			break;

		case ST_MENU_EXP_SAVE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_EXP_AMP;
			} else if (EV_SYS_ENTER == event) {
				p_dta->return_state = ST_MENU_EXP_SAVE;
				p_dta->state = ST_MENU_SAVE_SLOT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_EXP;
			}
			break;

		/* ---------------- NIVEL 4: PARÁMETROS PULSE ---------------- */
		case ST_MENU_PULSE_AMP:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_PULSE_PERIOD;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_PULSE;
			}
			break;

		case ST_MENU_PULSE_PERIOD:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_PULSE_DUTY;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_PULSE;
			}
			break;

		case ST_MENU_PULSE_DUTY:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_PULSE_SAVE;
			} else if (EV_SYS_ENTER == event) {
				p_dta->state = ST_MENU_PULSE_DUTY_EDIT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_PULSE;
			}
			break;

		case ST_MENU_PULSE_DUTY_EDIT:
			if (EV_SYS_NEXT == event) {
				if (90 <= p_dta->active_signal.pulse_duty_pct) {
					p_dta->active_signal.pulse_duty_pct = 10;
				} else {
					p_dta->active_signal.pulse_duty_pct += 10;
				}
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_PULSE_DUTY;
			}
			break;

		case ST_MENU_PULSE_SAVE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_PULSE_AMP;
			} else if (EV_SYS_ENTER == event) {
				p_dta->return_state = ST_MENU_PULSE_SAVE;
				p_dta->state = ST_MENU_SAVE_SLOT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_PULSE;
			}
			break;

		/* ---------------- NIVEL 4: PARÁMETROS GAUSS ---------------- */
		case ST_MENU_GAUSS_RMS:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_GAUSS_RANGE;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_GAUSS;
			}
			break;

		case ST_MENU_GAUSS_RANGE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_GAUSS_OFFSET;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_GAUSS;
			}
			break;

		case ST_MENU_GAUSS_OFFSET:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_GAUSS_SAVE;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_GAUSS;
			}
			break;

		case ST_MENU_GAUSS_SAVE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_GAUSS_RMS;
			} else if (EV_SYS_ENTER == event) {
				p_dta->return_state = ST_MENU_GAUSS_SAVE;
				p_dta->state = ST_MENU_SAVE_SLOT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_GAUSS;
			}
			break;

		/* ---------------- NIVEL 4: PARÁMETROS RECT ---------------- */
		case ST_MENU_RECT_AMP:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_RECT_FREQ;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_RECT;
			}
			break;

		case ST_MENU_RECT_FREQ:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_RECT_OFFSET;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_RECT;
			}
			break;

		case ST_MENU_RECT_OFFSET:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_RECT_POLARITY;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_RECT;
			}
			break;

		case ST_MENU_RECT_POLARITY:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_RECT_MODE;
			} else if (EV_SYS_ENTER == event) {
				p_dta->state = ST_MENU_RECT_POLARITY_EDIT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_RECT;
			}
			break;

		case ST_MENU_RECT_POLARITY_EDIT:
			if (EV_SYS_NEXT == event) {
				p_dta->active_signal.rect_polarity = (RECT_POL_POS == p_dta->active_signal.rect_polarity) ? RECT_POL_NEG : RECT_POL_POS;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_RECT_POLARITY;
			}
			break;

		case ST_MENU_RECT_MODE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_RECT_SAVE;
			} else if (EV_SYS_ENTER == event) {
				p_dta->state = ST_MENU_RECT_MODE_EDIT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_RECT;
			}
			break;

		case ST_MENU_RECT_MODE_EDIT:
			if (EV_SYS_NEXT == event) {
				p_dta->active_signal.rect_mode = (RECT_MODE_HALF == p_dta->active_signal.rect_mode) ? RECT_MODE_FULL : RECT_MODE_HALF;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_RECT_MODE;
			}
			break;

		case ST_MENU_RECT_SAVE:
			if (EV_SYS_NEXT == event) {
				p_dta->state = ST_MENU_RECT_AMP;
			} else if (EV_SYS_ENTER == event) {
				p_dta->return_state = ST_MENU_RECT_SAVE;
				p_dta->state = ST_MENU_SAVE_SLOT;
			} else if (EV_SYS_ESCAPE == event) {
				p_dta->state = ST_MENU_RECT;
			}
			break;

		default:
			p_dta->state = ST_MENU_MAIN;
			break;
	}

	/* Actualiza el generador DDS únicamente si se modificó la señal activa */
	if (0 != memcmp(&prev_signal, &p_dta->active_signal, sizeof(signal_cfg_t)))
	{
		task_system_sync_dac(&p_dta->active_signal);
	}

	task_system_menu_display(p_dta);
}

void task_system_menu_display(const task_system_dta_t *p_dta)
{
	char line0[COLUMNS + 1];
	char line1[COLUMNS + 1];
	char tmp[COLUMNS + 1];

	snprintf(line0, sizeof(line0), "%-16s", "Func Generator");
	snprintf(line1, sizeof(line1), "%-16s", "");

	switch (p_dta->state)
	{
		case ST_MENU_MAIN:
			snprintf(line0, sizeof(line0), "%-16s", "Start / Main");
			snprintf(line1, sizeof(line1), "%-16s", "> Press Enter");
			break;

		case ST_MENU_WAVEFORM:
			snprintf(line0, sizeof(line0), "%-16s", "Main Menu");
			snprintf(line1, sizeof(line1), "%-16s", "> Wave Form");
			break;

		case ST_MENU_LOAD_SIG:
			snprintf(line0, sizeof(line0), "%-16s", "Main Menu");
			snprintf(line1, sizeof(line1), "%-16s", "> Load Sig");
			break;

		case ST_MENU_BLUETOOTH:
			snprintf(line0, sizeof(line0), "%-16s", "Main Menu");
			snprintf(tmp, sizeof(tmp), "> BT: %s", p_dta->bluetooth_on ? "ON" : "OFF");
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_LOAD_SLOT:
			snprintf(line0, sizeof(line0), "%-16s", "Load Signal");
			snprintf(tmp, sizeof(tmp), "> Load %u %s",
					 (unsigned int)(p_dta->load_slot_idx + 1),
					 p_dta->saved_signals[p_dta->load_slot_idx].valid ? "[OK]" : "[--]");
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SAVE_SLOT:
			snprintf(line0, sizeof(line0), "%-16s", "Save to Slot");
			snprintf(tmp, sizeof(tmp), "> Slot %u", (unsigned int)(p_dta->save_slot_idx + 1));
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_CLASSIC:
			snprintf(line0, sizeof(line0), "%-16s", "Wave Form");
			snprintf(line1, sizeof(line1), "%-16s", "> Classic");
			break;

		case ST_MENU_SPECIAL:
			snprintf(line0, sizeof(line0), "%-16s", "Wave Form");
			snprintf(line1, sizeof(line1), "%-16s", "> Special");
			break;

		case ST_MENU_SIN:
			snprintf(line0, sizeof(line0), "%-16s", "Classic");
			snprintf(line1, sizeof(line1), "%-16s", "> Sin");
			break;

		case ST_MENU_SQUARE:
			snprintf(line0, sizeof(line0), "%-16s", "Classic");
			snprintf(line1, sizeof(line1), "%-16s", "> Square");
			break;

		case ST_MENU_SAWTOOTH:
			snprintf(line0, sizeof(line0), "%-16s", "Classic");
			snprintf(line1, sizeof(line1), "%-16s", "> Sawtooth");
			break;

		case ST_MENU_EXP:
			snprintf(line0, sizeof(line0), "%-16s", "Special");
			snprintf(line1, sizeof(line1), "%-16s", "> Exp");
			break;

		case ST_MENU_PULSE:
			snprintf(line0, sizeof(line0), "%-16s", "Special");
			snprintf(line1, sizeof(line1), "%-16s", "> Pulse");
			break;

		case ST_MENU_GAUSS:
			snprintf(line0, sizeof(line0), "%-16s", "Special");
			snprintf(line1, sizeof(line1), "%-16s", "> Gauss Noise");
			break;

		case ST_MENU_RECT:
			snprintf(line0, sizeof(line0), "%-16s", "Special");
			snprintf(line1, sizeof(line1), "%-16s", "> Rect");
			break;

		/* --- Parámetros Sin --- */
		case ST_MENU_SIN_AMP:
			snprintf(line0, sizeof(line0), "%-16s", "Sin Params");
			snprintf(tmp, sizeof(tmp), "> Amp: %umV", p_dta->active_signal.amplitude_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SIN_FREQ:
			snprintf(line0, sizeof(line0), "%-16s", "Sin Params");
			snprintf(tmp, sizeof(tmp), "> Frec: %luHz", (unsigned long)p_dta->active_signal.freq_hz);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SIN_OFFSET:
			snprintf(line0, sizeof(line0), "%-16s", "Sin Params");
			snprintf(tmp, sizeof(tmp), "> Off: %dmV", p_dta->active_signal.offset_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SIN_SAVE:
			snprintf(line0, sizeof(line0), "%-16s", "Sin Params");
			snprintf(line1, sizeof(line1), "%-16s", "> Save config");
			break;

		/* --- Parámetros Square --- */
		case ST_MENU_SQR_AMP:
			snprintf(line0, sizeof(line0), "%-16s", "Square Params");
			snprintf(tmp, sizeof(tmp), "> Amp: %umV", p_dta->active_signal.amplitude_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SQR_FREQ:
			snprintf(line0, sizeof(line0), "%-16s", "Square Params");
			snprintf(tmp, sizeof(tmp), "> Frec: %luHz", (unsigned long)p_dta->active_signal.freq_hz);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SQR_OFFSET:
			snprintf(line0, sizeof(line0), "%-16s", "Square Params");
			snprintf(tmp, sizeof(tmp), "> Off: %dmV", p_dta->active_signal.offset_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SQR_SAVE:
			snprintf(line0, sizeof(line0), "%-16s", "Square Params");
			snprintf(line1, sizeof(line1), "%-16s", "> Save config");
			break;

		/* --- Parámetros Sawtooth --- */
		case ST_MENU_SWT_AMP:
			snprintf(line0, sizeof(line0), "%-16s", "Sawtooth Params");
			snprintf(tmp, sizeof(tmp), "> Amp: %umV", p_dta->active_signal.amplitude_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SWT_FREQ:
			snprintf(line0, sizeof(line0), "%-16s", "Sawtooth Params");
			snprintf(tmp, sizeof(tmp), "> Frec: %luHz", (unsigned long)p_dta->active_signal.freq_hz);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SWT_OFFSET:
			snprintf(line0, sizeof(line0), "%-16s", "Sawtooth Params");
			snprintf(tmp, sizeof(tmp), "> Off: %dmV", p_dta->active_signal.offset_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_SWT_SAVE:
			snprintf(line0, sizeof(line0), "%-16s", "Sawtooth Params");
			snprintf(line1, sizeof(line1), "%-16s", "> Save config");
			break;

		/* --- Parámetros Exp --- */
		case ST_MENU_EXP_AMP:
			snprintf(line0, sizeof(line0), "%-16s", "Exp Params");
			snprintf(tmp, sizeof(tmp), "> Amp: %umV", p_dta->active_signal.amplitude_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_EXP_ALPHA:
			snprintf(line0, sizeof(line0), "%-16s", "Exp Params");
			snprintf(tmp, sizeof(tmp), "> Alpha: %u", p_dta->active_signal.exp_alpha);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_EXP_RISE_FALL:
			snprintf(line0, sizeof(line0), "%-16s", "Exp Params");
			snprintf(tmp, sizeof(tmp), "> %s", (EXP_RISE == p_dta->active_signal.exp_dir) ? "Rise" : "Fall");
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_EXP_RISE_FALL_EDIT:
			snprintf(line0, sizeof(line0), "%-16s", "Edit Rise/Fall");
			snprintf(tmp, sizeof(tmp), "* %s", (EXP_RISE == p_dta->active_signal.exp_dir) ? "Rise" : "Fall");
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_EXP_SAVE:
			snprintf(line0, sizeof(line0), "%-16s", "Exp Params");
			snprintf(line1, sizeof(line1), "%-16s", "> Save");
			break;

		/* --- Parámetros Pulse --- */
		case ST_MENU_PULSE_AMP:
			snprintf(line0, sizeof(line0), "%-16s", "Pulse Params");
			snprintf(tmp, sizeof(tmp), "> Amp: %umV", p_dta->active_signal.amplitude_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_PULSE_PERIOD:
			snprintf(line0, sizeof(line0), "%-16s", "Pulse Params");
			snprintf(tmp, sizeof(tmp), "> Per: %luus", (unsigned long)p_dta->active_signal.pulse_period_us);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_PULSE_DUTY:
			snprintf(line0, sizeof(line0), "%-16s", "Pulse Params");
			snprintf(tmp, sizeof(tmp), "> Duty: %u%%", p_dta->active_signal.pulse_duty_pct);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_PULSE_DUTY_EDIT:
			snprintf(line0, sizeof(line0), "%-16s", "Edit Duty-cycle");
			snprintf(tmp, sizeof(tmp), "* Duty: %u%%", p_dta->active_signal.pulse_duty_pct);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_PULSE_SAVE:
			snprintf(line0, sizeof(line0), "%-16s", "Pulse Params");
			snprintf(line1, sizeof(line1), "%-16s", "> Save");
			break;

		/* --- Parámetros Gauss --- */
		case ST_MENU_GAUSS_RMS:
			snprintf(line0, sizeof(line0), "%-16s", "Gauss Params");
			snprintf(tmp, sizeof(tmp), "> RMS: %umV", p_dta->active_signal.gauss_rms_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_GAUSS_RANGE:
			snprintf(line0, sizeof(line0), "%-16s", "Gauss Params");
			snprintf(tmp, sizeof(tmp), "> Rng: %umV", p_dta->active_signal.gauss_range_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_GAUSS_OFFSET:
			snprintf(line0, sizeof(line0), "%-16s", "Gauss Params");
			snprintf(tmp, sizeof(tmp), "> Off: %dmV", p_dta->active_signal.offset_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_GAUSS_SAVE:
			snprintf(line0, sizeof(line0), "%-16s", "Gauss Params");
			snprintf(line1, sizeof(line1), "%-16s", "> Save");
			break;

		/* --- Parámetros Rect --- */
		case ST_MENU_RECT_AMP:
			snprintf(line0, sizeof(line0), "%-16s", "Rect Params");
			snprintf(tmp, sizeof(tmp), "> Amp: %umV", p_dta->active_signal.amplitude_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_RECT_FREQ:
			snprintf(line0, sizeof(line0), "%-16s", "Rect Params");
			snprintf(tmp, sizeof(tmp), "> Frec: %luHz", (unsigned long)p_dta->active_signal.freq_hz);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_RECT_OFFSET:
			snprintf(line0, sizeof(line0), "%-16s", "Rect Params");
			snprintf(tmp, sizeof(tmp), "> Off: %dmV", p_dta->active_signal.offset_mv);
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_RECT_POLARITY:
			snprintf(line0, sizeof(line0), "%-16s", "Rect Params");
			snprintf(tmp, sizeof(tmp), "> Pol: %s", (RECT_POL_POS == p_dta->active_signal.rect_polarity) ? "Pos" : "Neg");
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_RECT_POLARITY_EDIT:
			snprintf(line0, sizeof(line0), "%-16s", "Edit Polarity");
			snprintf(tmp, sizeof(tmp), "* Pol: %s", (RECT_POL_POS == p_dta->active_signal.rect_polarity) ? "Pos" : "Neg");
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_RECT_MODE:
			snprintf(line0, sizeof(line0), "%-16s", "Rect Params");
			snprintf(tmp, sizeof(tmp), "> Mode: %s", (RECT_MODE_HALF == p_dta->active_signal.rect_mode) ? "Half" : "Full");
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_RECT_MODE_EDIT:
			snprintf(line0, sizeof(line0), "%-16s", "Edit Half/Full");
			snprintf(tmp, sizeof(tmp), "* Mode: %s", (RECT_MODE_HALF == p_dta->active_signal.rect_mode) ? "Half" : "Full");
			snprintf(line1, sizeof(line1), "%-16s", tmp);
			break;

		case ST_MENU_RECT_SAVE:
			snprintf(line0, sizeof(line0), "%-16s", "Rect Params");
			snprintf(line1, sizeof(line1), "%-16s", "> Save");
			break;

		default:
			break;
	}

	put_event_task_display(0, 0, line0);
	put_event_task_display(0, 1, line1);
}

void task_system_set_mode(task_system_mode_t task_system_mode)
{
	g_task_system_mode = task_system_mode;
}

/********************** end of file ******************************************/
