<div align="center">

# 🧵 Codexion

### Goal: simulate resource sharing without deadlocks, working with threads and mutexes

<br>

<img src="https://skillicons.dev/icons?i=c,linux" height="48" alt="C and Linux">

![pthreads](https://img.shields.io/badge/pthreads-POSIX-blue?style=flat-square)
![Schedulers](https://img.shields.io/badge/schedulers-fifo_%C2%B7_edf-8A2BE2?style=flat-square)
![Flags](https://img.shields.io/badge/cc-Wall_Wextra_Werror_pthread-A42E2B?style=flat-square)
![Platform](https://img.shields.io/badge/platform-Linux_%C2%B7_macOS-lightgrey?style=flat-square&logo=linux&logoColor=white)

**English** · [Español](README.es.md) · [Português](README.pt.md)

</div>

---

## 📌 Description

> Goal: simulate resource sharing without deadlocks, working with threads and mutexes

**Language:** C

---

### 🎭 Scenario

The project focuses on simulating a room of programmers (coders) sharing scarce resources without locking up the system or letting anyone burn out.

The scenario is the following: several coders are sitting at a round table and in the center there is a shared Quantum Compiler. At that table each coder continuously goes through the phases **Compile -> Debug -> Refactor**. In order to compile, a coder needs to hold 2 USB dongles at the same time (one in the left hand and one in the right), but there is only 1 dongle placed between each pair of neighbors at the table.

When a coder finishes compiling, they put both dongles back on the table and start debugging, and after that they start refactoring. The simulation stops when a coder burns out from lack of compiling, or when all the coders complete the required number of compiles.

The coders do not communicate with each other, so they do not know whether another coder is about to burn out. That is why there is a monitor that watches the coders.

---

### 🏗️ Project Structure

```bash
codexion/
├── Makefile
├── inc/
│   └── codexion.h
├── src/
│   ├── core/
│   │   ├── main.c
│   │   ├── parse.c
│   │   ├── time_utils.c
│   │   ├── init.c
│   │   ├── state.c
│   │   └── coder_state.c
│   ├── heap/
│   │   ├── heap.c
│   │   ├── heap_ops.c
│   │   ├── heap_sift.c
│   │   └── cmp.c
│   ├── threads/
│   │   ├── log.c
│   │   ├── routine.c
│   │   └── monitor.c
│   └── sync/
│       ├── dongle.c
│       ├── dongle_ops.c
│       └── cleanup.c
│
├── README.md         # English
├── README.es.md      # Español
└── README.pt.md      # Português
```

#### ⚙️ Core and Initialization ( src/core/ )

- **`src/core/main.c`** — Program entry point. Coordinates the overall sequence: argument parsing -> program initialization -> thread launch -> waiting for them to finish -> resource release.
- **`src/core/parse.c`** — Validation and conversion of the 8 input arguments.
- **`src/core/time_utils.c`** — Time utility functions in milliseconds.
- **`src/core/init.c`** — Memory allocation and initialization of the main structures and their respective mutexes.
- **`src/core/state.c`** — Mutex-protected getters and setters to control the simulation state and signal the threads to stop.
- **`src/core/coder_state.c`** — Getters and setters protected by the coder's mutex for the compile counter and the instant of the last compile.

#### 🗃️ Priority Queue / Heap ( src/heap/ )

- **`src/heap/heap.c`** — Initialization, destruction and inspection functions for the min-heap of requests.
- **`src/heap/heap_ops.c`** — Insertion and removal operations on the heap.
- **`src/heap/heap_sift.c`** — Reordering of the nodes in the heap array and swapping of positions.
- **`src/heap/cmp.c`** — Deterministic comparators for the FIFO and EDF schedulers with tie-breaking by ID.

#### 🧵 Coder Threads and Logs ( src/threads/ )

- **`src/threads/log.c`** — Unified, mutex-protected output function to guarantee that state change messages come out serialized without interleaving of lines.
- **`src/threads/routine.c`** — Life cycle of the coder thread, running the *compile -> debug -> refactor* phases and the start barrier to synchronize the beginning.
- **`src/threads/monitor.c`** — Independent monitoring thread responsible for checking whether some coder has *burned out* or whether all of them have reached the required number of compiles.

#### 🔒 Synchronization ( src/sync/ )

- **`src/sync/dongle.c`** — Access management and arbitration of the USB dongles with mutexes and condition variables.
- **`src/sync/dongle_ops.c`** — Acquisition and release of a coder's pair of dongles, always in increasing order of `id`.
- **`src/sync/cleanup.c`** — Destruction of the mutexes/cond vars and complete release of the allocated memory, including the handling of partial failures.

---

### 🚧 Blocking cases handled

| Problem | How it was handled |
| --- | --- |
| **Deadlock** (Coffman's circular wait) | The dongles are always acquired in increasing order of `id`, never in left/right order. With no wait cycle, there is no deadlock. |
| **Hold and wait** | The coder registers **both** requests before waiting on either of them, so the arbitration decides the order instead of each coder holding one dongle and blocking their neighbor. |
| **Starvation** | Each dongle has a priority queue (min-heap) with a `fifo` or `edf` policy, so nobody cuts ahead of whoever was already waiting. A 10 ms delay on the start of the even coders keeps the first round from turning into a single file line. |
| **Cooldown** | On release, the dongle records `free_at_ms = now + cooldown`. Whoever waits uses `pthread_cond_timedwait` until that instant, instead of polling the clock in a loop. |
| **Burnout** | A monitor thread sweeps the coders every 1 ms comparing `now - last_compile_start` against the `time_to_burnout`, well within the required 10 ms tolerance. |
| **Interleaved log** | Every message comes out of a single function, under the `log_mutex`. No line mixes with another, and nothing is printed after the end of the simulation, except `burned out` itself. |
| **Lost wakeup** | Every `pthread_cond_broadcast` happens with the dongle's mutex locked, including the monitor's one when it declares the burnout. That way no coder falls asleep right after a notification that should have woken them up. |
| **Spurious wakeup** | The wait is always inside a `while` that re-evaluates the predicate, never an `if`. |
| **`n == 1` case** | With a single dongle the second one never exists, so the coder waits passively on a condition variable until the monitor declares the burnout, without busy waiting and without hanging the program. |
| **Shutdown** | The `simulation_over` flag is checked inside the waits and the sleeps, so the simulation stops at the instant of the burnout instead of waiting for the end of the times already started. |

---

### 🔗 Thread synchronization mechanisms

- **`pthread_mutex_t`** — there is one mutex per shared piece of data, never a general mutex: four in the `t_table` (`stop_lock` for the stop flag, `log_mutex` for the output, `ready_lock` for the start and `seq_lock` for the arrival counter), one per coder (protecting `last_compile_start` and `compiles_done`) and one per dongle (protecting the owner, the cooldown and the queue). Since each dongle has its own mutex, coders on opposite sides of the table do not compete with each other.

- **`pthread_cond_t`** — there is one condition variable per dongle, where the coders wait passively instead of polling the clock in a loop. We use `pthread_cond_wait` when the dongle is busy and `pthread_cond_timedwait` when it is free but in cooldown, waking up at the exact instant of `free_at_ms`. The notification is always `broadcast` and never `signal`, because several coders may wait on the same dongle with different predicates, and waking only one of them would leave the right predicate unanswered.

- **Start event** — the `ready` flag, protected by the `ready_lock`, works as a start barrier: each thread waits on it before contending for any dongle. This guarantees that the burnout timer only starts after all the threads exist, which matters when creating 200 threads takes a few tens of milliseconds.

- **How race conditions are avoided** — no shared field is read or written outside its mutex, and every access goes through an accessor function (`sim_is_over`, `get_compiles_done`, `next_seq`, among others). Whoever locks is always whoever touches the data directly, so the caller never locks again — locking a non-recursive mutex twice would hang the thread itself. The wait is always inside a `while` that re-evaluates the predicate, never an `if`.

- **Coder ↔ monitor communication** — the two sides do not exchange messages, they only share protected state. The coder writes `last_compile_start` under its own mutex when it starts compiling; the monitor reads that same field under the same mutex on every sweep. On detecting the burnout, the monitor writes `simulation_over` under the `stop_lock` and broadcasts on all the dongles, each one with its mutex locked, so that no coder keeps sleeping. The coders, in turn, check that flag inside the waits and the sleeps, and finish on their own.

---

### 🧮 Scheduling policy

**FIFO**: sorts by increasing `seq` (sequence by order of arrival). Since `seq` is unique and monotonic, there is never a tie — the policy is deterministic for free.

**EDF** (*Earliest Deadline First*): sorts by increasing `deadline`. Here a tie is possible, because two coders may have started compiling in the same millisecond. For the policy to be *fully deterministic*, the tie-breaking follows three criteria:

1. Lowest `deadline`
2. In case of a tie, lowest `seq` — whoever asked first
3. In case of another tie, lowest `coder_id`

A coder's `deadline` changes on every compile. It is computed at request time (`last_compile_start + time_to_burnout`), so the request enters the queue already with the right value and does not change while it waits.

---

## 🚀 Instructions

### 🔨 Compilation

```bash
make
```

---

### ▶️ Execution

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

- **`number_of_coders`**
    - Number of people/coders who program and also the number of dongles
    - Of type `int` >= 1

- **`time_to_burnout`**
    - Maximum time a coder can go without **starting** to compile
    - Counted from the start of their last compile, or from the start of the simulation. If that time runs out, the coder burns out and the simulation ends
    - Of type `int` (in milliseconds) >= 1

- **`time_to_compile`**
    - Time a coder takes to compile
    - During that time, they must hold two dongles
    - Of type `int` (in milliseconds) >= 1

- **`time_to_debug`**
    - Time a coder takes to debug
    - Of type `int` (in milliseconds) >= 1

- **`time_to_refactor`**
    - Time a coder takes to refactor
    - Of type `int` (in milliseconds) >= 1

- **`number_of_compiles_required`**
    - Number of cycles each coder must complete
    - Of type `int` >= 1

- **`dongle_cooldown`**
    - Time a dongle stays unavailable, to cool down, after being released by a coder
    - Of type `int` (in milliseconds) >= 0

- **`scheduler`**
    - Arbitration policy used by each dongle to decide who gets it when more than one person requests it
    - Of type:
        - `fifo` (*First In, First Out*): the dongle is granted to the coder who requested it first
        - `edf` (*Earliest Deadline First*): the dongle is granted to the coder who is closest to burnout (deadline = last_compile_start + time_to_burnout)

> ⚠️ Any invalid input — a number of arguments other than 8, a negative value, a non-integer value or a scheduler other than `fifo` and `edf` — makes the program write `Error` to the error output and exit with code 1.

---

### 🧪 Examples

**Level 1:**

```bash
./codexion 5 800 200 200 100 5 0 fifo
./codexion 5 800 200 200 100 5 0 fifo | grep -c "comp"
```
> Passes: nobody burns out and the 5 coders complete the 5 compiles.

```bash
./codexion 2 400 100 100 100 10 0 edf
```
> Passes: the 2 coders alternate and complete the 10 compiles.

**Level 2:**

```bash
./codexion 5 800 200 200 100 7 60 fifo
```
> Passes: the 60 ms cooldown is respected and there is still slack in the deadline.

```bash
./codexion 200 800 200 200 100 5 0 edf
```
> Passes: 200 threads without deadlock and without interleaving of lines in the log.

**Level 3:**

```bash
./codexion 1 800 200 200 100 5 0 fifo
```
> Does not pass: with 1 dongle the coder waits for the second one forever and burns out in ~800 ms.

```bash
./codexion 4 310 200 100 10 5 0 edf
```
> Does not pass: the 310 ms cycle leaves no margin in the deadline and someone burns out in ~310 ms.

```bash
./codexion 5 800 200 200 100 5 300 fifo
```
> Does not pass: the 500 ms cycle plus 300 ms of cooldown overruns the 800 ms deadline.

**Check the difference:**

```bash
./codexion 15 350 200 200 100 5 0 fifo > fifo.txt
./codexion 15 350 200 200 100 5 0 edf > edf.txt
```

---

### 🧯 Check for memory leaks

```bash
valgrind --leak-check=full <execution>
valgrind --tool=helgrind <execution>
```

---

## 📚 Resources

### 🔖 Documentation and useful links

- [Threads na linguagem C](https://dev.to/pliniohr/threads-na-linguagem-c-598k)
- [Programação de Threads POSIX](https://hpc-tutorials.llnl.gov/posix/#note-this-tutorial-is-no-longer-supported-it-remains-for-archival-purposes)
- [Programa C para implementar o Binary Heap](https://www.geeksforgeeks.org/c/c-program-to-implement-binary-heap/)
- [Implement Heap in C](https://ssojet.com/data-structures/implement-heap-in-c#heap-data-structure-fundamentals-in-c)

**Books, articles and texts**

- The Linux Programming Interface, Kerrisk
- Operating Systems: Three Easy Pieces (OSTEP), Remzi H. Arpaci-Dusseau and Andrea C. Arpaci-Dusseau
- Original text of the Dining Philosophers Problem, Hierarchical ordering of sequential processes — Edsger W. Dijkstra (1971)
- System Deadlocks — E. G. Coffman Jr. (1971)

---

### 🤖 AI usage

The AI agent Sonnet, from Claude, was used to help with the structuring of the project (folders and subfolders, as well as their correct naming). Help pointing out which unit tests could be made. Translation of all the variables, functions and comments into English. As well as the translation of this README.

---

<div align="center">

### ✨ Note

*This project was created as part of the 42 curriculum by [gabde-so](https://profile-v3.intra.42.fr/users/gabde-so)*

![42](https://img.shields.io/badge/42-Codexion-000000?style=for-the-badge&logo=42&logoColor=white)

</div>
