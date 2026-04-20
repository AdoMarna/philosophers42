# Philosophers

A simulation of the [Dining Philosophers Problem](https://en.wikipedia.org/wiki/Dining_philosophers_problem), implemented in C using POSIX threads and mutexes.

## Problem

N philosophers sit at a round table. Each philosopher alternates between thinking, eating, and sleeping. Two forks are placed between each pair of adjacent philosophers. A philosopher needs both adjacent forks to eat. If any philosopher goes without eating for too long, they die.

The challenge: coordinate fork access between concurrent threads without deadlock, livelock, or data races.

## Implementation

- One thread per philosopher, running concurrently
- One mutex per fork — a philosopher locks both adjacent mutexes before eating
- A dedicated monitoring thread checks continuously for starvation death
- Timestamps logged with `gettimeofday` for sub-millisecond precision
- All shared state protected: no global variables, no race conditions

## Key concepts demonstrated

- POSIX threads (`pthread_create`, `pthread_join`)
- Mutex synchronisation (`pthread_mutex_lock`, `pthread_mutex_unlock`)
- Prevention of deadlock through consistent lock ordering
- Precise timing with `gettimeofday` and busy-wait loops
- Clean resource teardown (mutex destroy, thread join)

## Build & run

```bash
make
./philo <nb_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [nb_meals]
```

```bash
# 5 philosophers, die after 800ms, eat for 200ms, sleep for 200ms
./philo 5 800 200 200

# Same, stops after each philosopher has eaten 7 times
./philo 5 800 200 200 7
```

## Project info

| | |
|---|---|
| Language | C (C99) |
| Compiler | gcc -Wall -Wextra -Werror -pthread |
| School | École 42 Paris |
