# P11 - Water Tank Level and Pump Control System
## Requirements (R1-R8) and Module Mapping

| Req | Description | Responsible Module | Files | Leader |
| :--- | :--- | :--- | :--- | :--- |
| **R1** | Read at least 24 CSV records (10-min steps, `minute,demand_Lpm`), support up to 1000 records | M1 - Input & Data Processing | `input.c`, `input.h` | CENG |
| **R2** | Reject negative or non-increasing `minute`, or `demand_Lpm` outside 0-500 (`ERROR: invalid record at line N` to `stderr`, non-zero exit) | M1 - Input & Data Processing | `input.c`, `input.h` | CENG |
| **R3** | Tank capacity 10000 L, start 5000 L (50.00%), pump 250 L/min, 3.00 kW, starts OFF | M2 - Engineering Analysis (constants in `common.h`) | `common.h`, `analysis.c`, `analysis.h` | EEE (1) / CENG |
| **R4** | Hysteresis using level before step: ON at 30.00% or less, OFF at 80.00% or more, keep previous state in between | M3 - Decision & Control | `control.c`, `control.h` | EEE (2) |
| **R5** | Update volume (`volume + inflow - demand * 10`); clamp to 0-10000 L and compute overflow / shortage | M2 - Engineering Analysis | `analysis.c`, `analysis.h` | EEE (1) |
| **R6** | Alarm using level after step: LOW below 10.00%, HIGH at 95.00% or more, else NONE | M3 - Decision & Control | `control.c`, `control.h` | EEE (2) |
| **R7** | Pump energy (`ON steps * 3.00 kW * 10/60 h`) and pump start count (OFF to ON transition) | M2 (formula) & M3 (start count) | `analysis.c`, `control.c` | EEE (1) & EEE (2) |
| **R8** | Write formatted step table and SUMMARY (ON steps, starts, energy, total demand/shortage/overflow, min level, alarm counts) | M4 - Monitoring & Output | `report.c`, `report.h` | SENG |
