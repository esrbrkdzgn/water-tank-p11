#ifndef CONTROL_H
#define CONTROL_H

#include "common.h"

PumpState choose_pump(double level_before_pct, PumpState previous);
AlarmType choose_alarm(double level_after_pct);
const char *alarm_name(AlarmType alarm);
void simulate(TankRecord *recs, int count);

#endif
