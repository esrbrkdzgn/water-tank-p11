#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "input.h"

int read_records(const char *path, TankRecord *recs, int max_records, int *count) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open input file '%s'\n", path);
        return 1;
    }

    char line[256];
    int line_no = 1;
    int n = 0;
    int prev_minute = -1;

    if (fgets(line, sizeof(line), fp) == NULL) {
        fprintf(stderr, "ERROR: invalid record at line %d\n", line_no);
        fclose(fp);
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';

        if (n >= max_records) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_no);
            fclose(fp);
            return 1;
        }

        char *end = NULL;
        errno = 0;
        long m = strtol(line, &end, 10);
        if (errno != 0 || end == line || *end != ',' || m < 0 || m > INT_MAX) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_no);
            fclose(fp);
            return 1;
        }

        if (n > 0 && (int)m <= prev_minute) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_no);
            fclose(fp);
            return 1;
        }

        char *p2 = end + 1;
        errno = 0;
        double d = strtod(p2, &end);
        if (errno != 0 || end == p2 || *end != '\0') {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_no);
            fclose(fp);
            return 1;
        }

        if (!(d >= -EPS && d <= DEMAND_MAX_LPM + EPS)) {
            fprintf(stderr, "ERROR: invalid record at line %d\n", line_no);
            fclose(fp);
            return 1;
        }

        memset(&recs[n], 0, sizeof(TankRecord));
        recs[n].minute = (int)m;
        recs[n].demand_Lpm = d;
        recs[n].pump = PUMP_OFF;
        recs[n].alarm = ALARM_NONE;

        prev_minute = (int)m;
        n++;
    }

    fclose(fp);

    if (n == 0) {
        fprintf(stderr, "ERROR: no data records found in '%s'\n", path);
        return 1;
    }

    *count = n;
    return 0;
}
