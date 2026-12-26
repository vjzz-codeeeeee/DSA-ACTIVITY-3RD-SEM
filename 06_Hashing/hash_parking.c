/* HASHING APPLICATION: Vehicle parking using linear probing */
#include <stdio.h>
#define SIZE 10
#define EMPTY 0
#define DELETED -1

int slot[SIZE];                        /* holds vehicle numbers */

int find(int no) {
    int i, p;
    for (i = 0; i < SIZE; i++) {
        p = (no % SIZE + i) % SIZE;
        if (slot[p] == no) return p;
        if (slot[p] == EMPTY) break;
    }
    return -1;
}

void park(int no) {
    int i, p;
    if (find(no) != -1) { printf("Already parked\n"); return; }
    for (i = 0; i < SIZE; i++) {
        p = (no % SIZE + i) % SIZE;
        if (slot[p] == EMPTY || slot[p] == DELETED) {
            slot[p] = no;
            printf("Parked in slot %d\n", p);
            return;
        }
    }
    printf("Parking full\n");
}

int main(void) {
    int choice, no, p;
    while (1) {
        printf("\n1.Park  2.Find  3.Leave  4.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1 || choice == 4) break;
        if (choice < 1 || choice > 3) { printf("Invalid choice\n"); continue; }
        printf("Vehicle number: ");
        if (scanf("%d", &no) != 1) break;
        if (no <= 0) { printf("Invalid number\n"); continue; }
        if (choice == 1) {
            park(no);
        } else {
            p = find(no);
            if (p == -1) printf("Vehicle not found\n");
            else if (choice == 2) printf("Vehicle is in slot %d\n", p);
            else { slot[p] = DELETED; printf("Slot %d is now free\n", p); }
        }
    }
    return 0;
}
