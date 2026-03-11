#include"node.h"
#include "supplier.h"
#include <math.h>
using namespace std;


node::node(istream&in,int Id,int T,int S)
{
    in>>x>>y>>maxlevel>>I0;
    id = Id;
    for(int i =0; i<=T-1;i++)
    {
        int temp;
        in >>temp;
        demand.push_back(temp);
        currentdemand.push_back(-temp);  //初始化未被满足的需求
        choose.push_back(0);                     //被选择的状态初始化为0
    }



    for(int i =0;i<=S-1;i++)   // eg   s是2，有三个值
    {
        int temp;
        in>>temp;
        price.push_back(temp);
    }
    double cost=0;


    for(int i =0;i<=S-1;i++)  //库存成本取不变的平均值
    {
        double temp;
        in>>temp;
        cost=cost+temp;
    }
    cost =cost/(S-1);
    Icost = cost;

}



vector<int> node::updatereallevel(supplier zero,int t, int q)//输入：中心仓库，一个节点， 补货时期，补货量  t从1 开始，索引时候要-1
{
    vector<int> temp = reallevel;
    int life = zero.S;
    int times =zero.T;
    int currentq = q;
    for(int i =0; i<=life-1 && t+i<=times;i ++)
    {

        if(temp[i+t-1]<0)
        {
            int current = temp[t-1+i];
            temp[t-1+i] = temp[t-1+i] + currentq;
            currentq = max(currentq + current,0);
        }
        else
        {
            temp[t-1+i] = temp[t-1+i] + currentq;
        }



    }

    for(int m =0; m<=times-1;m++)      //reallevel 改变同时也维护改变level
    {
        int u = temp[m];
        //cout<<"更新level";
        if(u>=0)
            level[m]=u;
        else
            level[m]=0;
    }

    reallevel = temp;
    return temp;

}




double node::oneinventory(int T)      //返回当前节点的 库存成本
{
    double sum =0;
    for(int i =0; i<=T-1;i++)
    {
        sum = sum + level[i]+ demand[i] ;  //在过程中被消耗掉的 demand 别忘了他们的库存成本
    }
    sum = sum*Icost;
    return sum;
}

//对两个矩阵进行更新   需求完全满足返回1 不然 0
void node:: determineageproduct(supplier zero,int t, int q) // 输入补货时期和补货量，补货量确定的时候限制为不超过最大的level t =1 2  3
{

    int life =zero.S;
    int times = zero.T;
    for(int i =t-1, j =0; i<= t-1+life-1 && i <= times-1 && q> 0; i++,j++)
    {
        int consume =0; //消耗量
        //cout<<Ageproduct[0][0];
        Ageproduct[i][j] = Ageproduct[i][j]+q;
        consume = min(-currentdemand[i],q);
        int zz =  q + currentdemand[i];
        currentdemand[i]=min(currentdemand[i]+q,0);
        Ageproductconsume[i][j] =  Ageproductconsume[i][j] + consume;
        q = max(0, zz); // 继承到下一个阶段的补货量
    }


}

double node::onetimebenefit(int t)
{
    int life = this->price.size();
    double benefit =0;
    for(int i =0 ;i <=life -1;i ++)
    {
       benefit = benefit + Ageproductconsume[t-1][i]*price[i];
    }

    return benefit;
}

double node:: oneretailerbenefit(int T)
{
    double sum =0;
    for(int i = 1; i<= T; i++)
    {
        sum = sum + this->onetimebenefit(i);
    }
    return sum;
}

