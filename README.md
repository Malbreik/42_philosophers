# 42_philosophers
🍝 Philosophers – A concurrency simulation in C of the classic Dining Philosophers problem, developed at 42. 🔁 Focused on threads, mutexes, and avoiding deadlocks while managing shared resources efficiently.
# 🍝 Philosophers - The Dining Philosophers Problem
> 🎯 **Solve the classic concurrency problem** using threads and mutexes!
> 
## 📖 What is Philosophers?

**Philosophers** is a 42 School project based on the famous **Dining Philosophers Problem** by Edsger Dijkstra. You simulate philosophers sitting at a round table who:

- 🤔 **Think** - Ponder the meaning of life
- 🍴 **Eat** - Need TWO forks to eat spaghetti
- 😴 **Sleep** - Rest after eating
- 💀 **Die** - If they don't eat in time!

This teaches you:
- 🧵 **Threads** - Parallel execution
- 🔒 **Mutexes** - Prevent race conditions
- ⏱️ **Timing** - Precise time management
- 🔄 **Synchronization** - Coordinate multiple processes

---

## 🎯 The Problem

```
         🍴
    🧑         🧑
   🍴   🍝    🍴
    🧑         🧑
         🍴
```

- **N philosophers** sit at a round table
- **N forks** are placed between them
- Each philosopher needs **2 forks** to eat
- Philosophers can only use forks **adjacent** to them
- Challenge: **No one should starve!**

---

## 🔄 Philosopher Lifecycle

```
     ┌─────────────────────────────────────┐
     │                                     │
     ▼                                     │
┌─────────┐    ┌─────────┐    ┌─────────┐  │
│ THINKING │───▶│ EATING  │───▶│ SLEEPING│──┘
└─────────┘    └─────────┘    └─────────┘
     │              ▲
     │              │
     │      (needs 2 forks)
     │
     ▼
┌─────────┐
│  DEAD   │  ← If time_to_die exceeded without eating
└─────────┘
```

---

## 📁 Project Structure

```
philosophers/
├── 📄 philo.h       # Header with structs & prototypes
├── 📄 main.c        # Entry point
├── 📄 parse.c       # Argument parsing
├── 📄 parse2.c      # More parsing utilities
├── 📄 init.c        # Initialize data structures
├── 📄 init2.c       # Initialize philosophers
├── 📄 threads.c     # Thread creation & management
├── 📄 monitor.c     # Death detection thread
├── 📄 actions.c     # Think, eat, sleep functions
├── 📄 actions2.c    # More action functions
├── 📄 utils.c       # Time & print utilities
├── 📄 utils2.c      # More utilities
├── 📄 cleanup.c     # Free resources
└── 📄 Makefile
```

---

## 🛠️ Compilation

```bash
# Build
make

# Clean object files
make clean

# Full clean
make fclean

# Rebuild
make re
```

---

## 🚀 Usage

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [num_meals]
```

| Argument | Description |
|----------|-------------|
| `number_of_philosophers` | Number of philosophers (and forks) |
| `time_to_die` | Time (ms) until death if no eating |
| `time_to_eat` | Time (ms) to eat |
| `time_to_sleep` | Time (ms) to sleep |
| `[num_meals]` | (Optional) Stop after each eats this many times |

### Examples

```bash
# 5 philosophers, die at 800ms, eat for 200ms, sleep for 200ms
./philo 5 800 200 200

# Same but stop after each eats 7 times
./philo 5 800 200 200 7

# One philosopher (will die - can't eat with 1 fork)
./philo 1 800 200 200

