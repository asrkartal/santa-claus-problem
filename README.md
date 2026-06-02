# Santa Claus Problem - Implementation in C

An elegant implementation of the classic **Santa Claus synchronization problem** in C, using POSIX threads (`pthread`) and semaphores (`semaphore.h`).

Created as a course project for **CMPE 312 - Operating Systems Project** by **Asrin Kartal Kayali**.

---

## 🎄 Problem Description

Santa Claus sleeps in his shop at the North Pole and can only be awakened by either:
1. **All nine reindeer** returning from their vacation.
2. **Three elves** needing help with toy design.

### ⚡ Priority & Synchronization Rules
- **Reindeer have priority** over elves: If both all reindeer have arrived and a group of 3 elves is waiting, Santa must harness the reindeer, deliver the toys, and only after returning can he help the elves.
- **Turnstile Limit for Elves**: To prevent too many elves from waking Santa up or waiting endlessly, a gate limits the queue to at most **3 elves** at his door at one time. A 4th elf must wait outside the gate until Santa finishes helping the current group.

---

## 🛠️ Synchronization Primitives Used

- **`mutex`**: Protects shared state counters (`reindeer_count`, `elf_count`, etc.) to prevent race conditions.
- **`santaSem`** (init `0`): Used to wake Santa Claus. Posted by either the 9th reindeer or the 3rd elf.
- **`reindeerSem`** (init `0`): Reindeer wait on this semaphore until Santa finishes preparing the sleigh and harnesses them.
- **`elfSem`** (init `0`): Elves wait on this semaphore until Santa invites them into his office and helps them.
- **`elfDoorMutex`** (init `3`): A semaphore acting as a gate limiting the group size of elves. Only 3 elves can pass through to stand at Santa's door.

---

## 🚀 How to Run the Simulation

### Prerequisites
You need a C compiler (`gcc` or `clang`) with standard POSIX threads support (Linux, macOS, or WSL/MinGW on Windows).

### Compilation
Simply compile the code using the provided `Makefile`:

```bash
make
```

Or compile manually using:

```bash
gcc -Wall -Wextra -pthread -std=c99 code.c -o santa_claus_simulation
```

### Execution
Run the compiled simulation binary:

```bash
./santa_claus_simulation
```

### Cleanup
To clean up compiled binaries:

```bash
make clean
```

---

## 📊 Sample Output Screenshot / Flow

```text
============================================
  Santa Claus Problem - Simulation
  Reindeer: 9 | Elves: 10 | Rounds: 5
============================================

>> Santa: Sleeping...
  [Elf 1] Needs help. (At door: 1/3)
  [Elf 2] Needs help. (At door: 2/3)
  [Reindeer 1] Returned. (Total: 1/9)
  [Elf 3] Needs help. (At door: 3/3)
>> Santa: Helping 3 elves...
  [Elf 1] Got help, back to work.
  [Elf 2] Got help, back to work.
  [Elf 3] Got help, back to work.
>> Santa: Done helping elves. (Round 1/5)
...
```

---

## 📝 License
This project was implemented for educational purposes. Feel free to use and adapt!
