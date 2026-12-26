# Practical 1A: LED patterns

Shows three patterns on eight LEDs, chosen with pushbuttons. A hardware timer sets the pace of the moving patterns, so the main loop stays free to check the buttons.

## Controls

| Button | Pin | Action |
| --- | --- | --- |
| 0 | PA0 | Switch the timer between 1 s and 0.5 s |
| 1 | PA1 | Mode 1: one light moves back and forth |
| 2 | PA2 | Mode 2: all lights on except one, which moves back and forth |
| 3 | PA3 | Mode 3: random sparkle |

The LEDs are on pins PB0 to PB7.

## How it works

- **Modes 1 and 2** run inside the TIM16 interrupt. The 8 MHz clock is divided by 8000 and counts to 1000, which gives one interrupt per second. Each interrupt moves the light by one position and reverses it at either end.
- **Mode 3** runs from the main loop as a four-step state machine:
  1. Turn everything off and choose a random pattern.
  2. Show the pattern for a short random time.
  3. Turn off the next lit LED.
  4. Wait 100 to 150 ms, then go back to step 3 until all the LEDs are off.
- **Timing in mode 3** compares `HAL_GetTick()` values instead of using a blocking delay, so the buttons still respond.

## Topics

Timer interrupts, GPIO input and output, state machines, non-blocking timing.
