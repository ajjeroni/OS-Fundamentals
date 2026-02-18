### Adan Jeronimo
### ajjeroni@csu.fullerton.edu
## Programming Language
This program is written in **C++** and uses POSIX system calls such as `fork()` and `waitpid()` to demonstrate process creation and management on a Unix/Linux system.

## How to Execute the Program
Compile:
```bash
g++ processes.cpp -o processes 
```
Run:
```bash
./processes
```

## Special Notes
- The program creates a binary tree of processes up to a fixed depth (3).

- Each process prints its PID, PPID, and level in the tree.

- wait() is used to synchronize processes and prevent zombie processes.

- Output order may vary due to OS scheduling.
