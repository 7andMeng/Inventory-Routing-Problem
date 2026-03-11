//
// Created by Lenovo on 2024/4/6.
//
#include "operatorrelated.h"
#include "supplier.h"
#include "solution.h"

double nodetrans(int i, vector<int> route, vector<node> retailers) // i表示计算位置对应的序号 从0 开始
{
    int routenum =  route.size();
    if(i<0||i>=routenum)
        return 0;
    int a = i-1;
    int b = i+1;
    double left =0;
    double right =0;
    if(a==-1)
        left= retailers[route[i]-1].distance[0];
    else
        left = retailers[route[i]-1].distance[route[a]];

    if(b==routenum)
        right = retailers[route[i]-1].distance[0];
    else
        right = retailers[route[i]-1].distance[route[b]];


    return left + right;
}


double lefttrans(int i, vector<int> route, vector<node> retailers)
{
    int routenum =  route.size();
    int a = i-1;
    double left =0;

    //为了处理 删去点后的情况
    if(routenum==0)  return 0;
    if(i>=routenum)
        return retailers[route[routenum-1]-1].distance[0];
    //正常求解
    if(a==-1)
        left= retailers[route[0]-1].distance[0];
    else
        left = retailers[route[i]-1].distance[route[a]];
    return left;
}

double righttrans(int i, vector<int> route, vector<node> retailers)
{
    int routenum =  route.size();
    int b = i+1;
    double right =0;

    if(routenum==0)  return 0;
    if(i<0)
        return retailers[route[0]-1].distance[0];

    if(b==routenum)
        right = retailers[route[i]-1].distance[0];
    else
        right = retailers[route[i]-1].distance[route[b]];
    return right;
}

void shiftinsert(vector<int> id,int p,vector<int> & temp) //向temp中的第p个位置插入id
{
        int k = id.size();
        int num = temp.size();

       for(int i =0;i<=k-1;i++)
       {
           temp.push_back(0);
       }

       for(int i =num-1;i>= p+1;i--)
       {
           temp[i+k] = temp[i];
       }

       for(int i = p+1; i<=p+k;i++)
       {
           temp[i]=id[i-p-1];
       }
}




void shiftdelete(int k,int i,vector<int> & temp)  // k：删去的个数   i：删去的第一个位置   temp 删去的route
{
    int num = temp.size();
     for(int it = i+k; it<= num-1;it++)
     {
         temp[it-k] = temp[it];
     }
     for(int it = 0; it <=k-1;it++)
     {
         temp.pop_back();
     }
}


int cheapest(vector<int> route, vector<node> retailers,int id)  // id 是从 0开始的  , 返回的是需要插入到后面的位置  -1表示插入到后面一个
{
    if(route.size() ==0)
        return -1;   // 插入到 -1后面也就是 0

    int pos1 =-1;
    int pos2 =0;
    int bestpos =pos1;

    double  left = retailers[id].distance[0];
    double right = retailers[id].distance[route[pos2]];
    double temp = left + right;
    for(pos1 = 0; pos1 <= route.size() -1 ;pos1++)
    {
        pos2 = pos1;
        left = right;
        if(pos1 == route.size()-1)
        {
            right = retailers[id].distance[0];
        }
        else
        {
            right = retailers[id].distance[route[pos1]];
        }

        if(left + right <temp)
        {
            bestpos = pos1;
            temp =left +right;
        }


    }

    return bestpos;

}
//wait time是待删除的点对应的时期t，
void delete1(vector<int> &wait,vector<int> &waittime, vector<int>&route,vector<node> &retailers,int t,int v, solution & hope,int times,int vnum)
{

    int nodenum = route.size();
    if(nodenum>=1)
    {

        int deletenum = (nodenum/10)+1;//删去 10%
        for(int i =0;i<=deletenum -1;i++)
        {
            int operatorid = 1 + rand()%(2-1+1);//1:是随机删除   2：是选择最大的删除  算子多了，后面可以改成 case
            int id;
            switch(operatorid)
            {
                case 1:
                    id = randomdelete(route);
                    wait.push_back(id);
                    waittime.push_back(t);
                    //把 id从 route里面去掉在delete里面的函数实现，但是对于retailers的更新，直接在外面实现了。
                    retailers[id-1].choose[t]=0;
                    retailers[id-1].yi[t][v]=0;
                    break;
                case 2:
                    id = maxcostdelete(route,retailers);
                    wait.push_back(id);
                    waittime.push_back(t);
                    retailers[id-1].choose[t]=0;
                    retailers[id-1].yi[t][v]=0;
                    break;
                case 3:
                    emptyoneperiod(hope,retailers,vnum,t);
                    break;
                case 4:
                    emptyonevehicle(hope,retailers,times,v);
                    break;
            }

        }
    }
}

