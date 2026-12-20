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

#ifndef TASK_SYSTEM_ATTRIBUTE_H_
#define TASK_SYSTEM_ATTRIBUTE_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/
#include <stdint.h>
#include <stdbool.h>

/********************** macros ***********************************************/
#define SAVED_SLOTS_QTY		(15ul)

/********************** typedef **********************************************/
/* Events to excite Task System */
typedef enum task_system_ev {
	EV_SYS_IDLE,
	EV_SYS_ACTIVE,
	EV_SYS_BTN_A,
	EV_SYS_ENTER,
	EV_SYS_NEXT,
	EV_SYS_ESCAPE
} task_system_ev_t;

/* State of Task System */
typedef enum task_system_st {
	/* Modo NORMAL */
	ST_SYS_IDLE,
	ST_SYS_ACTIVE,

	/* Nivel 0 - Main */
	ST_MENU_MAIN,

	/* Nivel 1 - Categorías principales */
	ST_MENU_WAVEFORM,
	ST_MENU_LOAD_SIG,
	ST_MENU_BLUETOOTH,

	/* Nivel 2 - Wave Form */
	ST_MENU_CLASSIC,
	ST_MENU_SPECIAL,

	/* Nivel 2 - Load / Save Sig (Slots 1 a 15) */
	ST_MENU_LOAD_SLOT,
	ST_MENU_SAVE_SLOT,

	/* Nivel 3 - Classic */
	ST_MENU_SIN,
	ST_MENU_SQUARE,
	ST_MENU_SAWTOOTH,

	/* Nivel 3 - Special */
	ST_MENU_EXP,
	ST_MENU_PULSE,
	ST_MENU_GAUSS,
	ST_MENU_RECT,

	/* Nivel 4 - Parámetros Sin */
	ST_MENU_SIN_AMP,
	ST_MENU_SIN_FREQ,
	ST_MENU_SIN_OFFSET,
	ST_MENU_SIN_SAVE,

	/* Nivel 4 - Parámetros Square */
	ST_MENU_SQR_AMP,
	ST_MENU_SQR_FREQ,
	ST_MENU_SQR_OFFSET,
	ST_MENU_SQR_SAVE,

	/* Nivel 4 - Parámetros Sawtooth */
	ST_MENU_SWT_AMP,
	ST_MENU_SWT_FREQ,
	ST_MENU_SWT_OFFSET,
	ST_MENU_SWT_SAVE,

	/* Nivel 4 - Parámetros Exp */
	ST_MENU_EXP_AMP,
	ST_MENU_EXP_ALPHA,
	ST_MENU_EXP_RISE_FALL,
	ST_MENU_EXP_RISE_FALL_EDIT,
	ST_MENU_EXP_SAVE,

	/* Nivel 4 - Parámetros Pulse */
	ST_MENU_PULSE_AMP,
	ST_MENU_PULSE_PERIOD,
	ST_MENU_PULSE_DUTY,
	ST_MENU_PULSE_DUTY_EDIT,
	ST_MENU_PULSE_SAVE,

	/* Nivel 4 - Parámetros Gauss */
	ST_MENU_GAUSS_RMS,
	ST_MENU_GAUSS_RANGE,
	ST_MENU_GAUSS_OFFSET,
	ST_MENU_GAUSS_SAVE,

	/* Nivel 4 - Parámetros Rect */
	ST_MENU_RECT_AMP,
	ST_MENU_RECT_FREQ,
	ST_MENU_RECT_OFFSET,
	ST_MENU_RECT_POLARITY,
	ST_MENU_RECT_POLARITY_EDIT,
	ST_MENU_RECT_MODE,
	ST_MENU_RECT_MODE_EDIT,
	ST_MENU_RECT_SAVE
} task_system_st_t;

/* Tipos de forma de onda del menú (prefijo MENU_ para evitar colisión con signal_gen.h) */
typedef enum {
	MENU_WAVE_SIN = 0,
	MENU_WAVE_SQUARE,
	MENU_WAVE_SAWTOOTH,
	MENU_WAVE_EXP,
	MENU_WAVE_PULSE,
	MENU_WAVE_GAUSS,
	MENU_WAVE_RECT
} waveform_type_t;

/* Variables discretas modificables con Select (EV_SYS_NEXT) */
typedef enum {
	EXP_RISE = 0,
	EXP_FALL
} exp_dir_t;

typedef enum {
	RECT_POL_POS = 0,
	RECT_POL_NEG
} rect_polarity_t;

typedef enum {
	RECT_MODE_HALF = 0,
	RECT_MODE_FULL
} rect_mode_t;

/* Configuración completa de una señal (activa o guardada) */
typedef struct
{
	waveform_type_t	waveform;
	uint16_t		amplitude_mv;
	uint32_t		freq_hz;
	int16_t			offset_mv;

	/* Específicos de Exp */
	uint16_t		exp_alpha;
	exp_dir_t		exp_dir;

	/* Específicos de Pulse */
	uint32_t		pulse_period_us;
	uint8_t			pulse_duty_pct;

	/* Específicos de Gauss */
	uint16_t		gauss_rms_mv;
	uint16_t		gauss_range_mv;

	/* Específicos de Rect */
	rect_polarity_t	rect_polarity;
	rect_mode_t		rect_mode;

	bool			valid;
} signal_cfg_t;

typedef struct
{
	uint32_t			tick;
	task_system_st_t	state;
	task_system_st_t	return_state;
	task_system_ev_t	event;
	bool				flag;

	/* Señal activa y 15 slots guardados */
	signal_cfg_t		active_signal;
	signal_cfg_t		saved_signals[SAVED_SLOTS_QTY];
	uint8_t				save_slot_idx;
	uint8_t				load_slot_idx;

	/* Estado de Bluetooth */
	bool				bluetooth_on;
} task_system_dta_t;

/********************** external data declaration ****************************/
extern task_system_dta_t task_system_dta_list[];

/********************** external functions declaration ***********************/

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* TASK_SYSTEM_ATTRIBUTE_H_ */

/********************** end of file ******************************************/
