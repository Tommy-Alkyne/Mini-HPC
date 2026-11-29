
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
    

    // TODO 4: 创建大小为 local_n 的局部数组
    // 使用 std::vector<double>
    vector<int> a(local_n);

    // TODO 5: 初始化局部数组
    // 每个元素的值等于其全局索引
    for(int i=0;i<local_n;i++){
        a[i]=start+i;
    }


    // TODO 6: 输出 rank、local_n、start、end
    // 以及局部数组中的所有元素
    cout<<"rank: "<<rank<<" local n: "<<local_n<<" start&end: "<<start<<"-"<<end<<endl;
    for(int i=0;i<local_n;i++){
        cout<<a[i]<<endl;
    }


    MPI_Finalize();
    return 0;
}
