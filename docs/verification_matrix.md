# P11 - Requirements Verification Matrix

| Req | Requirement Summary | Verification Method | Test Case(s) | Status |
| :--- | :--- | :--- | :--- | :--- |
| **R1** | Read CSV (`minute,demand_Lpm`), 24 to 1000 records | Automated CLI execution | `sample_input.csv`, `tests/valid_1000.csv` | PASS |
| **R2** | Reject invalid/non-increasing `minute` or `demand` outside 0-500 (`stderr` + non-zero exit) | Negative & boundary testing | `tests/invalid_1001.csv`, `tests/invalid_negative.csv`, `tests/invalid_over500.csv`, `tests/invalid_minute_order.csv`, `tests/invalid_missing_field.csv`, `tests/invalid_text.csv` | PASS |
| **R3** | Tank 10000 L, start 5000 L (50.00%), pump 250 L/min, 3.00 kW, starts OFF | Output header & initial step check | `sample_input.csv` (`minute 0`) | PASS |
| **R4** | Hysteresis on level before step (`<=30.00%` ON, `>=80.00%` OFF, hold in between) | Multi-cycle simulation check | `tests/steady_use.csv`, `tests/pump_cycle.csv` | PASS |
| **R5** | Volume update (`volume + inflow - demand*10`), clamp 0-10000 L, overflow & shortage | Extreme demand boundary tests | `tests/dry_tank.csv`, `tests/overflow.csv` | PASS |
| **R6** | Alarms on level after step (`<10.00%` LOW, `>=95.00%` HIGH, else NONE) | Alarm threshold verification | `sample_input.csv`, `tests/dry_tank.csv`, `tests/overflow.csv` | PASS |
| **R7** | Pump energy (`ON_steps * 3.00 * 10/60 kWh`) and `OFF->ON` start count | Manual calculation vs SUMMARY | `sample_input.csv` (`14 steps = 7.00 kWh`, `2 starts`) | PASS |
| **R8** | Formatted step table and 9-line `SUMMARY` block in output file | Exact output diff verification | `sample_input.csv` -> `output.txt` | PASS |
