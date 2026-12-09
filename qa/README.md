# QA

Author: **Mladen Stamatoski**

| File | Contents |
|---|---|
| [`coordination.md`](coordination.md) | Ownership, weekly rhythm, task board, labels, Definition of Done (Sprint 1) |
| [`qa-process.md`](qa-process.md) | Review process, QA cycle, severity levels, evidence rules (Sprint 1) |
| [`test-plan-sprint2.md`](test-plan-sprint2.md) | Sprint 2 test cases and results |
| [`issues.md`](issues.md) | Prototype issues found, with steps to reproduce |
| [`tests/engine_checks.cpp`](tests/engine_checks.cpp) | Automated engine checks (no raylib needed) |
| [`evidence/sprint2/`](evidence/sprint2/) | Check output and screenshots from the Sprint 2 run |

## Run the engine checks

From the repository root, with the same MinGW-w64 `g++` used for the game:

```powershell
g++ -std=c++17 -Wall -Wextra qa/tests/engine_checks.cpp -o engine_checks.exe
.\engine_checks.exe
```

The last line must be `Result: N passed, 0 failed`. The program exits with code 1 if any check fails. Do not commit `engine_checks.exe`.

## Standalone Windows executable

After a Release build, copy only `RewindChess.exe` into a new empty folder outside the repository. Launch it with that folder as the working directory. Check that no terminal opens, the menu displays its fonts and piece preview, and Start game displays all 32 pieces. Play a move and close the window normally. The folder should still contain only the executable; no extracted assets or extra DLLs are needed.

The executable's imported DLLs (`objdump -p RewindChess.exe`) should all be Windows system libraries, with no raylib, MinGW or Visual C++ runtime DLL dependencies.
