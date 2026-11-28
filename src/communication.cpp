#include <mpi.h>
#include <iostream>
using namespace std;
int main(int argc, char** argv){
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int a=0;
    a+= rank;
    if(rank==1){
        MPI_Send(&a, 1, MPI_INT, 0, 'a', MPI_COMM_WORLD);
    }
    if(rank==0){
        MPI_Recv(&a, 1, MPI_INT, 1, 'a', MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }
    cout<<"Rank: "<<rank<<" Size: "<<size<<endl;
    cout<<a<<endl;
    MPI_Finalize();
    return 0;
}
