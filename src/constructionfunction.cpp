
#include "constructionfunction.h"


bool initial(const string& path, supplier& zero, vector<node>& retailers) // 初始化节点
{
    ifstream instance(path);
    if (!instance) {
        cerr << "Fail to open instance" << endl;
        return false;
    }
    cerr << "Load instance successful" << endl;
    instance >> zero;
    for(int i = 1; i <= zero.num; i++) {
        node temp(instance, i, zero.T, zero.S);
        retailers.push_back(temp);
    }
    return true;
}


void LEVEL0construction(supplier& zero, vector<node>& retailers) //初始化库存水平 h w 等参数   以及  reallevel
{

    int times = zero.T;  //时期
    int life =  zero.S;
    int num = zero.num;



    //初始化ageproduct和demand product：先用0构建一个矩阵出来
    vector<int> a;
    for(int t=1; t<=life; t++)
    {
        a.push_back(0);
    }
    for (int i = 0; i <= times - 1; i++) {
        retailers[0].Ageproduct.push_back(a);
    }
    retailers[0].Ageproductconsume = retailers[0].Ageproduct;
    //把用0初始化的复制一遍  这里的点0是id=1的retailer
    for (int i =1; i <= num-1; i++)
    {
        retailers[i].Ageproduct = retailers [i-1].Ageproduct;
        retailers[i].Ageproductconsume = retailers[i].Ageproduct;
    }
    //然后根据 I 0来

    for (int n =1; n <= num; n++) { //遍历 n个节点
        int q =retailers[n-1].I0;
        for (int i = 0, j = 0; i <= life - 1 && i <= times - 1; i++, j++) {
            int consume = 0; //消耗量
            retailers[n-1].Ageproduct[i][j] = retailers[n-1].Ageproduct[i][j] + q;
            consume = min(-retailers[n-1].currentdemand[i], q);
            int zz = retailers[n-1].currentdemand[i] + q;
            retailers[n-1].currentdemand[i] = min(retailers[n-1].currentdemand[i] + q, 0);
            retailers[n-1].Ageproductconsume[i][j] = retailers[n-1].Ageproductconsume[i][j] + consume;
            q = max(0, zz); // 继承到下一个阶段的补货量
        }
    }

    //计算 Hi: 下一时间段可用的库存 从 t=0开始
    for(int i =0;i <= num-1;i++)
    {
        int demandsum = 0; //用来计算demand的前缀和
        retailers[i].H.push_back(retailers[i].I0);   //下标为0时为I0
        for(int t =1;t<= times;t++)
        {
            demandsum =demandsum + retailers[i].demand[t-1];
            if(t< life) {                          //这里小于，是因为  下个时间会用到这个库存，下一个时间腐烂的，已经不能要了
                retailers[i].H.push_back(max(0, retailers[i].I0 - demandsum));
            }
            else
                retailers[i].H.push_back(0);
        }
    }

    for(int i =0; i<= num-1;i++ )     //计算 w 和 i,注意这里的遍历，要遍历  num，后续检查一下看看能不能改成直接遍历vector
    {


        //初始化level
        int sum =0;
        retailers[i].wi.push_back(0); // t =0时候，认为消耗为0；
        for(int t =1;t<= times;t++)
        {
            retailers[i].wi.push_back(min(retailers[i].H[t-1],retailers[i].demand[t-1])); // 注意这里的demand的第一个是指t=1的时候，所以要减去1
            sum = sum + retailers[i].wi[t];
            if(t<= life)
            {
                retailers[i].level.push_back(max(retailers[i].I0 - sum, 0));
            }
            else {
                retailers[i].level.push_back(0);
            }
        }
        retailers[i].level0 =retailers[i].level;
    }

    //初始化 reallevel t=1
    for(int i =0; i<= num-1;i++ )
    {
        retailers[i].reallevel.push_back(retailers[i].I0-retailers[i].demand[0]);
        for(int t =1 ;t <= times-1;t++)
        {
            if(t<life)    //这里如果reallevel为负，过期了也视为0，是没错的，因为后面的更新对于不同的负数是分别补充的
                retailers[i].reallevel.push_back(retailers[i].reallevel[t-1]-retailers[i].demand[t]);
            else //如果过期了，先变成0，再减去demand
                retailers[i].reallevel.push_back(-retailers[i].demand[t]);
        }
        retailers[i].reallevel0 = retailers[i].reallevel;
    }
}


