// TLV320DAC3100 initialisation for the P3 bench test (Adafruit #6309 breakout).
//
// Sequence follows TI SLAS671C section 6.3.10.15 "Example Register Setup to Play Digital Data
// Through DAC and Headphone/Speaker Outputs", with these deliberate differences:
//  - PLL input is BCLK (no MCLK wire): P0/R4 = 0x07 (PLL_CLKIN = BCLK, CODEC_CLKIN = PLL_CLK)
//  - PLL P = 1, R = 2, J = 32, D = 0: 1.4112 MHz (44.1 kHz x 32) x 32 x 2 = 90.3168 MHz,
//    inside 80..110 MHz and 4 <= R*J <= 259 (datasheet constraints). 48 kHz gives 98.304 MHz (also valid).
//  - NDAC = 8, MDAC = 2, DOSR = 128 (as the TI example): 90.3168 MHz / 2048 = 44.1 kHz.
//  - Processing block left at the reset default (PRB_P1) instead of PRB_P11 with adaptive filtering.
//  - Headset detection enabled (P0/R67) with 64 ms debounce; the class-D speaker is muted while a
//    headphone is detected (firmware routing). Whether detection works without MICBIAS is a bench item.
#include "driver/i2c_master.h"
#include "eval.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define TLV_ADDR 0x18

static i2c_master_bus_handle_t s_bus;
static i2c_master_dev_handle_t s_dev;
static int s_last_headset = -1;

static bool reg_write(uint8_t reg, uint8_t value)
{
    uint8_t buf[2] = {reg, value};
    return i2c_master_transmit(s_dev, buf, sizeof(buf), 100) == ESP_OK;
}

static int reg_read(uint8_t reg)
{
    uint8_t value = 0;
    if (i2c_master_transmit_receive(s_dev, &reg, 1, &value, 1, 100) != ESP_OK) {
        return -1;
    }
    return value;
}

static bool page(uint8_t number)
{
    return reg_write(0x00, number);
}

bool tlv320_init(void)
{
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = PIN_I2C_SDA,
        .scl_io_num = PIN_I2C_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    if (i2c_new_master_bus(&bus_cfg, &s_bus) != ESP_OK) {
        return false;
    }
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = TLV_ADDR,
        .scl_speed_hz = 100000,
    };
    if (i2c_master_bus_add_device(s_bus, &dev_cfg, &s_dev) != ESP_OK) {
        return false;
    }

    bool ok = true;
    // 1. Starting point: page 0, software reset
    ok &= page(0);
    ok &= reg_write(0x01, 0x01);
    vTaskDelay(pdMS_TO_TICKS(10));
    // 2. Clocks
    ok &= reg_write(0x04, 0x07);  // PLL_CLKIN = BCLK, CODEC_CLKIN = PLL_CLK
    ok &= reg_write(0x06, 32);    // J = 32
    ok &= reg_write(0x07, 0x00);  // D MSB (R8 must follow R7)
    ok &= reg_write(0x08, 0x00);  // D LSB
    ok &= reg_write(0x05, 0x92);  // PLL power up, P = 1, R = 2
    vTaskDelay(pdMS_TO_TICKS(10));
    ok &= reg_write(0x0B, 0x88);  // NDAC powered, = 8
    ok &= reg_write(0x0C, 0x82);  // MDAC powered, = 2
    ok &= reg_write(0x0D, 0x00);  // DOSR MSB
    ok &= reg_write(0x0E, 0x80);  // DOSR LSB = 128
    ok &= reg_write(0x1B, 0x00);  // I2S, 16 bit, BCLK and WCLK inputs (slave)
    ok &= reg_write(0x74, 0x00);  // DAC volume control through pin disabled
    ok &= reg_write(0x43, 0x88);  // headset detection enabled, 64 ms debounce
    // 3. Analog blocks (page 1)
    ok &= page(1);
    ok &= reg_write(0x1F, 0x04);  // common mode 1.35 V (TI example)
    ok &= reg_write(0x21, 0x4E);  // de-pop: power-on 800 ms, step 4 ms
    ok &= reg_write(0x23, 0x44);  // LDAC -> HPL, RDAC -> HPR (TI example routing; class-D signal source to verify on bench)
    ok &= reg_write(0x28, 0x06);  // HPL unmuted, 0 dB
    ok &= reg_write(0x29, 0x06);  // HPR unmuted, 0 dB
    ok &= reg_write(0x2A, 0x1C);  // class-D unmuted, 18 dB
    ok &= reg_write(0x1F, 0xC2);  // HPL and HPR powered up
    ok &= reg_write(0x20, 0x86);  // class-D powered up
    ok &= reg_write(0x24, 0x92);  // HPL analog volume -9 dB
    ok &= reg_write(0x25, 0x92);  // HPR analog volume -9 dB
    ok &= reg_write(0x26, 0x92);  // class-D analog volume -9 dB
    vTaskDelay(pdMS_TO_TICKS(900));  // de-pop power-on time
    // 5. DAC power and digital volume (page 0)
    ok &= page(0);
    ok &= reg_write(0x3F, 0xD4);  // left and right DAC powered, soft-step
    ok &= reg_write(0x41, 0xD4);  // left DAC digital gain -22 dB (TI example level)
    ok &= reg_write(0x42, 0xD4);  // right DAC digital gain -22 dB
    ok &= reg_write(0x40, 0x00);  // unmute DACs
    eval_event("codec", "tlv320_init ok=%d", ok ? 1 : 0);
    return ok;
}

// Polls headset status; mutes the class-D speaker while a headphone is inserted.
int tlv320_poll_headset(void)
{
    if (!s_dev) {
        return -1;
    }
    if (!page(0)) {
        return -1;
    }
    int value = reg_read(0x43);
    if (value < 0) {
        return -1;
    }
    int state = (value >> 5) & 0x03;  // 0 none, 1 headphone, 3 headset with microphone
    if (state != s_last_headset) {
        s_last_headset = state;
        page(1);
        reg_write(0x2A, state == 0 ? 0x1C : 0x18);  // class-D unmute / mute (gain kept at 18 dB)
        page(0);
        eval_event("codec", "headset_state=%d speaker=%s", state, state == 0 ? "on" : "muted");
    }
    return state;
}
