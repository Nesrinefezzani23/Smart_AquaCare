#include "hd44780.h"
#include "main.h"

/* PCF8574 I2C address (7-bit 0x27) shifted left for HAL: 0x4E */
#define PCF8574_ADDR (0x27 << 1)

/* Mapping assumptions (common modules):
   P0->D4, P1->D5, P2->D6, P3->D7, P4->BACKLIGHT, P5->EN, P6->RW, P7->RS
*/
#define PCF_BACKLIGHT 0x10
#define PCF_EN        0x20
#define PCF_RW        0x40
#define PCF_RS        0x80

extern I2C_HandleTypeDef hi2c1; /* from generated code */

static uint8_t backlight_on = 1;

static HAL_StatusTypeDef pcf_write(uint8_t data)
{
    return HAL_I2C_Master_Transmit(&hi2c1, PCF8574_ADDR, &data, 1, 50);
}

static void pulse_enable(uint8_t data)
{
    uint8_t d = data | PCF_EN;
    pcf_write(d);
    HAL_Delay(1);
    pcf_write(data & ~PCF_EN);
    HAL_Delay(1);
}

static void write4bits(uint8_t nibble, uint8_t mode)
{
    uint8_t data = (nibble & 0x0F) | (mode ? PCF_RS : 0);
    if (backlight_on) data |= PCF_BACKLIGHT;
    pulse_enable(data);
}

static void send(uint8_t value, uint8_t mode)
{
    /* high nibble */
    write4bits((value >> 4) & 0x0F, mode);
    /* low nibble */
    write4bits(value & 0x0F, mode);
}

static void sendCommand(uint8_t cmd)
{
    send(cmd, 0);
}

static void sendData(uint8_t data)
{
    send(data, 1);
}

void HD44780_Init(uint8_t cols)
{
    (void)cols;
    HAL_Delay(50);

    /* Initialize to 4-bit mode per datasheet */
    /* Send 0x03 3 times */
    write4bits(0x03, 0);
    HAL_Delay(5);
    write4bits(0x03, 0);
    HAL_Delay(5);
    write4bits(0x03, 0);
    HAL_Delay(2);
    /* Set to 4-bit interface */
    write4bits(0x02, 0);

    /* Function set: 4-bit, 2 lines, 5x8 dots */
    sendCommand(0x28);
    /* Display on, cursor off */
    sendCommand(0x0C);
    /* Clear */
    sendCommand(0x01);
    HAL_Delay(2);
    /* Entry mode */
    sendCommand(0x06);
}

void HD44780_Clear(void)
{
    sendCommand(0x01);
    HAL_Delay(2);
}

void HD44780_SetCursor(uint8_t col, uint8_t row)
{
    const uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    if (row > 1) row = 1;
    sendCommand(0x80 | (col + row_offsets[row]));
}

void HD44780_PrintStr(const char *s)
{
    while (*s)
    {
        sendData((uint8_t)*s++);
    }
}

void HD44780_Backlight(void)
{
    backlight_on = 1;
    /* write backlight state once so expander has correct value */
    uint8_t val = (backlight_on ? PCF_BACKLIGHT : 0);
    pcf_write(val);
}
