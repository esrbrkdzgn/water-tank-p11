#include <stdio.h>
#include "common.h"
#include "input.h"
#include "analysis.h"

int main(int argc, char *argv[]) {
    static TankRecord recs[MAX_RECORDS];
    int count = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: ./test_m2 input.csv\n");
        return 1;
    }

    if (read_records(argv[1], recs, MAX_RECORDS, &count) != 0) {
        return 1;
    }

    double vol = START_VOLUME_L;
    for (int i = 0; i < 2 && i < count; i++) {
        double before = litres_to_pct(vol);
        double nv = 0.0, ov = 0.0, sh = 0.0;
        update_volume(vol, PUMP_OFF, recs[i].demand_Lpm, &nv, &ov, &sh);
        double after = litres_to_pct(nv);
        printf("Adim %d (dk %d): once=%.2f%%, sonra=%.2f%%, ov=%.2f, sh=%.2f\n",
               i, recs[i].minute, before, after, ov, sh);
        vol = nv;
    }

    double nv_ov, ov_val, sh_val;
    update_volume(9000.0, PUMP_ON, 110.0, &nv_ov, &ov_val, &sh_val);
    printf("Overflow testi: yeni_hacim=%.2f L, overflow=%.2f L, shortage=%.2f L\n",
           nv_ov, ov_val, sh_val);

    update_volume(0.0, PUMP_ON, 500.0, &nv_ov, &ov_val, &sh_val);
    printf("Shortage testi: yeni_hacim=%.2f L, overflow=%.2f L, shortage=%.2f L\n",
           nv_ov, ov_val, sh_val);

    printf("14 ON adim enerjisi: %.2f kWh\n", pump_energy_kWh(14));
    return 0;
}
