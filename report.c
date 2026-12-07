#include <stdio.h>
#include "report.h"
#include "analysis.h"
#include "control.h"

int write_report(const char *path, const TankRecord *recs, int count) {
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open output file '%s'\n", path);
        return 1;
    }

    fprintf(fp, "WATER TANK LEVEL AND PUMP CONTROL REPORT\n");
    fprintf(fp, "Tank: 10000 L, start level: 50.00 %%, pump: 250 L/min, 3.00 kW, step: 10 min\n");
    fprintf(fp, "Minute,Demand_Lpm,Level_before_pct,Pump,Level_after_pct,Overflow_L,Shortage_L,Alarm\n");

    int on_steps = 0;
    int starts = 0;
    double total_demand = 0.0;
    double total_shortage = 0.0;
    double total_overflow = 0.0;
    double min_pct = (count > 0) ? recs[0].level_after_pct : 0.0;
    int min_min = (count > 0) ? recs[0].minute : 0;
    int low_count = 0;
    int high_count = 0;

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%.2f,%.2f,%s,%.2f,%.2f,%.2f,%s\n",
                recs[i].minute,
                recs[i].demand_Lpm,
                recs[i].level_before_pct,
                (recs[i].pump == PUMP_ON) ? "ON" : "OFF",
                recs[i].level_after_pct,
                recs[i].overflow_L,
                recs[i].shortage_L,
                alarm_name(recs[i].alarm));

        if (recs[i].pump == PUMP_ON) {
            on_steps++;
        }
        if (recs[i].pump_started) {
            starts++;
        }

        total_demand += recs[i].demand_Lpm * STEP_MIN;
        total_shortage += recs[i].shortage_L;
        total_overflow += recs[i].overflow_L;

        if (recs[i].level_after_pct < min_pct - EPS) {
            min_pct = recs[i].level_after_pct;
            min_min = recs[i].minute;
        }

        if (recs[i].alarm == ALARM_LOW) {
            low_count++;
        } else if (recs[i].alarm == ALARM_HIGH) {
            high_count++;
        }
    }

    double energy = pump_energy_kWh(on_steps);

    fprintf(fp, "SUMMARY\n");
    fprintf(fp, "Pump ON steps: %d\n", on_steps);
    fprintf(fp, "Pump starts: %d\n", starts);
    fprintf(fp, "Pump energy: %.2f kWh\n", energy);
    fprintf(fp, "Total demand: %.2f L\n", total_demand);
    fprintf(fp, "Total shortage: %.2f L\n", total_shortage);
    fprintf(fp, "Total overflow: %.2f L\n", total_overflow);
    fprintf(fp, "Minimum level: %.2f %% at minute %d\n", min_pct, min_min);
    fprintf(fp, "Alarm counts: LOW=%d, HIGH=%d\n", low_count, high_count);

    fclose(fp);
    return 0;
}
