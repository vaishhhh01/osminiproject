# PageSim - Page Replacement Simulator

A C-based Operating Systems project that simulates and compares the **FIFO** (First-In, First-Out) and **LRU** (Least Recently Used) page-replacement algorithms.

Given a page-reference string and a fixed number of memory frames, the program prints the frame state after every request, records hits and page faults, and identifies which of the two algorithms produced fewer faults for that input.

## What it demonstrates

- Demand paging and page faults
- FIFO page replacement using a circular replacement position
- LRU page replacement using last-access timestamps
- Frame-by-frame simulation traces
- A side-by-side comparison of page hits and page faults
- Input validation for up to 100 references and 10 frames

## Project structure

```text
.
|- source-code/
|  `- pagesim.c                         # FIFO and LRU simulator
|- screenshots/
|  `- sample-execution.png              # Output captured in the submitted report
|- project-report/
|  `- Operating System Principles Submission P.pdf
|- .gitignore
|- LICENSE
`- README.md
```

## Build and run

You need a C compiler such as GCC.

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic source-code/pagesim.c -o pagesim
./pagesim
```

On Windows, run `pagesim.exe` after compiling.

## Example input

```text
Number of page references: 13
Page reference string: 8 1 2 3 1 4 1 5 3 4 1 4 3
Number of frames: 3
```

For this trace, the documented sample output reports:

- FIFO: 3 hits and 10 page faults
- LRU: 4 hits and 9 page faults

## Screenshot

![Sample terminal execution](screenshots/sample-execution.png)

## Submitted-report note

The course report calls the project *PageSim+* and discusses a proposed repeat-reference-based adaptive selector. The supplied C program and its captured execution implement the FIFO/LRU comparison shown above. To keep the repository accurate, describe it on a resume as a FIFO and LRU page-replacement simulator unless the adaptive selector is implemented and tested separately.

## License

This project is available under the [MIT License](LICENSE).
