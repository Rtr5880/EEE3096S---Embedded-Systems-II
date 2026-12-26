# Practical 2: LED counter in assembly

Counts up in binary on eight LEDs, written entirely in ARM Thumb assembly. It controls the pins by writing straight to the hardware registers, with no library functions.

## Controls

| Button | Pin | Action while held |
| --- | --- | --- |
| None | | Count up by 1 about every 0.7 s |
| SW0 | PA0 | Count up by 2 instead of 1 |
| SW1 | PA1 | Count faster, about every 0.3 s |
| SW2 | PA2 | Show the fixed pattern `0xAA` (alternate LEDs on) |
| SW3 | PA3 | Freeze the current value |

SW0 and SW1 can be held together to count faster in steps of 2. SW2 takes priority over the other buttons, followed by SW3.

## How it works

- **Setup:** enables the clocks for ports A and B, turns on the button pull-up resistors and sets the LED pins as outputs.
- **Main loop:** reads all four buttons at once from the port A input register, then checks them one bit at a time. A pressed button reads as 0.
- **Counter:** register `R2` always holds the value shown on the LEDs. It goes back to 0 after passing 255, the largest value eight LEDs can show.
- **Delays:** two subroutines count down from 1,400,000 or 600,000 to create the long and short delays.

## Topics

ARM Thumb assembly, register access, bit masking, subroutines, delay loops.