# Test death detection
./philo 4 310 200 100
```

---

## 📊 Output Format

```
timestamp_in_ms X has taken a fork
timestamp_in_ms X has taken a fork
timestamp_in_ms X is eating
timestamp_in_ms X is sleeping
timestamp_in_ms X is thinking
timestamp_in_ms X died
```

**Example output:**
```
0 1 is thinking
0 2 has taken a fork
0 2 has taken a fork
0 2 is eating
0 4 has taken a fork
0 4 has taken a fork
0 4 is eating
200 2 is sleeping
200 4 is sleeping
200 1 has taken a fork
...
```

---

## 🔑 Key Concepts

### 1. Threads
Each philosopher runs in their own thread:
```c
pthread_t thread;
pthread_create(&thread, NULL, philosopher_routine, &philo);
pthread_join(thread, NULL);  // Wait for thread to finish
```

### 2. Mutexes (Forks)
Forks are protected by mutexes to prevent two philosophers grabbing the same fork:
```c
pthread_mutex_t fork;
pthread_mutex_init(&fork, NULL);   // Initialize
pthread_mutex_lock(&fork);          // Pick up fork
pthread_mutex_unlock(&fork);        // Put down fork
pthread_mutex_destroy(&fork);       // Cleanup
```

### 3. Time Management
```c
// Get current time in milliseconds
long long get_time(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

// Precise sleep
void precise_sleep(long long ms)
{
    long long start = get_time();
    while (get_time() - start < ms)
        usleep(100);  // Check every 0.1ms
}
```

---

## 🧠 The Data Structures

```c
typedef struct s_philo
{
    int             id;             // Philosopher number (1 to N)
    int             meals_eaten;    // How many times eaten
    long long       last_meal_time; // When they last ate
    pthread_mutex_t *left_fork;     // Pointer to left fork
    pthread_mutex_t *right_fork;    // Pointer to right fork
    struct s_data   *data;          // Shared data pointer
}   t_philo;

typedef struct s_data
{
    int             number_of_philosophers;
    int             time_to_die;
    int             time_to_eat;
    int             time_to_sleep;
    int             num_meals;      // Optional meal limit
    long long       start_time;     // Simulation start
    int             stop;           // Stop flag
    t_philo         *philos;        // Array of philosophers
    pthread_mutex_t *forks;         // Array of fork mutexes
    pthread_mutex_t print_mtx;      // Protect print output
}   t_data;
```

---

## ⚔️ Avoiding Deadlock

**Deadlock**: Everyone holds one fork and waits forever for another.

```
❌ DEADLOCK SCENARIO:
Philo 1 holds fork 1, waits for fork 2
Philo 2 holds fork 2, waits for fork 3
Philo 3 holds fork 3, waits for fork 4
Philo 4 holds fork 4, waits for fork 1
→ Everyone waits forever!
```

**Solutions:**

### 1. Odd/Even Strategy
- Odd philosophers pick up left fork first
- Even philosophers pick up right fork first
```c
if (philo->id % 2 == 0)
{
    pick_up(right_fork);
    pick_up(left_fork);
}
else
{
    pick_up(left_fork);
    pick_up(right_fork);
}
```

### 2. Resource Ordering
- Always pick up lower-numbered fork first
```c
if (left_fork_id < right_fork_id)
{
    pick_up(left_fork);
    pick_up(right_fork);
}
else
{
    pick_up(right_fork);
    pick_up(left_fork);
}
```

---

## 🖥️ The Monitor Thread

A separate thread constantly checks if anyone died:

```c
void *monitor_routine(void *arg)
{
    while (1)
    {
        for (int i = 0; i < num_philos; i++)
        {
            if (get_time() - philo[i].last_meal > time_to_die)
            {
                print_status(&philo[i], "died");
                stop_simulation();
                return (NULL);
            }
        }
        usleep(1000);  // Check every 1ms
    }
}
```

---

## ⚠️ Race Conditions to Avoid

### 1. Protect `last_meal_time`
```c
// ❌ WRONG - Race condition!
if (get_time() - philo->last_meal_time > time_to_die)

// ✅ CORRECT - Use mutex
pthread_mutex_lock(&philo->mtx);
long long last_meal = philo->last_meal_time;
pthread_mutex_unlock(&philo->mtx);
if (get_time() - last_meal > time_to_die)
```

### 2. Protect Print Output
```c
// ❌ WRONG - Messages can interleave
printf("%lld %d is eating\n", timestamp, id);

// ✅ CORRECT - Mutex around print
pthread_mutex_lock(&print_mtx);
printf("%lld %d is eating\n", timestamp, id);
pthread_mutex_unlock(&print_mtx);
```

---

## ✅ Testing Checklist

### Basic Tests
- [ ] `./philo 1 800 200 200` - Should die (can't eat with 1 fork)
- [ ] `./philo 5 800 200 200` - No one should die
- [ ] `./philo 5 800 200 200 7` - Stops after 7 meals each
- [ ] `./philo 4 410 200 200` - No one should die
- [ ] `./philo 4 310 200 100` - Someone should die

### Edge Cases
- [ ] `./philo 2 800 200 200` - 2 philosophers
- [ ] `./philo 200 800 200 200` - Many philosophers
- [ ] Invalid args: `./philo -5 800 200 200`
- [ ] Invalid args: `./philo 5 800 200`

### Death Timing
A philosopher should die:
- At most 10ms after their `time_to_die`
- Not before their `time_to_die`

---

## 🔍 Debugging Tips

```bash
# Check for data races
valgrind --tool=helgrind ./philo 5 800 200 200

# Check for memory leaks
valgrind --leak-check=full ./philo 5 800 200 200 7

# Add debug prints (remember mutex!)
printf("DEBUG: Philo %d last ate at %lld\n", id, last_meal);
```

---

## 📚 Useful Resources

- 📖 `man pthread_create` - Create threads
- 📖 `man pthread_mutex_init` - Initialize mutex
- 📖 `man gettimeofday` - Get precise time
- 📖 `man usleep` - Sleep in microseconds
- 🎥 [Dining Philosophers Problem (YouTube)](https://www.youtube.com/results?search_query=dining+philosophers+problem)

---

## 🎓 What You'll Learn

1. 🧵 **Multithreading** - Running code in parallel
2. 🔒 **Mutex locks** - Preventing race conditions
3. 💀 **Deadlock prevention** - Resource ordering strategies
4. ⏱️ **Precise timing** - Millisecond accuracy
5. 🔄 **Thread synchronization** - Coordinating parallel processes

---

## 👤 Author

**malbreik** - 42 Student

---

## ⭐ Pro Tips

1. 🚫 **No busy waiting** - Use `usleep()` not empty loops
2. ⏱️ **Precise timing** - Check time frequently, not just after sleep
3. 🔒 **Lock order** - Always acquire mutexes in same order
4. 🐛 **Debug prints** - But protect them with mutex!
5. 💀 **Death check** - Monitor thread should check frequently (≤10ms)
6. 🍴 **One philosopher** - Special case, will always die!
7. 🧪 **Test extensively** - Timing issues are subtle

---

*Made with ❤️ at 42 School*
