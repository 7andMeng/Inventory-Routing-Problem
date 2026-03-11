#include"supplier.h"
#include"math.h"
#include <algorithm>

istream &operator>>(istream &in, supplier &zero)
{
    zero.id=0;  //id为0
    in>>zero.num>>zero.S>>zero.k>>zero.T>>zero.capacity>>zero.x>>zero.y;
    //因为supplier需求这里不需要，在数据集中手动删去
    return in;
}

void  supplier:: createdistance(vector<node>& retailers)
{
    //初始化中心仓库与零售店的距离
    distance.push_back(0);

    for (int i = 1; i <=num ; i++)
    {
        double a = abs(x -retailers[i-1].x);
        double b = abs(y-retailers[i-1].y);
         distance.push_back(sqrt(a*a+b*b));
    }

    //初始化 零售店 彼此之间的距离，和 0 之间从上面的矩阵找一下
    for(int i =1;i <=num;i++)
    {
        retailers[i-1].distance.push_back(distance[i]);
        for(int j =1 ; j <= num;j++)
        {
            double a = abs(retailers[j-1].x -retailers[i-1].x);
            double b = abs(retailers[j-1].y -retailers[i-1].y);
             retailers[i-1].distance.push_back(sqrt(a*a+b*b));

        }
    }

}



int supplier:: insert(vector<node> &retailers,solution &hope,int t)     //读入待补货的第几个时期  从 1开始
{
    vector<int> initial;
    hope.currentcapacity.push_back(initial);//先初始化一下，防止内存访问错误
    int vehicles = this->k;  //读入车辆数
    int num = this->num;

    vector<int> p;//存储pai来排序   序号0对应者retailer的id 1...
    for (int i = 0; i <= num - 1; i++)
        {
           p.push_back( retailers[i].pai[t-1]);//每个节点对应的pai
        }
    vector<vector<int>> currentroutes;


    for(int temp=1; temp <= vehicles ;temp++)
    {

        vector<int> croute;
        int exceed = 0;
        int currentnum = 0; //目前载货量
        auto maxposition = max_element(p.begin(), p.end());// maxposition - p.begin表示最大的位置
        // 找到最大的数  插入他  然后把这个pai变成0 再重复这个操作，直到vector中的所有数都变成 0
        // max - p.begin 是现在的位置 从0开始
        //*maxposition表示pai的值
        while (*maxposition != 0 && exceed ==0) {
            int id = maxposition - p.begin() + 1; //待加入到路径中的车辆 retailers[id-1]
            if (currentnum + retailers[id - 1].q[t - 1] <= this->capacity) {
                currentnum = currentnum + retailers[id-1].q[t-1];
                croute.push_back(id);
                //cout<<id<<endl;
                *maxposition = 0;
                //更新 choose状态
                retailers[id-1].choose[t-1]=temp;//对应的车辆数
            }
            else
                exceed = -1;
            //首先，我是对所有待补货的车辆遍历，直到装满到下一辆车
            //把id加到routes中， 车辆的索引不用管，默认就是 1 2 3
            maxposition = max_element(p.begin(), p.end());
        }
              hope.currentcapacity[t-1].push_back(currentnum);
              currentroutes.push_back(croute);
    }

    hope.routes.push_back(currentroutes); //因为我是按时期来添加的，所以可以直接push back进去
    //把没插入的 q 变成 0   并且更新 yi（node）
    for( int i = 0; i <= num - 1; i++)
    {
        retailers[i].q[t-1]=retailers[i].q[t-1]*min(1,retailers[i].choose[t-1]);
        vector<int> temp;
        for(int j =1;j<=vehicles;j++)
        {
            if(j==retailers[i].choose[t-1])
            {
                temp.push_back(1);
            }
            else
                temp.push_back(0);
        }
        retailers[i].yi.push_back(temp);
    }


    return 0;
}


double supplier::suminventorycost(vector<node> retailers)  //返回总的库存成本
{
    double sum =0;
    for(int i = 0 ; i<= this->num-1;i++)
    {
        sum = sum + retailers[i].oneinventory(this->T);
    }

    return sum;
}

double supplier:: sumbenefit(vector<node> retailers)
{
    double sum =0;
    for(auto i:retailers)
    {
        sum = sum + i.oneretailerbenefit(this->T);
    }
    return sum;
}
void supplier:: updatey0(vector<node> retailers)
{

   for(int t =0; t<=T-1; t++)
   {
       vector<int> temp;

       for(int v =0 ;v<=k-1; v++)
       {
           int judge=0;
           for(int i =0;i<=num-1;i++)
           {
               judge =judge + retailers[i].yi[t][v];
           }

           if(judge>0)
               temp.push_back(1);
           else
               temp.push_back(0);
       }

       this->y0.push_back(temp);
   }
}