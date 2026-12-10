#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define THRESHOLD 1024

void merge(int *arr, int *temp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];

    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
}

/* Versión 1: Puramente secuencial (sin OpenMP) */
void merge_sort_seq(int *arr, int *temp, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    merge_sort_seq(arr, temp, left, mid);
    merge_sort_seq(arr, temp, mid + 1, right);
    merge(arr, temp, left, mid, right);
}

/* Versión 2: Paralela con OpenMP tasks */
void merge_sort_parallel(int *arr, int *temp, int left, int right) {
    if (left >= right) return;

    if ((right - left + 1) <= THRESHOLD) {
        merge_sort_seq(arr, temp, left, right);
        return;
    }

    int mid = left + (right - left) / 2;

    #pragma omp task shared(arr, temp) if ((right - left) > THRESHOLD)
    merge_sort_parallel(arr, temp, left, mid);

    #pragma omp task shared(arr, temp) if ((right - left) > THRESHOLD)
    merge_sort_parallel(arr, temp, mid + 1, right);

    #pragma omp taskwait
    merge(arr, temp, left, mid, right);
}

static double elapsed_seconds(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}

void benchmark(int n) {
    int *base = (int *)malloc((size_t)n * sizeof(int));
    int *arr_seq = (int *)malloc((size_t)n * sizeof(int));
    int *arr_par = (int *)malloc((size_t)n * sizeof(int));
    int *temp_seq = (int *)malloc((size_t)n * sizeof(int));
    int *temp_par = (int *)malloc((size_t)n * sizeof(int));

    if (!base || !arr_seq || !arr_par || !temp_seq || !temp_par) {
        free(base); free(arr_seq); free(arr_par); free(temp_seq); free(temp_par);
        fprintf(stderr, "Error asignando memoria para n = %d\n", n);
        return;
    }

    srand(42);
    for (int i = 0; i < n; i++) {
        base[i] = rand();
    }

    memcpy(arr_seq, base, (size_t)n * sizeof(int));
    memcpy(arr_par, base, (size_t)n * sizeof(int));

    struct timespec t0, t1;

    /* 1. Medición NO paralela (secuencial) */
    clock_gettime(CLOCK_MONOTONIC, &t0);
    merge_sort_seq(arr_seq, temp_seq, 0, n - 1);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double t_seq = elapsed_seconds(t0, t1);

    /* 2. Medición paralela */
    clock_gettime(CLOCK_MONOTONIC, &t0);
    #pragma omp parallel
    {
        #pragma omp single
        {
            merge_sort_parallel(arr_par, temp_par, 0, n - 1);
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double t_par = elapsed_seconds(t0, t1);

    double ahorro_seg = t_seq - t_par;
    double ahorro_pct = (t_seq > 0.0) ? ((ahorro_seg / t_seq) * 100.0) : 0.0;
    double speedup = (t_par > 0.0) ? (t_seq / t_par) : 0.0;

    printf("%-10d | %-11.6f | %-11.6f | %-11.6f | %6.2f%% | %.2fx\n",
           n, t_seq, t_par, ahorro_seg, ahorro_pct, speedup);

    free(base);
    free(arr_seq);
    free(arr_par);
    free(temp_seq);
    free(temp_par);
}

int main(void) {
    int tamanos[] = {10000, 100000, 1000000, 5000000, 10000000};
    int num_pruebas = (int)(sizeof(tamanos) / sizeof(tamanos[0]));

    printf("Hilos disponibles en OpenMP: %d\n\n", omp_get_max_threads());
    printf("%-10s | %-11s | %-11s | %-11s | %-7s | %s\n",
           "Elementos", "Seq (s)", "Par (s)", "Ahorro (s)", "Ahorro", "Speedup");
    printf("------------------------------------------------------------------------\n");

    for (int i = 0; i < num_pruebas; i++) {
        benchmark(tamanos[i]);
    }

    return 0;
}