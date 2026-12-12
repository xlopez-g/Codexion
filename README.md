*This project has been created as part of the 42 curriculum by xlopez-g.*

# Codexion

## Description

**Codexion** is a multithreaded concurrency simulation in C inspired by the classic Dining Philosophers problem, adapted to a collaborative coding environment where developers (`coders`) share a circular ring of limited hardware resources (`dongles`).

Each coder alternates through a strict lifecycle: acquiring two adjacent dongles, compiling, releasing both dongles, debugging, and refactoring. To prevent burnout, every coder must start compiling within a strict `time_to_burnout` window since their last compilation (or the start of the simulation). Unlike standard mutex-only implementations, Codexion enforces deterministic resource arbitration on each dongle using an array-backed **Min-Heap** priority queue supporting two scheduling policies: **FIFO** (First-In, First-Out) and **EDF** (Earliest Deadline First).

The primary objective of this project is to master POSIX thread management, fine-grained locking, condition-variable signaling, priority-based scheduling, and deterministic termination without deadlocks, starvation, data races, or memory leaks.

---

## Instructions

### Prerequisites

* **Compiler:** `cc` (`gcc` or `clang`) supporting C99/C11
* **Build tool:** `make`
* **Libraries:** POSIX Threads (`pthread`)

### Compilation

Clone the repository and build the `codexion` binary using the provided `Makefile`:

```bash
git clone <repository-url> codexion
cd codexion
make

```

Standard Makefile rules included:

* `make` / `make all`: Compiles the executable with `-Wall -Wextra -Werror -pthread`.
* `make clean`: Removes intermediate object files (`.o`).
* `make fclean`: Removes object files and the `codexion` binary.
* `make re`: Performs a full rebuild.

### Execution

Run the binary with the following 8 positional arguments:

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>

```

| Parameter | Unit | Description |
| --- | --- | --- |
| `number_of_coders` | count | Number of coder threads and shared dongles in the ring. |
| `time_to_burnout` | ms | Maximum time a coder can survive without starting a compilation. |
| `time_to_compile` | ms | Duration of the compilation phase while holding two dongles. |
| `time_to_debug` | ms | Duration of the debugging phase after releasing dongles. |
| `time_to_refactor` | ms | Duration of the refactoring phase before requesting dongles again. |
| `number_of_compiles_required` | count | Target number of compilations per coder to complete the simulation. |
| `dongle_cooldown` | ms | Mandatory recovery period after a dongle is released before it can be acquired again. |
| `scheduler` | string | Arbitration policy for dongle wait queues: `fifo` or `edf`. |

#### Usage Examples

```bash
# 5 coders under Earliest Deadline First (EDF) scheduling with 10 ms dongle cooldown
./codexion 5 800 200 200 200 7 10 edf

# 4 coders under First-In, First-Out (FIFO) scheduling with zero cooldown
./codexion 4 410 200 100 100 5 0 fifo

# Edge case: single coder (cannot acquire two dongles, burns out at ~400 ms)
./codexion 1 400 200 100 100 3 0 fifo

