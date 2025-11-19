#ifndef GLOBAL_H
#define GLOBAL_H

#include <stdint.h>

extern uint16_t adc_buffer[4];
extern int water_level_pct; // percentatge based
extern int water_reading;
extern int water_threshhold;

extern int temperature;
extern int temperature_reading;// Température en °C (LM35)
extern int temperature_threshhold;

extern int light_pct;
extern int light_reading ;

extern int humidity_pct ;
extern int humidity_reading ;

extern uint8_t pump_on ;             // 1 = pompe active
extern uint8_t fan_on ;              // 1 = ventilateur actif

//TODO: verify the diagnostics range values
extern int diagnostics_temp_range[2] ;
extern int diagnostics_water_level_range[2] ;
extern int diagnostics_light_range[2] ;
extern int diagnostics_humidity_range[2] ;

//modes
extern uint8_t emergency_mode ;
extern uint8_t diagnostics_mode ;

typedef enum{
	EMERGENCY_MODE,
	DIAGNOSTICS_MODE,
	IDLE_MODE
} operation_mode;

extern operation_mode mode;

#endif
