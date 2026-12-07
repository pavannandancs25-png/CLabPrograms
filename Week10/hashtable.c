#include <stdio.h>
#include <stdlib.h>

int hash_func(int key, int m) {
    return key % m;
}

void insert_key(int ht[], int m, int key, int *count) {
    if (*count == m) {
        printf("Overflow %d\n", key);
        return;
    }

    int index = hash_func(key, m);

    while (ht[index] != -1) {
        index = (index + 1) % m;
    }

    ht[index] = key;
    (*count)++;
    printf("Key %d stored at address %02d\n", key, index);
}

void display_table(int ht[], int m) {
    printf("\nHash Table:\n");
    for (int i = 0; i < m; i++) {
        if (ht[i] != -1) {
            printf("  %02d - %d\n", i, ht[i]);
        } else {
            printf("  %02d - [Empty]\n", i);
        }
    }
}

int main() {
    int m, key, choice, count = 0;

    printf("Hash table size m : ");
    if (scanf("%d", &m) != 1 || m <= 0 || m > 100) {
        printf("Invalid table size.\n");
        return 1;
    }

    int *ht = (int *)malloc(m * sizeof(int));
    if (ht == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < m; i++) {
        ht[i] = -1;
    }

    while (1) {
        printf("1.Insert\n");
        printf("2.Display\n");
        printf("3.Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter key: ");
                if (scanf("%d", &key) == 1) {
                    insert_key(ht, m, key, &count);
                } else {
                    printf("Invalid key\n");
                }
                break;

            case 2:
                display_table(ht, m);
                break;

            case 3:
                free(ht);
                printf("Exit\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    free(ht);
    return 0;
}
