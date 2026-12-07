#ifndef COMMON_H
#define COMMON_H

#define MAX_RECORDS     1000
#define TANK_CAPACITY_L 10000.0
#define START_VOLUME_L  5000.0
#define PUMP_FLOW_LPM   250.0
#define PUMP_POWER_KW   3.0
#define STEP_MIN        10.0
#define PUMP_ON_PCT     30.0
#define PUMP_OFF_PCT    80.0
#define ALARM_LOW_PCT   10.0
#define ALARM_HIGH_PCT  95.0
#define DEMAND_MAX_LPM  500.0
#define EPS             0.0001

typedef enum {
    PUMP_OFF = 0,
    PUMP_ON  = 1
} PumpState;

typedef enum {
    ALARM_NONE = 0,
    ALARM_LOW  = 1,
    ALARM_HIGH = 2
} AlarmType;

typedef struct {
    int minute;
    double demand_Lpm;
    double level_before_pct;
    double level_after_pct;
    PumpState pump;
    int pump_started;
    double overflow_L;
    double shortage_L;
    AlarmType alarm;
} TankRecord;

#endif
