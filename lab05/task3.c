#include <stdio.h>
#include <stddef.h>

int calculate_mean(const int *start_ptr, size_t n, double *out_mean) {
    if (start_ptr == NULL || out_mean == NULL || n == 0) {
        return 1;
    }

    const int *end_ptr = start_ptr + n;
    const int *ptr = start_ptr;
    long long total_sum = 0;

    while (ptr < end_ptr) {
        total_sum += *ptr;
        ptr++;
    }

    ptrdiff_t processed_count = ptr - start_ptr;
    if (processed_count <= 0) {
        return 1;
    }

    *out_mean = (double)total_sum / (double)processed_count;
    return 0;
}

int sum_above_mean(const int *ptr, size_t n, double mean, long long *out_sum) {
    if (ptr == NULL || out_sum == NULL || n == 0) {
        return 1;
    }

    const int *end_ptr = ptr + n;
    long long sum = 0;

    for (size_t i = 0; i < n; i++) {
        const int *current = ptr + i;
        if (current >= end_ptr) {
            break;
        }
        if (*(ptr + i) > mean) {
            sum += *(ptr + i);
        }
    }

    *out_sum = sum;
    return 0;
}

void print_array(const int *start_ptr, size_t n) {
    const int *end_ptr = start_ptr + n;
    for (const int *p = start_ptr; p < end_ptr; p++) {
        printf("%d ", *p);
    }
    printf("\n");
}

int main(void) {
    int buffer[] = {12, 45, 8, 30, 15, 50, 10, 22};
    size_t size = sizeof(buffer) / sizeof(*buffer);

    double mean = 0.0;
    long long sum_gt_mean = 0;

    printf("Vkhidnyi masyv: ");
    print_array(buffer, size);

    if (calculate_mean(buffer, size, &mean) != 0) {
        printf("Pomylka obchyslennia serednoho znachennia.\n");
        return 1;
    }

    if (sum_above_mean(buffer, size, mean, &sum_gt_mean) != 0) {
        printf("Pomylka obchyslennia sumy.\n");
        return 1;
    }

    printf("Serednie aryfmetychne: %.2f\n", mean);
    printf("Suma elementiv, bilshykh za serednie: %lld\n", sum_gt_mean);

    return 0;
}