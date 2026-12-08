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
*Fecha:*
*Cuatrimestre de cursada: * 2do cuatrimestre 2026  
*Curso-Grupo:* 1-03


Taller de Sistemas Embebidos (TA134)

Universidad de Buenos Aires | Facultad de Ingeniería

*Trabajo realizado en la Ciudad Autónoma de Buenos Aires para la asignatura TA134*

---

</div>

# Resumen 
En el presente trabajo se presenta el desarrollo de un generador de funciones utilizando la placa NUCLEO-F103RB y programación en "C" de la misma, orientado a producir señales de prueba para el análisis del comportamiento de circuitos electrónicos. El sistema propuesto contempla la generación de ondas senoidales, cuadradas y triangulares, con el ajuste de los parámetros: frecuencia, amplitud, duty-cycle y offset.

La arquitectura constituye en un conversor digital-analógico externo (DAC), una pantalla OLED para presentar la información de los parámetros y un módulo Bluetooth HM-10 para el intercambio de comandos con un dispositivo. También de una memoria no volátil en la cuál se almacenaran señales especiales o customizadas por el usuario. 

# Registro de Versiones
*Historial de revisiones del documento.*

La Tabla 0.1 resume el historial de revisiones y entregas de esta memoria.

| Revisión | Cambios realizados | Fecha |
| :---: | --- | :---: |
| 1.0 | Entrega N°1 | ??? |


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
Un generador de funciones es un instrumento que entrega señales eléctricas con formas y características controladas. Es utilizado para estimular circuitos electrónicos y observar su respuesta, su comportamiento ante ciertos estímulos eléctricos.

El objetivo de este trabajo fue abordar el diseño de un prototipo de generador de funciones utilizando el microcontrolador de la placa NUCLEO-F103RB. La propuesta contempló tres formas de onda convencionales: senoidal, cuadrada y triangular, y un conjunto de señales especiales como exponenciales periódicas, pulsos, sumas de senoidales, ruido gaussiano y senoidales rectificadas. Los parámetros considerados para la configuración fueron la frecuencia, la amplitud, el duty-cycle en las señales que corresponda y el offset. 

Se planteó la configuración local mediante potenciómetros y pulsadores, acompañada por una interfaz visual y un canal Bluetooth para la configuración remota. 

### 1.2 Alternativas consideradas


### 1.3 Alternativa seleccionada y enfoque técnico

### 1.4 Alcance previsto y aspectos por validar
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