```

---

## Blocking Cases Handled

### 1. Deadlock Prevention (Breaking Coffman Conditions)

A deadlock requires four simultaneous conditions (Mutual Exclusion, Hold and Wait, No Preemption, and Circular Wait). While mutual exclusion on dongles is mandatory, **Circular Wait** is broken via asymmetric resource acquisition:

* Odd-indexed coders acquire their **right** dongle first, then their **left** dongle.
* Even-indexed coders acquire their **left** dongle first, then their **right** dongle.
* If a coder acquires the first dongle and the simulation terminates before the second dongle becomes available, the first dongle is immediately released to guarantee clean thread exit.

### 2. Starvation Prevention & Priority Arbitration (Min-Heap)

Standard mutex contention relies on the OS scheduler, which can starve threads with tight deadlines. Each dongle owns a pre-allocated binary **Min-Heap** (`t_min_heap`) acting as an explicit priority queue:

* **FIFO Mode:** Each request is keyed by its exact microsecond arrival timestamp (`time_in_micros`). The earliest requester remains at index `0` until served.
* **EDF Mode:** Each request is keyed by the coder's absolute burnout deadline (`last_compile + time_to_burnout * 1000`). Coders closest to burnout bubble up to the root of the heap (`sift_up`), preempting threads with more slack time.
* A waiting thread may only pop the root and claim the dongle when `heap_first(wait_queue).id == coder->coder_id`.

### 3. Dongle Cooldown Management

When a coder finishes compiling and releases a dongle, `last_release` is recorded in microseconds under the dongle's mutex. If the thread at the root of the Min-Heap wakes up while `dongle->available == 1` but the elapsed time since `last_release` is less than `dongle_cooldown`, it temporarily unlocks `dongle_mutex`, sleeps for the remaining microseconds (`ft_sleep_in_micros`), and re-acquires the lock to re-verify both cooldown expiration and heap root ownership.

### 4. Accurate Burnout Detection & Single-Coder Edge Case

* A dedicated **monitor thread** polls all active coders every `500 µs`, comparing `now - last_compile` in microsecond precision against `time_to_burnout * 1000`.
* Coders who have already reached `compiles_required` are excluded from burnout checks so completed threads do not trigger false failures while waiting for slower peers.
* When `number_of_coders == 1`, the single coder acquires its sole dongle and blocks waiting for a second dongle that never becomes free; the monitor detects the timeout, sets `end_simulation = 1`, and wakes all condition variables so the thread exits cleanly without hanging.

### 5. Log Serialization & Termination Ordering

All state transitions (`has taken a dongle`, `is compiling`, `is debugging`, `is refactoring`) check `is_simulation_over()` inside `print_mutex`. When a burnout occurs, the monitor acquires `print_mutex` and `end_mutex` atomically, sets `end_simulation = 1`, and prints `<timestamp> <id> burned out`, guaranteeing that no state message is ever printed after a burnout event or interleaved across threads.

---

## Thread Synchronization Mechanisms

### Primitives Used

| Primitive / Structure | Scope | Purpose |
| --- | --- | --- |
| `pthread_mutex_t dongle_mutex` | Per dongle | Protects `available`, `last_release`, and all mutations (`heap_push`, `pop_first`, `heap_first`) on that dongle's Min-Heap. |
| `pthread_cond_t dongle_cond` | Per dongle | Suspends coders waiting for the dongle to become free or reach the head of the Min-Heap; signaled via `pthread_cond_broadcast`. |
| `pthread_mutex_t coder_mutex` | Per coder | Synchronizes reads and writes to `last_compile` and `compile_number` between the coder thread and the monitor thread. |
| `pthread_mutex_t end_mutex` | Global (`t_simulation`) | Guards the shared `end_simulation` flag used for coordinated shutdown across all threads. |
| `pthread_mutex_t print_mutex` | Global (`t_simulation`) | Serializes `stdout` logging and enforces strict chronological ordering of events. |
| `t_min_heap` | Per dongle | Custom binary Min-Heap storing `(coder_id, priority)` pairs for $O(\log N)$ insertion/extraction and $O(1)$ peek. |

### Avoiding Data Races & Coordinating Worker–Monitor Communication

1. **Condition Variable + Heap Predicate Loop:**
Because `pthread_cond_broadcast` wakes all threads queued on a dongle—and POSIX allows spurious wakeups—every waiting coder evaluates a compound predicate inside a `while` loop under `dongle_mutex`:
```c
while (is_simulation_over(sim) == 0
    && (dongle->available == 0 || heap_first(dongle->wait_queue).id != coder->coder_id))
    pthread_cond_wait(&dongle->dongle_cond, &dongle->dongle_mutex);

```


Only the thread sitting at `wait_queue->data[0]` exits the loop, calls `pop_first()`, sets `available = 0`, and unlocks `dongle_mutex`.
2. **Race-Free Deadline & Burnout Tracking:**
* When starting compilation, the coder locks `coder_mutex` and updates `coder->last_compile = time_in_micros(coder)` before sleeping for `time_to_compile`.
* Both the monitor thread (during burnout checks) and competing coders (when computing EDF keys) read `last_compile` exclusively through `get_last_compile()`, which acquires and releases `coder_mutex`.


3. **Broadcast Wakeup on Shutdown:**
Once the monitor detects either a burnout or that all coders have completed `compiles_required`, it sets `end_simulation = 1` under `end_mutex` and calls `wake_up_dongles()`, which locks each `dongle_mutex` and invokes `pthread_cond_broadcast(&dongle->dongle_cond)`. Blocked coders immediately break out of `pthread_cond_wait`, release any held dongle, and return so the main thread can cleanly join all threads and free all heap allocations.

---

## Resources

### Technical References

* **Dijkstra, E. W.** (1971). *Hierarchical Ordering of Sequential Processes* (EWD310) — Original formulation of the Dining Philosophers resource allocation problem.
* **Coffman, E. G., Elphick, M., & Shoshani, A.** (1971). *System Deadlocks*. ACM Computing Surveys, 3(2), 67–78 — Formal definition of the four necessary conditions for deadlock.
* **Liu, C. L., & Layland, J. W.** (1973). *Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment*. Journal of the ACM, 20(1), 46–61 — Theoretical foundation of Earliest Deadline First (EDF) scheduling.
* **Williams, J. W. J.** (1964). *Algorithm 232: Heapsort*. Communications of the ACM, 7(6), 347–348 — Binary heap array representation and `sift_up` / `sift_down` invariants.
* **IEEE Std 1003.1 (POSIX.1-2017)** — Manual pages for `pthread_create(3)`, `pthread_mutex_lock(3)`, `pthread_cond_wait(3)`, `pthread_cond_broadcast(3)`, and `gettimeofday(2)`.

### AI Usage Disclosure

* **Scope of Use:** AI assistance (Google Gemini) was used as a technical sparring partner during architectural design and code review.
* **Specific Tasks:**
* Reviewing index arithmetic and edge cases (empty-heap underflow and `sift_up` parent indexing) in the C binary Min-Heap implementation.
* Auditing thread synchronization paths for potential data races (e.g., `last_compile` visibility between coder threads and the monitor, microsecond vs. millisecond unit consistency in cooldown and EDF deadline calculations) and verifying cleanup paths on partial `malloc` failures.
* Structuring and proofreading this `README.md` documentation.


* **Implementation:** All C source files, data structures, Makefile, and Norminette refactoring were written, debugged, and validated directly by `xlopez-g`.