#include <stdint.h>
#include <stddef.h>
#include <string.h>

#include "rp2040-map.h"
#include "helpers.h"
#include "gpio.h"
#include "spi.h"
#include "max7219.h"
#include "resets.h"
#include "clocks.h"
#include "uart.h"
#include "protocall.h"

#define LED_PIN (25)

static inline void set_spi0_pinmux(void);
static inline void set_uart0_pinmux(void);
static void uart_callback(void);

int main(void) {
	static uint16_t frame[8];
	uint8_t *data;
	size_t i = 0;
	size_t max = 0;


	init_xosc();
	set_perif_clock_xosc();

	set_reset(RESETS_PLL_USB, 0);
	set_reset(RESETS_PLL_SYS, 0);
	set_usb_pll();
	set_sys_pll();

	set_sys_clock_pll_sys();

	set_reset(RESETS_IO_BANK0, 0);
	set_reset(RESETS_SPI0, 0);
	set_reset(RESETS_UART0, 0);

	set_spi0_pinmux();
	set_uart0_pinmux();

	set_pinfunc(LED_PIN, 5);

	SIO_BASE[9] = 1 << LED_PIN; // OE_SET

	uart_init();
	init_spi(0);
	init_max7219();

	uart_set_callback(uart_callback);
	uart_rx_int_en();

	//max7219_gen_frame(data, frame);
	//spi_fill_tx_fifo(frame, 8);
	while(1) {
		uint32_t speed = protocall_getspeed() << 8;

		if(protocall_is_animate())
			speed <<= 1;

		delay(speed);

		max7219_set_brightness(protocall_getbrightness());

		data = protocall_getdata(&max);
		if(!data)
			continue;

		if (i >= max)
			i = 0;

		if (protocall_is_animate())
			max7219_gen_frame(&data[i * 8], frame);
		else
			max7219_gen_frame_cir(data, frame, i, max);

		spi_fill_tx_fifo(frame, 8);

		i++;
		//uart_puts("hello!\r\n");
	}

	return 0;
}

static void uart_callback(void) {
	int ch = 0, ret;

	ch = uart_getc();
	if(ch != -1) {
		ret = protocall_appended(ch);
		if (ret == PROTOCALL_INVALID) {
			SIO_BASE[7] = 1 << LED_PIN; // OUT_XOR
		}
	}
}

static inline void set_uart0_pinmux(void) {
	set_pinfunc(0, GPIO_FUNC_UART); /* TX, PICO PIN 1 */
	set_pinfunc(1, GPIO_FUNC_UART); /* RX, PICO PIN 2 */
}

static inline void set_spi0_pinmux(void) {
	set_pinfunc(2, GPIO_FUNC_SPI); /* SCK, PICO PIN 4*/
	set_pinfunc(3, GPIO_FUNC_SPI); /* TX,  PICO PIN 5*/
	set_pinfunc(4, GPIO_FUNC_SPI); /* RX,  PICO PIN 6*/
	set_pinfunc(5, GPIO_FUNC_SPI); /* CS,  PICO PIN 7*/
}
