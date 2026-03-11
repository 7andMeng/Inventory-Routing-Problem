
#include  "gurobi_c++.h"
#include "node.h"
using namespace  std;
void lp(vector<node>retailers,supplier zero,int&obj0,int trans,int best,int &test)
{
    int s =zero.S;//保质期
    int vnum = zero.k;
    int inum = retailers.size();
    int Times = zero.T;

    //计算 y0
    vector<vector<int>> y0;


    GRBEnv env = GRBEnv(true);
    env.set("LogFile", "mip1.log");
    env.set(GRB_IntParam_OutputFlag, 0); //控制台输出关闭
    env.start();
    GRBModel model = GRBModel(env);
    //声明 环境 和 模型         可不可以传递进来模型呢？

    //连续决策变量

    //消耗后的水平 I i t s   : 大于等于0的连续变量

    vector<vector<vector<GRBVar>>> I(inum);
    for (int i = 0; i < inum; ++i) {
        I[i].resize(Times);
        for (int j = 0; j < Times; ++j) {
            I[i][j].resize(s);
            for (int k = 0; k <= min(j, s - 1); ++k) {
                string varName = "I_" + to_string(i) + "_" + to_string(j) + "_" + to_string(k);
                // Adding variables to the model, each named "I" and within the range [0, +inf)
                I[i][j][k] = model.addVar(0.0, GRB_INFINITY, 0.0, GRB_CONTINUOUS, varName);
            }
        }
    }
    model.update();



    // w  每个时期的消耗量
    vector<vector<vector<GRBVar>>> W(inum);
    for (int i = 0; i < inum; ++i) {
        W[i].resize(Times);
        for (int j = 0; j < Times; ++j) {
            W[i][j].resize(s);
            for (int k = 0; k <= min(j, s - 1); ++k) {
                string varName = "W_" + to_string(i) + "_" + to_string(j) + "_" + to_string(k);
                // Adding variables to the model, each named "I" and within the range [0, +inf)
                W[i][j][k] = model.addVar(0.0, GRB_INFINITY, 0.0, GRB_CONTINUOUS, varName);
            }
        }
    }
    model.update();



    // q  每辆车每个时期给每个点的补货，四维数组 k i t s 这样  its在一起感觉和前面的好乘在一起  但是因为这里是 只考虑 补最新鲜的，所以只是三维，s那里一直是1

    vector<vector<vector<GRBVar>>> q(vnum);
    for (int a = 0; a <= vnum-1; ++a) {
        q[a].resize(inum);
        for (int i = 0; i < inum; ++i) {
            q[a][i].resize(Times);
            for (int j = 0; j<=Times-1; ++j) {
                string varName = "q_" + to_string(a) + "_" + to_string(i) + "_" + to_string(j);
                // Adding variables to the model, each named "I" and within the range [0, +inf)
                q[a][i][j] = model.addVar(0.0, GRB_INFINITY, 0.0, GRB_CONTINUOUS, varName);
            }
        }
    }

    model.update();



// 添加约束


    //与retailer处水平相关的约束，对应模型中 （4）
    GRBLinExpr retailer4;
    for(int i =0 ; i <= inum-1;i++)
    {
        for(int j =0; j<= Times -1;j++)
        {
            for(int k =0; k<=s-1 && k<=j ;k++)
            {

                retailer4.clear();
                for(int a =0; a<=vnum-1;a++)
                    retailer4 += q[a][i][j];

                if(j==0) //j=0, k 也肯定是0
                {
                    model.addConstr(I[i][j][k]==retailers[i].I0+retailer4-W[i][j][k]);
                }
                else if(k ==0)  // 第二个时期的 k ==0时候
                {
                    model.addConstr(I[i][j][k]==retailer4-W[i][j][k]);
                }
                else //   k不是0只能继承，因为只补充最新鲜的货
                    model.addConstr(I[i][j][k]==I[i][j-1][k-1]-W[i][j][k]);
            }
        }
    }



    //约束 5
    GRBLinExpr demand5;
    for(int i =0 ; i <= inum-1;i++) {
        for (int j = 0; j <= Times - 1; j++) {

            demand5.clear();
            for(int k =0; k<=s-1&&k<=j;k++)
                demand5 += W[i][j][k];

            model.addConstr(demand5 == retailers[i].demand[j]);
        }

    }



    // 约束6
    GRBLinExpr I6,q6;

    for(int i =0 ; i <= inum-1;i++)
    {
        for (int j = 0; j <= Times - 1; j++)
        {
            I6.clear();
            q6.clear();
            for(int a =0; a<=vnum-1;a++)
            {
                q6 += q[a][i][j];
            }
            if(j==0)
            {
                model.addConstr(retailers[i].I0+q6<=retailers[i].maxlevel);

            }
            else
            {
                for(int k =0; k<=s-2 && k<=j-1;k++) //这里的j-1和j是一样的，感觉
                {
                    I6 += I[i][j-1][k];
                }
                model.addConstr(I6+q6<=retailers[i].maxlevel);

            }
        }
    }




    //MCF 约束 1
    GRBLinExpr MCF1;
    for(int i =0 ; i <= inum-1;i++) {
        for(int a =0; a<=vnum-1;a++)
        {
            for (int j = 0; j <= Times - 1; j++)
            {
                MCF1.clear();

                MCF1 = q[a][i][j];

                model.addConstr(MCF1<=retailers[i].maxlevel*retailers[i].yi[j][a]);

            }

        }

    }






    //MCF 约束 2
    GRBLinExpr MCF2  ;
    for(int a =0; a<=vnum-1;a++)
    {
        for (int j = 0; j <= Times - 1; j++) {
            MCF2.clear();

            for(int i =0 ; i <= inum-1;i++) {

                MCF2 += q[a][i][j];

            }
            model.addConstr(MCF2<=zero.capacity*zero.y0[j][a]);


        }
    }



    //目标函数
    GRBLinExpr obj ;
    for(int i =0 ; i <= inum-1;i++) {
        for (int j = 0; j <= Times - 1; j++) {
            for(int k = 0; k<=s-1&&k<=j;k++)
            {
                obj += retailers[i].price[k]*W[i][j][k] - retailers[i].Icost*I[i][j][k];
            }
        }
    }
    model.setObjective(obj,GRB_MAXIMIZE);

    model.update();



    //开始求解

    try{
        model.optimize();
        obj0= model.get(GRB_DoubleAttr_ObjVal);
        if(obj0-trans>best)
        {
            model.write("C:\\Users\\Lenovo\\Desktop\\IRPALNS\\src\\lp.lp");
            model.write("C:\\Users\\Lenovo\\Desktop\\IRPALNS\\src\\lp.sol");
        }

        test=1;

       // cout<<"lp求解成功,其obj0为"<<obj0<<endl;
    }
    catch (...)
    {
        //cout<<"lp求解失败"<<endl;
        test=0;
    }

    //cout<<" 求解结果"<< obj0<<endl;




}