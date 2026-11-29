#define _CRT_SECURE_NO_WARNINGS
#define __USE_MINGW_ANSI_STDIO 1
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <ctype.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>

#ifndef _WIN64
#error Compile for Windows x64.
#endif
#define RUNS 30

void acceleration_asm(const float *matrix, int32_t *output, size_t rows);

#ifdef _MSC_VER
__declspec(noinline)
#else
__attribute__((noinline))
#endif
static void acceleration_c(const float *matrix, int32_t *output, int rows)
{
    for (size_t i = 0; i < (size_t)rows; i++) {
        float initial = matrix[i * 3] / 3.6f;
        float final = matrix[i * 3 + 1] / 3.6f;
        float acceleration = (final - initial) / matrix[i * 3 + 2];
        output[i] = _mm_cvtss_si32(_mm_set_ss(acceleration));
    }
}

static int read_float(float *value)
{
    int ch;
    do { ch = getchar(); } while (ch == ',' || isspace((unsigned char)ch));
    if (ch == EOF) return 0;
    ungetc(ch, stdin);
    return scanf("%f", value) == 1;
}

static int correct(const int32_t *a, const int32_t *b, int rows)
{
    for (int i = 0; i < rows; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}

static int benchmark(void)
{
    const int sizes[] = {10, 100, 1000, 10000};
    LARGE_INTEGER frequency, start, stop;
    if (!QueryPerformanceFrequency(&frequency)) return EXIT_FAILURE;
    float *matrix = malloc(10000 * 3 * sizeof(float));
    int32_t *c_output = malloc(10000 * sizeof(int32_t));
    int32_t *asm_output = malloc(10000 * sizeof(int32_t));
    FILE *csv = fopen("results/benchmark.csv", "w");
    int status = EXIT_FAILURE;
    if (!matrix || !c_output || !asm_output || !csv) {
        puts("Error: allocation failed or results/benchmark.csv could not be opened.");
        goto cleanup;
    }
    srand(20261129);
    fprintf(csv, "rows,run,c_us,nasm_us,mismatches\n");
    puts("30 timed calls per function and size, after 10 warm-ups.");
    printf("Timer frequency: %lld ticks/s.\n", (long long)frequency.QuadPart);
    puts("Rows     C mean (us)    NASM mean (us)    Correctness");
    for (int size = 0; size < 4; size++) {
        int rows = sizes[size];
        double c_total = 0.0, asm_total = 0.0;
        for (int i = 0; i < rows; i++) {
            matrix[i * 3] = (rand() % 15001) / 100.0f;
            matrix[i * 3 + 1] = (rand() % 30001) / 100.0f;
            matrix[i * 3 + 2] = (rand() % 2991 + 10) / 100.0f;
        }
        for (int run = 0; run < 10; run++) {
            acceleration_c(matrix, c_output, rows);
            acceleration_asm(matrix, asm_output, rows);
        }
        for (int run = 0; run < RUNS; run++) {
            QueryPerformanceCounter(&start);
            acceleration_c(matrix, c_output, rows);
            QueryPerformanceCounter(&stop);
            double c_us = (stop.QuadPart - start.QuadPart) * 1000000.0 / frequency.QuadPart;

            QueryPerformanceCounter(&start);
            acceleration_asm(matrix, asm_output, rows);
            QueryPerformanceCounter(&stop);
            double asm_us = (stop.QuadPart - start.QuadPart) * 1000000.0 / frequency.QuadPart;

            int match = correct(c_output, asm_output, rows);
            if (fprintf(csv, "%d,%d,%.6f,%.6f,%d\n", rows, run + 1, c_us, asm_us, !match) < 0)
                goto cleanup;
            if (!match) {
                puts("Correctness: FAIL (C and NASM differ).");
                goto cleanup;
            }
            c_total += c_us;
            asm_total += asm_us;
        }
        printf("%-8d %-14.6f %-17.6f PASS\n", rows, c_total / RUNS, asm_total / RUNS);
    }
    puts("Measurements saved to results/benchmark.csv");
    status = EXIT_SUCCESS;
cleanup:
    if (csv && fclose(csv) != 0) status = EXIT_FAILURE;
    free(asm_output);
    free(c_output);
    free(matrix);
    return status;
}

int main(int argc, char **argv)
{
    const float sample[] = {0.0f, 62.5f, 10.1f, 60.0f, 122.3f, 5.5f, 30.0f, 160.7f, 7.8f};
    const int32_t expected[] = {2, 3, 5};
    int rows = 3, status = EXIT_FAILURE;
    int sample_mode = argc == 2 && strcmp(argv[1], "--sample") == 0;
    _MM_SET_ROUNDING_MODE(_MM_ROUND_NEAREST);
    if (argc == 2 && strcmp(argv[1], "--benchmark") == 0) return benchmark();
    if (argc != 1 && !sample_mode) {
        puts("Usage: car-acceleration.exe [--sample | --benchmark]");
        return EXIT_FAILURE;
    }
    if (!sample_mode) {
        printf("Number of cars: ");
        if (scanf("%d", &rows) != 1 || rows <= 0) {
            puts("Error: enter a positive number of cars.");
            return EXIT_FAILURE;
        }
    }
    float *matrix = malloc((size_t)rows * 3 * sizeof(float));
    int32_t *c_output = malloc((size_t)rows * sizeof(int32_t));
    int32_t *asm_output = malloc((size_t)rows * sizeof(int32_t));
    if (!matrix || !c_output || !asm_output) {
        puts("Error: memory allocation failed.");
        goto cleanup;
    }
    if (sample_mode) {
        memcpy(matrix, sample, sizeof(sample));
    } else {
        puts("Enter initial km/h, final km/h, and seconds for each car:");
        for (int i = 0; i < rows; i++) {
            float *row = matrix + (size_t)i * 3;
            if (!read_float(&row[0]) || !read_float(&row[1]) || !read_float(&row[2]) ||
                !isfinite(row[0]) || !isfinite(row[1]) || !isfinite(row[2]) || row[2] <= 0.0f) {
                puts("Error: each car needs three finite floats and positive time.");
                goto cleanup;
            }
            float acceleration = (row[1] / 3.6f - row[0] / 3.6f) / row[2];
            if (!(acceleration >= -2147483648.0f && acceleration < 2147483648.0f)) {
                puts("Error: acceleration is outside the signed 32-bit integer range.");
                goto cleanup;
            }
        }
    }
    acceleration_c(matrix, c_output, rows);
    acceleration_asm(matrix, asm_output, rows);
    puts("Acceleration (m/s^2):");
    for (int i = 0; i < rows; i++) printf("%d\n", asm_output[i]);
    int match = correct(c_output, asm_output, rows);
    if (sample_mode) match = match && correct(asm_output, expected, rows);
    printf("Correctness: %s (C and NASM compared%s).\n", match ? "PASS" : "FAIL",
        sample_mode ? "; expected 2, 3, 5" : "");
    status = match ? EXIT_SUCCESS : EXIT_FAILURE;
cleanup:
    free(asm_output);
    free(c_output);
    free(matrix);
    return status;
}