# EEE3096S Embedded Systems II

Practicals for the EEE3096S Embedded Systems II course at the University of Cape Town, 2025. They start with blinking LEDs from a timer interrupt and end with audio played through DMA and PWM, written in C and ARM assembly for STM32 microcontrollers.

![Oscilloscope traces of the six Practical 4 waveforms](practical-4/images/oscilloscope.jpg)

*The six waveforms from Practical 4, measured on an oscilloscope.*

## Practicals

| Practical | What it does | Chip family | Language |
| --- | --- | --- | --- |
| [1A: LED patterns](practical-1a/README.md) | Moving and sparkling LED patterns, chosen with buttons | STM32F0 | C |
| [1B: Mandelbrot benchmark](practical-1b/README.md) | Times the same calculation with fixed-point and floating-point arithmetic | STM32F0 | C |
| [2: LED counter](practical-2/README.md) | Binary counter with speed, step and freeze buttons | STM32F0 | ARM assembly |
| [3: Performance study](practical-3/README.md) | Compares two microcontrollers across number formats, image sizes and compiler settings | STM32F0, STM32F4 | Results only |
| [4: Waveform and audio playback](practical-4/README.md) | Plays six waveforms from memory without using the CPU for each sample | STM32F4 | C |

Each practical has its own page with the details.

## Skills covered

- **Peripherals:** GPIO, timers, PWM, DMA and external interrupts
- **Low-level programming:** ARM Thumb assembly and direct register access
- **Software design:** interrupt handlers, state machines, button debouncing and non-blocking timing
- **Performance:** fixed-point arithmetic, the floating-point unit, compiler optimisation and benchmarking
- **Hardware testing:** checking output signals with an oscilloscope

## Running the code

Each folder holds the source file written for that practical, not a complete project. To run one:

1. Create or open an STM32CubeIDE project for the matching board, with the course's project files.
2. Replace the project's `main.c` or `assembly.s` with the one from this repository.
3. Build the project and flash it to the board.

Practical 4 also needs the course LCD driver, `lcd_stm32f4.h`.

## Team

Mokhele Malepe and Simphiwe Kubheka.
