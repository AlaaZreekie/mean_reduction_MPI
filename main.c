#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    if (world_rank == 0) {
        printf("MPI Environment initialized. Processes: %d\n", world_size);
    }

    int N = 1000;
    double *global_data = NULL;

    // 1. Root generates data
    if (world_rank == 0) {
        global_data = (double*)malloc(N * sizeof(double));
        srand(time(NULL)); // Seed random number generator
        
        printf("[Root] Generating %d random numbers...\n", N);
        for (int i = 0; i < N; i++) {
            global_data[i] = (double)(rand() % 100); // Random 0-99
        }
    }

    // 2. Calculate distribution (Scatterv parameters)
    // Every process needs to know how many elements to receive.
    int *send_counts = (int*)malloc(world_size * sizeof(int));
    int *displs = (int*)malloc(world_size * sizeof(int));

    int remainder = N % world_size;
    int sum = 0;
    for (int i = 0; i < world_size; i++) {
        send_counts[i] = N / world_size + (i < remainder ? 1 : 0);
        displs[i] = sum;
        sum += send_counts[i];
    }

    MPI_Finalize();
    return 0;
}