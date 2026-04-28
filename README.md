_This project has been created as part of the 42 curriculum by qdecross._

# Codexion: Master the Race for Resources

## Description

Codexion is an advanced concurrency and resource-sharing simulation written in C, inspired by the classic Dining Philosophers problem but with a modern twist. In this simulation, several coders work in a shared space and must repeatedly alternate between three states: compiling, debugging, and refactoring.

To compile their quantum code, a coder must simultaneously hold two shared USB dongles (the one on their left and the one on their right). The challenge lies in orchestrating this limited hardware access using POSIX threads, mutexes, and condition variables, ensuring that no coder burns out from waiting too long. Furthermore, the simulation implements complex arbitration policies (FIFO or Earliest Deadline First - EDF) to determine who gets access to the dongles in a high-contention environment.

## Instructions

### Compilation

The project includes a `Makefile` at the root directory. To compile the source files and generate the executable, simply run:

```
make
```

This will compile the project using `cc` with the flags `-Wall -Wextra -Werror -pthread`.

### Execution

Run the program with the following 8 mandatory arguments:

```
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

**Arguments breakdown:**

-   `number_of_coders`: Number of threads (and dongles).
    
-   `time_to_burnout`: Time (in ms) a coder can survive without starting a new compilation.
    
-   `time_to_compile`: Time (in ms) spent compiling (holding 2 dongles).
    
-   `time_to_debug`: Time (in ms) spent debugging (holding 0 dongles).
    
-   `time_to_refactor`: Time (in ms) spent refactoring (holding 0 dongles).
    
-   `number_of_compiles_required`: Target number of compilations for the simulation to end peacefully.
    
-   `dongle_cooldown`: Time (in ms) a dongle must remain untouched after being released.
    
-   `scheduler`: Arbitration policy for the wait queue (`fifo` or `edf`).
    

**Example:**

```
./codexion 4 425 200 100 100 5 10 edf
```

## Resources

-   **Multithreading in C:** [POSIX Threads Programming (Lawrence Livermore National Laboratory)](https://hpc-tutorials.llnl.gov/posix/)
    
-   **Concurrency concepts:** [Coffman's conditions for Deadlock](https://www.google.com/search?q=https://en.wikipedia.org/wiki/Deadlock%23Necessary_conditions)
    
-   **Scheduling Algorithms:** Understanding [FIFO](https://en.wikipedia.org/wiki/FIFO_(computing_and_electronics)) and [Earliest Deadline First (EDF)](https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling).
    

**AI Usage:** Artificial Intelligence (Large Language Models) was used as a pedagogical assistant during this project to help clarify complex concurrency concepts and review C code to ensure strict adherence to the 42 Norm limits (e.g., extracting logic to keep functions under 25 lines). AI was not used to blindly generate the core architecture, but rather as a sounding board to validate algorithmic choices and debug edge cases (like ThreadSanitizer warnings).

## Blocking cases handled

Our simulation anticipates and manages several critical concurrency issues to maintain system stability:

-   **Deadlock prevention & Coffman's conditions:** Deadlocks typically occur when Coffman's four conditions are met (Mutual Exclusion, Hold and Wait, No Preemption, Circular Wait). We break the **Circular Wait** condition using an asymmetric acquisition strategy based on parity. Odd-numbered coders take their left dongle first, then the right. Even-numbered coders take their right dongle first, then the left. Additionally, a slight start delay (`usleep(1000)`) is applied to even coders to prevent an initialization bottleneck.
    
-   **Starvation prevention:** By implementing strict `fifo` and `edf` (Earliest Deadline First) priority queues for the dongles, we ensure that coders are granted access based on absolute fairness or imminent burnout, preventing aggressive threads from monopolizing resources. A tie-breaker logic is implemented for EDF to guarantee determinism.
    
-   **Cooldown handling:** Instead of making threads blindly sleep, each dongle holds an `available_after` timestamp. Coders requesting a dongle check this timestamp within their waiting loop, only proceeding when `get_time_in_ms() > available_after`.
    
-   **Precise burnout detection:** A dedicated monitor thread runs independently, actively polling the status of all coders. By executing a tiny `usleep(500)` in its loop, the monitor frees the CPU to prevent OS starvation while retaining a sub-millisecond precision to detect and log a burnout strictly within the required 10ms window.
    
-   **Log serialization:** The standard output is protected by a global `lock_print` mutex. This guarantees that messages like `timestamp_in_ms X has taken a dongle` are printed atomically and never interleave, even with hundreds of active threads.
    

## Thread synchronization mechanisms

The project heavily relies on POSIX thread primitives to safely orchestrate the shared environment:

-   **`pthread_mutex_t`:** * `dongle->lock`: Protects the state of each USB dongle (`is_available`, priority queue modification, cooldown timestamp).
    
    -   `time_lock`: Exists for each coder to protect their `last_compile_time` and `nb_compilations` from data races when the monitor reads them while the coder writes to them.
        
    -   `death_lock`: A global lock protecting the `is_dead` boolean, ensuring thread-safe communication between the monitor and the coders.
        
-   **`pthread_cond_t`:**
    
    -   `dongle->cond`: Used to manage the wait queues efficiently. When a coder cannot acquire a dongle (because it's taken, cooling down, or it's not their turn in the queue), they call `pthread_cond_wait`. This safely puts the thread to sleep without burning CPU cycles.
        
    -   When a coder finishes compiling and releases a dongle, they call `pthread_cond_broadcast` to wake up all sleeping coders, who then check if they are the next in line to proceed.
        

**Preventing Race Conditions & Thread-Safe Communication:** No variable accessed by multiple threads is left unprotected. For example, to check if the simulation should stop, coders do not read the raw global memory. Instead, they call a `check_death()` function which locks the `death_lock`, copies the boolean state, unlocks the mutex, and returns the value. The Monitor thread acts as the ultimate authority: it locks a coder's `time_lock`, verifies if `get_time_in_ms() - last_compile_time >= time_to_burnout`, and if true, locks `death_lock` to flag the end of the simulation, broadcasting to all condition variables to ensure no coder remains stuck waiting for a dongle indefinitely.