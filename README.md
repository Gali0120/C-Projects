# C-Projects

A collection of C programs written for coursework and practice, focused on
systems-level programming, memory management, and problem-solving.

## Projects

### Library_Sim.c
Command-line library checkout simulator. Users select a membership type (student/faculty/public/premium), then enter book categories and borrow durations. The program enforces membership policies (max books + checkout period), validates inputs, and produces an itemized checkout summary including per-book fees, membership discounts, capped late fees, optional damage fees, and a processing fee that can be waived under a policy threshold.

### Eval_Sim.c
Command-line performance evaluation tool. Users select a department, enter how many criteria are being evaluated, then input scores (0–100). The program validates inputs, computes the average score, determines bonus eligibility, and prints a performance rating based on score ranges. Built with helper functions to keep the main flow clean.


## Skills Demonstrated
- C programming
- Structs and memory management
- File I/O
- Debugging and program design

## Languages known
- C
- Python
- JavaScript

## How to Run

Compile with:
gcc Library_Sim.c -o library_sim
gcc Eval_Sim.c -o eval_sim

Run with:
./library_sim
./eval_sim
