*This project has been created as part of the 42 curriculum by alesferr.*

# Codexion

**Master the race for resources before the deadline masters you.**

## Description

Codexion is a concurrency programming project developed in C as part of the 42 curriculum.

The project simulates a group of coders working around a shared Quantum Compiler in a circular workspace. Each coder needs to acquire two USB dongles simultaneously to compile their code. However, the number of available dongles is limited, and multiple coders may compete for the same resources.

The objective is to coordinate these concurrent activities while ensuring fair resource allocation, preventing synchronization problems, and avoiding coder burnout.

Each coder follows three sequential activities:

- **Compiling:** Requires holding two USB dongles simultaneously.
- **Debugging:** Begins after compilation, once both dongles have been released.
- **Refactoring:** Begins after debugging. Once completed, the coder attempts to acquire the dongles again.

The simulation ends when either a coder burns out or all coders reach the required number of compilations.

### Project objectives

- Understand concurrent programming in C.
- Implement multithreading using POSIX threads.
- Manage shared resources using mutexes and condition variables.
- Prevent race conditions and deadlocks.
- Implement fair resource scheduling.
- Handle time-sensitive events and synchronization.
- Understand the challenges of coordinating concurrent processes.

## Features

- Multiple concurrent coders represented by POSIX threads.
- Shared USB dongles protected by mutexes.
- Two scheduling policies:
  - **FIFO (First In, First Out):** Requests are served in arrival order.
  - **EDF (Earliest Deadline First):** Requests are prioritized according to the earliest burnout deadline.
- Mandatory dongle cooldown period.
- Coder burnout monitoring.
- Synchronized console output.
- Simulation termination based on burnout or compilation requirements.
- Custom priority queue (heap) for resource scheduling.

## Instructions

### Requirements

- C compiler (`cc`).
- POSIX threads (`pthread`).
- Make.

### Compilation

Clone the repository:

```bash
git clone <repository-url>
cd Codexion
```

Compile the project:

```bash
make
```

This generates the `codexion` executable.

### Available Makefile rules

| Command | Description |
|---|---|
| `make` | Compiles the project. |
| `make all` | Compiles the project. |
| `make clean` | Removes object files. |
| `make fclean` | Removes object files and the executable. |
| `make re` | Rebuilds the project from scratch. |

### Execution

Run the program using the following syntax:

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

### Arguments

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders and USB dongles. |
| `time_to_burnout` | Maximum time in milliseconds a coder can go without starting a new compilation. |
| `time_to_compile` | Time in milliseconds required to compile. |
| `time_to_debug` | Time in milliseconds spent debugging. |
| `time_to_refactor` | Time in milliseconds spent refactoring. |
| `number_of_compiles_required` | Number of compilations each coder must complete before the simulation ends. |
| `dongle_cooldown` | Time in milliseconds a dongle remains unavailable after being released. |
| `scheduler` | Resource scheduling policy: `fifo` or `edf`. |

All arguments are mandatory.

The program must reject invalid inputs, including negative numbers, non-integer values, and unsupported scheduling policies.

### Examples

Run with FIFO scheduling:

```bash
./codexion 5 800 200 200 200 3 50 fifo
```

Run with EDF scheduling:

```bash
./codexion 5 800 200 200 200 3 50 edf
```

Run without a compilation limit:

```bash
./codexion 4 800 200 200 200 0 50 fifo
```

### Output format

The program displays timestamped state changes for each coder.

Example:

```text
0 1 has taken a dongle
1 1 has taken a dongle
1 1 is compiling
201 1 is debugging
401 1 is refactoring
402 2 has taken a dongle
403 2 has taken a dongle
403 2 is compiling
603 2 is debugging
803 2 is refactoring
1204 3 burned out
```

Each message represents a state transition, and timestamps are expressed in milliseconds.

## Blocking cases handled

This section describes the concurrency problems addressed by the implementation.

### Deadlock prevention

[Describe how the implementation prevents deadlocks when multiple coders compete for two dongles.]

### Coffman's conditions

[Explain which of the four necessary conditions for deadlock are prevented or broken by your resource allocation strategy.]

The four conditions are:

- Mutual exclusion.
- Hold and wait.
- No preemption.
- Circular wait.

### Starvation prevention

[Explain how FIFO and EDF scheduling ensure fair access to dongles and prevent coders from being indefinitely delayed.]

### Dongle cooldown

[Describe how the implementation prevents a dongle from being acquired before its cooldown period has elapsed.]

### Precise burnout detection

[Explain how the monitor detects burnout and how the implementation meets the 10 ms logging requirement.]

### Log serialization

[Explain how simultaneous state changes are handled to prevent messages from different threads from mixing.]

## Thread synchronization mechanisms

This section explains how synchronization primitives coordinate concurrent activities and protect shared resources.

### Mutexes (`pthread_mutex_t`)

[Describe where mutexes are used in the implementation, including dongle access, shared simulation state, and console output.]

### Condition variables (`pthread_cond_t`)

[Explain how condition variables are used to coordinate waiting threads, manage resource availability, and notify threads about relevant state changes.]

### Custom event implementation

[Describe the custom event mechanism, if implemented, and how it communicates events safely between coder threads and the monitor.]

### Race condition prevention

[Provide examples of shared data that require synchronization and explain how simultaneous access is controlled.]

### Communication between coders and monitor

[Explain how the monitor receives information about coder activity, checks deadlines, and communicates simulation termination safely.]

## Resources

The following resources are useful for understanding the concepts behind this project.

### Documentation

- [POSIX Threads Programming](https://hpc-tutorials.llnl.gov/posix/)
- [Linux man-pages – pthread_create](https://man7.org/linux/man-pages/man3/pthread_create.3.html)
- [Linux man-pages – pthread_mutex_lock](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html)
- [Linux man-pages – pthread_cond_wait](https://man7.org/linux/man-pages/man3/pthread_cond_wait.3p.html)
- [Linux man-pages – clock_gettime](https://man7.org/linux/man-pages/man2/clock_gettime.2.html)

### Concurrency concepts

- Deadlock and Coffman's conditions.
- Race conditions and mutual exclusion.
- Thread synchronization.
- FIFO scheduling.
- Earliest Deadline First (EDF).
- Priority queues and binary heaps.

### AI usage

AI tools were used as learning and documentation assistants during the development of this project.

They supported:

- Understanding concurrency concepts and POSIX thread synchronization.
- Clarifying technical concepts and exploring implementation approaches.
- Organizing and improving project documentation.

All AI-assisted explanations and suggestions were reviewed critically. The implementation and technical decisions must be understood and validated by the author.

## Author

**alesferr**

42 São Paulo — Software Engineering Student

[GitHub Profile](https://github.com/alesferr)