void repair(solution &hope,vector<int> &temp,vector<int> &waittime,int vehiclenum,int times,vector<node> & retailers) {

        int repairnum = temp.size();
        for (int i = 0; i <= repairnum - 1; i++) {
            int operatorid = 1 + rand() % (4 - 1 + 1);//1:是随机修复   2：是选择最便宜的修复  算子多了，后面可以改成 case
            int id;
           // cout<<"repair是 "<< operatorid<<endl;
            //选一个算子插入，插入后要更新choose和yi
            switch (operatorid) {
                case 1:
                    randomrepair(hope, temp, waittime,vehiclenum, times,retailers);
                    break;
                case 2:
                    cheapestrepair(hope, temp,waittime, vehiclenum, times,retailers);
                    break;
                case 3: //不插入，相当于直接删除
                    directrepair(hope, temp,waittime, vehiclenum, times,retailers);
                    break;
                case 4: // 插入没被访问的点
                    zerorepair(hope, temp,waittime, vehiclenum, times,retailers);
                    break;
            }

        }

}

int randomdelte1(supplier &hope)
{

    return 1;
}
int randomdelete(vector<int> &route)
{
    int num = route.size();
    int pos = 0+rand()%(num-1 +1);
    if(num>=1)
    {
        int id = route[pos];

        shiftdelete(1,pos,route);

        return id;
    }

}

int maxcostdelete(vector<int> &route,vector<node> retailers)
{
    int pos = expensive(route,retailers);
    int id = route[pos];
    shiftdelete(1,pos,route);
    return id;
}

int expensive(vector<int> route, vector<node> retailers)
{
    int num = route.size();
    if(num<=1)
    {
        return 0;
    }
    else
    {
        int bestpos=0;
        double best = retailers[route[0]-1].distance[0] +  retailers[route[0]-1].distance[route[1]];
        int a =1;
        while(a<num-1)
        {
            double temp = retailers[route[a]-1].distance[route[a-1]]+retailers[route[a]-1].distance[route[a+1]];
            if(temp > best)
            {
                best=temp;
                bestpos =a;
            }
            a++;
        }

        double temp = retailers[route[num-1]-1].distance[route[num-2]] + retailers[route[num-1]-1].distance[0];
       if(temp>best)
       {
           bestpos =num-1;
       }

       return bestpos;
    }
}

int randomrepair(solution &hope,vector<int> &temp, vector<int> & waittime,int vehiclenum,int times,vector<node>& retailers)
{

    int v = 0+ rand()%(vehiclenum-1+1);

    int num = temp.size();
    vector<int> id;
    int t = waittime[num-1];
    id.push_back(temp[num-1]);
    vector<int> route =hope.routes[t][v];

    if(retailers[id[0]-1].choose[t] !=0)//防止opt4给他补过一次了
    {
        temp.pop_back();
        waittime.pop_back();
        return 0;
    }

    //随机插入一个位置
    int size = route.size();
    int p = -1 + rand()%(size +1); //生成-1到size-1

    //int case0 = 1 +rand()%(3-1+1);
    int case0 =1;
    if(case0 ==3&&num>=3) //可能出现三个不是一个路径的
    {

    }
    else if(case0 ==2 && num>=2)
    {

    }
    else
  {
        shiftinsert(id,p,route);
        retailers[id[0]-1].choose[t]=v+1;
        retailers[id[0]-1].yi[t][v]=1;
        //一个 back 一次
        temp.pop_back();
        waittime.pop_back();
        hope.routes[t][v]=route;
        return id[0];
    }




}

int cheapestrepair(solution &hope,vector<int> &temp,vector<int> & waittime,int vehiclenum,int times,vector<node> &retailers)
{

    int v = 0+ rand()%(vehiclenum-1+1);

    int num = temp.size();
    vector<int> id;
    int t = waittime[num-1];
    id.push_back(temp[num-1]);
    vector<int> route =hope.routes[t][v];

    if(retailers[id[0]-1].choose[t] !=0)//防止opt4给他补过一次了
    {
        temp.pop_back();
        waittime.pop_back();
        return 0;
    }


    //cout<<"repair 2 修复的是"<<id[0]<<endl;
    int p = cheapest(route,retailers,id[0]-1);//参数 id从0开始

    shiftinsert(id,p,route);
    retailers[id[0]-1].choose[t]=v+1;
    retailers[id[0]-1].yi[t][v]=1;
    //一个 back 一次
    temp.pop_back();
    waittime.pop_back();
    hope.routes[t][v]=route;

    return 1;
}

