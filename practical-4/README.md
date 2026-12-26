# Practical 4: Waveform and audio playback

Plays six waveforms on an STM32F4 using only a PWM pin. Direct Memory Access (DMA) moves every sample from memory to the timer, so the processor isn't needed while a waveform is playing.

![Oscilloscope traces of the six waveforms](images/oscilloscope.jpg)

*Measured in the lab at a playback frequency of about 30 Hz. The falling sawtooth is expected, because the amplifier inverts the signal.*

## How it works

```mermaid
flowchart LR
    LUT[Lookup table<br>512 samples] -->|DMA1 Stream 5| CCR[TIM3 duty cycle]
    TIM2[TIM2<br>sets the sample rate] -->|requests next sample| LUT
    CCR --> PWM[PWM output] --> AMP[Op-amp and volume control] --> OUT[Speaker or oscilloscope]
    BTN[Button on PA0] -->|interrupt| SW[Change table<br>and update LCD] --> LUT
```

- **Lookup tables:** each waveform is stored as 512 values from 0 to 4095, matching the 12-bit PWM resolution.
- **PWM (TIM3, channel 3):** the duty cycle sets the average output voltage. The PWM frequency is about 3.9 kHz.
- **Sample timing (TIM2, channel 1):** triggers a DMA transfer for each sample. The timer period is worked out from the playback frequency.
- **DMA in circular mode:** starts again automatically at the end of the table, so the waveform repeats.
- **Button interrupt:** stops the DMA, switches to the next table, updates the LCD and restarts. Presses within 200 ms are ignored to avoid switch bounce.

The button cycles through sine, sawtooth, triangle, piano, guitar and drum.

## Hardware

| Part | Connection |
| --- | --- |
| PWM output | TIM3 channel 3, on PB0 |
| Button | PA0 |
| LCD control (RS, E) | PC14, PC15 |
| LCD data (D4 to D7) | PB8, PB9, PA12, PA15 |

The PWM output feeds an inverting op-amp built on a breadboard. A potentiometer in its feedback loop controls the volume.

## Changing the playback speed

Set `PLAYBACK_FREQ_HZ` near the top of `main.c` to the number of times per second the table should repeat. The code here is set to 3 Hz.

## Limitations

- The output has no dedicated low-pass filter, so some PWM noise remains.
- Each sound is a short repeating clip, because the tables have to fit in memory.

## Topics

DMA, PWM, timers, external interrupts, debouncing, LCD output, analogue amplification.
