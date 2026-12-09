// The pins of the XL are numbered as if they are part of the RP so A0 is 30 , B0 is 38 and B7 is 46
#pragma once

#define SNOWDIVE
#define SNOWDIVE_BTM_PALMTOP
#define SNOWDIVE_BTM_PALMTOP_V1

#define USB_VID				0x1209
#define USB_PID				0xB182
#define USB_PRODUCT			"Snowdive BTM V0"

// CPU-connected bus
#define PIN_PUPPET_SDA		28 //
#define PIN_PUPPET_SCL		29 //
#define PIN_INT				22 // EC int

// internal touchpad and other I2C device bus
#define PIN_SDA				18 //
#define PIN_SCL				23 //

// touchpad/other addon pins (likely absent okok)
//#define PIN_TP_MOTION		24 //
#define PIN_ADDON_RP_1		24 //
#define PIN_ADDON_RP_2		25 //
#define PIN_ADDON_EX_1		45 //
#define PIN_ADDON_EX_2		44 //

// just to avoid bothering with compiling touchpad module in or out
#define PIN_TP_MOTION       PIN_ADDON_RP_1
#define PIN_TP_RESET        PIN_ADDON_EX_1
#define PIN_TP_SHUTDOWN     PIN_ADDON_EX_2

// IO expanders

#define HAS_XL9535

#define XL9535_BTM_LEFT_ADDR 0x26 // U21, addr range from 30 to 45 (inclusive)
#define XL9535_BTM_RIGHT_ADDR 0x27 // U28, addr range from 46 to 61 (inclusive)
#define XL9535_TOP_LEFT_ADDR 0x24 // U27, addr range from 62 to 77 (inclusive)
#define XL9535_TOP_RIGHT_ADDR 0x25 // U25, addr range from 78 to 93 (inclusive)

#define PIN_XL9535_BOTTOM_INT  17 // two expander INTs joined together, bottom board
#define PIN_XL9535_TOP_INT  16 // two expander INTs joined together, bottom board

#define HAS_I2C_RTC
#define HAS_I2C_RTC_INTBUG

// very important pin, switches the two top board IO expanders to EC control instead of CPU control
#define PIN_IO_MUX_SEL 38 //

/*

POWER and USB-C

*/

#define PIN_3V3_EC_EN 42 // very important, needed for the top IO expanders to show up
#define PIN_PI_PWR 62 // # TOP BOARD
#define PIN_ESP_PWR 65 // # TOP BOARD
#define PIN_5V_BOOST_EN 72 // 0x52 // # TOP BOARD
#define PIN_5V_PGOOD 73 // 0x52 // # TOP BOARD
#define PIN_5V_BTM_PGOOD 54 // 0x52 //
#define PIN_5V_BTM_BOOST_EN 52 // 0x52 //
#define PIN_VBUS_DET 26 // ADC, actually

#define PIN_CHG_DIS 55 // 0x52 //
#define PIN_CHG_PWR 56 // 0x52 //
#define PIN_VBUS_BYPASS 59 //
#define PIN_VINB_PGOOD 58 //
#define PIN_VINB_EN 57 // inverted!

#define PIN_BAT_ADC 27 //

// USB-C

#define FUSB302_ADDR 0x23 // new FUSB is the B01 variant, to avoid conflicts with the top FUSB302
#define FUSB302_TOP_ADDR 0x22 // top board, may not be present depending on the FUSB mux state
#define PIN_FUSB_INT 43 //
#define PIN_FUSB_MUX_SEL 75 // 0x51 // TOP BOARD
#define PIN_FUSB_TOP_INT 77 // TOP BOARD

// two USB-C ports on the sides
#define WUSB_LEFT_ADDR 0x60
#define PIN_WUSB_LEFT_INT 30 //
#define PIN_WUSB_LEFT_PWR 31 //
#define WUSB_RIGHT_ADDR 0x68
#define PIN_WUSB_RIGHT_INT 60 //
#define PIN_WUSB_RIGHT_PWR 61 //

// 3 TMP102 sensors onboard, 0x49,0x4a on top board, and U34 0x4b.
// will be used for monitoring power circuitry local temperature
#define TEMP_BASE_ADDR 0x49

/*

PERIPHERALS

*/

#define HAS_VIBROMOTOR

// Snowdive uses Neopixels just like Blepis
#define PIN_NEO_PIXEL 20 //
#define NEOPIXEL_AMOUNT 4 // two on bottom board, two on top board

// ESP32-C6 pins
#define PIN_ESP_EN 63 // # TOP BOARD
#define PIN_ESP_BOOT 64 // # TOP BOARD

#define PIN_BUZZER 19 //
#define PIN_VIBRO_DRV 21 // 0x50 //
#define PIN_DISP_EXTIN 68 // 0x53 // # TOP BOARD
#define PIN_DISP_RST  69 // 0x53 // # TOP BOARD
// backlights (currently driven exclusively together)
//#define PIN_BKL	      25 // BKL //
// LCD-specific backlight
//#define PIN_LCDBL_DRV 24 // BKL //

#define IS31FL3193_TOP_ADDR 0x6a
#define IS31FL3193_BTM_ADDR 0x69

#define PIN_UART_MUX_SEL 66 // TOP BOARD
#define PIN_I2C_PU_PWR 37 //
#define PIN_RTC_INT 36 //

