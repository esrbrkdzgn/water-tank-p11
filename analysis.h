#ifndef ANALYSIS_H
#define ANALYSIS_H

#include "common.h"

double litres_to_pct(double volume_L);
void update_volume(double volume_L, PumpState pump, double demand_Lpm,
                   double *new_volume_L, double *overflow_L, double *shortage_L);
double pump_energy_kWh(int on_steps);

#endif
