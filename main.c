#include <stdio.h>
#include "common.h"
#include "input.h"
#include "analysis.h"
#include "control.h"

int main(int argc, char *argv[]) {
    static TankRecord recs[MAX_RECORDS];
    int count = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: ./test_m3 input.csv\n");
        return 1;
    }

    if (read_records(argv[1], recs, MAX_RECORDS, &count) != 0) {
        return 1;
    }

    simulate(recs, count);

    int on_steps = 0, starts = 0, low_cnt = 0, high_cnt = 0;
    for (int i = 0; i < count; i++) {
        if (recs[i].pump == PUMP_ON) on_steps++;
        if (recs[i].pump_started) starts++;
        if (recs[i].alarm == ALARM_LOW) low_cnt++;
        if (recs[i].alarm == ALARM_HIGH) high_cnt++;
        if (i < 3) {
            printf("dk %d: once=%.2f%%, pompa=%s, sonra=%.2f%%, alarm=%s\n",
                   recs[i].minute, recs[i].level_before_pct,
                   recs[i].pump == PUMP_ON ? "ON" : "OFF",
                   recs[i].level_after_pct, alarm_name(recs[i].alarm));
        }
    }

    printf("Ozet -> ON steps: %d | Starts: %d | Enerji: %.2f kWh | LOW=%d, HIGH=%d\n",
           on_steps, starts, pump_energy_kWh(on_steps), low_cnt, high_cnt);
    return 0;
}
