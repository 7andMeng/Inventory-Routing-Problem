#include "node.h"
#include "route.h"
#include "supplier.h"
#include <math.h>
#include <iostream>
#include "constructionfunction.h"
#include "Gurobilp.h"
#include "operatorrelated.h"
#include "ALNS.h"
#include "time.h"
#include<random>
using namespace std;
int main() {

    // 用于计算时间
    time_t begin, end;
    time(&begin);


    supplier zero;
   // string path = "C:\\Users\\Lenovo\\Desktop\\IRP\\instance\\pirp-30-5-2-10-2.dat";

  string path = "C:\\Users\\Lenovo\\Desktop\\IRPALNS\\instance\\pirp-10-2-1-3-1.dat";
   path="C:\\Users\\Lenovo\\Desktop\\IRPALNS\\instance\\pirp-10-2-1-3-10.dat";



    vector<node> retailers;
    vector<route> routes;
    if (!initial(path, zero, retailers)) {
        return 1; // 算例读取错误，则返回错误代码
    }

    //计算距离
    zero.createdistance(retailers);
    //初始化库存水平I，初始reallevel，age product 矩阵
    LEVEL0construction(zero, retailers);
    //确定补货量
    solution hope;
    determineratio(zero, retailers, hope);
    //更新 y0
    zero.updatey0(retailers);
    // 算出初始可行解对应的利润
    cout << "初始可行解的利润组成为：" << endl;

    double initial= hope.sumallbenefit(zero, retailers);
    double best = initial;
    //LNS
    int maxcapacity =zero.capacity;
    int times = zero.T;
    int vehiclenum = zero.k;

    //开始模拟退火
    double temp0 =30000;
    double ct = 0.999701;
     ct=0.98;

    double tempend = 0.01;//结束温度是 0.01,最后可以迭代50000次左右
    double temp = temp0;

    vector<node> tempretailers = retailers;  // temp  目前被找邻域的一些解
    solution temphope = hope;
    supplier tempzero = zero;
    double tempbest =best;

    vector<node> curretailers = retailers;  // cur，当前接受的解
    solution curhope = hope;
    supplier curzero = zero;
    double curbest = best;
    int count =0;
    int segmentphi =200; //segement的次数

    int segmenti =0; //用来计算每个segment的边界

    while(temp>tempend && count <50000 )  // 每次是从新的current出发
    {
        vector<node> retailers0 = tempretailers;  // 把没改进前的存放了，防止后面拒绝。
        solution  hope0 = temphope;
        supplier zero0 = tempzero;
        double best0 = tempbest;

       //用轮盘赌博选一个 delete 和 repair 算子

       int t = 0+ rand()%(times-1+1);
       int v = 0+ rand()%(vehiclenum-1+1);

        vector <double> weightd,weightr;
        vector<double> scored,scorer;
        vector<int> timesd, timesr; //一个segment中的使用次数
        int deletenum=2,repairnum=3;
        initdeletescore(weightd,scored,deletenum);
        initrepairscore(weightr,scorer,repairnum);
        timesd.resize(deletenum);
        timesr.resize(repairnum);


       vector<int> tempwait;
       vector<int> waittime;//  待删除的点 和 对应的 t

       delete1(tempwait,waittime,temphope.routes[t][v],tempretailers,t,v,temphope,zero.T,zero.k);   //目前没更新 capacity(构造路径，不需要capacity检查)；temp是待 补点的集合
       //repair
       while(tempwait.size()!=0)
       {
           repair(temphope,tempwait,waittime,vehiclenum,times,tempretailers);
       }

        //对改变后的路径，进行lp求解
        zero.updatey0(tempretailers);

        int obj0=0,test=0;
        double trans = temphope.sumtrans(times, tempretailers);
        temphope.transcost = trans; //更新运输成本
        //cout<<"新的运输成本为: "<< trans<<endl;
        lp(tempretailers,tempzero,obj0,trans,best,test);
        double detat = obj0-trans;


        if (detat > best && test==1) {
            cout<<" 比最优解好,新的最优解为 "<< detat << endl;//如果比全局好，更新全局最优解
            best = detat;
            hope = temphope;
            retailers = tempretailers;
            zero = tempzero;
        }
        if(test==1) // 加一个test是为了防止    不能解的被暂时接受 // 这个到底有没有用
        {

            if (detat > curbest  )//更新当前最优解
            {
                cout<<"找到更好的解"<<endl;
                curbest = detat;
                curhope = temphope;
                curretailers = tempretailers;
                curzero = tempzero;
            }
            else  // 如果不好，概率接受这个;否则还是hope
            {

                mt19937 rng(std::random_device{}());
                // 创建均匀分布的实例，范围从0到1（注意：1是包含的）
                uniform_real_distribution<double> dist(0.0, 1.0);
                // 生成随机数
                double randomValue = dist(rng);

                if(exp((-tempbest+detat)/temp)>randomValue)
                {
                    // cout<<"概率接受"<<endl;
                    curbest = obj0 - trans;
                    curhope = temphope;
                    curretailers = tempretailers;
                    curzero = tempzero;

                }
                else
                {
                    tempretailers=retailers0;  // 把没改进前的存放了，防止后面拒绝。
                    temphope= hope0;
                    tempzero= zero0;
                    tempbest= best0 ;

                }

            }

        }
        temp =temp*ct; //迭代完毕后降温
        //cout<<"退火成功"<<endl;
        count++;
        segmenti++;
        //在这里更新权重
        if(segmenti == segmentphi)
        {
            segmenti=0;
            //hope.tobeshort(vehiclenum,times,retailers,zero);//贪心repari算子，每隔以恶个segement使用
        }
    }


    //cout<<"ALNS的最大利润为："<< best<<endl;

    // SI improve
    int obj0=0;
    //hope.init(retailers,times,vehiclenum);

    //SI(retailers,zero,obj0,hope.transcost,best);
   // if (obj0>0)
       // cout<<"SI improve后利润为: "<<obj0-hope.transcost<<endl;


    //

   // hope.tobeshort(vehiclenum,times,retailers,zero);





    //
      obj0=0; int test=0;
    double trans = hope.sumtrans(times, retailers);
    hope.transcost = trans; //更新运输成本
    //cout<<"新的运输成本为: "<< trans<<endl;
    lp(retailers,zero,obj0,trans,best,test);
    double detat = obj0-trans;
    cout<<"ALNS的最大利润为："<< detat<<endl;

    obj0=0;

    hope.init(retailers,times,vehiclenum);
    SI(retailers,zero,obj0,hope.transcost,best);
    if (obj0>0)
        cout<<"SI improve后利润为: "<<obj0-hope.transcost<<endl;


    time(&end);
    time_t elapsed = end - begin;
    cout<<"ALNS总运行时间为"<<elapsed<<endl;


    return 0;

    }


