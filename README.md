# P11 - Water Tank Level and Pump Control System

Modular C (C99) simulation program that reads 10-minute water demand records from a CSV file, applies pump hysteresis control, computes tank volume, overflow, shortage, and pump energy consumption, and generates a formatted engineering report.

## Build and Run

Compile with zero warnings using `make`:

    make

Run the simulation:

    ./water_tank sample_input.csv output.txt

Clean build artifacts:

    make clean

## Module Architecture

- `common.h`: Shared constants (`TANK_CAPACITY_L`, `PUMP_FLOW_LPM`, `EPS`, etc.), enums (`PumpState`, `AlarmType`), and `TankRecord` struct.
- `input.h` / `input.c` (M1): CSV parsing and strict validation (`minute` ordering, `demand_Lpm` bounds `[0, 500]`, max 1000 records).
- `analysis.h` / `analysis.c` (M2): Litre-to-percentage conversion, volume balance with `[0, 10000]` clamping, overflow/shortage calculation, and pump energy formula.
- `control.h` / `control.c` (M3): Hysteresis pump switching (`<=30.00%` ON, `>=80.00%` OFF), post-step alarm evaluation (`<10.00%` LOW, `>=95.00%` HIGH), and full simulation loop.
- `report.h` / `report.c` (M4): Formatted step table and `SUMMARY` report generation.
- `main.c`: Command-line entry point coordinating M1 -> M3/M2 -> M4.

## Documentation & Tests

- `docs/requirements_and_modules.md`: R1-R8 requirement-to-module mapping.
- `docs/test_plan.md`: Input validation test plan.
- `docs/verification_matrix.md`: End-to-end requirement verification matrix.
- `docs/defect_log.md`: Defect tracking log.
- `tests/`: Valid boundary, scenario, and invalid input CSV datasets.
