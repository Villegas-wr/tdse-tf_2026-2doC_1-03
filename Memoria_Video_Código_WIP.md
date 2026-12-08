<div align="center">

<img width="332" height="116" alt="image" src="https://github.com/user-attachments/assets/4d37edb0-dd1e-4d64-8be6-1043f9219c48" />


# Memoria del Trabajo Final: Generador de funciones

Generador de funciones 

## Autores

| **Apellido, Nombre**                 | **Padrón** |
| ------------------------------------ | ---------- |
| Pollero, Johann Leandro              | 108752     |
| Rivalora Giovannini, Ignacio Martin  | 112199     |
| Villegas, Wanda Rocio                | 113805     |

*Docente:* Cruz, Juan Manuel  
*Tutor:* Lutenberg, Ariel  
*Fecha:* 11/12/2026
*Cuatrimestre de cursada:* 2do cuatrimestre 2026  
*Curso-Grupo:* 1-03


Taller de Sistemas Embebidos (TA134)

Universidad de Buenos Aires | Facultad de Ingeniería

*Trabajo realizado en la Ciudad Autónoma de Buenos Aires para la asignatura TA134*

---

</div>

# Resumen 
En el presente trabajo se presenta el desarrollo de un generador de funciones basado en la placa NUCLEO-F103RB, programada en lenguaje C, orientado a producir señales de prueba para el análisis del comportamiento de circuitos electrónicos. 

El sistema contempla la generación de señales periódicas convencionales, como senoidales, cuadradas y triangulares, así como formas de onda especiales. Se permite configurar los parámetros de las señales: frecuencia, amplitud, *duty-cycle* y *offset*, mediante controles locales.

La arquitectura propuesta incorpora un DAC (Digital-to-Analog Converter, Conversor Digital-Analógico) externo para la generación de señales, una pantalla OLED para visualización de información y un módulo Bluetooth HM-10 para la comunicación con un dispositivo externo. Además, se contempla el uso de memoria no volátil destinada al almacenamiento de formas de onda especiales o customizadas por el usuario. 

# Registro de Versiones
*Historial de revisiones del documento.*

La Tabla 0.1 resume el historial de revisiones y entregas de esta memoria.

| Revisión | Cambios realizados | Fecha |
| :---: | --- | :---: |
| 1.0 | Entrega N°1 | 11/12/2026 |


<em>Tabla 0.1 — Registro de versiones del documento.</em><br><br>

# Índice General