int directrepair(solution &hope,vector<int> &temp,vector<int>& waittime,int vehiclenum,int times,vector<node> &retailers)
{
    int num = temp.size();
    int t =waittime[num-1];
    //直接pop back
    if(num>=1&&t==0)
    //if(num>=1)
    {
       waittime.pop_back();
       temp.pop_back();

       return 1;
    }
}

int zerorepair(solution &hope,vector<int> &temp,vector<int>& waittime,int vehiclenum,int times,vector<node> &retailers)
{
    //不使用到 temp 和 waittime,只是选一个 t，然后加入进去

    int t =  0 + rand()%(times-1  +1);// 1 到 times-1 //0 就不加进去了
    int v = 0 + rand()%(vehiclenum-1 +1);

    //选一个  不在这个 时间段的 顾客
    int id = 0 + rand()%(retailers.size()-1+1);

    if(retailers[id].choose[t] !=0) //多试一次 id
    {
        id = 0 + rand()%(retailers.size()-1+1);
    }

    if(  retailers[id].choose[t] ==0 && t!=0)
    {
        //插入到 tv的最便宜的位置
        int posleft = cheapest(hope.routes[t][v],retailers,id);
        // this->transcost = this->transcost - righttrans(posleft,routes[t][v],retailers);
        //插入到cheaptest的位置， choose的状态，和 yi，y0需要改变
        vector<int> temp7;
        temp7.push_back(id+1);
        shiftinsert(temp7,posleft,hope.routes[t][v]);
        // this->transcost =     this->transcost + nodetrans(posleft+1,routes[t][v],retailers);
        //id 查到 posleft 后面的位置，在route【t】【v】中

        //更新
        retailers[id].choose[t] = v+1 ;//choose从1开始的
        retailers[id].yi[t][v] =1;

        return 1;
    }



    //更新 y0和trans等,是在ALNS后进行的，在alns里只能用 choose和yi

}

int emptyoneperiod(solution &hope,vector<node> & retailers,int vnum, int trand)
{

   for(int v =0; v<= vnum-1;v++)
   {
       while(hope.routes[trand][v].size()!=0)
       {
           int id = hope.routes[trand][v][hope.routes[trand][v].size()-1];
           hope.routes[trand][v].pop_back();
           //更新 yi 和 choose
           retailers[id-1].choose[trand]=0;
           retailers[id-1].yi[trand][v]=0;
       }
   }

    return 1;
}



int emptyonevehicle(solution &hope,vector<node> & retailers,int times,int vrand)
{



    for(int t =0;t<=times-1;t++)
    {
         while(hope.routes[t][vrand].size()!=0)
         {
             int id = hope.routes[t][vrand][hope.routes[t][vrand].size()-1];
             hope.routes[t][vrand].pop_back();
             //更新 yi和 choose
             retailers[id-1].choose[t]=0;
             retailers[id-1].yi[t][vrand]=0;
         }

    }

    return 1;

}

int shawremove(solution &hope,vector<node> & retailers,supplier & zero)
{

    int vnum =zero.k;
    int times =zero.T;
    int trand = 0 + rand()%(times-1+1);
    int vrand = 0+ rand()%(vnum-1+1);
    int retailernum = hope.routes[trand][vrand].size();
    if(retailernum ==0)
        return 0;

    int numrand = 0 + rand()%(retailernum-1 +1);
    int id = hope.routes[trand][vrand][numrand];

    //下面要去找 route里最近的，然后去掉 2倍数以内的，感觉是不是适合多点的

    return id; //这个要改

}


int swaprepair()
{
  return 1;
}


int shawrepair()
{
  return 1;
}



void initdeletescore(vector<double> &weight, vector<double> &score,int deletenum)
{

    for(int it =0; it<=deletenum-1;it++)
    {
        weight.push_back(1);
    }
    score.resize(deletenum);


}

void initrepairscore(vector<double> &weight, vector<double> &score,int repairnum)
{
    for(int it =0; it<=repairnum-1;it++)
    {
        weight.push_back(1);
    }
    score.resize(repairnum);


}



