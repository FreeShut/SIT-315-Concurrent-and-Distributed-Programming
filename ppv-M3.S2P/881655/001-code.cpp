#include <mpi.h>
#include <stdio.h>
#include <cstring>

int main(int argc, char** argv) {
    int numtasks, rank, name_len, tag = 1;
    char name[MPI_MAX_PROCESSOR_NAME];
    char message[50];  

    MPI_Init(&argc, &argv);

    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    MPI_Get_processor_name(name, &name_len);

    if (rank == 0) { 
        strcpy(message, "Hello World!");  
        for (int i = 1; i < numtasks; i++) {
            MPI_Send(message, strlen(message) + 1, MPI_CHAR, i, tag, MPI_COMM_WORLD);
        }
    }
    else {  
        MPI_Recv(message, 50, MPI_CHAR, 0, tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Received: %s. You get this message from %s, rank %d out of %d\\n",
            message, name, rank, numtasks);
    }

    MPI_Finalize();
}
