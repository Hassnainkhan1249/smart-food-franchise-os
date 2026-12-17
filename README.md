# Smart Food Franchise — Multithreaded Order System in C

An Operating Systems lab project that simulates a fast-food franchise with **POSIX threads**.
A manager thread takes orders from the console, **cook threads** prepare them and **waiter threads**
deliver them, all sharing queues protected by **mutexes**.

## What it demonstrates

| OS concept | Where it appears |
|---|---|
| Thread creation (`pthread_create`) | 2 cooks + 2 waiters started in `manager.c` |
| Producer–consumer queues | `order_queue` (manager → cooks) and `ready_queue` (cooks → waiters) |
| Mutual exclusion | `order_mutex` guards both queues, `file_mutex` guards the sales logs |
| Critical-section design | Cooks copy an order out and release the lock *before* cooking, so other threads are not blocked |
| File I/O under concurrency | Sales are appended to `sales.txt` and `waiter_sales.txt` |

## Project structure

```
├── common.h     Shared structs (MenuItem, Order), globals and function prototypes
├── manager.c    main(): loads the menu, starts threads, console menu for orders and reports
├── worker.c     cook_thread() and waiter_thread()
├── customer.c   Placeholder (customer flow lives in manager.c)
├── gui.c        Optional ncurses front-end mock-up (not part of the default build)
├── menu.txt     Menu data: id,name,price,prep_time
└── Makefile
```

## Build and run (Linux / macOS)

```bash
make
./smartfood
```

Menu options: `1` view menu, `2` add an order, `3` sales report, `4` exit.

Optional ncurses UI:

```bash
cc gui.c -o gui -lncurses && ./gui
```

## Example

```
1.View Menu
2.Add Order
3.Report
4.Exit
Choice: 2
Customer Name: Ali
Phone: 0300xxxxxxx
Number of items: 2
Item ID: 1
Item ID: 3
Order placed. Bill = 700
...
Order 1 delivered
```

## Notes

- Built for the Operating Systems Lab, BS Computer Engineering, Bahria University Islamabad.
- Input is validated (name length, item count, queue capacity) to avoid buffer overflows.
