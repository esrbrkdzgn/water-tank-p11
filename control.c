#include "control.h"
#include "analysis.h"

PumpState choose_pump(double level_before_pct, PumpState previous) {
    if (level_before_pct <= PUMP_ON_PCT + EPS) {
        return PUMP_ON;
    }
    if (level_before_pct >= PUMP_OFF_PCT - EPS) {
        return PUMP_OFF;
    }
    return previous;
}

AlarmType choose_alarm(double level_after_pct) {
    if (level_after_pct < ALARM_LOW_PCT - EPS) {
        return ALARM_LOW;
    }
    if (level_after_pct >= ALARM_HIGH_PCT - EPS) {
        return ALARM_HIGH;
    }
    return ALARM_NONE;
}

const char *alarm_name(AlarmType alarm) {
    switch (alarm) {
        case ALARM_LOW:
            return "LOW";
        case ALARM_HIGH:
            return "HIGH";
        default:
            return "NONE";
    }
}

void simulate(TankRecord *recs, int count) {
    double vol = START_VOLUME_L;
    PumpState pump = PUMP_OFF;

    for (int i = 0; i < count; i++) {
        double nv = 0.0;
        double ov = 0.0;
        double sh = 0.0;

        recs[i].level_before_pct = litres_to_pct(vol);
        PumpState np = choose_pump(recs[i].level_before_pct, pump);
        recs[i].pump_started = (pump == PUMP_OFF && np == PUMP_ON) ? 1 : 0;
        recs[i].pump = np;

        update_volume(vol, np, recs[i].demand_Lpm, &nv, &ov, &sh);
        recs[i].overflow_L = ov;
        recs[i].shortage_L = sh;
        recs[i].level_after_pct = litres_to_pct(nv);
        recs[i].alarm = choose_alarm(recs[i].level_after_pct);

        vol = nv;
        pump = np;
    }
}
