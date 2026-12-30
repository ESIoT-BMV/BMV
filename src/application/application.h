#ifndef APPLICATION_H
#define APPLICATION_H

#include "fsm.h"
#include <math.h>

#define MIN_RPM 1000
#define MAX_RPM 5000

void start_engine(void);
void stop_engine(void);
void activate_blinker(Blinker_t _b);
void compute_car(float_t _gas, float_t _brake, float_t _dt);
int8_t upshift(void);
int8_t downshift(void);

float_t get_vel(void);
uint16_t get_rpm(void);
int8_t get_max_gear_idx(void);

#endif