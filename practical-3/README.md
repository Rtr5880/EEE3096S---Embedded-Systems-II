# Practical 3: Mandelbrot performance on STM32F0 and STM32F4

A benchmark of the same Mandelbrot calculation on two microcontrollers, to see how much the processor, number format, compiler settings and image size affect speed.

| | STM32F0 | STM32F4 |
| --- | --- | --- |
| Core | Cortex-M0 | Cortex-M4 |
| Clock | 48 MHz | 120 MHz |
| Hardware floating point | None | Single precision |

## Main findings

- **Processor:** the STM32F4 was about 8 times faster than the STM32F0 with double precision.
- **Number format:** single precision was about 34 times faster than double on the STM32F4, because its floating-point unit only handles single precision. The checksum changed by less than 0.02%.
- **Fixed point:** scaled integers took about 45% less time than double precision on the STM32F4.
- **Compiler:** `-O2` was 1.36 times faster than `-O0` on the STM32F0 and 1.30 times faster on the STM32F4. `-O3` gave almost no further gain.
- **Memory:** pixels are calculated one at a time and added to a checksum, so no image is stored. Even Full HD ran on the STM32F0.

## Results

Every run used a limit of 100 iterations per pixel unless stated. The checksum is the total number of iterations over the whole image, so matching checksums mean matching results.

### STM32F0 and STM32F4, double precision

| Image size | STM32F0 (ms) | STM32F4 (ms) | Checksum on both |
| --- | ---: | ---: | ---: |
| 128 x 128 | 21,982 | 2,697 | 429,384 |
| 160 x 160 | 34,642 | 4,396 | 669,829 |
| 192 x 192 | 49,921 | 6,302 | 966,024 |
| 224 x 224 | 67,790 | 8,476 | 1,314,999 |
| 256 x 256 | 88,103 | 10,800 | 1,715,812 |
| 1280 x 720 | 1,254,962 | 159,271 | 24,097,935 |
| 1920 x 1080 | 2,825,751 | 359,609 | 54,210,277 |

### Number formats on the STM32F4, 256 x 256

| Format | Time (ms) | Checksum |
| --- | ---: | ---: |
| Double precision | 10,785 | 1,715,812 |
| Fixed point, scale 1,000,000 | 6,000 | 1,715,815 |
| Single precision | 320 | 1,715,808 |

### Iteration limit, 256 x 256

| Limit | STM32F0 (ms) | STM32F4 (ms) |
| ---: | ---: | ---: |
| 100 | 88,103 | 10,800 |
| 250 | 195,006 | 23,866 |
| 500 | 371,651 | 45,439 |
| 750 | 547,685 | 66,929 |
| 1000 | 723,442 | 88,380 |

### Compiler optimisation

Total time for the five square image sizes.

| Setting | STM32F0 size (bytes) | STM32F0 time (ms) | STM32F4 size (bytes) | STM32F4 time (ms) |
| --- | ---: | ---: | ---: | ---: |
| `-O0` | 16,624 | 349,404 | 10,320 | 40,937 |
| `-O2` | 14,108 | 257,606 | 8,240 | 31,386 |
| `-O3` | 14,508 | 257,386 | 8,648 | 31,373 |
| `-Os` | 13,560 | 265,530 | 7,900 | 33,386 |

## Code

The benchmark project for this practical is not in this repository. The Mandelbrot functions it was based on are in [`practical-1b/main.c`](../practical-1b/main.c), and they reproduce the double-precision checksums above.

## Team

Mokhele Malepe and Simphiwe Kubheka.
