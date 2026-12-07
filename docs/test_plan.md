# P11 - Module 1 (Input) Test Plan

| Test File | Purpose | Expected Result |
| :--- | :--- | :--- |
| `sample_input.csv` | Provided baseline dataset (24 records) | Exit code `0`, reads 24 records cleanly |
| `tests/valid_boundaries.csv` | Boundary values: `minute = 0`, `demand_Lpm = 0` and `500` (24 records) | Exit code `0`, reads 24 records cleanly |
| `tests/valid_1000.csv` | Upper capacity limit (`MAX_RECORDS = 1000`) | Exit code `0`, reads 1000 records cleanly |
| `tests/invalid_1001.csv` | Exceeding `MAX_RECORDS` (1001st data row at file line 1002) | `ERROR: invalid record at line 1002` on `stderr`, exit code `1` |
| `tests/invalid_negative.csv` | Negative demand (`-5`) on line 4 | `ERROR: invalid record at line 4` on `stderr`, exit code `1` |
| `tests/invalid_over500.csv` | Demand above 500 (`500.01`) on line 3 | `ERROR: invalid record at line 3` on `stderr`, exit code `1` |
| `tests/invalid_minute_order.csv` | Non-increasing minute (`10` repeated) on line 4 | `ERROR: invalid record at line 4` on `stderr`, exit code `1` |
| `tests/invalid_missing_field.csv` | Missing `demand_Lpm` value (`10,`) on line 3 | `ERROR: invalid record at line 3` on `stderr`, exit code `1` |
| `tests/invalid_text.csv` | Non-numeric text (`abc`) on line 2 | `ERROR: invalid record at line 2` on `stderr`, exit code `1` |
| `tests/nonexistent.csv` | Missing input file check | `ERROR: cannot open input file` on `stderr`, exit code `1` |
