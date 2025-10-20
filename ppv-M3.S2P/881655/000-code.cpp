#include <mpi.h>
#include <stdio.h>
#include <cstring>

int main(int argc, char** argv) {
    int numtasks, rank, name_len;
    char name[MPI_MAX_PROCESSOR_NAME];
    char message[50] = "Hello World!"; 

    MPI_Init(&argc, &argv);

    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    MPI_Get_processor_name(name, &name_len);

    MPI_Bcast(message, strlen(message) + 1, MPI_CHAR, 0, MPI_COMM_WORLD);

    printf("Received: %s. You get this message from %s, rank %d out of %d\\n",
        message, name, rank, numtasks);

    MPI_Finalize();
}
