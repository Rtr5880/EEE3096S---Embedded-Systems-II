# EEE3096S Embedded Systems II

Practicals for the EEE3096S Embedded Systems II course at the University of Cape Town, 2025, written in C and ARM assembly for STM32 microcontrollers.

| Folder | Project | Chip family | Main topics |
| --- | --- | --- | --- |
| `practical-1a/` | LED patterns selected with pushbuttons | STM32F0 | Timer interrupts, GPIO, state machine |
| `practical-1b/` | Mandelbrot benchmark | STM32F0 | Fixed-point and floating-point arithmetic, timing |
| `practical-2/` | LED counter | STM32F0 | ARM Thumb assembly, register access |
| `practical-3/` | Mandelbrot performance study (results only) | STM32F0, STM32F4 | Benchmarking, floating-point unit, compiler optimisation |
| `practical-4/` | Waveform and audio playback | STM32F4 | DMA, PWM, external interrupts, LCD |

## Practicals

**1A: LED patterns.** Three buttons choose between a single light moving back and forth, the inverse of that, and a random sparkle. A fourth button switches the timer between 1 s and 0.5 s.

**1B: Mandelbrot benchmark.** Calculates the Mandelbrot set using scaled integers or doubles, and records the run time and a checksum so the two can be compared.

**2: LED counter in assembly.** Counts up in binary on eight LEDs. Buttons change the step size, change the speed, show the fixed pattern `0xAA`, or freeze the count.

**3: Performance study.** Compares the Mandelbrot benchmark on two microcontrollers across number formats, image sizes and compiler settings. The [write-up](practical-3/README.md) has the results.

**4: Waveform and audio playback.** Plays sine, sawtooth, triangle, piano, guitar and drum samples from 512-point lookup tables. DMA copies each sample to the PWM duty cycle without using the CPU, and a button switches between waveforms and updates the LCD.

## Running the code

Each folder except `practical-3/` holds only the source file written for that practical. To run one, add it to an STM32CubeIDE project for the matching board, with the course's project files. Practical 4 also needs the course LCD driver (`lcd_stm32f4.h`).

## Team

Mokhele Malepe and Simphiwe Kubheka.
