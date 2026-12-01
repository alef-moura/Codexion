*This project has been created as part of the 42 curriculum by alesferr.*


# Codexion


**Master the race for resources before the deadline masters you.**

---

## Table of Contents
1. [Description](#description)
2. [Visual Overview & Core Concepts](#visual-overview--core-concepts)
3. [Instructions](#instructions)
4. [Blocking Cases Handled](#blocking-cases-handled)
5. [Thread Synchronization Mechanisms](#thread-synchronization-mechanisms)
6. [Simulation Benchmarks & Verification](#simulation-benchmarks--verification)
7. [Resources](#resources)


---


## Description


**Codexion** is a multithreaded concurrency and resource-arbitration simulation written in C using POSIX threads (`pthread`).

In a circular co-working hub, multiple coders sit around a shared **Quantum Compiler**. To compile their code, each coder requires **two USB dongles** simultaneously—one on their left and one on their right. Because there are as many dongles as there are coders, resources are scarce and must be carefully shared without communication between coders.

The goal of this project is to orchestrate concurrent threads so that coders smoothly cycle through **compiling**, **debugging**, and **refactoring** without encountering deadlocks, data races, or resource starvation—ensuring no coder misses their compilation deadline and **burns out**.


---


## Visual Overview & Core Concepts


If you are new to concurrent programming, think of **threads** as independent workers operating at the exact same time, and **mutexes** as physical keys to locked rooms: only the worker holding the key can enter and modify what is inside.


### 1. Circular Hub Topology
Each coder sits between two shared dongles. Coder `N` shares their left dongle with Coder `N - 1` and their right dongle with Coder `N + 1` (wrapping around in a circle so Coder `1` sits next to the last coder).

```text
                [ Dongle 1 ]
               /            \
        (Coder 1)          (Coder 2)
           |                  |
     [ Dongle 4 ]        [ Dongle 2 ]
           |                  |
        (Coder 4)          (Coder 3)
               \            /
                [ Dongle 3 ]
```
*(Special edge case: When `number_of_coders == 1`, there is only 1 dongle on the table, making compilation impossible and guaranteeing a burnout.)*


### 2. The Coder Lifecycle
Every coder thread repeats a strict state machine until either **everyone** reaches `number_of_compiles_required` or **someone** burns out:

```text
  +-------------------------------------------------------------------+
  |                                                                   |
  v                                                                   |
[ ACQUIRE 2 DONGLES ] ---> [ COMPILE ] ---> [ DEBUG ] ---> [ REFACTOR ]
  (Wait in Heap Queue)    (Holds 2 USBs)   (Releases USBs)  (Releases USBs)
         |
         +--- If (now - last_compile_start >= time_to_burnout) ---> [ BURNED OUT ]
```


### 3. Arbitration Policies: FIFO vs. EDF
When multiple coders request the same dongle (or when a dongle is in cooldown), requests are stored in a custom **Min-Heap Priority Queue** attached to each dongle:

```text
FIFO (First-In, First-Out)              EDF (Earliest Deadline First)
Orders by request arrival time:         Orders by urgency (burnout deadline):

  [ Request @ 102ms ] -> Served 1st       [ Deadline @ 950ms ]  -> Served 1st
  [ Request @ 105ms ] -> Served 2nd       [ Deadline @ 1200ms ] -> Served 2nd
  [ Request @ 110ms ] -> Served 3rd       [ Deadline @ 1500ms ] -> Served 3rd
```


---


## Instructions


### Prerequisites
* A POSIX-compliant OS (Linux or macOS)
* `cc` compiler (`gcc` or `clang`) with `pthread` support
* `make`


### Compilation
Clone the repository and run `make` at the root directory. The binary `codexion` will be compiled using `-Wall -Wextra -Werror -pthread`:

```bash
make
```

Other standard Makefile rules available:
* `make clean` — Removes compiled object files (`.o`).
* `make fclean` — Removes object files and the `codexion` executable.
* `make re` — Performs a full recompilation (`fclean` followed by `all`).


### Execution
Run the binary by passing all **8 mandatory arguments** in the exact order below:

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

| Argument | Unit / Type | Description |
| :--- | :--- | :--- |
| `number_of_coders` | Integer (`>= 1`) | Total number of coder threads and USB dongles. |
| `time_to_burnout` | Milliseconds | Max time allowed since simulation start or last compile start before burnout. |
| `time_to_compile` | Milliseconds | Duration spent compiling while holding both left and right dongles. |
| `time_to_debug` | Milliseconds | Duration spent debugging after releasing both dongles. |
| `time_to_refactor` | Milliseconds | Duration spent refactoring before attempting to acquire dongles again. |
| `number_of_compiles_required` | Integer (`>= 1`) | Target compilation count per coder to successfully end the simulation. |
| `dongle_cooldown` | Milliseconds | Mandatory recovery time after a dongle is released before it can be taken again. |
| `scheduler` | `fifo` or `edf` | Priority queue policy used by dongles to arbitrate competing requests. |


**Example:**
```bash
./codexion 5 2000 200 200 200 10 0 fifo
```


---


## Blocking Cases Handled


### 1. Deadlock Prevention (Coffman's Conditions)
A classic circular deadlock occurs if every coder picks up their left dongle simultaneously and waits indefinitely for their right dongle. To break Coffman's **Circular Wait** and **Hold-and-Wait** conditions:
* **Asymmetric Acquisition Order:** Coders acquire dongles in a strict deterministic pointer/index order (e.g., even-indexed coders vs. odd-indexed coders, or lowest dongle ID first). Because no circular dependency graph can form, mutual deadlock is mathematically impossible.
* **Single-Coder Edge Case:** When `number_of_coders == 1`, the lone coder takes the single available dongle and waits safely on a timed condition wait until `time_to_burnout` expires, avoiding an infinite hang.

### 2. Starvation Prevention & Liveness (EDF + Deterministic Tie-Breaking)
Under heavy resource contention, a naive lock allows fast threads to repeatedly steal dongles while slower threads starve and burn out.
* Each dongle maintains a custom binary **Min-Heap** (`priority_queue`).
* Under `edf`, coders are prioritized by `deadline = last_compile_start + time_to_burnout`.
* If two coders share the exact same millisecond deadline, a deterministic tie-breaker (such as arrival sequence ID or coder ID) guarantees total ordering and prevents livelocks.

### 3. Mandatory Dongle Cooldown
When a coder finishes compiling and releases a dongle, its `available_at` timestamp is set to `current_time + dongle_cooldown`. Waiting threads check both:
1. Whether the dongle is currently unheld (`is_taken == 0`), **and**
2. Whether `current_time >= dongle->available_at`.
If the dongle is free but still cooling down, threads sleep efficiently via `pthread_cond_timedwait` until the exact millisecond the cooldown expires—avoiding CPU-burning busy loops.

### 4. Precise Burnout Detection (< 10 ms Tolerance)
A dedicated **Monitor Thread** continuously audits every coder's `last_compile_start` timestamp against `time_to_burnout` and checks whether all coders have met `number_of_compiles_required`.
* As soon as `now - last_compile_start >= time_to_burnout`, the monitor atomically sets the shared `simulation_over` flag, broadcasts to all condition variables so sleeping coders wake up and exit immediately, and prints the burnout log well within the **10 ms** requirement.

### 5. Log Serialization
All console output passes through a single helper function guarded by `log_mutex`. Before printing any state transition (`has taken a dongle`, `is compiling`, `is debugging`, `is refactoring`), the function verifies that `simulation_over` is false, guaranteeing that:
* Two threads never interleave characters on the same line.
* No stray messages are ever printed after a `burned out` announcement.


---


## Thread Synchronization Mechanisms

To achieve zero data races (`-fsanitize=thread` and `helgrind` clean) without busy-waiting, the architecture relies on the following POSIX synchronization primitives:

### 1. Synchronization Primitives Breakdown

| Primitive | Scope | Purpose |
| :--- | :--- | :--- |
| `dongle->mutex` (`pthread_mutex_t`) | Per Dongle | Protects dongle ownership state (`is_taken`), `available_at` cooldown timestamp, and the dongle's internal Min-Heap priority queue. |
| `dongle->cond` (`pthread_cond_t`) | Per Dongle | Suspends threads waiting in the dongle's heap until they become the root (highest priority) **and** the dongle is both free and cooled down. |
| `coder->state_mutex` (`pthread_mutex_t`) | Per Coder | Protects `last_compile_start` and `compile_count` so the monitor thread can safely read deadlines while coders update them. |
| `sim->state_mutex` (`pthread_mutex_t`) | Global Simulation | Protects the `simulation_over` flag shared across all coders and the monitor thread. |
| `sim->log_mutex` (`pthread_mutex_t`) | Global Output | Serializes `printf`/`write` calls and enforces the rule that `burned out` is strictly the final line printed. |

### 2. Preventing Race Conditions: Coder vs. Monitor Handshake
A common race condition occurs when a coder starts compiling at the exact millisecond the monitor checks for burnout. This is prevented via lock ordering:

```c
// Coder Thread (starting compilation)
pthread_mutex_lock(&coder->state_mutex);
coder->last_compile_start = get_current_time_ms();
coder->compile_count++;
pthread_mutex_unlock(&coder->state_mutex);
print_status(sim, coder->id, "is compiling");

// Monitor Thread (auditing burnout)
pthread_mutex_lock(&coder->state_mutex);
long elapsed = get_current_time_ms() - coder->last_compile_start;
bool done = (coder->compile_count >= sim->required_compiles);
pthread_mutex_unlock(&coder->state_mutex);
```
Because both threads lock `coder->state_mutex` before reading or mutating `last_compile_start`, partial reads or stale deadline checks cannot occur.

### 3. Custom Event & Queue Wakeup Flow
When a coder releases a dongle:
1. Locks `dongle->mutex`.
2. Marks `dongle->is_taken = false` and sets `dongle->available_at = now + dongle_cooldown`.
3. Calls `pthread_cond_broadcast(&dongle->cond)` so waiting threads re-evaluate the top of the priority queue.
4. Unlocks `dongle->mutex`.


---


## Simulation Benchmarks & Verification

The table below outlines standard behavioral scenarios and sanitizer commands used to validate correctness, timing precision, and memory safety:

| Test Scenario | Command | Expected Behavior |
| :--- | :--- | :--- |
| **Single Coder (Edge Case)** | `./codexion 1 800 200 200 200 100 fifo` | Only 1 dongle exists; coder takes 1 dongle and burns out around `800 ms`. |
| **Viable Run (FIFO)** | `./codexion 5 2000 200 200 200 10 0 fifo` | No burnout; stops cleanly once all 5 coders compile at least 10 times. |
| **Viable Run (EDF)** | `./codexion 5 2000 200 200 200 7 0 edf` | No burnout; stops cleanly once all 5 coders compile at least 7 times. |
| **Impossible Timing** | `./codexion 5 500 200 200 200 10 0 fifo` | Cycle (`600 ms`) > burnout (`500 ms`); burnout occurs around `500 ms` as the final line. |
| **Cooldown Enforcement** | `./codexion 5 3000 200 200 200 10 400 fifo` | Released dongles remain locked for `400 ms` before re-acquisition; finishes with 0 burnouts. |
| **High Contention (FIFO vs EDF)** | `./codexion 5 3000 200 200 200 10 800 edf` | Heavy queuing due to `800 ms` cooldown; EDF dynamically prioritizes coders closest to their deadline. |


### Sanitizer & Memory Audit Commands
To verify zero memory leaks, zero data races, and strict lock ordering:

```bash
# 1. Memory leaks & invalid reads/writes
valgrind --leak-check=full --show-leak-kinds=all ./codexion 5 2000 200 200 200 5 0 fifo

# 2. Thread race conditions & lock order verification (Helgrind / DRD)
valgrind --tool=helgrind ./codexion 5 2000 200 200 200 5 100 edf
valgrind --tool=drd ./codexion 5 2000 200 200 200 5 100 edf

# 3. Compile with ThreadSanitizer (TSan)
cc -Wall -Wextra -Werror -pthread -fsanitize=thread -g srcs/*.c -I includes -o codexion_tsan
./codexion_tsan 5 2000 200 200 200 5 100 edf
```

> **Architectural Note on Scheduler Policy:** The arbitration policy is encapsulated inside the priority queue comparator (`heap_compare`). Switching between arrival-order policies (such as FIFO or LIFO) and deadline-based policies (EDF) only requires adjusting the heap key comparison without altering mutex locking or logging logic.


---


## Resources


### Technical References
* **POSIX Threads Programming:** Blaise Barney, *Lawrence Livermore National Laboratory (LLNL)* — Comprehensive guide on `pthread` creation, mutexes, and condition variables.
* **The Dining Philosophers Problem:** Edsger W. Dijkstra (1965) — Classic concurrency problem illustrating deadlock, livelock, and resource hierarchy solutions.
* **Coffman Conditions:** E. G. Coffman Jr. et al. (1971), *System Deadlocks*, ACM Computing Surveys — Formal definition of the four necessary conditions for deadlock.
* **Earliest Deadline First (EDF) Scheduling:** C. L. Liu & James W. Layland (1973), *Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment*.
* **Linux Manual Pages:** `man 7 pthreads`, `man 3 pthread_cond_timedwait`, `man 2 gettimeofday`.


### AI Usage Disclosure
In accordance with the 42 curriculum guidelines on transparent AI usage, AI tools were utilized strictly as a learning and productivity aid in the following areas:
* **Conceptual Exploration & Concurrency Theory:** Discussing edge cases around spurious wakeups in `pthread_cond_timedwait`, Coffman's deadlock conditions, and binary min-heap tie-breaking strategies for EDF scheduling.
* **Debugging & Testing Workflows:** Generating edge-case test parameters and structuring Valgrind/Helgrind/ThreadSanitizer verification commands to validate thread safety.
* **Documentation Formatting:** Organizing the structure, ASCII diagrams, and technical explanations in this `README.md`.


All core C implementation, data structures, synchronization logic, and Norminette compliance were written, tested, and verified manually by the author.
