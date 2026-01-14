STM32F4 ADC Sampling Using Timer Trigger, DMA, and Internal Temperature Sensor (Bare-Metal)
-
Overview

This project demonstrates bare-metal, register-level configuration of the STM32F407 microcontroller to perform periodic ADC sampling using the internal temperature sensor as the analog source.

The system uses:
-
TIM2 as a hardware trigger generator

ADC1 configured for external trigger mode

Internal temperature sensor 

DMA2 Stream0 for autonomous data transfer

ITM/SWO for non-intrusive debug output

Once configured, the sampling pipeline operates fully autonomously, with no software-triggered ADC conversions.


Key Features:
-
No HAL / SPL / CubeMX — direct register programming

ADC conversions triggered by timer overflow (TRGO)

Sampling of on-chip temperature sensor

Circular DMA buffer for continuous acquisition

Deterministic sampling rate (100 Hz)

Minimal CPU involvement

ITM-based logging without UART timing distortion


TIM2 (100 Hz update event)
        │
        └── TRGO
             │
             ▼
        ADC1 Conversion
      (Internal Temp Sensor)
             │
             ▼
     DMA2 Stream0 → Memory Buffer
             │
             ▼
      DMA Transfer Complete IRQ


Sampling Configuration
Parameter                	Value
----------------------------------
System Clock -            	168 MHz|
Timer	     -               TIM2|
Timer Update Rate -	        100 Hz|
ADC Resolution -          	12-bit|
ADC Channel	    -          Internal Temperature Sensor|
DMA Mode	       -         Circular|
Buffer Size	      -        10 samples|
DMA IRQ Rate	     -       10 Hz
