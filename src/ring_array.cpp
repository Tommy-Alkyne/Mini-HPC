#include <mpi.h>
#include <iostream>
using namespace std;

int main(int argc, char *argv[]){
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int left = (rank + size - 1) % size;
    int right = (rank + 1) % size;

    const int N = 3;

    int send_data[N];
    int recv_data[N];

    // TODO 1: 初始化发送数组
    // send_data[i] = rank * 10 + i
    for(int i=0;i<=3;i++){
        send_data[i]=rank * 10 +i;
    }

    // TODO 2: 使用 MPI_Sendrecv 交换数组
    MPI_Sendrecv(&send_data,3,MPI_INT,right,0,&recv_data,3,MPI_INT,left,0,MPI_COMM_WORLD,MPI_STATUS_IGNORE);

    // TODO 3: 输出接收到的数组
    cout<<"rank: "<<rank<<endl;
    for(int i=0;i<=3;i++){
        cout<<recv_data[i]<<endl;
    }

    MPI_Finalize();
    return 0;
}