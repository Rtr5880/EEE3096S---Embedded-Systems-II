/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "stm32f4xx.h"
#include "lcd_stm32f4.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
DMA_HandleTypeDef hdma_tim2_ch1;

uint8_t current_waveform = 0;

/* USER CODE BEGIN PV */
// TODO: Add code for global variables, including LUTs
#define TIMER_CLK_HZ    16000000UL  // 16 MHz timer input
//#define PWM_FREQUENCY 3500UL        // Desired PWM frequency: 3 kHz
#define NS          512U             // Number of samples in LUT

/* choose desired playback frequency here (Hz). Set to 0 if you will stream samples differently. */
#define PLAYBACK_FREQ_HZ   3U
#define UPDATE_FREQ_HZ     (PLAYBACK_FREQ_HZ * NS)  // how often DMA must update CCR


uint32_t TIM2_Ticks = (TIMER_CLK_HZ / UPDATE_FREQ_HZ) -1 ;   // How often to write new LUT value
uint32_t TIM3_Ticks = 4095;//(TIMER_CLK_HZ / PWM_FREQUENCY) - 1;
uint32_t DestAddress = (uint32_t) &(TIM3->CCR3);  // Destination address for DMA (PWM duty cycle register)


//1. Triangle lookup table
const int Triangle_LUT[NS] = {
    0, 16, 32, 48, 64, 80, 96, 112, 128, 144, 160, 176, 192, 208, 224, 240, 256, 272, 288, 305, 321, 337, 353, 369,
    385, 401, 417, 433, 449, 465, 481, 497, 513, 529, 545, 561, 577, 594, 610, 626, 642, 658, 674, 690, 706, 722, 738,
    754, 770, 786, 802, 818, 834, 850, 866, 883, 899, 915, 931, 947, 963, 979, 995, 1011, 1027, 1043, 1059, 1075,
    1091, 1107, 1123, 1139, 1155, 1172, 1188, 1204, 1220, 1236, 1252, 1268, 1284, 1300, 1316, 1332, 1348, 1364, 1380,
    1396, 1412, 1428, 1444, 1460, 1477, 1493, 1509, 1525, 1541, 1557, 1573, 1589, 1605, 1621, 1637, 1653, 1669, 1685,
    1701, 1717, 1733, 1749, 1766, 1782, 1798, 1814, 1830, 1846, 1862, 1878, 1894, 1910, 1926, 1942, 1958, 1974, 1990,
    2006, 2022, 2038, 2055, 2071, 2087, 2103, 2119, 2135, 2151, 2167, 2183, 2199, 2215, 2231, 2247, 2263, 2279, 2295,
    2311, 2327, 2344, 2360, 2376, 2392, 2408, 2424, 2440, 2456, 2472, 2488, 2504, 2520, 2536, 2552, 2568, 2584, 2600,
    2616, 2633, 2649, 2665, 2681, 2697, 2713, 2729, 2745, 2761, 2777, 2793, 2809, 2825, 2841, 2857, 2873, 2889, 2905,
    2921, 2938, 2954, 2970, 2986, 3002, 3018, 3034, 3050, 3066, 3082, 3098, 3114, 3130, 3146, 3162, 3178, 3194, 3210,
    3227, 3243, 3259, 3275, 3291, 3307, 3323, 3339, 3355, 3371, 3387, 3403, 3419, 3435, 3451, 3467, 3483, 3499, 3516,
    3532, 3548, 3564, 3580, 3596, 3612, 3628, 3644, 3660, 3676, 3692, 3708, 3724, 3740, 3756, 3772, 3788, 3805, 3821,
    3837, 3853, 3869, 3885, 3901, 3917, 3933, 3949, 3965, 3981, 3997, 4013, 4029, 4045, 4061, 4077, 4094, 4094, 4077,
    4061, 4045, 4029, 4013, 3997, 3981, 3965, 3949, 3933, 3917, 3901, 3885, 3869, 3853, 3837, 3821, 3805, 3788, 3772,
    3756, 3740, 3724, 3708, 3692, 3676, 3660, 3644, 3628, 3612, 3596, 3580, 3564, 3548, 3532, 3516, 3499, 3483, 3467,
    3451, 3435, 3419, 3403, 3387, 3371, 3355, 3339, 3323, 3307, 3291, 3275, 3259, 3243, 3227, 3210, 3194, 3178, 3162,
    3146, 3130, 3114, 3098, 3082, 3066, 3050, 3034, 3018, 3002, 2986, 2970, 2954, 2938, 2921, 2905, 2889, 2873, 2857,
    2841, 2825, 2809, 2793, 2777, 2761, 2745, 2729, 2713, 2697, 2681, 2665, 2649, 2633, 2616, 2600, 2584, 2568, 2552,
    2536, 2520, 2504, 2488, 2472, 2456, 2440, 2424, 2408, 2392, 2376, 2360, 2344, 2327, 2311, 2295, 2279, 2263, 2247,
    2231, 2215, 2199, 2183, 2167, 2151, 2135, 2119, 2103, 2087, 2071, 2055, 2038, 2022, 2006, 1990, 1974, 1958, 1942,
    1926, 1910, 1894, 1878, 1862, 1846, 1830, 1814, 1798, 1782, 1766, 1749, 1733, 1717, 1701, 1685, 1669, 1653, 1637,
    1621, 1605, 1589, 1573, 1557, 1541, 1525, 1509, 1493, 1477, 1460, 1444, 1428, 1412, 1396, 1380, 1364, 1348, 1332,
    1316, 1300, 1284, 1268, 1252, 1236, 1220, 1204, 1188, 1172, 1155, 1139, 1123, 1107, 1091, 1075, 1059, 1043, 1027,
    1011, 995, 979, 963, 947, 931, 915, 899, 883, 866, 850, 834, 818, 802, 786, 770, 754, 738, 722, 706, 690, 674,
    658, 642, 626, 610, 594, 577, 561, 545, 529, 513, 497, 481, 465, 449, 433, 417, 401, 385, 369, 353, 337, 321, 305,
    288, 272, 256, 240, 224, 208, 192, 176, 160, 144, 128, 112, 96, 80, 64, 48, 32, 16, 0
};

