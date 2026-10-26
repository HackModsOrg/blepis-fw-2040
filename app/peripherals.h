#pragma once

#include <stdint.h>

void peripherals_init(bool standalone);
void boost_enable(void);
void boost_disable(void);
void charger_enable(void);
void charger_disable(void);
void charger_lopwr(void);
void charger_hipwr(void);
void usbmux_rp_cpu_keyboard_fallback(void);
void usbmux_rp_center(void);
void usbmux_rp_disconnect(void);
void usbmux_hub(void);
void usbmux_host(void);
void usbmux_rp2040(void);
void fusbmux_rp2040(void);
void fusbmux_zero(void);
void uartmux_exp(void);
void uartmux_intl(void);
