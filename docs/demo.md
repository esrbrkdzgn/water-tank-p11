# Live Demo and Output Test

Environment: Windows, MSYS2 **UCRT64** terminal (gcc + make).

## 0. Before the demo

Open **MSYS2 UCRT64** from the Start menu. The prompt must show `UCRT64`.

Go to the project folder (change the path if the project is somewhere else):

```
cd /c/Users/softw/Desktop/water-tank-p11-main
```

## 1. Build

```
make clean
make
```

Expected: one `gcc -Wall -Wextra -std=c99 ...` line and no warnings.

## 2. Run with the sample input

```
./water_tank sample_input.csv output.txt
```

Nothing is printed on the screen. The report is written to `output.txt`.

## 3. Show the report

First lines:

```
head -8 output.txt
```

SUMMARY:

```
tail -9 output.txt
```

Expected SUMMARY:

```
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

## 4. Show an invalid input

```
./water_tank sample_error.csv out.txt
echo $?
```

Expected:

```
ERROR: invalid record at line 5
1
```

Line 5 of `sample_error.csv` is `30,-45.0` (negative demand). The program stops with exit code 1 and writes no report.

## 5. Output test with the new CSV file

1. Download the CSV file from Teams.
2. Copy it into the project folder with a fixed name. Replace `NEW_FILE.csv` with the real file name. If it was saved to the Desktop, use `/c/Users/softw/Desktop/` instead of `/c/Users/softw/Downloads/`.

```
cp /c/Users/softw/Downloads/NEW_FILE.csv P11_eval_input.csv
```

3. Run the program and check the result:

```
./water_tank P11_eval_input.csv P11_output.txt
tail -9 P11_output.txt
```

4. Open the folder and send `P11_output.txt` on Teams immediately:

```
explorer .
```

## 6. Practice run (before the new file is given)

Use the sample file as if it were the new file:

```
cp sample_input.csv P11_eval_input.csv
./water_tank P11_eval_input.csv P11_output.txt
tail -9 P11_output.txt
```

Clean up after practice:

```
rm -f output.txt out.txt P11_eval_input.csv P11_output.txt
clear
```

## Command list

| # | Step | Command |
|---|------|---------|
| 1 | Go to the project folder | `cd /c/Users/softw/Desktop/water-tank-p11-main` |
| 2 | Remove old build | `make clean` |
| 3 | Build | `make` |
| 4 | Run sample input | `./water_tank sample_input.csv output.txt` |
| 5 | Show first lines | `head -8 output.txt` |
| 6 | Show SUMMARY | `tail -9 output.txt` |
| 7 | Run invalid input | `./water_tank sample_error.csv out.txt` |
| 8 | Show exit code | `echo $?` |
| 9 | Copy the new CSV | `cp /c/Users/softw/Downloads/NEW_FILE.csv P11_eval_input.csv` |
| 10 | Run the new CSV | `./water_tank P11_eval_input.csv P11_output.txt` |
| 11 | Check the result | `tail -9 P11_output.txt` |
| 12 | Open the folder | `explorer .` |
