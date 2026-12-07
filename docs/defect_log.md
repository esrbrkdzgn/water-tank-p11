# P11 - Defect Log (CENG)

| ID | Date | Module / File | Symptom | Root Cause | Fix | Commit |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| D-01 | 2026-12-07 | M1 (`input.c`) | Initial preventive fix for Windows `\r\n` endings and trailing text in numbers | `sscanf` accepts partial numbers (`100abc`) and Windows CSVs contain `\r` | Used `strcspn` to strip `\r\n` and `strtol`/`strtod` with strict `*end` checks | `36caf80` |
