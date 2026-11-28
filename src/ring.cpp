#include <mpi.h>
#include <iostream>
using namespace std;
int main(int argc, char *argv[]){
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int left=(size+rank-1)%size;
    int right=(size+rank+1)%size;

    int send_data=rank;
    int recv_data=-1;
    cout<<rank<<endl;
    MPI_Sendrecv(&send_data,1,MPI_INT,right,0,&recv_data,1,MPI_INT,left,0,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
    cout<<"Rank: "<<rank<<" Received "<<recv_data<<endl;

    MPI_Finalize();
    return 0;
}
