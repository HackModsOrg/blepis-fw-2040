#include "backlight.h"
#include "reg.h"
#include "shared_i2c.h"

#include <hardware/pwm.h>
#include <hardware/i2c.h>
#include <pico/stdlib.h>

// a parameter to allow controlling BK2 from BKL, but disengage as soon as BK2 gets written for the first time
bool backlight_bonded = true;

void backlight_sync(uint8_t num)
{
    #ifdef IS31FL3193_TOP_ADDR
    i2c_inst_t* i2c = get_shared_i2c_instance();
    uint8_t buffer[2];
    #endif
    if (num == 1) {
        #ifdef PIN_BKL
    	pwm_set_gpio_level(PIN_BKL, reg_get_value(REG_ID_BKL)  * 0x80);
        #endif
        #ifdef IS31FL3193_BTM_ADDR
        buffer[0] = 0x4;
        buffer[1] = reg_get_value(REG_ID_BKL);
        i2c_write_timeout_us(i2c, IS31FL3193_BTM_ADDR, buffer, sizeof(buffer), false, 1000);
        #endif
    }
    #ifdef PIN_LCDBL_DRV
    if (num == 2 || backlight_bonded) {
        if (backlight_bonded && num == 2)
            backlight_bonded = false;
        uint8_t value = backlight_bonded ? reg_get_value(REG_ID_BKL) : reg_get_value(REG_ID_BK2);
    	pwm_set_gpio_level(PIN_LCDBL_DRV, value  * 0x80);
    }
    #endif
    #ifdef IS31FL3193_TOP_ADDR
    if (num == 2 || backlight_bonded) {
        i2c_inst_t* i2c = get_shared_i2c_instance();
        if (backlight_bonded && num == 2)
            backlight_bonded = false;
        uint8_t value = backlight_bonded ? reg_get_value(REG_ID_BKL) : reg_get_value(REG_ID_BK2);
        buffer[0] = 0x4;
        buffer[1] = value;
        uint8_t buffer[2] = { 0x4, value };
        i2c_write_timeout_us(i2c, IS31FL3193_TOP_ADDR, buffer, sizeof(buffer), false, 1000);
    }
    #endif

}

void backlight_init(void)
{
    #ifdef PIN_BKL
	gpio_set_function(PIN_BKL, GPIO_FUNC_PWM);

	const uint slice_num = pwm_gpio_to_slice_num(PIN_BKL);

	pwm_config config = pwm_get_default_config();
	pwm_init(slice_num, &config, true);
    #endif

    #ifdef PIN_LCDBL_DRV
	//display backlight

	gpio_set_function(PIN_LCDBL_DRV, GPIO_FUNC_PWM);

	const uint slice_num2 = pwm_gpio_to_slice_num(PIN_LCDBL_DRV);

	pwm_config config2 = pwm_get_default_config();
	pwm_init(slice_num2, &config2, true);
    #endif

    #ifdef IS31FL3193_TOP_ADDR
    i2c_inst_t* i2c = get_shared_i2c_instance();
    uint8_t buffer[2] = { 0x0, 0x20 };
    i2c_write_timeout_us(i2c, IS31FL3193_TOP_ADDR, buffer, sizeof(buffer), false, 1000);
    buffer[0] = 0x5;
    buffer[1] = 0x10;
    i2c_write_timeout_us(i2c, IS31FL3193_TOP_ADDR, buffer, sizeof(buffer), false, 1000);
    buffer[0] = 0x4;
    buffer[1] = 0x10;
    i2c_write_timeout_us(i2c, IS31FL3193_TOP_ADDR, buffer, sizeof(buffer), false, 1000);
    buffer[0] = 0x7;
    buffer[1] = 0x0;
    i2c_write_timeout_us(i2c, IS31FL3193_TOP_ADDR, buffer, sizeof(buffer), false, 1000);
    buffer[0] = 0x2;
    buffer[1] = 0x0;
    i2c_write_timeout_us(i2c, IS31FL3193_TOP_ADDR, buffer, sizeof(buffer), false, 1000);
    #endif

    #ifdef IS31FL3193_BTM_ADDR
    buffer[0] = 0x4;
    buffer[1] = 0x20;
    i2c_write_timeout_us(i2c, IS31FL3193_BTM_ADDR, buffer, sizeof(buffer), false, 1000);
    buffer[0] = 0x5;
    buffer[1] = 0x10;
    i2c_write_timeout_us(i2c, IS31FL3193_BTM_ADDR, buffer, sizeof(buffer), false, 1000);
    buffer[0] = 0x4;
    buffer[1] = 0x10;
    i2c_write_timeout_us(i2c, IS31FL3193_BTM_ADDR, buffer, sizeof(buffer), false, 1000);
    buffer[0] = 0x7;
    buffer[1] = 0x0;
    i2c_write_timeout_us(i2c, IS31FL3193_BTM_ADDR, buffer, sizeof(buffer), false, 1000);
    buffer[0] = 0x2;
    buffer[1] = 0x0;
    i2c_write_timeout_us(i2c, IS31FL3193_BTM_ADDR, buffer, sizeof(buffer), false, 1000);
    #endif

	backlight_sync(1);
}