//2. Sawtooth
const int Saw_LUT[NS] = {
    0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120,
    128, 136, 144, 152, 160, 168, 176, 184, 192, 200, 208, 216, 224,
    232, 240, 248, 256, 264, 272, 280, 288, 296, 304, 312, 320, 328,
    336, 344, 352, 360, 368, 376, 384, 392, 400, 408, 416, 424, 432,
    440, 448, 456, 464, 472, 480, 488, 496, 504, 512, 520, 528, 536,
    544, 552, 560, 568, 576, 585, 593, 601, 609, 617, 625, 633, 641,
    649, 657, 665, 673, 681, 689, 697, 705, 713, 721, 729, 737, 745,
    753, 761, 769, 777, 785, 793, 801, 809, 817, 825, 833, 841, 849,
    857, 865, 873, 881, 889, 897, 905, 913, 921, 929, 937, 945, 953,
    961, 969, 977, 985, 993, 1001, 1009, 1017, 1025, 1033, 1041, 1049,
    1057, 1065, 1073, 1081, 1089, 1097, 1105, 1113, 1121, 1129, 1137,
    1145, 1153, 1161, 1170, 1178, 1186, 1194, 1202, 1210, 1218, 1226,
    1234, 1242, 1250, 1258, 1266, 1274, 1282, 1290, 1298, 1306, 1314,
    1322, 1330, 1338, 1346, 1354, 1362, 1370, 1378, 1386, 1394, 1402,
    1410, 1418, 1426, 1434, 1442, 1450, 1458, 1466, 1474, 1482, 1490,
    1498, 1506, 1514, 1522, 1530, 1538, 1546, 1554, 1562, 1570, 1578,
    1586, 1594, 1602, 1610, 1618, 1626, 1634, 1642, 1650, 1658, 1666,
    1674, 1682, 1690, 1698, 1706, 1714, 1722, 1730, 1738, 1746, 1755,
    1763, 1771, 1779, 1787, 1795, 1803, 1811, 1819, 1827, 1835, 1843,
    1851, 1859, 1867, 1875, 1883, 1891, 1899, 1907, 1915, 1923, 1931,
    1939, 1947, 1955, 1963, 1971, 1979, 1987, 1995, 2003, 2011, 2019,
    2027, 2035, 2043, 2051, 2059, 2067, 2075, 2083, 2091, 2099, 2107,
    2115, 2123, 2131, 2139, 2147, 2155, 2163, 2171, 2179, 2187, 2195,
    2203, 2211, 2219, 2227, 2235, 2243, 2251, 2259, 2267, 2275, 2283,
    2291, 2299, 2307, 2315, 2323, 2331, 2340, 2348, 2356, 2364, 2372,
    2380, 2388, 2396, 2404, 2412, 2420, 2428, 2436, 2444, 2452, 2460,
    2468, 2476, 2484, 2492, 2500, 2508, 2516, 2524, 2532, 2540, 2548,
    2556, 2564, 2572, 2580, 2588, 2596, 2604, 2612, 2620, 2628, 2636,
    2644, 2652, 2660, 2668, 2676, 2684, 2692, 2700, 2708, 2716, 2724,
    2732, 2740, 2748, 2756, 2764, 2772, 2780, 2788, 2796, 2804, 2812,
    2820, 2828, 2836, 2844, 2852, 2860, 2868, 2876, 2884, 2892, 2900,
    2908, 2916, 2925, 2933, 2941, 2949, 2957, 2965, 2973, 2981, 2989,
    2997, 3005, 3013, 3021, 3029, 3037, 3045, 3053, 3061, 3069, 3077,
    3085, 3093, 3101, 3109, 3117, 3125, 3133, 3141, 3149, 3157, 3165,
    3173, 3181, 3189, 3197, 3205, 3213, 3221, 3229, 3237, 3245, 3253,
    3261, 3269, 3277, 3285, 3293, 3301, 3309, 3317, 3325, 3333, 3341,
    3349, 3357, 3365, 3373, 3381, 3389, 3397, 3405, 3413, 3421, 3429,
    3437, 3445, 3453, 3461, 3469, 3477, 3485, 3493, 3501, 3510, 3518,
    3526, 3534, 3542, 3550, 3558, 3566, 3574, 3582, 3590, 3598, 3606,
    3614, 3622, 3630, 3638, 3646, 3654, 3662, 3670, 3678, 3686, 3694,
    3702, 3710, 3718, 3726, 3734, 3742, 3750, 3758, 3766, 3774, 3782,
    3790, 3798, 3806, 3814, 3822, 3830, 3838, 3846, 3854, 3862, 3870,
    3878, 3886, 3894, 3902, 3910, 3918, 3926, 3934, 3942, 3950, 3958,
    3966, 3974, 3982, 3990, 3998, 4006, 4014, 4022, 4030, 4038, 4046,
    4054, 4062, 4070, 4078, 4086, 4095};

