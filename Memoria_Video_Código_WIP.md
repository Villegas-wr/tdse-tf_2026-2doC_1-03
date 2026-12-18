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
*Cuatrimestre de cursada:* 2do cuatrimestre 2026  
*Curso-Grupo:* 1-03


Taller de Sistemas Embebidos (TA134)

Universidad de Buenos Aires | Facultad de Ingeniería

*Trabajo realizado en la Ciudad Autónoma de Buenos Aires para la asignatura TA134*

---

</div>

# Resumen 
En el presente trabajo se presenta el desarrollo de un generador de funciones basado en la placa NUCLEO-F103RB, programada en lenguaje C, orientado a producir señales de prueba para el análisis del comportamiento de circuitos electrónicos. 

El sistema contempla la generación de señales periódicas convencionales, como senoidales, cuadradas y triangulares, así como formas de onda especiales. Se permite configurar los parámetros de las señales: frecuencia, amplitud, *duty-cycle* y *offset*, mediante controles locales y dispositivos externos con Bluetooth.


# Registro de Versiones
*Historial de revisiones del documento.*

La Tabla 0.1 resume el historial de revisiones y entregas de esta memoria.

| Revisión | Cambios realizados | Fecha |
| :---: | --- | :---: |
| 1.0 | Versión esqueleto | 11/12/2026 |
| 1._ | Entrega N°1 | N/A |
| 1._ | Entrega N°2 | N/A |
| 1._ | Entrega FINAL | N/A |


<em>Tabla 0.1 — Registro de versiones del documento.</em><br><br>

# Índice General

