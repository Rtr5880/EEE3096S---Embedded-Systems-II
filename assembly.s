/*
 * assembly.s
 *
 */
 
 @ DO NOT EDIT
	.syntax unified
    .text
    .global ASM_Main
    .thumb_func

@ DO NOT EDIT
vectors:
	.word 0x20002000
	.word ASM_Main + 1

@ DO NOT EDIT label ASM_Main
ASM_Main:

	@ Some code is given below for you to start with
	LDR R0, RCC_BASE  		@ Enable clock for GPIOA and B by setting bit 17 and 18 in RCC_AHBENR
	LDR R1, [R0, #0x14]
	LDR R2, AHBENR_GPIOAB	@ AHBENR_GPIOAB is defined under LITERALS at the end of the code
	ORRS R1, R1, R2
	STR R1, [R0, #0x14]

	LDR R0, GPIOA_BASE		@ Enable pull-up resistors for pushbuttons
	MOVS R1, #0b01010101
	STR R1, [R0, #0x0C]
	LDR R1, GPIOB_BASE  	@ Set pins connected to LEDs to outputs
	LDR R2, MODER_OUTPUT
	STR R2, [R1, #0]
	MOVS R2, #0         	@ NOTE: R2 will be dedicated to holding the value on the LEDs

@ TODO: Add code, labels and logic for button checks and LED patterns

main_loop:

	main_loop:
    @ Read pushbuttons (SW0-SW3 from GPIOA->IDR)
    LDR R4, GPIOA_BASE
    LDR R5, [R4, #0x10]       @ R5 = GPIOA->IDR

    @ Mask for bits 0-3
    MOVS R0, #0x0F
    ANDS R5, R5, R0            @ R5 = R5 & 0x0F

    @ SW2 check (bit 2 = 0)
    MOVS R0, #0x04             @ Mask for SW2
    ANDS R0, R5, R0            @ R0 = R5 & 0x04
    CMP R0, #0
    BNE check_sw3
    MOVS R2, #0xAA             @ Set LED pattern to 0xAA
    BL delay_long
    B write_leds

check_sw3:
    @ SW3 check (bit 3 = 0)
    MOVS R0, #0x08             @ Mask for SW3
    ANDS R0, R5, R0
    CMP R0, #0
    BNE normal_mode
    BL delay_long               @ Freeze
    B write_leds

normal_mode:
    MOVS R6, #1                @ Default increment = 1

    @ SW0 check (bit 0 = 0)
    MOVS R0, #0x01             @ Mask for SW0
    ANDS R0, R5, R0
    CMP R0, #0
    BNE check_sw1
    MOVS R6, #2                @ Increment by 2 if pressed

check_sw1:
    @ SW1 check (bit 1 = 0)
    MOVS R0, #0x02             @ Mask for SW1
    ANDS R0, R5, R0
    CMP R0, #0
    BNE do_increment
    BL delay_short              @ Use short delay
    ADDS R2, R2, R6            @ Then increment
    B update_leds              @ Skip long delay

do_increment:
    ADDS R2, R2, R6
    BL delay_long

update_leds:
    CMP R2, #0xFF
    BLS write_leds
    MOVS R2, #0

write_leds:
    STR R2, [R1, #0x14]
    B main_loop


@ Delay Subroutines
delay_long:
	LDR R3, =LONG_DELAY_CNT @ load the address value into R3
	LDR R3, [R3]			@ load the counter
delay_long_loop:
	SUBS R3, R3, #1			@ subtract 1 and set flags
	BNE delay_long_loop		@ repeat until R3 = 0
	BX LR					@ return to caller

delay_short:
	LDR R3, =SHORT_DELAY_CNT
	LDR R3, [R3]
delay_short_loop:
	SUBS R3, R3, #1
	BNE delay_short_loop
	BX LR

@ LITERALS; DO NOT EDIT
	.align
RCC_BASE: 			.word 0x40021000
AHBENR_GPIOAB: 		.word 0b1100000000000000000
GPIOA_BASE:  		.word 0x48000000
GPIOB_BASE:  		.word 0x48000400
MODER_OUTPUT: 		.word 0x5555

@ TODO: Add your own values for these delays
LONG_DELAY_CNT: 	.word 1400000    @ ~0.7s
SHORT_DELAY_CNT: 	.word 600000   @~0.3s