const int Sin_LUT[NS] = {
    2047, 2072, 2097, 2122, 2147, 2173, 2198, 2223, 2248, 2273, 2298,
    2323, 2347, 2372, 2397, 2422, 2446, 2471, 2496, 2520, 2545, 2569,
    2593, 2617, 2641, 2665, 2689, 2713, 2737, 2760, 2784, 2807, 2831,
    2854, 2877, 2900, 2922, 2945, 2968, 2990, 3012, 3034, 3056, 3078,
    3100, 3121, 3142, 3164, 3185, 3205, 3226, 3246, 3267, 3287, 3307,
    3326, 3346, 3365, 3384, 3403, 3422, 3441, 3459, 3477, 3495, 3512,
    3530, 3547, 3564, 3581, 3597, 3614, 3630, 3646, 3661, 3676, 3692,
    3706, 3721, 3735, 3749, 3763, 3777, 3790, 3803, 3816, 3829, 3841,
    3853, 3864, 3876, 3887, 3898, 3909, 3919, 3929, 3939, 3948, 3957,
    3966, 3975, 3983, 3991, 3999, 4006, 4013, 4020, 4027, 4033, 4039,
    4045, 4050, 4055, 4060, 4064, 4068, 4072, 4076, 4079, 4082, 4085,
    4087, 4089, 4091, 4092, 4093, 4094, 4094, 4095, 4094, 4094, 4093,
    4092, 4091, 4089, 4087, 4085, 4082, 4079, 4076, 4072, 4068, 4064,
    4060, 4055, 4050, 4045, 4039, 4033, 4027, 4020, 4013, 4006, 3999,
    3991, 3983, 3975, 3966, 3957, 3948, 3939, 3929, 3919, 3909, 3898,
    3887, 3876, 3864, 3853, 3841, 3829, 3816, 3803, 3790, 3777, 3763,
    3749, 3735, 3721, 3706, 3692, 3676, 3661, 3646, 3630, 3614, 3597,
    3581, 3564, 3547, 3530, 3512, 3495, 3477, 3459, 3441, 3422, 3403,
    3384, 3365, 3346, 3326, 3307, 3287, 3267, 3246, 3226, 3205, 3185,
    3164, 3142, 3121, 3100, 3078, 3056, 3034, 3012, 2990, 2968, 2945,
    2922, 2900, 2877, 2854, 2831, 2807, 2784, 2760, 2737, 2713, 2689,
    2665, 2641, 2617, 2593, 2569, 2545, 2520, 2496, 2471, 2446, 2422,
    2397, 2372, 2347, 2323, 2298, 2273, 2248, 2223, 2198, 2173, 2147,
    2122, 2097, 2072, 2047, 2022, 1997, 1972, 1947, 1921, 1896, 1871,
    1846, 1821, 1796, 1771, 1747, 1722, 1697, 1672, 1648, 1623, 1598,
    1574, 1549, 1525, 1501, 1477, 1453, 1429, 1405, 1381, 1357, 1334,
    1310, 1287, 1263, 1240, 1217, 1194, 1172, 1149, 1126, 1104, 1082,
    1060, 1038, 1016, 994, 973, 952, 930, 909, 889, 868, 848, 827, 807,
    787, 768, 748, 729, 710, 691, 672, 653, 635, 617, 599, 582, 564, 547,
    530, 513, 497, 480, 464, 448, 433, 418, 402, 388, 373, 359, 345, 331,
    317, 304, 291, 278, 265, 253, 241, 230, 218, 207, 196, 185, 175, 165,
    155, 146, 137, 128, 119, 111, 103, 95, 88, 81, 74, 67, 61, 55, 49, 44,
    39, 34, 30, 26, 22, 18, 15, 12, 9, 7, 5, 3, 2, 1, 0, 0, 0, 0, 0, 1,
    2, 3, 5, 7, 9, 12, 15, 18, 22, 26, 30, 34, 39, 44, 49, 55, 61, 67,
    74, 81, 88, 95, 103, 111, 119, 128, 137, 146, 155, 165, 175, 185, 196,
    207, 218, 230, 241, 253, 265, 278, 291, 304, 317, 331, 345, 359, 373,
    388, 402, 418, 433, 448, 464, 480, 497, 513, 530, 547, 564, 582, 599,
    617, 635, 653, 672, 691, 710, 729, 748, 768, 787, 807, 827, 848, 868,
    889, 909, 930, 952, 973, 994, 1016, 1038, 1060, 1082, 1104, 1126, 1149,
    1172, 1194, 1217, 1240, 1263, 1287, 1310, 1334, 1357, 1381, 1405, 1429,
    1453, 1477, 1501, 1525, 1549, 1574, 1598, 1623, 1648, 1672, 1697, 1722,
    1747, 1771, 1796, 1821, 1846, 1871, 1896, 1921, 1947, 1972, 1997, 2022
};

