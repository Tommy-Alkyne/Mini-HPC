
#include <mpi.h>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main(int argc, char** argv)
{
    MPI_Init(&argc, &argv);

    int rank, size;

    // TODO 1: 获取 rank 和 size
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);

    const int N = 17;

    int local_n, start, end;

    // TODO 2: 计算局部区域大小 local_n
    local_n=N/size;
    int mod=N%size;
    if(rank<mod){
        local_n+=1;
        start=local_n*(rank);
        end=local_n*(rank+1)-1;
    }

    // TODO 3: 计算全局起始索引 start
    // 以及终止索引 end（不包含）
    else{
        start=local_n*(rank)+mod;
        end=local_n*(rank+1)-1+mod;
    }
    // TODO 4: 创建局部数组
    // 两端分别增加一个 Ghost Cell
    // 所有元素初始化为 -1
    vector<int> a(local_n+2);
    for(int i=0;i<=local_n+1;i++){
        a[i]=-1;
    }

    // TODO 5: 初始化真实网格
    // 注意真实网格的局部索引从 1 开始
    for(int i=1;i<=local_n;i++){
        a[i]=start+i-1;
    }

    int left, right;

    // TODO 6: 确定左右邻居进程
    // 非周期边界使用 MPI_PROC_NULL
    if (N==1){
        left=MPI_PROC_NULL;
        right=MPI_PROC_NULL;
    }
    else if(rank==0){
        left=MPI_PROC_NULL;
        right=rank+1;
    }
    else if (rank==size-1)
    {
        /* code */
        left=rank-1;
        right=MPI_PROC_NULL;
    }
    else{
        left=rank-1;right=rank+1;
    }
    


    // TODO 7: 使用 MPI_Sendrecv
    // 向右发送最右侧真实网格
    // 从左接收数据至左侧 Ghost Cell
    MPI_Sendrecv(&a[local_n],1,MPI_INT,right,0,&a[0],1,MPI_INT,left,0,MPI_COMM_WORLD,MPI_STATUS_IGNORE);


    // TODO 8: 使用 MPI_Sendrecv
    // 向左发送最左侧真实网格
    // 从右接收数据至右侧 Ghost Cell
    MPI_Sendrecv(&a[1],1,MPI_INT,left,0,&a[local_n+1],1,MPI_INT,right,0,MPI_COMM_WORLD,MPI_STATUS_IGNORE);


    // TODO 9: 输出整个局部数组
    // 包括两个 Ghost Cell
   cout<<"rank: "<<rank<<" local n: "<<local_n<<" start&end: "<<start<<"-"<<end<<endl;
    for(int i=0;i<=local_n+1;i++){
        cout<<a[i]<<endl;
    }


    MPI_Finalize();
    return 0;
}
