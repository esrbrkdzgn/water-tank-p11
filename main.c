#include <stdio.h>
#include "common.h"
#include "input.h"
#include "analysis.h"
#include "control.h"
#include "report.h"

int main(int argc, char *argv[]) {
    static TankRecord recs[MAX_RECORDS];
    int count = 0;

    if (argc != 3) {
        fprintf(stderr, "Usage: ./water_tank input.csv output.txt\n");
        return 1;
    }

    if (read_records(argv[1], recs, MAX_RECORDS, &count) != 0) {
        return 1;
    }

    simulate(recs, count);

    if (write_report(argv[2], recs, count) != 0) {
        return 1;
    }

    return 0;
}
