# P11 - Module 4 (Output) Verification

Module 4 (`report.c`, `report.h`) writes the output file: three header lines, one line per step and the SUMMARY block (R8).

## 1. Format check against the project document

| Item | Required | Our output | Result |
| :--- | :--- | :--- | :--- |
| Line 1 | `WATER TANK LEVEL AND PUMP CONTROL REPORT` | same | PASS |
| Line 2 | `Tank: 10000 L, start level: 50.00 %, pump: 250 L/min, 3.00 kW, step: 10 min` | same | PASS |
| Line 3 | `Minute,Demand_Lpm,Level_before_pct,Pump,Level_after_pct,Overflow_L,Shortage_L,Alarm` | same | PASS |
| Step lines | 8 comma-separated columns in the same order | same | PASS |
| Decimals | 2 decimals for demand, levels, overflow, shortage, energy and totals (`%.2f`) | same | PASS |
| Pump column | `ON` / `OFF` | same | PASS |
| Alarm column | `LOW` / `HIGH` / `NONE` | same | PASS |
| Percent sign | `50.00 %` and `0.00 % at minute 190` (printed with `%%`) | same | PASS |
| SUMMARY | `SUMMARY` + 8 lines in the document order | same | PASS |
| Rounding | only when printing, not during calculation | yes | PASS |

## 2. sample_input.csv

Command:

```
./water_tank sample_input.csv output.txt
```

First step lines and SUMMARY are the same as the example in the project document:

```
0,100.00,50.00,OFF,40.00,0.00,0.00,NONE
10,100.00,40.00,OFF,30.00,0.00,0.00,NONE
...
230,10.00,58.00,ON,82.00,0.00,0.00,NONE
SUMMARY
Pump ON steps: 14
Pump starts: 2
Pump energy: 7.00 kWh
Total demand: 32100.00 L
Total shortage: 300.00 L
Total overflow: 0.00 L
Minimum level: 0.00 % at minute 190
Alarm counts: LOW=2, HIGH=2
```

Where the SUMMARY values come from:

| SUMMARY line | Check |
| :--- | :--- |
| Pump ON steps: 14 | ON at minutes 20-50 (4 steps) and 140-230 (10 steps) |
| Pump starts: 2 | OFF -> ON at minute 20 (level before 30.00 %) and minute 140 (29.00 %) |
| Pump energy: 7.00 kWh | 14 x 3.00 kW x 10/60 h |
| Total demand: 32100.00 L | sum of demand_Lpm = 3210, x 10 min |
| Total shortage: 300.00 L | minute 190: 700 + 2500 - 3500 = -300 L |
| Total overflow: 0.00 L | volume never goes above 10000 L |
| Minimum level: 0.00 % at minute 190 | only 0.00 value |
| Alarm counts: LOW=2, HIGH=2 | LOW at 180 (7.00 %) and 190 (0.00 %), HIGH at 50 (99.00 %) and 60 (exactly 95.00 %) |

## 3. P11_eval_input.csv (output test, 30 Dec 2026)

Command:

```
./water_tank P11_eval_input.csv P11_output.txt
```

```
0,300.00,50.00,OFF,20.00,0.00,0.00,NONE
10,0.00,20.00,ON,45.00,0.00,0.00,NONE
20,100.00,45.00,ON,60.00,0.00,0.00,NONE
30,50.00,60.00,ON,80.00,0.00,0.00,NONE
40,0.00,80.00,OFF,80.00,0.00,0.00,NONE
50,500.00,80.00,OFF,30.00,0.00,0.00,NONE
60,460.00,30.00,ON,9.00,0.00,0.00,LOW
70,400.00,9.00,ON,0.00,0.00,600.00,LOW
80,0.00,0.00,ON,25.00,0.00,0.00,NONE
90,0.00,25.00,ON,50.00,0.00,0.00,NONE
100,0.00,50.00,ON,75.00,0.00,0.00,NONE
110,220.00,75.00,ON,78.00,0.00,0.00,NONE
120,0.00,78.00,ON,100.00,300.00,0.00,HIGH
130,100.00,100.00,OFF,90.00,0.00,0.00,NONE
SUMMARY
Pump ON steps: 10
Pump starts: 2
Pump energy: 5.00 kWh
Total demand: 21300.00 L
Total shortage: 600.00 L
Total overflow: 300.00 L
Minimum level: 0.00 % at minute 70
Alarm counts: LOW=2, HIGH=1
```

Hand check of the important steps:

| Minute | Check |
| :--- | :--- |
| 10 | level before 20 % <= 30 % -> pump ON (start 1) |
| 40 | level before 80 % >= 80 % -> pump OFF |
| 60 | level before exactly 30 % -> pump ON (start 2), 3000 + 2500 - 4600 = 900 L -> 9.00 % LOW |
| 70 | 900 + 2500 - 4000 = -600 L -> shortage 600 L, minimum level |
| 120 | level before 78 % -> pump stays ON, 7800 + 2500 = 10300 L -> overflow 300 L, HIGH |
| Energy | 10 ON steps x 0.5 kWh = 5.00 kWh |

## 4. Special rules

| Rule | Test | Expected | Result |
| :--- | :--- | :--- | :--- |
| Equal minimum levels: report the first one | level after 40, 30, 0, 25, 0 at minutes 0-40 | `Minimum level: 0.00 % at minute 20` | PASS |
| Pump start counts only OFF -> ON | sample_input.csv | 2 starts (not 14) | PASS |
| Invalid input writes no report | `./water_tank sample_error.csv out.txt` | error at line 5, exit code 1, `out.txt` not created | PASS |
| Output file cannot be opened | output path in a folder that does not exist | `ERROR: cannot open output file`, exit code 1 | PASS |
