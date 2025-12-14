# Process Genealogy Display

**University of Alicante**
Department of Computer Science & Engineering
Course: Operating Systems (Erasmus 2024–2025)
Author: Athanasios Georvasilis

---

## Description

This project implements a C program (`hijos.c`) that generates a process tree and displays the **genealogy of each process** in a hierarchical structure.
The program demonstrates recursive process creation and parent-child tracking using **`fork()`**, **`wait()`**, and **PID tracing**.

The structure consists of:

* A sequence of `x` generations, where each process creates one child.
* The last process in the chain (the *superfather*) spawns `y` additional child processes.
* Each final child displays its full genealogy (ancestry of process IDs).

---

## Compilation and Execution

```bash
# compile
gcc -o hijos hijos.c

# run (example: 3 generations, 4 final children)
./hijos 3 4
```

---

## Program Overview

* **Argument Handling:**
  The program expects two integer arguments:

  * `x`: number of generations
  * `y`: number of child processes created by the final generation

* **Genealogy Tracking:**
  A genealogy tree (array of `pid_t`) stores the PIDs of all ancestors for each process.
  This allows printing a clear lineage for every child process.

* **Process Creation:**

  * The program creates `x` generations sequentially, each process spawning a single child.
  * The last process in this chain acts as the *superfather*, creating `y` additional child processes.

* **Printing Genealogy:**
  Each final child prints its PID and the PIDs of its ancestors using the `print_genealogy()` function.

* **Synchronization:**
  Each parent process waits for its child using `wait(NULL)` to ensure orderly execution and prevent premature termination.

---

## Example Output

```
I am the subchild with PID 35266, my parents are: 35263 35264 35265 35266
I am the superfather (PID: 35266): my final children will be:
I am the subchild with PID 35268, my parents are: 35263 35264 35265 35266
I am the subchild with PID 35269, my parents are: 35263 35264 35265 35266
I am the subchild with PID 35270, my parents are: 35263 35264 35265 35266
I am the subchild with PID 35271, my parents are: 35263 35264 35265 35266
```

---

## Related Files

* `hijos.c` – Source code
* `report.pdf` – Report explaining the implementation and output examples

---

## Key Concepts

* Process creation using `fork()`
* Parent-child synchronization with `wait()`
* Hierarchical genealogy tracking using PID arrays
* Structured display of process lineage

---
