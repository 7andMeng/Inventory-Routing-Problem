#include "solution.h"
#include <algorithm>
#include "operatorrelated.h"
#include "SI.h"

using namespace  std;

int solution::goodornot(solution hope2, vector<node> retailers1, vector<node> retailers2,supplier zero)  // 1 好返回1 ，2 好返回2
{

    if( this->routes.size() == 0)
        return 2;

    double sum1 = 0;
    double sum2 =0;
    int T =zero.T;
    //添加上trans
    sum1 = sum1 - this->sumtrans(T ,retailers1);
    sum2 = sum2 - hope2.sumtrans(T,retailers2);
    //添加 Icost
    sum1 = sum1 - zero.suminventorycost(retailers1);
    sum2 =sum2 - zero.suminventorycost(retailers2);
    //添加 benefit
    sum1 = sum1 + zero.sumbenefit(retailers1);
    sum2 = sum2 + zero.sumbenefit(retailers2);

    if(sum1 >sum2)
        return 1;
    else
        return 2;
    //返回1 是  retailer1 和 solution1 好，反之是 2好


}


double solution::onetimetrans(int t, vector<node> retailers) //t决策时期的trans
{
    if(routes.size()==0)
            return 0;

    if(routes[t-1].size() ==0)
        return 0;

    vector<vector<int>> route = routes[t-1];
    double sum =0;
    int listnum = route.size(); // route里面包含多少辆车
   // cout<<listnum<<endl;
    if(route.size() == 0)
    {
        return 0;
    }

    for(int i =1;i <= listnum;i ++) {

        int nodenum = route[i - 1].size();


        if (nodenum == 0)
            sum = sum;
        else {
            int a = 0;
            int b = nodenum - 1;
            //两端距离
            sum = sum + retailers[route[i - 1][a] - 1].distance[0] + retailers[route[i - 1][b] - 1].distance[0];
            //中间距离
            if (a < b) {
                while (a != b) {
                    sum = sum + retailers[route[i - 1][a] - 1].distance[route[i - 1][a + 1]];
                    a++;
                }
            }
        }
    }


    return sum;
}

double solution:: sumtrans(int T,vector<node> retailers)  //一共的运输成本
{
    double sum =0;
    for(int t =1 ;t <= T; t++)
    {
       sum = sum + onetimetrans(t,retailers);
      //sum=0;
    }
    return sum;
}


double solution:: sumallbenefit(supplier zero, vector<node> retailers)
{
    if(this->routes.size() ==0)
    {
        return -1 ;
    }
    int T =zero.T;
    double sum1 =0;
    //添加上trans
    double trans = this->sumtrans(T ,retailers);
    this->transcost = trans;
    sum1 = sum1 - trans;
    cout<<"运输成本："<<trans<<endl;
    //添加 Icost
    double Inventory = zero.suminventorycost(retailers);
    this->inventorycost = Inventory;
    sum1 = sum1 - Inventory;
    cout<<"库存成本"<< Inventory<<endl;
    //添加 benefit
    double benefit = zero.sumbenefit(retailers);
    this->sellbenefit = benefit;
    sum1 = sum1 + benefit;
    cout<<"销售收入" << benefit<<endl;
    cout<<"总目标函数值"<< sum1 << endl;
    return sum1;


}


void solution:: init(vector<node> &retailers,int times,int vnum) //  retailer 中的 insert 和 remove
{

    int num = retailers.size();
    for(int i =0 ;i<= num-1;i++)
    {
        retailers[i].remove.resize(times);
        retailers[i].insert.resize(times);

        for(int t=0;t<=times-1;t++)
        {
            retailers[i].remove[t].resize(vnum);
            retailers[i].insert[t].resize(vnum);

            for(int a =0;a<=vnum-1;a++)
            {
                //  cout<<i<<" "<<t<<" "<<a<<endl;
                //cout<<retailers[i].yi[t][a]<<" "<<endl;
                if(retailers[i].yi[t][a] ==0)
                {

                    retailers[i].remove[t][a]=0;

                    vector<int> temproute = this->routes[t][a];
                    double temp1 = oneroutetrans(temproute,retailers);
                    int pos= cheapest(temproute,retailers,i);
                    vector<int> id;
                    id.push_back(i+1);
                    shiftinsert(id,pos,temproute);
                    double temp2= oneroutetrans(temproute,retailers);
                    retailers[i].insert[t][a]= temp2 -temp1;

                }
                else
                {
                    retailers[i].insert[t][a]=0;
                    vector<int> temproute = this->routes[t][a];

                    double temp1 = oneroutetrans(temproute,retailers);

                    int pos=0;

                    for(int it=0;it<=temproute.size()-1;it++)
                    {
                        if(temproute[it]==i+1)
                            pos = it;
                    }


                    shiftdelete(1,pos,temproute);
                    double temp2= oneroutetrans(temproute,retailers);
                    retailers[i].remove[t][a]= temp1-temp2;
                }

            }
        }

    }
}




void solution:: tobeshort(int vehiclenum, int times,vector<node> retailers, supplier zero)
{

    for(int t =0; t<= times-1;t++)
    {
        for(int v=0;v<= vehiclenum-1;v++)
        {
            int nodenum = this->routes[t][v].size();
            if(nodenum>=2)
            {
                vector<int> temp = this->routes[t][v];
                vector <int> tobe; //用来向里面贪心放的
                //先找 0 和 routes[t][v]里的
                int idmin = temp[0];
                double dismin = zero.distance[idmin];
                int posmin =0;
                for(int it=0;it<=nodenum-1;it++)
                {
                    double tempdis = zero.distance[temp[it]];
                    if(tempdis< dismin)
                    {
                        dismin = tempdis;
                        idmin = temp[it];
                        posmin = it;
                    }
                }
                // 插入后再删掉
                tobe.push_back(idmin);
                shiftdelete(1,posmin,temp);
                nodenum--;


                //再插后面的
                for(;nodenum>0;nodenum--)
                {

                    idmin = temp[0];
                    dismin =retailers[tobe.back()-1].distance[idmin];
                    posmin =0;

                    for(int it=0;it<=nodenum-1;it++)
                    {
                        double tempdis = retailers[tobe.back()-1].distance[temp[it]];
                        if(tempdis< dismin)
                        {
                            dismin = tempdis;
                            idmin = temp[it];
                            posmin = it;
                        }
                    }

                    tobe.push_back(idmin);
                    shiftdelete(1,posmin,temp);
                }

                this->routes[t][v]= tobe;

            }
        }
    }

}