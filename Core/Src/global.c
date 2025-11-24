#include<global.h>

uint16_t adc_buffer[4] = {0};
int water_level_pct = 0; // percentatge based
int water_reading = 0;
int water_threshhold = 23;

int temperature = 0;
int temperature_reading = 0;// Température en °C (LM35)
int temperature_threshhold = 15;

int light_pct = 0;
int light_reading = 0;

int humidity_pct = 0;
int humidity_reading = 0;

uint8_t pump_on = 0;             // 1 = pompe active
uint8_t fan_on = 0;              // 1 = ventilateur actif

//TODO: verify the diagnostics range values
int diagnostics_temp_range[2] = {22, 28};      // Température en degrés Celsius
int diagnostics_water_level_range[2] = {80, 100}; // Niveau d'eau (en pourcentage, par exemple)
int diagnostics_light_range[2] = {30, 80};    // Luminosité (en valeur relative, jour)
int diagnostics_humidity_range[2] = {0, 60};   // Humidité ambiante (en pourcentage)

//modes
uint8_t emergency_mode = 0;
uint8_t diagnostics_mode = 0;
operation_mode mode = IDLE_MODE;