- [Capítulo 1: Introducción general](#capítulo-1-introducción-general)
  - [1.1 Análisis de necesidad y objetivo](#11-análisis-de-necesidad-y-objetivo)
  - [1.2 Funcionamiento de un generador de funciones](#12-funcionamiento-de-un-generador-de-funciones)
      - [1.2.1 Principio de funcionamiento](#121-principio-de-funcionamiento)
      - [1.2.2 Configuración de las señales](#122-configuración-de-las-señales)
      - [1.2.3 Características y limitaciones de los generadores comerciales](#123-características-y-limitaciones-de-los-generadores-comerciales)
  - [1.3 Hardware obligatorio y adicional](#13-hardware-obligatorio-y-adicional)
  - [1.4 Programación obligatoria y adicional](#14-programación-obligatoria-y-adicional)



- [Capítulo 2: Información especifica](#capítulo-2-introducción-específica)
  - [2.1 Requisitos del sistema](#21-requisitos-del-sistema)
  - [2.2 Casos de uso](#22-casos-de-uso)
    - [2.2.1 Configuración manual y generación de onda](#221-configuración-manual-y-generación-de-onda)
    - [2.2.2 Navegación de menú y visualización en pantalla OLED](#222-navegación-de-menú-y-visualización-en-pantalla-oled)
    - [2.2.3 Control remoto y telemetría vía Bluetooth](#223-control-remoto-y-telemetría-vía-bluetooth)
    - [2.2.4 Almacenamiento y recuperación de configuración](#224-almacenamiento-y-recuperación-de-configuración)
  - [2.3 Descripción de módulos y tecnologías utilizadas](#23-descripción-de-módulos-y-tecnologías-utilizadas)
    - [2.3.1 Placa de desarrollo NUCLEO-F103RB](#231-placa-de-desarrollo-nuleo---f103rb)
    - [2.3.2 Conversor digital-analógico externo (DAC)](#232-conversor-digital---analógico-externo-(dac))
    - [2.3.3 Pantalla gráfica OLED](#233-pantalla-gráfica-oled)
    - [2.3.4 Módulo Bluetooth HM-10](#234-módulo-bluetooth-hm---10)
    - [2.3.5 Amplificador operacional LM324N](#235-amplificador-operacional-lm324n)
    - [2.3.6 Potenciometro digital MCP4018](#236-potenciometro-digital-mcp4018)
  - [2.4 Entorno de desarrollo y herramientas de modelado](#24-entorno-de-desarrollo-y-herramientas-de-modelado)
      
- [Capítulo 3: Diseño e implementación](#capítulo-3-diseño-e-implementación)
  - [3.1 Arquitectura de Hardware](#31-arquitectura-de-hardware)
  - [3.2 Diseño de Firmware (Máquinas de Estado)](#32-diseño-de-firmware-máquinas-de-estado)
  - [3.3 Esquema Eléctrico y Vistas de Cableado](#33-esquema-eléctrico-y-vistas-de-cableado)
  - [3.4 Aplicación Web](#34-aplicación-web)
    
- [Capítulo 4: Ensayos y resultados](#capítulo-4-ensayos-y-resultados)
  - [4.1 Pruebas funcionales de Hardware](#41-pruebas-funcionales-de-hardware)
  - [4.2 Pruebas funcionales de Firmware](#42-pruebas-funcionales-de-firmware)
  - [4.3 Pruebas de integración](#43-pruebas-de-integración)
  - [4.4 Medición y análisis de consumo](#44-medición-y-análisis-de-consumo)
  - [4.5 Análisis de uso de memoria](#45-análisis-de-uso-de-memoria)
  - [4.6 Medición y análisis de WCET por tarea](#46-medición-y-análisis-de-wcet-por-tarea)
  - [4.7 Factor de utilización de CPU](#47-factor-de-utilización-de-cpu)
  - [4.8 Verificación del cumplimiento de requisitos](#48-verificación-del-cumplimiento-de-requisitos)
    
- [Capítulo 5: Conclusiones](#capítulo-5-conclusiones)
  - [5.1 Resultados obtenidos](#51-resultados-obtenidos)
  - [5.2 Próximos pasos](#52-próximos-pasos)
    
- [Capítulo 6: Uso de herramientas de inteligencia artificial](#capítulo-6-uso-de-herramientas-de-inteligencia-artificial)
- [Capítulo 7: Bibliografía y referencias](#capítulo-7-bibliografía-y-referencias)



---

## Capítulo 1: Introducción general

### 1.1 Análisis de necesidad y objetivo
Un generador de funciones es un instrumento electrónico capaz de producir señales eléctricas con formas de onda y parámetros controlados. Es utilizado para estimular circuitos electrónicos y analizar su comportamiento ante distintas condiciones de entrada. 

El objetivo de este trabajo fue abordar el diseño y desarrollo de un prototipo de generador de funciones utilizando la placa NUCLEO-F103RB como unidad de procesamiento y control. Aunque existen instrumentos comerciales que cumplen estas funciones, el desarrollo de un prototipo propio permite estudiar e integrar los principios de generación digital de señales, adquisición analógica y control mediante sistemas embebidos. 

La propuesta contempló tres formas de onda convencionales: senoidal, cuadrada y triangular, además de un conjunto de señales especiales como exponenciales periódicas, pulsos, sumas de senoidales, ruido gaussiano y senoidales rectificadas. También permitir la configuración de los parámetros considerados fueron la frecuencia, la amplitud, el ciclo de trabajo (*duty-cycle*) en las señales que corresponda, y el nivel de continua (*offset*).  

Se planteó la configuración local mediante potenciómetros y pulsadores, acompañada por una interfaz visual con una pantalla OLED para la visualización de información de la onda y un módulo Bluetooth para la configuración remota. 

### 1.2 Funcionamiento de generador de funciones
Los generadores comerciales permiten seleccionar distintas formas de onda que generalmente son: senoidales, cuadradas, triangulares, rampas y pulsos. Además, ofrecen controles para modificar parámetros como la frecuencia, la amplitud y el nivel de continua (*offset*). En las señales de pulsos también es posible ajustar el ciclo de trabajo (*duty cycle*) [2].

La Figura 1.1 presenta un ejemplo de generador de funciones comercial, en el cual pueden identificarse la pantalla de visualización, los controles de configuración y los conectores utilizados para entregar las señales eléctricas.

<img width="1200" height="579" alt="image" src="https://github.com/user-attachments/assets/13ffdc88-b59d-438a-ba2e-cabbacfef748" />

<em>Figura 1.1: Generador de funciones arbitrarias Rigol DG1022Z de la serie DG1000Z del fabricante SiFi de Rigol.</em><br><br>

#### 1.2.1 Principio de funcionamiento
En los generadores digitales es habitual utilizar síntesis digital directa (DDS, Direct Digital Synthesis). Esta técnica permite obtener señales periódicas mediante una representación digital de la forma de onda y una referencia temporal controlada. Los valores digitales resultantes son posteriormente convertidos en una señal analógica mediante un conversor digital-analógico (DAC, Digital-to-Analog Converter) [1].

La señal obtenida en la salida del DAC presenta niveles de tensión discretos. Por este motivo, se utilizan etapas de filtrado y acondicionamiento analógico para atenuar componentes no deseadas, adaptar la amplitud y entregar la señal al circuito bajo ensayo.

El principio general de funcionamiento de un generador digital se representa en la Figura 1.2 proveniente de la referencia [1].

<img width="1536" height="1024" alt="image" src="https://github.com/user-attachments/assets/81739ee5-11f5-4414-a59e-5a3580775918" />

<em>Figura 1.2: Principio de funcionamiento de un generador digital de señales.</em><br><br>

#### 1.2.2 Configuración de las señales
Los generadores comerciales permiten modificar las características de las señales en un panel para el usuario. Los principales parámetros configurables son:

- Frecuencia: indica la cantidad de ciclos que se producen por segundo y se expresa en hertz (Hz).

- Amplitud: representa la magnitud de la señal, que puede especificarse mediante su valor pico o pico a pico.

- Nivel de continua (*Offset*): corresponde a la componente continua que desplaza verticalmente la forma de onda.

- Ciclo de trabajo (*Duty cycle*): indica la proporción del período durante la cual una señal de pulsos permanece en su nivel activo.

#### 1.2.3 Características y limitaciones de los generadores comerciales

La calidad de la señal producida depende tanto del método de generación como de las características de los circuitos utilizados.

En un generador digital, lo más importante en la resolución es el DAC, el cuál determina la cantidad de niveles discretos de tensión disponibles. Para un conversor ideal de (N) bits, el número de niveles posibles es:

$$ L=2^N $$

Con una mayor resolución se puede  representar variaciones de tensión más pequeñas dentro de un mismo rango de salida [1].

Otro parámetro importante es el ancho de banda, que limita las frecuencias que el instrumento puede entregar sin una atenuación significativa y afecta especialmente la reproducción de señales cuadradas y pulsos, debido a su contenido armónico [1].

Asimismo, debe considerarse la impedancia de salida del instrumento y la carga conectada. Muchos generadores comerciales utilizan una impedancia nominal de salida de 50 Ω. Por este motivo, la tensión indicada por el equipo puede diferir de la tensión efectivamente medida cuando se conecta una carga de alta impedancia, dependiendo de la configuración del instrumento [2].

Finalmente, algunos generadores incorporan la capacidad de producir formas de onda definidas por el usuario, que permiten almacenar y reproducir señales personalizadas.


### 1.3 Hardware obligatorio y adicional 

El sistema se basa en la placa de desarrollo STM32 NUCLEO-F103RB y en un conjunto de periféricos destinados a la configuración, generación y visualización de señales eléctricas.

Hardware obligatorio:

- Placa de desarrollo: STM32 NUCLEO-F103RB (ARM Cortex-M3).
- Entradas analógicas: potenciómetros conectados a canales ADC para configurar los parámetros de la señal.
- Indicadores: LEDs para señalización de estados de funcionamiento y buzzer para advertencias sonoras.
- Comunicación inalámbrica: módulo Bluetooth HM-10 conectado mediante UART, destinado al intercambio de comandos con un dispositivo externo.
- Almacenamiento no volátil: memoria externa o Flash interna para conservar información del sistema.
- Pantalla OLED: módulo gráfico basado en el controlador SSD1306 para visualizar los parámetros configurados y una representación teórica de la forma de onda seleccionada.


Hardware adicional:

- Conversor digital-analógico (DAC): módulo MCP4725 de 12 bits, comunicado mediante I²C, para convertir las muestras digitales en niveles de tensión analógica.
- Operacional: integrado LM324N para modificar la amplitud de la señal digital. 
- Memoria no volátil externa: destinada al almacenamiento de señales especiales y formas de onda customizadas.


### 1.4 Programación obligatoria y adicional
El firmware del generador de funciones se desarrolla bajo la arquitectura Bare Metal Event-Triggered, con código estrictamente no bloqueante estructurado modularmente.

Programación obligatoria:

- Máquinas de estados finitos (FSM): administración de los distintos modos de funcionamiento, incluyendo NORMAL, SET_UP y FALLA.
- Base de tiempos (SysTick): generación de una interrupción periódica de 1 ms para gestionar temporizaciones y eventos del sistema.
- GPIO: configuración de entradas analógicas y salidas. 
- ADC: adquisición de las entradas analógicas correspondientes a los potenciómetros de configuración.
- Comunicación con periféricos: utilización de interfaces I²C, SPI y UART según los dispositivos integrados correspondientes.
- Menú interactivo: implementación de una interfaz para la selección de modos y configuración de parámetros.

Programación adicional:

- Síntesis digital de señales: generación de muestras correspondientes a formas de onda convencionales y especiales mediante tablas de consulta (LUT).
- Control del DAC externo: transmisión de muestras mediante I²C hacia el MCP4725, con una temporización compatible con la frecuencia de generación.
- Configuración de parámetros: procesamiento de los valores adquiridos mediante ADC para establecer frecuencia, amplitud, offset y ciclo de trabajo.
- Interfaz gráfica OLED: representación teórica de la forma de onda seleccionada y visualización de sus parámetros numéricos.
- Protocolo de comunicación Bluetooth: recepción, interpretación y validación de comandos mediante UART, así como transmisión de respuestas hacia el dispositivo externo.
- Gestión de memoria no volátil: almacenamiento y recuperación de configuraciones y formas de onda personalizadas.
- Gestión de errores: identificación de condiciones de funcionamiento inválidas y activación de indicadores o alarmas según su importancia.
- Aplicación de control remoto: interfaz externa para consultar y modificar los parámetros de generación mediante Bluetooth.

---

## Capítulo 2: Introducción específica

En este capítulo se presentan los requisitos funcionales y no funcionales definidos para el trabajo, detallando los ajustes de alcance realizados durante el desarrollo. Asimismo, se describen los casos de uso principales del sistema y los módulos de hardware y tecnologías externas empleados para su implementación.

### 2.1 Requisitos del sistema

Al inicio del proyecto se estableció un conjunto de requisitos de hardware y software orientados a cumplir con las pautas de la asignatura y con las funcionalidades previstas para el generador de funciones. En la Tabla 2.1 se detallan los requisitos originalmente definidos en la propuesta inicial.


| Categoría | ID | Descripción del requisito |
| --- | :---: | --- |
| Hardware | 1.1 | Entradas analógicas mediante potenciómetros conectados a canales ADC para ajustar frecuencia, amplitud, *duty-cycle* y *offset*. |
| Hardware | 1.2 | Botones y *dip-switches* para selección de forma de onda, navegación por menú y selección de modo. |
| Hardware | 1.3 | Módulo Bluetooth HM-10 mediante enlace serie UART inalámbrico para interacción con aplicación móvil externa. |
| Hardware | 1.4 | Memoria no volátil para almacenamiento permanente de configuraciones (*SET_UP*) mediante EEPROM externa o *Flash* interna. |
| Hardware | 1.5 | Indicadores locales compuestos por LEDs de estado operativo y *buzzer* para alertas sonoras. |
| Hardware | 1.6 | Montaje definitivo sobre placa base soldada, sin uso de *protoboard* ni cables *Dupont*. |
| Hardware | 1.7 | Pantalla OLED con interfaz I²C o SPI para visualización en tiempo real de la forma de onda, parámetros numéricos y menú interactivo. |
| Software | 2.1 | Arquitectura *bare-metal* sin sistema operativo, basada en un sistema disparado por eventos (*event-triggered system*). |
| Software | 2.2 | Estructura modular organizada bajo el esquema escrutar, procesar y actuar. |
| Software | 2.3 | Ejecutor cíclico (*super-loop*) no bloqueante con tiempo por vuelta inferior a 1 ms. |
| Software | 2.4 | Base de tiempo mediante temporizador *SysTick* de 1 ms con rutinas de interrupción (*callbacks*). |
| Software | 2.5 | Tareas no bloqueantes implementadas mediante conteo de *ticks*, evitando retardos bloqueantes. |
| Software | 2.6 | Modelado de comportamientos mediante máquinas de estado finitas diseñadas en *Itemis CREATE* e implementadas en lenguaje C. |
| Software | 2.7 | Menú interactivo para navegación y configuración de parámetros y modos de uso. |
| Software | 2.8 | Implementación de los modos de operación *NORMAL*, *SET_UP* y *FALLA*. |
| Software | 2.9 | Comunicación periférica mediante buses I²C, SPI y UART gestionada por *polling* no bloqueante, interrupciones o DMA. |
| Software | 2.10 | Gestión de modos de bajo consumo del microcontrolador durante períodos de inactividad. |
| Software | 2.11 | Síntesis digital de señales convencionales (senoidal, cuadrada y triangular) y especiales mediante tablas de consulta (LUT) y salida por DAC. |
| Software | 2.12 | Protocolo de comandos Bluetooth con analizador sintáctico (*parser*) no bloqueante de tramas UART. |

<em>Tabla 2.1: Requisitos iniciales del sistema (versión original).</em><br><br>


Durante la etapa de desarrollo y tras la elaboración del informe de avance, se revisó el estado de implementación de cada funcionalidad (desglosada en la estructura de descomposición del trabajo o WBS). Si bien en esa instancia inicial se había puesto en duda la utilidad práctica del almacenamiento en memoria no volátil externa (requisito 1.4), finalmente se decidió mantener dicho módulo dentro del alcance del trabajo y, en su lugar, acotar las prestaciones de la pantalla OLED (requisito 1.7).

En particular, se resolvió que la pantalla OLED represente únicamente la forma de onda teórica seleccionada por el usuario junto con sus parámetros numéricos configurados, descartando la adquisición y graficación en tiempo real de la señal física efectiva presente a la salida del dispositivo. Esta decisión permitió evitar el consumo adicional de canales de conversión analógico-digital y recursos de procesamiento necesarios para muestrear la salida, priorizando la estabilidad temporal del bucle principal y la integración del almacenamiento externo. En la Tabla 2.2 se presenta la especificación actualizada de requisitos con los ajustes de alcance adoptados para el cierre del trabajo.


| Categoría | ID | Descripción del requisito |
| --- | :---: | --- |
| Señales | 1.1 | Generación de formas de onda básicas: senoidal, cuadrada y triangular. |
| Señales | 1.2 | Generación de formas de onda especiales: exponencial periódica, pulsos, sumatoria de senoidales, ruido gaussiano, senoidal rectificada de media onda y de onda completa. |
| Tratamiento | 2.1 | Configuración y comunicación mediante bus I²C con el DAC externo MCP4725 para la síntesis analógica. |
| Tratamiento | 2.2 | Acondicionamiento analógico de la señal de salida mediante etapas de filtrado, *offset* y amplificación o atenuación. |
| Controles | 3.1 | Selección local del tipo de forma de onda y configuración de frecuencia, amplitud, *duty-cycle* y *offset*. |
| Visualización | 4.1 | Visualización en pantalla OLED de los parámetros configurados y de la representación gráfica de la forma de onda teórica seleccionada (sin adquisición ni graficación de la señal física medida a la salida). |
| Conectividad | 5.1 | Comunicación inalámbrica mediante módulo Bluetooth para recepción de comandos de configuración y visualización remota de parámetros. |
| Almacenamiento | 6.1 | Guardado y recuperación de configuraciones y señales especiales en memoria no volátil externa. |
| Señalización | 7.1 | Indicadores locales mediante LED de estado, *buzzer* de alarma y botón de encendido y apagado. |
| Arquitectura | 8.1 | Arquitectura *bare-metal* modular (escrutar, procesar y actuar) con *super-loop* de tiempo de ciclo inferior a 1 ms y montaje soldado en placa experimental. |

<em>Tabla 2.2: Requisitos ajustados del sistema durante el desarrollo.</em><br><br>

El grado de cumplimiento final de cada uno de estos requisitos se analiza en detalle en el capítulo 4.

### 2.2 Casos de uso

A continuación se describen los principales casos de uso del sistema, los cuales contemplan tanto la operación local mediante controles físicos como la interacción a través de la pantalla OLED y el enlace inalámbrico.

#### 2.2.1 Configuración manual y generación de onda

La Tabla 2.3 define el caso de uso correspondiente al ajuste local de la forma de onda y sus parámetros mediante pulsadores y potenciómetros.


| Elemento | Definición |
| --- | --- |
| Actor | Usuario (operador o estudiante). |
| Disparador | Pulsación de botón de selección de onda o variación en los potenciómetros analógicos. |
| Precondiciones | El generador de funciones se encuentra encendido y operando en modo *NORMAL*. |
| Flujo básico | Filtrado antirrebote (*debounce*) de botón y lectura periódica de canales ADC -> actualización de tipo de onda y parámetros (frecuencia, amplitud, *duty-cycle*, *offset*) -> recálculo de temporización y actualización de muestras enviadas al DAC -> entrega de señal acondicionada en la salida. |
| Alternativas | Si un parámetro excede los límites operativos soportados, el sistema acota el valor al máximo permitido y emite una alerta sonora breve mediante el *buzzer*. |
| Postcondiciones | El prototipo genera en tiempo real la señal configurada sin bloquear la ejecución del bucle principal. |

<em>Tabla 2.3: Caso de uso de configuración manual y generación de onda.</em><br><br>


#### 2.2.2 Navegación de menú y visualización en pantalla OLED

La Tabla 2.4 describe el caso de uso asociado a la interfaz gráfica local y la navegación de opciones de configuración.


| Elemento | Definición |
| --- | --- |
| Actor | Usuario. |
| Disparador | Pulsación prolongada o combinación de botones para ingresar al modo *SET_UP*. |
| Precondiciones | Pantalla OLED inicializada correctamente mediante bus I²C o SPI y sistema activo. |
| Flujo básico | Despliegue de menú interactivo (tipo de onda, frecuencia, amplitud, *duty-cycle*, *offset* y guardado) -> navegación mediante botones -> refresco no bloqueante de la pantalla dibujando la vista previa de la forma de onda teórica seleccionada y los valores numéricos -> confirmación y retorno a modo *NORMAL*. |
| Alternativas | Si ocurre un error de comunicación con el controlador de la pantalla, el sistema continúa operando mediante controles locales y señaliza la anomalía en el LED de estado. |
| Postcondiciones | La pantalla OLED exhibe de manera actualizada los parámetros configurados y el perfil gráfico teórico de la señal seleccionada. |

<em>Tabla 2.4: Caso de uso de navegación de menú y visualización en pantalla OLED.</em><br><br>


#### 2.2.3 Control remoto y telemetría vía Bluetooth

La Tabla 2.5 detalla el caso de uso correspondiente a la configuración remota y supervisión desde un dispositivo externo mediante Bluetooth.


| Elemento | Definición |
| --- | --- |
| Actor | Usuario a través de dispositivo móvil o aplicación externa. |
| Disparador | Recepción de una trama de comando por la interfaz UART conectada al módulo Bluetooth. |
| Precondiciones | Módulo Bluetooth emparejado con el dispositivo externo y enlace serie operativo. |
| Flujo básico | Recepción de caracteres en *buffer* mediante interrupciones o DMA -> validación de sintaxis mediante *parser* no bloqueante -> actualización de parámetros de generación -> envío de trama de confirmación (*ACK*) y actualización de la pantalla OLED. |
| Alternativas | Si la trama recibida presenta errores de formato o parámetros fuera de rango, el sistema descarta el comando, mantiene la configuración previa y responde con una trama de error. |
| Postcondiciones | La señal de salida y la interfaz visual reflejan los nuevos parámetros establecidos de forma remota. |

<em>Tabla 2.5: Caso de uso de control remoto y telemetría vía Bluetooth.</em><br><br>


#### 2.2.4 Almacenamiento y recuperación de configuración

La Tabla 2.6 resume el caso de uso previsto para la persistencia de configuraciones entre ciclos de encendido.


| Elemento | Definición |
| --- | --- |
| Actor | Usuario / Sistema. |
| Disparador | Selección manual de guardado en el menú o transcurso de un tiempo de inactividad tras un ajuste en modo *SET_UP*. |
| Precondiciones | Existencia de parámetros válidos configurados en el sistema. |
| Flujo básico | Empaquetado de la estructura de configuración en un arreglo de bytes -> escritura no bloqueante en memoria no volátil externa -> confirmación sonora mediante *buzzer* y mensaje en pantalla -> lectura y restauración automática al reiniciar el equipo. |
| Alternativas | En caso de fallar la lectura o verificación de integridad en el arranque, el sistema inicializa con valores por defecto seguros. |
| Postcondiciones | El último perfil configurado queda disponible tras un corte de alimentación. |

<em>Tabla 2.6: Caso de uso de almacenamiento y recuperación de configuración.</em><br><br>


### 2.3 Descripción de módulos y tecnologías utilizadas

En esta sección se describen los componentes de hardware externos, protocolos y plataformas empleadas en el trabajo que no fueron diseñados desde cero, pero cuya selección condicionó la arquitectura del sistema.

#### 2.3.1 Placa de desarrollo NUCLEO-F103RB

Como núcleo de procesamiento se utilizó la placa de desarrollo STM32 NUCLEO-F103RB de *STMicroelectronics* [3] de la Figura 2.1, la cuál se trabajó durante la cursada de la materia "Taller de Sistemas Embebidos", equipada con un microcontrolador STM32F103RBT6 basado en arquitectura *ARM Cortex-M3* de 32 bits con frecuencia de reloj de hasta 72 MHz, 128 KB de memoria *Flash* y 20 KB de SRAM [5]. Su elección se fundamentó en la disponibilidad de múltiples canales ADC de 12 bits, temporizadores de propósito general y control avanzado, interfaces de comunicación SPI, I²C y USART, y compatibilidad directa con el entorno de desarrollo *STM32CubeIDE* y el depurador integrado *ST-Link*.

<p align="center">
  <img src="./imagénes componentes/nucleo-f030r8.png" alt="image1" width="30%">
</p>

<p align="center">
  <em>Figura 2.1: Placa NUCLEO-F103RB</em>
</p>

#### 2.3.2 Conversor digital-analógico externo (DAC)

Debido a que el microcontrolador STM32F103RBT6 no dispone de un periférico DAC integrado en el chip, se incorporó el conversor digital-analógico externo MCP4725 de *Microchip Technology* [6] de la Figura 2.2, comunicado mediante el bus serie síncrono I²C (*Inter-Integrated Circuit*). Este dispositivo recibe las palabras digitales correspondientes a las muestras de la tabla de consulta y las convierte en niveles discretos de tensión analógica, los cuales luego atraviesan una etapa de filtrado y acondicionamiento con amplificadores operacionales para ajustar la ganancia y el nivel de continua.

La selección del integrado MCP4725 frente a otras alternativas de conversión se fundamentó en los siguientes criterios técnicos:

* Resolución de 12 bits, que proporciona 4096 niveles discretos de cuantización y ofrece una granularidad adecuada para reconstruir tanto formas de onda convencionales como señales especiales con baja distorsión escalonada.
* Interfaz I²C de dos hilos (SDA y SCL), que reduce la cantidad de pines utilizados respecto a un bus SPI, simplifica el conexionado en la placa experimental y soporta los modos *Fast* (400 kHz) y *High-Speed* (3,4 MHz) para alcanzar tasas de actualización acordes al rango de frecuencias del prototipo.
* Compatibilidad eléctrica directa con la placa NUCLEO-F103RB, dado que admite una tensión de alimentación de 2,7 V a 5,5 V y opera con niveles lógicos de 3,3 V sin requerir etapas adicionales de adaptación de nivel.
* Disponibilidad comercial en módulos compactos con salida de tensión *rail-to-rail* y memoria EEPROM integrada, lo que facilitó tanto su montaje soldado como la fijación de un valor inicial conocido tras el encendido.

<p align="center">
<img src="./imagénes componentes/DAC.png" alt="image1" width="30%">
  
</p>

<p align="center">
  <em>Figura 2.2: DAC MCP4725 </em>
</p>

#### 2.3.3 Pantalla gráfica OLED

Para la interfaz visual local se empleó un módulo de pantalla OLED monocromática basada en el controlador SSD1306 de la Figura 2.3, conectada al microcontrolador mediante bus I²C o SPI. Esta tecnología fue seleccionada frente a los visualizadores alfanuméricos LCD tradicionales debido a su capacidad de direccionamiento a nivel de píxel, lo que permitió trazar gráficamente el perfil teórico de la forma de onda seleccionada junto con sus parámetros numéricos y menús de navegación, manteniendo un bajo consumo energético y una alta relación de contraste.

<p align="center">
<img src="./imagénes componentes/oled.png" alt="image1" width="30%">
</p>
<p align="center">
  <em>Figura 2.3: OLED SSD1306 </em>
</p>


#### 2.3.4 Módulo Bluetooth HM-10

La conectividad inalámbrica se implementó mediante el módulo transceptor HM-10, basado en el estándar *Bluetooth Low Energy* (BLE 4.0) de la Figura 2.4. El módulo opera como un puente serie transparente conectado a uno de los periféricos USART del microcontrolador a través de las líneas TX y RX, permitiendo el intercambio bidireccional de tramas de control y telemetría con una aplicación externa sin requerir la implementación de pilas de protocolo complejas dentro del microcontrolador.

<p align="center">
<img src="./imagénes componentes/hm10.png" alt="image1" width="30%">
</p>
<p align="center">
  <em>Figura 2.4: Módulo Bluetooth HM-10 </em>
</p>

#### 2.3.5. Amplificador operacional LM324N
Como etapa final de acondicionamiento y salida analógica se utilizó el circuito integrado LM324N de *Texas Instruments* [6], que integra cuatro amplificadores operacionales independientes de bajo consumo en un mismo encapsulado. Este componente recibe la señal acondicionada por el potenciómetro digital MCP4018 para adaptar impedancias y regular la amplitud entregada al circuito bajo ensayo.

Su selección frente a otras alternativas analógicas se fundamentó en los siguientes criterios:

* Desacoplamiento y protección del microcontrolador y del DAC, gracias a su elevada impedancia de entrada y baja impedancia de salida con protección interna contra cortocircuitos, evitando que la conexión de cargas externas demande corriente excesiva o dañe los circuitos integrados de control.
* Regulación directa de amplitud y acondicionamiento de señal, permitiendo implementar etapas seguidoras de tensión (*buffer*) y amplificadoras cuya ganancia se ajusta en conjunto con la red resistiva del potenciómetro digital.
* Integración de cuatro etapas operacionales en un encapsulado de inserción (*through-hole*), lo cual facilitó el montaje soldado sobre la placa experimental y permitió resolver con un único componente el aislamiento de entrada, el ajuste de ganancia, el filtrado activo de reconstrucción y el desplazamiento de nivel de continua (*offset*).
* Operación con fuente de alimentación simple (rango de 3 V a 32 V) y margen de tensión de entrada en modo común que incluye el potencial de masa (0 V), permitiendo su polarización directa a partir de los rieles de tensión disponibles en la placa de desarrollo.

<p align="center">
<img src="./imagénes componentes/lm324.png" alt="image1" width="30%">
</p>
<p align="center">
  <em>Figura 2.5: Operacional LM324N </em>
</p>

#### 2.3.6 Potenciometro digital MCP4018
Para el control programable de la amplitud de salida se incorporó el potenciómetro digital volátil MCP4018 de *Microchip Technology* [7] que muestra la Figura 2.6, de 7 bits de resolución (128 pasos discretos) e interfaz de comunicación serie I²C. Este componente se intercaló entre la salida analógica del conversor DAC MCP4725 y la etapa de amplificación operacional, actuando como un divisor resistivo controlado por firmware.

La elección del integrado MCP4018 se justificó por las siguientes características técnicas:

* Reutilización del bus I²C del sistema, dado que opera como dispositivo esclavo con dirección fija compatible con las mismas líneas de datos y reloj (SDA y SCL) empleadas por el DAC MCP4725 en modo *Fast Mode* (hasta 400 kHz), sin requerir pines adicionales del microcontrolador.
* Preservación de la resolución efectiva de conversión, ya que al regular la atenuación analógica mediante el cursor (*wiper*) del potenciómetro digital antes de la etapa de salida, el DAC puede trabajar cercano a su excursión máxima de 12 bits incluso cuando se seleccionan amplitudes reducidas.
* Compatibilidad eléctrica con el dominio lógico de 3,3 V de la placa NUCLEO-F103RB, admitiendo tensiones de alimentación entre 2,7 V y 5,5 V y permitiendo actualizar el valor resistivo mediante tramas I²C de un único byte de datos.

<p align="center">
<img src="./imagénes componentes/MCP4018.png" alt="image1" width="30%">
</p>
<p align="center">
  <em>Figura 2.6: Potenciometro digital MCP4018 </em>
</p>

### 2.4 Entorno de desarrollo y herramientas de modelado

El desarrollo del firmware en lenguaje C se realizó sobre *STM32CubeIDE*, utilizando las bibliotecas HAL (*Hardware Abstraction Layer*) para la inicialización de periféricos y el acceso a registros. Para el diseño formal y la verificación lógica de las máquinas de estado finitas del sistema se empleó la herramienta *Itemis CREATE*, a partir de la cual se estructuraron los estados, eventos y transiciones implementados en el código fuente.


---

## Capítulo 3: Diseño e implementación
En este capítulo se presenta la arquitectura del sistema, detallando la integración de los módulos de hardware y la organización del firmware desarrollado para la STM32 NUCLEO-F103RB. Se describen las interfaces utilizadas, el comportamiento del sistema y las decisiones de diseño adoptadas durante su implementación.

### 3.1 Arquitectura de Hardware
Se presenta el diagrama en bloques del sistema y se describen las conexiones entre el microcontrolador, las entradas analógicas, el DAC externo, la pantalla OLED, el módulo Bluetooth y la memoria no volátil.

[A COMPLETAR: diagrama en bloques y tabla de asignación de pines del microcontrolador]

### 3.2 Diseño de Firmware (Máquinas de estado)
Se describe la arquitectura modular adoptada para el firmware, las tareas implementadas y los mecanismos utilizados para gestionar eventos, periféricos y temporizaciones.

[A COMPLETAR: diagrama de tareas, descripción del super-loop, SysTick e interfaces entre módulos.]

### 3.3 Esquema eléctrico y vistas de cableado
A continuación se presenta el conexionado final de los componentes.

Esquema Eléctrico: [A COMPLETAR: Pegar captura del esquema eléctrico]

Vista de Cableado (Prototipo Físico): [A COMPLETAR: Pegar foto del conexionado final de la placa acá]

### 3.4 Aplicación web
Se describe la interfaz utilizada para establecer comunicación con el generador y transmitir comandos de configuración mediante Bluetooth. El cuál se implementará usando App Inventor MIT. 

[A COMPLETAR: capturas de la aplicación, protocolo de comandos y descripción de su funcionamiento.]

---

## Capítulo 4: Ensayos y resultados
En este capítulo se documentan los procedimientos de verificación del sistema y los resultados experimentales obtenidos. Se evalúa el cumplimiento de los requisitos establecidos, el comportamiento de los módulos implementados y las principales limitaciones observadas.

### 4.1 Pruebas funcionales de Hardware
[A COMPLETAR: pruebas de alimentación, entradas analógicas, DAC, pantalla OLED, memoria externa y comunicación Bluetooth.]

### 4.2 Pruebas funcionales de Firmware
[A COMPLETAR: pruebas de máquinas de estados, procesamiento de eventos, generación de señales y gestión de comandos.]

### 4.3 Pruebas de integración
En esta sección se detalla la prueba de integración final, validando el correcto funcionamiento en conjunto de todos los módulos del firmware y periféricos del hardware según los casos de uso definidos.

Link al Video: [A COMPLETAR: enlace al video de demostración acá]

### 4.4 Medición y análisis de consumo
[A COMPLETAR: mediciones de consumo en líneas de 3,3 V y 5 V, en funcionamiento normal y bajo consumo, junto con metodología e instrumental.]

### 4.5 Análisis de uso de memoria
[A COMPLETAR: capturas de Console y Build Analyzer, tamaños de las secciones text, data y bss, utilización de RAM y Flash en bytes y porcentajes.]

### 4.6 Medición y análisis de WCET por tarea
[A COMPLETAR: método de medición, tiempos de ejecución en el peor caso y verificación del límite temporal del super-loop.]

### 4.7 Factor de utilización de CPU

[A COMPLETAR: cálculo del factor de uso U a partir de los tiempos de ejecución y períodos de las tareas.]

### 4.8 Verificación del cumplimiento de requisitos

[A COMPLETAR: tabla de requisitos finales con estado de cumplimiento, evidencia experimental y observaciones.]

---

## Capítulo 5: Conclusiones
En este capítulo se presenta una evaluación general de los resultados alcanzados durante el desarrollo del generador de funciones, considerando el cumplimiento de los objetivos iniciales, las dificultades técnicas y las posibles mejoras.

### 5.1 Resultados obtenidos

[A COMPLETAR: síntesis de funcionalidades implementadas, resultados de ensayos y requisitos cumplidos.]

### 5.2 Próximos pasos 

[A COMPLETAR: limitaciones observadas, decisiones que afectaron el alcance y propuestas de desarrollo futuro.]

---

## Capítulo 6: Uso de herramientas de inteligencia artificial
Durante el desarrollo del trabajo se utilizaron herramientas de inteligencia artificial como apoyo en determinadas actividades de análisis, documentación y resolución de consultas técnicas.
En esta sección se detallarán las herramientas empleadas, las tareas en las que se utilizaron y los procedimientos adoptados para revisar y verificar sus resultados.

[A Completar: explicar el uso de la IA en el proyecto]

---
## Capítulo 7: Bibliografía y referencias 

Referencias de generador de funciones comerciales:

[1] "Generar una señal: Tipos de generadores de funciones, consideraciones de DAC y otra terminología común" `https://www.ni.com/es/shop/electronic-test-instrumentation/waveform-generators/generating-signals-function-generators.html?srsltid=AY6E961EaaeqzmSMrqbp33DcDCO3B76ryUTdrFVgJIsvkGOME_t6H-l0`

[2] "Generador de Funciones Explicado: Cómo Funciona, Formas de Onda, Usos y Cómo Elegir" `https://www.ic-components.es/blog/Function-Generator-Explained-How-It-Works,Waveforms,Uses,and-How-to-Choose.jsp`

Referencias de microcontrolador y componentes:

[3] STMicroelectronics, *UM1724 - STM32 Nucleo-64 boards user manual*. 

[4] STMicroelectronics, *MB1136 - Electrical Schematic - STM32 Nucleo-64 boards*.  

[5] STMicroelectronics, *STM32F103RB Datasheet*

[6] Texas Instruments, *LM324x Quadruple Operational Amplifiers Datasheet*.

[7] Microchip Technology, *MCP4017/18/19: 7-Bit Single I2C Digital POT with Volatile Memory in SC70/SOT-23 Datasheet*.


Referencias internas del repositorio:
- `README.md`
- `Informe_de_Avances.md`

---
