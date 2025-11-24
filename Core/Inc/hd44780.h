#ifndef HD44780_H
#define HD44780_H

#include <stdint.h>

void HD44780_Init(uint8_t cols);
void HD44780_Clear(void);
void HD44780_SetCursor(uint8_t col, uint8_t row);
void HD44780_PrintStr(const char *s);
void HD44780_Backlight(void);

#endif // HD44780_H
