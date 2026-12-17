#include "common.h"

void *cook_thread(void *arg) {
    (void)arg;
    while (1) {
        Order o;
        int have = 0;

        pthread_mutex_lock(&order_mutex);
        if (order_count > 0) {
            o = order_queue[0];
            for (int i = 0; i < order_count - 1; i++)
                order_queue[i] = order_queue[i + 1];
            order_count--;
            have = 1;
        }
        pthread_mutex_unlock(&order_mutex);

        if (have) {
            /* cook outside the lock so other cooks and the manager are not blocked */
            for (int i = 0; i < o.item_count; i++)
                sleep(1);

            pthread_mutex_lock(&order_mutex);
            if (ready_count < MAX_ORDERS)
                ready_queue[ready_count++] = o;
            pthread_mutex_unlock(&order_mutex);
        }
        sleep(1);
    }
    return NULL;
}

void *waiter_thread(void *arg) {
    (void)arg;
    while (1) {
        pthread_mutex_lock(&order_mutex);
        if (ready_count > 0) {
            Order o = ready_queue[0];
            o.delivered_at = time(NULL);

            for (int i = 0; i < ready_count - 1; i++)
                ready_queue[i] = ready_queue[i + 1];
            ready_count--;

            pthread_mutex_lock(&file_mutex);
            Regular_Waiter_Sales += o.total_bill;
            FILE *fp = fopen("waiter_sales.txt", "a");
            if (fp) fprintf(fp, "Order %d: %d\n", o.order_id, o.total_bill);
            if (fp) fclose(fp);
            pthread_mutex_unlock(&file_mutex);

            printf("Order %d delivered\n", o.order_id);
        }
        pthread_mutex_unlock(&order_mutex);
        sleep(1);
    }
    return NULL;
}

