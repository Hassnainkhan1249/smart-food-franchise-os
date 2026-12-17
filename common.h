#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

/* ---------- CONSTANTS ---------- */
#define MAX_MENU_ITEMS   20
#define MAX_ORDER_ITEMS  10
#define MAX_ORDERS       50
#define NAME_LEN         64

/* ---------- MENU ---------- */
typedef struct {
    int id;
    char name[NAME_LEN];
    int price;
    int prep_time;
} MenuItem;

/* ---------- ORDER ---------- */
typedef struct {
    int order_id;
    char customer_name[NAME_LEN];
    char phone[NAME_LEN];
    int item_ids[MAX_ORDER_ITEMS];
    int item_count;
    int total_bill;
    int remaining_dishes;
    time_t placed_at;
    time_t delivered_at;
} Order;

/* ---------- GLOBALS (DECLARATIONS ONLY) ---------- */
extern MenuItem menu[MAX_MENU_ITEMS];
extern int menu_count;

extern Order order_queue[MAX_ORDERS];
extern int order_count;

extern Order ready_queue[MAX_ORDERS];
extern int ready_count;

extern long Regular_Sales;
extern long Regular_Waiter_Sales;

extern pthread_mutex_t order_mutex;
extern pthread_mutex_t file_mutex;

/* ---------- FUNCTIONS ---------- */
int load_menu(const char *file);
void print_menu(void);

void *cook_thread(void *arg);
void *waiter_thread(void *arg);

#endif

