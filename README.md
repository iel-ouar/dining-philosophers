# Dining Philosophers

A C simulation of threads competing for shared resources. Each philosopher needs two forks to eat. Adjacent philosophers share a fork, so the order in which they take and release forks matters.

## Build and run

Use Make and a C compiler with POSIX threads on Linux.

```sh
make
./philo 5 800 200 200 2
```

| Argument | Meaning in this example |
| --- | --- |
| 5 | Five philosophers and five forks |
| 800 | Maximum time in milliseconds since the start of the last meal, or since the simulation began |
| 200 | Milliseconds spent eating |
| 200 | Milliseconds spent sleeping |
| 2 | Optional target number of meals per philosopher |

Without a meal target, the simulation continues until a philosopher dies or you stop the process. Event timing depends on thread scheduling.

## Synchronization

[Thread setup](create_threads.c) starts one thread per philosopher and a monitor. The [routine](philo_routine.c) checks whose turn it is before attempting a meal. Mutexes protect shared state, including the stop flag and printed events. The [monitor](monitor.c) checks the simulation as it runs.

Part of the 42 Network curriculum at 1337 Coding School.
