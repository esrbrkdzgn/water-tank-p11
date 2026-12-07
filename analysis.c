#include "analysis.h"

double litres_to_pct(double volume_L) {
    return (volume_L / TANK_CAPACITY_L) * 100.0;
}

void update_volume(double volume_L, PumpState pump, double demand_Lpm,
                   double *new_volume_L, double *overflow_L, double *shortage_L) {
    double inflow = (pump == PUMP_ON) ? (PUMP_FLOW_LPM * STEP_MIN) : 0.0;
    double v = volume_L + inflow - (demand_Lpm * STEP_MIN);

    *overflow_L = 0.0;
    *shortage_L = 0.0;

    if (v > TANK_CAPACITY_L) {
        *overflow_L = v - TANK_CAPACITY_L;
        v = TANK_CAPACITY_L;
    } else if (v < 0.0) {
        *shortage_L = -v;
        v = 0.0;
    }

    *new_volume_L = v;
}

double pump_energy_kWh(int on_steps) {
    return (double)on_steps * PUMP_POWER_KW * (STEP_MIN / 60.0);
}
