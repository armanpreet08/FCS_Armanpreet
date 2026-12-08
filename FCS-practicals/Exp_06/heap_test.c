#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    void *start_brk = sbrk(0);
    printf("Starting heap break address : %p\n", start_brk);

    /* Expand data segment by 8192 bytes (2 memory pages) */
    if (sbrk(8192) == (void *)-1) {
        perror("sbrk error");
        return EXIT_FAILURE;
    }
    printf("Heap break after sbrk(8192) : %p\n", sbrk(0));

    /* Allocate an array of 500 doubles dynamically */
    size_t count = 500;
    double *buffer = (double *)malloc(count * sizeof(double));
    if (buffer == NULL) {
        perror("malloc error");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < count; i++) {
        buffer[i] = (double)(i + 1) * 1.5;
    }

    printf("Allocated %zu bytes at      : %p\n", count * sizeof(double), (void *)buffer);
    printf("Element buffer[100]         : %.2f\n", buffer[100]);
    printf("Heap break after malloc()   : %p\n", sbrk(0));

    free(buffer);
    printf("Dynamic buffer released via free().\n");
    return EXIT_SUCCESS;
}