//B. Music waves
//1. Piano wave


uint32_t Piano_LUT[NS] = { 1459, 1366, 1273, 1172, 1076, 988, 903, 818, 741, 669, 601, 550, 514, 474, 432, 396, 366, 343, 319, 301, 292, 285, 281, 281, 294, 316, 335, 348, 373, 426, 496, 581, 663, 735, 805, 870, 938, 1002, 1068, 1140, 1213, 1291, 1369, 1443, 1509, 1578, 1660, 1748, 1835, 1917, 2001, 2074, 2129, 2189, 2250, 2297, 2328, 2360, 2397, 2418, 2425, 2429, 2433, 2435, 2431, 2427, 2433, 2444, 2442, 2428, 2412, 2397, 2383, 2364, 2339, 2304, 2259, 2212, 2158, 2090, 2009, 1917, 1828, 1748, 1673, 1601, 1532, 1466, 1406, 1355, 1305, 1255, 1211, 1184, 1173, 1163, 1155, 1153, 1150, 1145, 1144, 1156, 1179, 1201, 1222, 1249, 1280, 1306, 1330, 1355, 1385, 1424, 1472, 1522, 1573, 1623, 1669, 1713, 1759, 1800, 1835, 1875, 1917, 1962, 2011, 2065, 2123, 2178, 2227, 2270, 2307, 2340, 2374, 2413, 2452, 2492, 2527, 2554, 2572, 2585, 2601, 2617, 2629, 2632, 2629, 2626, 2616, 2599, 2581, 2567, 2550, 2529, 2512, 2491, 2462, 2425, 2386, 2350, 2316, 2281, 2248, 2213, 2173, 2131, 2088, 2040, 1991, 1946, 1911, 1882, 1854, 1825, 1797, 1771, 1744, 1715, 1694, 1681, 1669, 1649, 1628, 1607, 1594, 1586, 1575, 1558, 1538, 1526, 1525, 1530, 1538, 1544, 1551, 1562, 1580, 1607, 1642, 1683, 1732, 1788, 1851, 1914, 1972, 2029, 2088, 2148, 2209, 2271, 2330, 2388, 2444, 2497, 2545, 2589, 2630, 2670, 2706, 2740, 2772, 2801, 2823, 2837, 2848, 2855, 2858, 2855, 2847, 2834, 2816, 2796, 2773, 2748, 2718, 2684, 2647, 2609, 2569, 2527, 2487, 2450, 2411, 2364, 2313, 2260, 2209, 2158, 2108, 2056, 2004, 1953, 1905, 1857, 1811, 1770, 1736, 1704, 1670, 1636, 1605, 1582, 1563, 1549, 1541, 1541, 1548, 1560, 1573, 1587, 1601, 1620, 1644, 1675, 1710, 1746, 1785, 1827, 1871, 1913, 1953, 1992, 2034, 2081, 2132, 2183, 2231, 2278, 2322, 2364, 2401, 2436, 2471, 2508, 2547, 2586, 2626, 2664, 2698, 2730, 2764, 2797, 2827, 2854, 2879, 2903, 2926, 2944, 2957, 2965, 2971, 2975, 2979, 2982, 2980, 2968, 2947, 2920, 2891, 2860, 2822, 2778, 2731, 2686, 2643, 2600, 2554, 2503, 2449, 2393, 2337, 2279, 2222, 2164, 2104, 2043, 1983, 1930, 1885, 1845, 1806, 1769, 1735, 1702, 1668, 1635, 1607, 1588, 1580, 1579, 1585, 1596, 1610, 1631, 1656, 1686, 1720, 1759, 1805, 1857, 1915, 1977, 2040, 2102, 2164, 2228, 2299, 2375, 2455, 2537, 2620, 2703, 2784, 2864, 2944, 3027, 3108, 3188, 3265, 3341, 3416, 3487, 3553, 3612, 3663, 3707, 3743, 3776, 3807, 3836, 3858, 3872, 3875, 3871, 3859, 3842, 3818, 3786, 3747, 3703, 3655, 3604, 3550, 3493, 3433, 3370, 3300, 3224, 3142, 3055, 2966, 2876, 2784, 2690, 2596, 2500, 2403, 2302, 2200, 2096, 1994, 1891, 1787, 1686, 1588, 1493, 1397, 1300, 1204, 1113, 1030, 952, 879, 809, 745, 686, 631, 578, 525, 478, 437, 404, 380, 363, 354, 348, 347, 350, 357, 369, 384, 404, 431, 466, 508, 556, 605, 656, 708, 761, 818, 879, 944, 1012, 1081, 1149, 1216, 1284, 1351, 1417, 1483, 1549, 1612, 1672, 1725, 1774, 1820, 1863, 1902, 1936, 1964, 1987, 2007, 2023, 2036, 2049, 2060, 2067, 2070, 2067, 2060, 2047, 2029, 2004, 1975, 1945, 1915, 1887, 1858, 1826, 1791, 1751, 1709, 1664, 1618, 1574, 1533, 1495, 1460, 1426, 1395, 1365, 1338, 1310 };
uint32_t Guitar_LUT[NS] = { 1991, 1978, 1969, 1954, 1938, 1948, 1975, 1982, 1951, 1911, 1905, 1931, 1945, 1934, 1936, 1975, 2016, 2015, 1989, 1984, 2007, 2023, 2008, 1982, 1980, 1994, 1993, 1972, 1958, 1974, 2007, 2031, 2038, 2026, 2000, 1989, 2001, 2006, 1985, 1957, 1942, 1932, 1917, 1898, 1881, 1879, 1896, 1918, 1931, 1948, 1968, 1979, 1993, 2028, 2051, 2031, 2006, 2026, 2064, 2062, 2016, 1981, 2000, 2056, 2082, 2057, 2034, 2063, 2103, 2086, 2032, 2018, 2053, 2086, 2077, 2035, 2003, 2003, 2012, 2000, 1980, 1984, 2006, 2022, 2024, 2024, 2038, 2073, 2116, 2143, 2138, 2117, 2110, 2117, 2111, 2097, 2093, 2103, 2116, 2117, 2102, 2078, 2062, 2060, 2064, 2066, 2066, 2052, 2035, 2047, 2053, 1992, 1907, 1905, 1986, 2030, 1967, 1887, 1908, 1995, 2025, 1970, 1925, 1967, 2047, 2046, 1949, 1874, 1897, 1949, 1933, 1863, 1827, 1849, 1865, 1840, 1795, 1754, 1733, 1735, 1749, 1757, 1741, 1692, 1647, 1646, 1676, 1671, 1610, 1573, 1620, 1661, 1618, 1568, 1606, 1695, 1744, 1715, 1654, 1637, 1681, 1722, 1707, 1666, 1665, 1702, 1733, 1736, 1716, 1677, 1656, 1689, 1737, 1731, 1678, 1654, 1692, 1733, 1709, 1646, 1626, 1676, 1732, 1714, 1649, 1643, 1713, 1770, 1763, 1732, 1737, 1779, 1810, 1806, 1799, 1808, 1810, 1802, 1812, 1845, 1871, 1875, 1875, 1894, 1913, 1910, 1912, 1957, 2018, 2037, 2013, 1993, 2011, 2042, 2039, 2016, 2020, 2049, 2061, 2046, 2037, 2064, 2109, 2132, 2127, 2118, 2113, 2103, 2096, 2100, 2089, 2057, 2046, 2082, 2126, 2123, 2081, 2067, 2114, 2178, 2191, 2153, 2140, 2191, 2236, 2206, 2146, 2129, 2152, 2175, 2182, 2165, 2128, 2105, 2126, 2168, 2180, 2159, 2145, 2164, 2188, 2172, 2111, 2063, 2086, 2138, 2139, 2099, 2089, 2115, 2126, 2104, 2084, 2113, 2174, 2201, 2178, 2152, 2164, 2196, 2196, 2165, 2163, 2203, 2241, 2253, 2251, 2254, 2269, 2292, 2319, 2341, 2340, 2317, 2301, 2311, 2331, 2328, 2296, 2282, 2327, 2391, 2398, 2355, 2339, 2384, 2447, 2470, 2447, 2435, 2474, 2523, 2517, 2459, 2418, 2434, 2462, 2454, 2432, 2438, 2472, 2496, 2492, 2486, 2490, 2477, 2443, 2421, 2423, 2416, 2381, 2355, 2384, 2432, 2416, 2352, 2339, 2393, 2418, 2366, 2319, 2354, 2426, 2431, 2351, 2272, 2269, 2308, 2299, 2229, 2175, 2186, 2222, 2218, 2170, 2125, 2121, 2145, 2153, 2113, 2046, 2002, 1992, 1979, 1940, 1880, 1819, 1796, 1821, 1836, 1788, 1713, 1683, 1701, 1702, 1649, 1577, 1543, 1553, 1543, 1472, 1393, 1372, 1390, 1385, 1337, 1289, 1278, 1296, 1316, 1325, 1315, 1285, 1261, 1261, 1263, 1236, 1198, 1189, 1222, 1268, 1277, 1241, 1224, 1264, 1307, 1290, 1238, 1223, 1257, 1274, 1231, 1162, 1124, 1121, 1119, 1104, 1093, 1101, 1126, 1154, 1180, 1201, 1208, 1200, 1199, 1212, 1216, 1198, 1186, 1210, 1250, 1259, 1246, 1259, 1303, 1346, 1360, 1354, 1369, 1416, 1449, 1448, 1450, 1482, 1516, 1523, 1520, 1534, 1550, 1554, 1568, 1598, 1621, 1625, 1628, 1654, 1689, 1695, 1666, 1642, 1667, 1710, 1706, 1662, 1654, 1704, 1757, 1766, 1749, 1758, 1803, 1846, 1855, 1840, 1833, 1854, 1886, 1906, 1903, 1875, 1848, 1857, 1900, 1933, 1933, 1928, 1952, 1989, 1996, 1975, 1968, 1999, 2036, 2039, 2014, 2003, 2023, 2047, 2047, 2045, 2081, 2143, 2174, 2153, 2127, 2144, 2186, 2204, 2194, 2182, 2188 };
uint32_t Drum_LUT[NS] = { 3900, 4091, 4095, 4095, 4095, 4093, 4095, 4058, 3823, 3657, 3859, 4082, 4095, 4091, 4093, 4093, 4091, 4046, 4024, 4033, 4069, 4093, 4095, 4094, 4072, 4095, 3942, 3555, 3369, 3419, 3574, 3727, 3881, 4059, 4089, 4086, 4030, 3710, 3435, 3456, 3507, 3427, 3379, 3420, 3501, 3553, 3342, 3012, 2925, 2833, 2517, 2340, 2504, 2775, 2890, 2737, 2481, 2410, 2449, 2408, 2389, 2436, 2364, 2112, 1809, 1594, 1643, 1911, 2004, 1744, 1454, 1430, 1451, 1190, 835, 761, 948, 1094, 1028, 755, 548, 756, 1111, 1189, 1154, 1190, 1190, 1057, 778, 526, 579, 715, 480, 132, 41, 65, 67, 47, 17, 13, 10, 33, 203, 450, 424, 208, 117, 54, 19, 50, 103, 164, 111, 22, 11, 78, 168, 104, 22, 20, 7, 50, 73, 20, 7, 3, 43, 91, 54, 0, 5, 2, 3, 7, 11, 0, 0, 0, 9, 48, 28, 0, 1, 13, 13, 0, 0, 0, 0, 5, 7, 0, 0, 11, 11, 5, 14, 33, 10, 4, 41, 49, 38, 55, 87, 115, 155, 166, 127, 88, 87, 118, 134, 117, 103, 139, 240, 343, 365, 340, 437, 721, 925, 865, 776, 859, 1050, 1231, 1306, 1308, 1414, 1712, 2092, 2316, 2257, 2095, 2117, 2356, 2635, 2816, 2855, 2848, 2885, 2908, 2982, 3114, 3137, 3163, 3301, 3378, 3389, 3428, 3424, 3458, 3646, 3736, 3573, 3373, 3354, 3539, 3673, 3638, 3671, 3794, 3845, 3783, 3652, 3651, 3778, 3852, 3880, 3931, 3940, 3860, 3811, 3870, 3921, 3898, 3846, 3829, 3845, 3860, 3877, 3900, 3887, 3850, 3868, 3918, 3944, 3897, 3745, 3613, 3646, 3674, 3643, 3715, 3828, 3860, 3842, 3860, 3917, 3924, 3840, 3688, 3651, 3784, 3859, 3853, 3902, 3966, 3989, 4002, 4026, 4014, 3991, 4025, 4039, 3978, 3884, 3873, 3983, 4055, 4059, 4066, 4048, 4007, 4024, 4079, 3986, 3771, 3659, 3648, 3714, 3794, 3730, 3636, 3633, 3602, 3557, 3578, 3555, 3376, 3165, 3008, 2835, 2699, 2689, 2722, 2693, 2626, 2571, 2430, 2248, 2169, 2075, 1893, 1728, 1610, 1572, 1566, 1458, 1350, 1296, 1049, 716, 624, 588, 514, 579, 552, 377, 357, 424, 398, 312, 220, 182, 186, 177, 203, 268, 273, 217, 189, 179, 191, 222, 243, 237, 181, 143, 200, 253, 222, 179, 162, 165, 187, 218, 247, 236, 181, 152, 159, 146, 143, 181, 199, 203, 196, 192, 218, 238, 220, 177, 134, 126, 132, 108, 104, 112, 88, 75, 84, 108, 121, 98, 89, 124, 127, 94, 84, 90, 109, 116, 88, 66, 83, 98, 85, 57, 47, 54, 46, 43, 59, 72, 70, 85, 97, 105, 116, 122, 149, 189, 192, 215, 321, 484, 605, 608, 615, 763, 923, 976, 1011, 1099, 1213, 1256, 1192, 1214, 1399, 1534, 1568, 1632, 1746, 1883, 2040, 2207, 2344, 2387, 2337, 2291, 2341, 2494, 2703, 2874, 2928, 2891, 2834, 2820, 2893, 3007, 3085, 3146, 3304, 3554, 3699, 3682, 3651, 3673, 3722, 3758, 3795, 3924, 4064, 4095, 4095, 4088, 4069, 4079, 4087, 4077, 4086, 4091, 4091, 4095, 4087, 4089, 4080, 4081, 4095, 4095, 4091, 4095, 4095, 4095, 4095, 4088, 4074, 4080, 4089, 4095, 4093, 4083, 4082, 4089, 4085, 4090, 4094, 4094, 4095, 4095, 4095, 4095, 4095, 4095, 4090, 4071, 4053, 4062, 4083 };

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
/* USER CODE BEGIN PFP */
void EXTI0_IRQHandler(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  init_LCD();


  /* USER CODE BEGIN 2 */
  // TODO: Start TIM3 in PWM mode on channel 3
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);

  // TODO: Start TIM2 in Output Compare (OC) mode on channel 1
  HAL_TIM_OC_Start(&htim2, TIM_CHANNEL_1);

  // TODO: Start DMA in IT mode on TIM2->CH1. Source is LUT and Dest is TIM3->CCR3; start with Sine LUT
  HAL_DMA_Start_IT(&hdma_tim2_ch1, (uint32_t)Sin_LUT, DestAddress, NS);
  current_waveform = 1;

  // TODO: Write current waveform to LCD(Sine is the first waveform)
  lcd_command(CLEAR);
  lcd_putstring("Sine");

  // TODO: Enable DMA (start transfer from LUT to CCR)
  __HAL_TIM_ENABLE_DMA(&htim2, TIM_DMA_CC1);
  /* USER CODE END 2 */


  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 0;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = TIM2_Ticks;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_OC_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN TIM2_Init 2 */
  /* TIM2_CH1 DMA Init */
  __HAL_RCC_DMA1_CLK_ENABLE();

  hdma_tim2_ch1.Instance = DMA1_Stream5;
  hdma_tim2_ch1.Init.Channel = DMA_CHANNEL_3;         // TIM2_CH1 is on channel 3
  hdma_tim2_ch1.Init.Direction = DMA_MEMORY_TO_PERIPH; // Memory -> TIM3->CCR3
  hdma_tim2_ch1.Init.PeriphInc = DMA_PINC_DISABLE;    // Peripheral address fixed
  hdma_tim2_ch1.Init.MemInc = DMA_MINC_ENABLE;        // Memory address increments
  hdma_tim2_ch1.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;
  hdma_tim2_ch1.Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
  hdma_tim2_ch1.Init.Mode = DMA_CIRCULAR;            // Repeat LUT automatically
  hdma_tim2_ch1.Init.Priority = DMA_PRIORITY_HIGH;
  hdma_tim2_ch1.Init.FIFOMode = DMA_FIFOMODE_DISABLE;

  if (HAL_DMA_Init(&hdma_tim2_ch1) != HAL_OK)
  {
      Error_Handler();
  }

  /* Link DMA handle to TIM2 handle */
  __HAL_LINKDMA(&htim2, hdma[TIM_DMA_ID_CC1], hdma_tim2_ch1);
  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 0;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = TIM3_Ticks;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();

  // -------------------------------
  // LCD pins configuration
  // -------------------------------
  // Configure PC14 (RS) and PC15 (E) as output push-pull
  GPIO_InitStruct.Pin = GPIO_PIN_14 | GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  // Configure PB8 (D4) and PB9 (D5) as output push-pull
  GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  // Configure PA12 (D6) and PA15 (D7) as output push-pull
  GPIO_InitStruct.Pin = GPIO_PIN_12 | GPIO_PIN_15;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  // Set all LCD pins LOW initially
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8 | GPIO_PIN_9, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12 | GPIO_PIN_15, GPIO_PIN_RESET);


  // -------------------------------
  // Button0 configuration (PA0)
  // -------------------------------
  GPIO_InitStruct.Pin = Button0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING; // Interrupt on rising edge
  GPIO_InitStruct.Pull = GPIO_PULLUP;         // Use pull-up resistor
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  // Enable and set EXTI line 0 interrupt priority
  HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void EXTI0_IRQHandler(void){

// TODO: Debounce using HAL_GetTick()
static uint32_t last_button_press_time = 0;
uint32_t current_time = HAL_GetTick();

 // Debounce check: Ensure at least 200 ms between button presses
if (current_time - last_button_press_time >= 200) {
// Update last button press time
last_button_press_time = current_time;

// Disable DMA before switching LUT
__HAL_TIM_DISABLE_DMA(&htim2, TIM_DMA_CC1);
HAL_DMA_Abort_IT(&hdma_tim2_ch1);

// Switch waveform
switch (current_waveform) {
case 0: current_waveform = 1; HAL_DMA_Start_IT(&hdma_tim2_ch1, (uint32_t)Sin_LUT, DestAddress, NS); lcd_command(CLEAR); lcd_putstring("Sine"); break;
case 1: current_waveform = 2; HAL_DMA_Start_IT(&hdma_tim2_ch1, (uint32_t)Saw_LUT, DestAddress, NS); lcd_command(CLEAR); lcd_putstring("Sawtooth"); break;
case 2: current_waveform = 3; HAL_DMA_Start_IT(&hdma_tim2_ch1, (uint32_t)Triangle_LUT, DestAddress, NS); lcd_command(CLEAR); lcd_putstring("Triangular"); break;
case 3: current_waveform = 4; HAL_DMA_Start_IT(&hdma_tim2_ch1, (uint32_t)Piano_LUT, DestAddress, NS); lcd_command(CLEAR); lcd_putstring("Piano"); break;
case 4: current_waveform = 5; HAL_DMA_Start_IT(&hdma_tim2_ch1, (uint32_t)Guitar_LUT, DestAddress, NS); lcd_command(CLEAR); lcd_putstring("Guitar"); break;
case 5: current_waveform = 0; HAL_DMA_Start_IT(&hdma_tim2_ch1, (uint32_t)Drum_LUT, DestAddress, NS); lcd_command(CLEAR); lcd_putstring("Drum"); break;
}

// Re-enable DMA transfer after changing LUT
__HAL_TIM_ENABLE_DMA(&htim2, TIM_DMA_CC1);
}
HAL_GPIO_EXTI_IRQHandler(Button0_Pin); // Clear interrupt flags
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