- [Capítulo 1: Introducción general](#capítulo-1-introducción-general)
  - [1.1 Análisis de necesidad y objetivo](#11-análisis-de-necesidad-y-objetivo)
  - [1.2 Prototipo a desarrollar y alcance](#12-Prototipo-a-desarrollado-y-alcance)
- [Capítulo 2: Información especifica](#capítulo-2-introducción-específica)
  - [2.1 Requisitos del sistema](#21-requisitos-del-sistema)
  - [2.2 Casos de uso](#22-casos-de-uso)
  - [2.3 Descripción de módulos y tecnologías utilizadas](#23-descripción-de-módulos-y-tecnologías-utilizadas)
- [Capítulo 3: Diseño e implementación](#capítulo-3-diseño-e-implementación)
  - [3.1 Arquitectura de Hardware](#31-arquitectura-de-hardware)
  - [3.2 Diseño de Firmware (Máquinas de Estado)](#32-diseño-de-firmware-máquinas-de-estado)
  - [3.3 Esquema Eléctrico y Vistas de Cableado](#33-esquema-eléctrico-y-vistas-de-cableado)
  - [3.4 Aplicación Web](#34-aplicación-web)
- [Capítulo 4: Ensayos y resultados](#capítulo-4-ensayos-y-resultados)
  - [4.1 Pruebas de integración Hardware-Software](#41-pruebas-de-integración-hardware-software)
  - [4.2 Pruebas de campo simuladas](#42-pruebas-de-campo-simuladas)
- [Capítulo 5: Conclusiones](#capítulo-5-conclusiones)
- [Capítulo 6: Uso de herramientas de inteligencia artificial](#capítulo-6-uso-de-herramientas-de-inteligencia-artificial)
- [Capítulo 7: Bibliografía y referencias](#capítulo-7-bibliografía-y-referencias)

---

## Capítulo 1: Introducción general

### 1.1 Análisis de necesidad y objetivo
Un generador de funciones es un instrumento electrónico capaz de producir señales eléctricas con formas de onda y parámetros controlados. Es utilizado para estimular circuitos electrónicos y analizar su comportamiento ante distintas condiciones de entrada. 

Aunque existen instrumentos comerciales que cumplen estas funciones, el desarrollo de un prototipo propio permite estudiar e integrar los principios de generación digital de señales, adquisición analógica y control mediante sistemas embebidos. 

El objetivo de este trabajo fue abordar el diseño y desarrollo de un prototipo de generador de funciones utilizando la placa NUCLEO-F103RB como unidad de procesamiento y control. 

La propuesta contempló tres formas de onda convencionales: senoidal, cuadrada y triangular, además de un conjunto de señales especiales como exponenciales periódicas, pulsos, sumas de senoidales, ruido gaussiano y senoidales rectificadas. 

También permitir la configuración de los parámetros considerados para la configuración fueron la frecuencia, la amplitud, el ciclo de trabajo (*duty-cycle*) en las señales que corresponda, y el nivel de continua (*offset*). 

Se planteó la configuración local mediante potenciómetros y pulsadores, acompañada por una interfaz visual con una pantalla OLED para la visualización de información y un módulo Bluetooth para la configuración remota del prototipo. 

### 1.2 Funcionamiento de generador de funciones
Los generadores comerciales permiten seleccionar distintas formas de onda que generalmente son: senoidales, cuadradas, triangulares, rampas y pulsos. Además, ofrecen controles para modificar parámetros como la frecuencia, la amplitud y el nivel de continua (*offset*). En las señales de pulsos también es posible ajustar el ciclo de trabajo (*duty cycle*) [2].

La Figura 1.1 presenta un ejemplo de generador de funciones comercial, en el cual pueden identificarse la pantalla de visualización, los controles de configuración y los conectores utilizados para entregar las señales eléctricas.

<img width="1200" height="579" alt="image" src="https://github.com/user-attachments/assets/13ffdc88-b59d-438a-ba2e-cabbacfef748" />

Figura 1.1: Generador de funciones arbitrarias Rigol DG1022Z de la serie DG1000Z del fabricante SiFi de Rigol.

#### 1.2.1 Principio de funcionamiento
En los generadores digitales es habitual utilizar síntesis digital directa (DDS, Direct Digital Synthesis). Esta técnica permite obtener señales periódicas mediante una representación digital de la forma de onda y una referencia temporal controlada. Los valores digitales resultantes son posteriormente convertidos en una señal analógica mediante un conversor digital-analógico (DAC, Digital-to-Analog Converter) [1].

La señal obtenida en la salida del DAC presenta niveles de tensión discretos. Por este motivo, se utilizan etapas de filtrado y acondicionamiento analógico para atenuar componentes no deseadas, adaptar la amplitud y entregar la señal al circuito bajo ensayo.

El principio general de funcionamiento de un generador digital se representa en la Figura 1.2.

<img width="882" height="553" alt="image" src="https://github.com/user-attachments/assets/765d2091-c9d3-4310-a3ce-7bc914992c3f" />

Figura 1.2: Principio de funcionamiento de un generador digital de señales.

#### 1.2.2 Configuración de las señales
Los generadores comerciales permiten modificar las características de las señales en un panel para el usuario. Siendo los principales parámetros configurables son:

- Frecuencia: indica la cantidad de ciclos que se producen por segundo y se expresa en hertz (Hz).

- Amplitud: representa la magnitud de la señal, que puede especificarse mediante su valor pico o pico a pico.

- Nivel de continua (*Offset*): corresponde a la componente continua que desplaza verticalmente la forma de onda.

- Ciclo de trabajo (*Duty cycle*): indica la proporción del período durante la cual una señal de pulsos permanece en su nivel activo.

#### 1.2.3 Características y limitaciones de los generadores comerciales

La calidad de la señal producida depende tanto del método de generación como de las características de los circuitos utilizados.

En un generador digital, lo más importante en la resolución es el DAC, el cuál determina la cantidad de niveles discretos de tensión disponibles. Para un conversor ideal de (N) bits, el número de niveles posibles es:

´[L=2N]´

Con una mayor resolución se puede  representar variaciones de tensión más pequeñas dentro de un mismo rango de salida [1].

Otro parámetro importante es el ancho de banda, que se encarga de limitar las frecuencias que el instrumento puede entregar sin una atenuación significativa y afecta especialmente la reproducción de señales cuadradas y pulsos, debido a su contenido armónico [1].

Asimismo, debe considerarse la impedancia de salida del instrumento y la carga conectada. Muchos generadores comerciales utilizan una impedancia nominal de salida de 50 Ω. Por este motivo, la tensión indicada por el equipo puede diferir de la tensión efectivamente medida cuando se conecta una carga de alta impedancia, dependiendo de la configuración del instrumento [2].

Finalmente, algunos generadores incorporan la capacidad de producir formas de onda definidas por el usuario, que permiten almacenar y reproducir señales personalizadas.


### 1.3 Justificación de enfoque técnico
Para el desarrollo del generador de funciones se utilizó la placa STM32 NUCLEO-F103RB, basada en un microcontrolador ARM Cortex-M3.
La plataforma dispone de conversores analógico-digitales (ADC), temporizadores, entradas y salidas digitales (GPIO) e interfaces de comunicación, tales como SPI, I²C y UART. Estos recursos permiten implementar una arquitectura de control centralizada, con tareas diferenciadas para el procesamiento de entradas, la generación de señales y la interacción con el usuario.

Dado que el microcontrolador no incorpora un conversor digital-analógico de propósito general, se contempló la utilización de un DAC externo para convertir las muestras digitales en niveles de tensión. La comunicación mediante SPI constituye una alternativa para transmitir las muestras requeridas por la generación de las formas de onda.

Para la configuración local se propuso utilizar potenciómetros conectados a las entradas ADC, complementados con pulsadores para la selección de modos y funciones. Asimismo, se seleccionó una pantalla OLED por su capacidad de representar gráficamente las señales y mostrar sus parámetros característicos.

La incorporación del módulo Bluetooth HM-10 permite disponer de una interfaz de comunicación con dispositivos externos para el envío de comandos y la modificación remota de parámetros.

Por otra parte, se contempló el uso de memoria no volátil para almacenar formas de onda personalizadas, permitiendo su recuperación y posterior reproducción sin necesidad de definirlas nuevamente.

Finalmente, el firmware se organizó conceptualmente mediante una arquitectura modular orientada a eventos y máquinas de estados, con el propósito de separar las responsabilidades de los distintos subsistemas y facilitar su desarrollo, integración y verificación.

### 1.4 Limitaciones
Las principales limitaciones técnicas del prototipo se encuentran:

- Rango de frecuencias: condicionado por la velocidad de actualización del DAC, la cantidad de muestras utilizadas por período y la capacidad de procesamiento del sistema.

- Resolución y precisión: determinadas por las características del DAC, la referencia de tensión y los errores introducidos durante la conversión y el acondicionamiento analógico.

- Amplitud y offset: limitados por los rangos de tensión y las características eléctricas de la etapa de salida.

- Capacidad de carga: dependiente de la corriente disponible y de la impedancia de salida del circuito implementado.

- Visualización: condicionada por la resolución de la pantalla y, en caso de implementarse la adquisición de salida, por la frecuencia de muestreo y las características del ADC.

---

## Capítulo 2: Introducción específica

### 2.1 Requisitos del sistema

### 2.2 Casos de uso

### 2.3 Descripción de módulos y tecnologías utilizadas


---

## Capítulo 3: Diseño e implementación

### 3.1 Arquitectura de Hardware

### 3.2 Diseño de Firmware (Máquinas de Estado)

### 3.3 Esquema Eléctrico y Vistas de Cableado

### 3.4 Aplicación Web

---

## Capítulo 4: Ensayos y resultados

### 4.1 Pruebas funcionales de hardware

### 4.2 Pruebas funcionales de firmware

### 4.3 Pruebas de integración

### 4.4 Medición y análisis de consumo

### 4.5 Análisis de uso de memoria

### 4.6 Medición y análisis de WCET por tarea

---

## Capítulo 5: Conclusiones

---

## Capítulo 6: Uso de herramientas de inteligencia artificial

---
## Capítulo 7: Bibliografía y referencias 

Referencias de generador de funciones comerciales:
[1] Generar una señal: Tipos de generadores de funciones, consideraciones de DAC y otra terminología común `https://www.ni.com/es/shop/electronic-test-instrumentation/waveform-generators/generating-signals-function-generators.html?srsltid=AY6E961EaaeqzmSMrqbp33DcDCO3B76ryUTdrFVgJIsvkGOME_t6H-l0`
[2] Generador de Funciones Explicado: Cómo Funciona, Formas de Onda, Usos y Cómo Elegir `https://www.ic-components.es/blog/Function-Generator-Explained-How-It-Works,Waveforms,Uses,and-How-to-Choose.jsp`
[3]

Referencias de microcontrolador y componentes:
[4] STMicroelectronics, *UM1724 - STM32 Nucleo-64 boards user manual*.  
[5] STMicroelectronics, *MB1136 - Electrical Schematic - STM32 Nucleo-64 boards*.  
[6] STMicroelectronics, *STM32F103RB Datasheet*

Referencias internas del repositorio:
- `README.md`
- `Informe_de_Avances.md`

---

**Fin de la Memoria Técnica**  
Autores: Pollero, Johann Leandro;  Rivalora Giovannini, Ignacio Martin; Villegas, Wanda Rocio 
Fecha de edición: ???
