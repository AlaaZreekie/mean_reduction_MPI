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

    // 3. Allocate local buffer
    int local_count = send_counts[world_rank];
    double *local_data = (double*)malloc(local_count * sizeof(double));

    // 4. Scatter data
    MPI_Scatterv(global_data, send_counts, displs, MPI_DOUBLE,
                    local_data, local_count, MPI_DOUBLE,
                    0, MPI_COMM_WORLD);

    // 5. Requirement 1: Print received elements (First 5 for brevity)
    printf("[Process %d] Received %d elements: %.2f %.2f ...\n", 
            world_rank, local_count, local_data[0], local_data[1]);

    // 6. Requirement 2: Calculate Local Average
    double local_sum = 0.0;
    for (int i = 0; i < local_count; i++) {
        local_sum += local_data[i];
    }
    double local_mean = (local_count > 0) ? (local_sum / local_count) : 0.0;
    
    printf("[Process %d] Local Mean: %.4f\n", world_rank, local_mean);


    // 7. Requirement 3: Global Average
    // We sum all local_sums to get the global_sum
    double global_sum = 0.0;
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (world_rank == 0) {
        double final_mean = global_sum / N;
        printf("----------------------------------------\n");
        printf("FINAL RESULT: Global Mean = %.4f\n", final_mean);
        printf("----------------------------------------\n");
    }

    // 8. Cleanup Memory
    if (global_data) free(global_data);
    free(local_data);
    free(send_counts);
    free(displs);

    MPI_Finalize();
    return 0;
}