// defining a testpointed (non-pulled) pin so it can be set to output to avoid wasting time on possible interrupts
#define PIN_UNUSED1 35 //

// on Snowdive, there's seven USB muxes: five on the bottom board and a pair on the top board.
// the top board muxes switch between device and host mode (which is kinda what the driver expects)
// specifically, the two muxes switch a USB hub in/out.
// the bottom board muxes boot the board into a standalone "keyboard and hub" mode by default,
// but it will connect all peripherals to FFC once you switch a GPIO instead.
// it also connects RP2040 to FFC which is useful for failsafe mode
// (keyboard and mouse support before the beepy-kbd driver has loaded).
// it's not perfect sadly since v1 bottom board kinda breaks keyboard&mouse mode, but it do be like that.

#define PIN_USB_MUX_BTM_MODE 39 // "USBC_MUX_MODE"
#define PIN_USB_MUX_BTM_ADDON 40 // "USB_MUX_ADDON"
#define PIN_USB_MUX_BTM_CENTER_EN 41 // "USBC_CENTER_EN"
#define PIN_USB_MUX_TOP_C_SEL 76 // TOP BOARD, "USBC_C_MUX". these two have to be driven in unison and inverted. maybe v1 fixes that
#define PIN_USB_MUX_TOP_S_SEL 74 // TOP BOARD, "USBC_S_MUX".
//#define PIN_USB_MUX_EN ?? // TOP BOARD, but not present. maybe oversight? yet unused but I've had plans.

#define PIN_TAL 53 //
#define PIN_USBC_OUT_EN 88 // TOP BOARD, "USBC_SRC_EN"
#define PIN_USBC_OUT_FLG 89 // TOP BOARD, "USBC_SRC_FLG"
#define PIN_USBC_IN_EN 90 // TOP BOARD, "USBC_SNK_EN"
#define PIN_USBC_IN_FLG 91 // TOP BOARD, "USBC_SNK_FLG"

// on Snowdive, there's also an LTE modem

#define PIN_MODEM_IO_PWRKEY 80 // 0x52 // # TOP BOARD
#define PIN_MODEM_IO_RST 81 // 0x52 // # TOP BOARD
#define PIN_MODEM_IO_BOOTCFG 82 // 0x52 // # TOP BOARD
#define PIN_MODEM_PWR_PGOOD 92 // 0x52 // # TOP BOARD
#define PIN_MODEM_PWR_EN 93 // 0x52 // # TOP BOARD

// and there's an optional TPM we can reset!

#define PIN_TPM_RST 79 // 0x52 // # TOP BOARD

//PIN_PROG_DET not present
//PIN_CHG_DET not present
//PIN_CLED_EN not present
//PIN_USBC_OUT_PWR_EN not present

/*

KEYBOARD and BUTTONS

*/

// keyboard matrix

// side buttons
#define PIN_BUTTON_3 32 //
#define PIN_BUTTON_2 33 //
#define PIN_BUTTON_1 34 //
// keyboard buttons
#define PIN_KBUTTON_1 51 //
#define PIN_KBUTTON_2 50 //
#define PIN_KBUTTON_3 49 //
#define PIN_KBUTTON_4 48 //
#define PIN_KBUTTON_5 47 //
#define PIN_KBUTTON_6 46 //
// bottom buttons
#define PIN_TBUTTON_1 87 //
#define PIN_TBUTTON_2 86 //
#define PIN_TBUTTON_3 85 //
#define PIN_TBUTTON_4 84 //
#define PIN_TBUTTON_5 83 //

#define NUM_OF_ROWS			8
#define PINS_COLS \
	8,  \
	10, \
	12, \
	14, \
	9,  \
	11, \
	13, \
    15

#define NUM_OF_COLS			8
#define PINS_ROWS \
	6, \
	5, \
	4, \
	3, \
	2, \
	1, \
    0, \
    7

#define NUM_OF_BTNS			14
#define POWER_BTN           3
#define PINS_BTNS \
	PIN_BUTTON_1, PIN_BUTTON_2, PIN_BUTTON_3, PIN_KBUTTON_1, PIN_KBUTTON_2, PIN_KBUTTON_3, PIN_KBUTTON_4, PIN_KBUTTON_5, PIN_KBUTTON_6, PIN_TBUTTON_1, PIN_TBUTTON_2, PIN_TBUTTON_3, PIN_TBUTTON_4, PIN_TBUTTON_5
#define BTN_KEYS \
	KEY_F7, KEY_F8, KEY_F18, KEY_F1, KEY_F2, KEY_F3, KEY_F4, KEY_F5, KEY_F6, KEY_F9, KEY_F10, KEY_F11, KEY_F12, KEY_F13

#define PIN_GPIOEXP0 PIN_ESP_EN
#define PIN_GPIOEXP1 PIN_ESP_PWR
#define PIN_GPIOEXP2 PIN_ESP_BOOT
#define PIN_GPIOEXP3 PIN_MODEM_PWR_EN
#define PIN_GPIOEXP4 PIN_MODEM_IO_PWRKEY
#define PIN_GPIOEXP5 PIN_MODEM_IO_RST
#define PIN_GPIOEXP6 PIN_MODEM_IO_BOOTCFG
#define PIN_GPIOEXP7 PIN_USBC_OUT_EN

#define PICO_FLASH_SIZE_BYTES (16 * 1024 * 1024)
