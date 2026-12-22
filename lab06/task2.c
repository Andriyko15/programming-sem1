#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t capacity = 3;
    size_t count = 0;

    int *arr = (int *)malloc(capacity * sizeof(int));
    if (arr == NULL) {
        printf("Krytychna pomylka: ne vystachaie pamiati RAM.\n");
        return 1;
    }

    printf("Vvodte cili chysla (dlia zupynky vvedit chyslo, kratne 10):\n");

    while (1) {
        int value;
        printf("> ");
        if (scanf("%d", &value) != 1) {
            printf("Pomylka vvedennia.\n");
            free(arr);
            arr = NULL;
            return 1;
        }

        if (value % 10 == 0) {
            printf("Zupynka: vvedeno chyslo %d, shcho dilitsia na 10.\n", value);
            break;
        }

        if (count == capacity) {
            size_t new_capacity = capacity * 2;
            int *temp = (int *)realloc(arr, new_capacity * sizeof(int));
            if (temp == NULL) {
                printf("Krytychna pomylka: ne vdalosia rozshyryty bufer.\n");
                free(arr);
                arr = NULL;
                return 1;
            }
            arr = temp;
            capacity = new_capacity;
            printf("[Bufer rozshyreno: nova mistkist = %zu]\n", capacity);
        }

        arr[count] = value;
        count++;
    }

    printf("\nZibrano elementiv: %zu (mistkist: %zu)\n", count, capacity);
    if (count > 0) {
        printf("Nakopycheni dani: ");
        for (size_t i = 0; i < count; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    }

    free(arr);
    arr = NULL;

    return 0;
}