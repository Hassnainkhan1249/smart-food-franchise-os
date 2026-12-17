#include "common.h"

MenuItem menu[MAX_MENU_ITEMS];
int menu_count = 0;

Order order_queue[MAX_ORDERS];
int order_count = 0;

Order ready_queue[MAX_ORDERS];
int ready_count = 0;

long Regular_Sales = 0;
long Regular_Waiter_Sales = 0;

pthread_mutex_t order_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t file_mutex = PTHREAD_MUTEX_INITIALIZER;

/* ---------------- MENU ---------------- */
int load_menu(const char *file) {
    FILE *fp = fopen(file, "r");
    if (!fp) return 0;

    while (fscanf(fp, "%d,%63[^,],%d,%d\n",
                  &menu[menu_count].id,
                  menu[menu_count].name,
                  &menu[menu_count].price,
                  &menu[menu_count].prep_time) == 4) {
        menu_count++;
    }
    fclose(fp);
    return 1;
}

void print_menu(void) {
    printf("\n----- MENU -----\n");
    for (int i = 0; i < menu_count; i++) {
        printf("%d) %s - %d Rs (%ds)\n",
               menu[i].id, menu[i].name,
               menu[i].price, menu[i].prep_time);
    }
    printf("----------------\n");
}

/* ---------------- MAIN ---------------- */
int main() {
    if (!load_menu("menu.txt")) {
        printf("Menu load failed\n");
        return 1;
    }

    int cooks = 2, waiters = 2;
    pthread_t cook_t[cooks], waiter_t[waiters];

    for (int i = 0; i < cooks; i++)
        pthread_create(&cook_t[i], NULL, cook_thread, NULL);

    for (int i = 0; i < waiters; i++)
        pthread_create(&waiter_t[i], NULL, waiter_thread, NULL);

    int choice;
    while (1) {
        printf("\n1.View Menu\n2.Add Order\n3.Report\n4.Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            print_menu();
        }
        else if (choice == 2) {
            Order o;
            o.order_id = order_count + 1;
            printf("Customer Name: ");
            scanf("%63s", o.customer_name);
            printf("Phone: ");
            scanf("%63s", o.phone);

            printf("Number of items: ");
            scanf("%d", &o.item_count);
            if (o.item_count < 1 || o.item_count > MAX_ORDER_ITEMS) {
                printf("Item count must be 1-%d\n", MAX_ORDER_ITEMS);
                continue;
            }

            o.total_bill = 0;
            o.remaining_dishes = o.item_count;
            o.placed_at = time(NULL);

            for (int i = 0; i < o.item_count; i++) {
                printf("Item ID: ");
                scanf("%d", &o.item_ids[i]);
                for (int j = 0; j < menu_count; j++)
                    if (menu[j].id == o.item_ids[i])
                        o.total_bill += menu[j].price;
            }

            pthread_mutex_lock(&order_mutex);
            if (order_count >= MAX_ORDERS) {
                pthread_mutex_unlock(&order_mutex);
                printf("Order queue full, try again later\n");
                continue;
            }
            order_queue[order_count++] = o;
            pthread_mutex_unlock(&order_mutex);

            pthread_mutex_lock(&file_mutex);
            Regular_Sales += o.total_bill;
            FILE *fp = fopen("sales.txt", "a");
            fprintf(fp, "Order %d: %d\n", o.order_id, o.total_bill);
            fclose(fp);
            pthread_mutex_unlock(&file_mutex);

            printf("Order placed. Bill = %d\n", o.total_bill);
        }
        else if (choice == 3) {
            printf("\nRegular Sales: %ld\n", Regular_Sales);
            printf("Waiter Sales: %ld\n", Regular_Waiter_Sales);
        }
        else {
            break;
        }
    }

    return 0;
}

