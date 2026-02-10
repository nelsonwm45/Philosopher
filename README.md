# Philosopher

The Dining Philosophers problem solution in C using threads and mutexes. This project explores concurrent programming issues like deadlock and race conditions.

## Learning Objectives

-   **Threads**: Creating and managing threads with `pthread_create` and `pthread_join`.
-   **Synchronization**: Using mutexes (`pthread_mutex_lock`, `pthread_mutex_unlock`) to prevent data races.
-   **Concurrency**: Handling shared resources (forks) among multiple threads (philosophers).

## Scope

### Mandatory Part

-   **Philosophers**: Each philosopher is a thread.
-   **Forks**: Each fork is a mutex. There is one fork between each pair of philosophers.
-   **Simulation Rules**:
    -   Philosophers alternate between eating, sleeping, and thinking.
    -   A philosopher needs two forks to eat.
    -   The simulation stops if a philosopher dies of starvation.
-   **Arguments**: `number_of_philosophers` `time_to_die` `time_to_eat` `time_to_sleep` `[number_of_times_each_philosopher_must_eat]`

## Getting Started

### Prerequisites

-   `gcc` compiler
-   `make`

### Installation & Usage

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/nelsonwm45/Philosopher.git
    cd Philosopher
    ```

2.  **Build the project:**
    ```bash
    make
    ```
    This creates the `philo` executable.

3.  **Run the Simulation:**
    ```bash
    ./philo [number_of_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [number_of_times_each_philosopher_must_eat]
    ```

    **Examples:**

    -   **Infinite simulation (until death):**
        ```bash
        ./philo 5 800 200 200
        ```
        5 philosophers, 800ms to die, 200ms to eat, 200ms to sleep.

    -   **Simulation stops after eating 7 times:**
        ```bash
        ./philo 5 800 200 200 7
        ```
        Each philosopher must eat at least 7 times.