int determineq(supplier zero, node retailer, int t, double ratio_demand)        //确定 t时期每个节点的补货量
{

    double vcapacity = zero.capacity;
    int nodecapacity = retailer.maxlevel;
    int q;
    if(t==1)
        q= min(ratio_demand*(nodecapacity-retailer.I0),vcapacity);
    else if(t==zero.T)
    {
        if(retailer.reallevel[t-1]<=0)
            q= - retailer.reallevel[t-1];
        else
            q=0;
    }//优化的地方

    else
        q= min(ratio_demand*(nodecapacity-retailer.level[t-2]),vcapacity); //

    return q;
}

void  determineratio(supplier zero, vector<node> &retailers,solution & hope)  //把最好的 retailers和hope找出来返回，以及对应的参数
{

    double ratio_demand = 1;
    double bestratio = 1.0;
    int bestlook = 0;  //记录最好的参数

    vector<node> feasible;

    int life = zero.S;
    int num = zero.num;
    int times = zero.T;

    vector<node> temp; //存储将与最好的 解比较的  对象
    solution hopetemp;


    vector<node> besttemp = retailers;
    solution besthopetemp = hope;
    //为了 besttemp 一开始不空

    while (ratio_demand > 0) {
        int look_ahead = 1;
        while (look_ahead <= life) {
            temp = retailers;
            hopetemp = hope;
            int judgeinsert = 0;//判断车辆路径可行性的
            int judgedemand = 1;  //1 可行 0 不可行

            for (int t = 1; t <= times && judgeinsert == 0&& judgedemand == 1; t++) {
                //计算pai
                for (int i = 1; i <= num && judgeinsert == 0&& judgedemand == 1; i++) {
                    //确定补货量
                    int q = determineq(zero, temp[i - 1], t, ratio_demand);
                    //cout<<q<<endl;
                    temp[i - 1].q.push_back(q);
                    int pai = 0;
                    //计算不补货的紧急程度
                    for (int p = t; p <= times && p <= t + look_ahead; p++) {
                        if (temp[i - 1].reallevel[p - 1] < 0)
                            pai++;
                    }
                    temp[i - 1].pai.push_back(pai);
                }

                //路径的插入操作
                //对暂时的 temp 和 hope temp 引用操作
                if(judgedemand==1)
                {

                    judgeinsert = judgeinsert + zero.insert(temp, hopetemp, t);

                    for (int i = 1; i <= num && judgedemand ==1 &&judgeinsert ==0; i++)
                    {
                        temp[i - 1].updatereallevel(zero, t, temp[i-1].q[t-1]);
                        temp[i - 1].determineageproduct(zero, t, temp[i-1].q[t-1]);
                        if(temp[i-1].currentdemand[t-1]<0)
                        {
                            judgedemand =0;
                        }
                    }
                }
            }



           if (judgeinsert == 0&&judgedemand==1)
           {
                //更新最好的解；=》使用到 两个维护的矩阵了(根据当前最好的hope 和 retailers存储的补货量{从而得到ageproduct}去比较？)
                int judge = besthopetemp.goodornot(hopetemp, besttemp, temp, zero);
                if (judge == 2) //车辆可行的情况下，又好，就更新
                {
                    cout << "找到更好的可行解" << endl;
                    bestratio = ratio_demand;
                    bestlook = look_ahead;
                    besthopetemp = hopetemp; //solution
                    besttemp = temp;  // retailer
                    //judge ==1 都不变
                }
            }


            look_ahead++;
        }

        ratio_demand = ratio_demand - 0.01;
    }
    hope = besthopetemp;
    retailers = besttemp;
    cout << bestratio << endl << bestlook << endl;
}









