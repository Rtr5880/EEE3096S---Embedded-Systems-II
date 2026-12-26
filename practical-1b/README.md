# Practical 1B: Mandelbrot benchmark

Calculates the Mandelbrot set on a small microcontroller and measures how long it takes. The set needs a lot of arithmetic, which makes it a useful test of processor speed.

## Two versions of the same calculation

| Function | Number format |
| --- | --- |
| `calculate_mandelbrot_double` | 64-bit floating point |
| `calculate_mandelbrot_fixed_point_arithmetic` | 64-bit integers scaled by 1,000,000 |

The STM32F0 has no floating-point hardware, so every floating-point operation has to be done in software. Fixed point stores decimals as scaled integers instead.

## How it works

1. LED 0 turns on and the start time is recorded.
2. For each pixel, the calculation repeats until the value escapes or reaches 100 iterations.
3. The iterations for all pixels are added into a checksum, so no image has to be stored in memory.
4. The end time is recorded and LED 1 turns on. Both LEDs turn off after one second.

The results are kept in the `execution_time` and `checksum` variables, which can be read with the debugger. To try the other version or another image size, change the function call in `main` or the `width` and `height` variables.

## Accuracy

The two versions give nearly identical checksums:

| Image size | Floating point | Fixed point | Difference |
| --- | ---: | ---: | ---: |
| 128 x 128 | 429,384 | 429,346 | 0.009% |
| 160 x 160 | 669,829 | 669,809 | 0.003% |
| 192 x 192 | 966,024 | 966,227 | 0.021% |
| 224 x 224 | 1,314,999 | 1,315,085 | 0.007% |
| 256 x 256 | 1,715,812 | 1,715,815 | 0.0002% |

[Practical 3](../practical-3/README.md) takes this further and compares speeds on two microcontrollers.

## Topics

Fixed-point arithmetic, software floating point, execution timing.
