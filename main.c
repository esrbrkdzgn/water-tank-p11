#include <stdio.h>
#include "common.h"
#include "input.h"

int main(int argc, char *argv[]) {
    static TankRecord recs[MAX_RECORDS];
    int count = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: ./test_input input.csv\n");
        return 1;
    }

    if (read_records(argv[1], recs, MAX_RECORDS, &count) != 0) {
        return 1;
    }

    printf("Toplam okunan kayit: %d\n", count);
    for (int i = 0; i < count; i++) {
        printf("Satir %d -> minute=%d, demand=%.2f\n",
               i + 2, recs[i].minute, recs[i].demand_Lpm);
    }
    return 0;
}
