
#include "SI.h"
#include "node.h"
using namespace  std;


void SI(vector<node>retailers,supplier zero, int &obj0,int trans,int best)
{

    int s =zero.S;//保质期  0,1,... S-1 ?
    int vnum = zero.k;
    int inum = retailers.size();
    int Times = zero.T;


    GRBEnv env2 = GRBEnv(true);
    env2.set("LogFile", "mip1.log");
    env2.set(GRB_IntParam_OutputFlag, 0); //控制台输出关闭
    env2.start();
    GRBModel model2 = GRBModel(env2);

    //决策变量


    //（12） I


    vector<vector<vector<GRBVar>>> I(inum);
    for (int i = 0; i < inum; ++i) {
        I[i].resize(Times);
        for (int j = 0; j < Times; ++j) {
            I[i][j].resize(s);
            for (int k = 0; k <= min(j, s - 1); ++k) {
                string varName = "I_" + to_string(i) + "_" + to_string(j) + "_" + to_string(k);
                // Adding variables to the model, each named "I" and within the range [0, +inf)
                I[i][j][k] = model2.addVar(0.0, GRB_INFINITY, 0.0, GRB_CONTINUOUS, varName);
            }
        }
    }
    model2.update();

    //（14） W

    vector<vector<vector<GRBVar>>> W(inum);
    for (int i = 0; i < inum; ++i) {
        W[i].resize(Times);
        for (int j = 0; j < Times; ++j) {
            W[i][j].resize(s);
            for (int k = 0; k <= min(j, s - 1); ++k) {
                string varName = "W_" + to_string(i) + "_" + to_string(j) + "_" + to_string(k);
                // Adding variables to the model, each named "I" and within the range [0, +inf)
                W[i][j][k] = model2.addVar(0.0, GRB_INFINITY, 0.0, GRB_CONTINUOUS, varName);
            }
        }
    }
    model2.update();


    //（27） b
    vector<vector<GRBVar>> b(inum);
    for(int i =0; i<=inum-1;i++)
    {
        b[i].resize(Times);
        for(int j =0;j<= Times-1 && j<= s-1;j++)
        {
            string varName = "b_" + to_string(i) + "_" + to_string(j) ;
            // Adding variables to the model, each named "I" and within the range [0, +inf)
            b[i][j] = model2.addVar(0.0, GRB_INFINITY, 0.0, GRB_CONTINUOUS, varName);
        }
    }
    model2.update();



    // (26) q
    vector<vector<vector<vector<GRBVar>>>>  q(vnum);

    for(int a =0; a< vnum;a++)
    {
        q[a].resize(inum);

        for(int i =0; i< inum ;i ++)
        {
            q[a][i].resize(Times);

            for(int j =0;j < Times; j++)
            {
                int Tst = min(Times-1, j+s-1)  ;
                q[a][i][j].resize(Tst+2); //这步不知道对不对
                for(int m = j; m<=Tst+1;m++) // 下标是 j开始（t） 到 Tst+1,总数组用 +2 序号可以到+1
                {
                    string varName = "q_" +to_string(a) + "_"+ to_string(i) + "_" + to_string(j)  +"_" + to_string(m);
                    q[a][i][j][m] = model2.addVar(0.0, GRB_INFINITY, 0.0, GRB_CONTINUOUS, varName);
                }
            }

        }
    }
    model2.update();
    // 0 -1 决策变量

    //（77）  deta
    vector<vector<vector<GRBVar>>> deta(vnum);
    for(int a =0; a< vnum;a++) {
        deta[a].resize(inum);

        for (int i = 0; i < inum; i++) {
            deta[a][i].resize(Times);

            for (int j = 0; j < Times; j++) {
                string varName = "deta_" +to_string(a) + "_" + to_string(i) + "_" + to_string(j) ;
                deta[a][i][j]= model2.addVar(0,1,0,GRB_BINARY, varName);;

            }
        }
    }
    model2.update();



    //（78） gama
    vector<vector<vector<GRBVar>>> gama(vnum);
    for(int a =0; a< vnum;a++) {
        gama[a].resize(inum);

        for (int i = 0; i < inum; i++) {
            gama[a][i].resize(Times);

            for (int j = 0; j < Times; j++) {
                string varName = "deta_" +to_string(a) + "_" + to_string(i) + "_" + to_string(j) ;
                gama[a][i][j]= model2.addVar(0,1,0,GRB_BINARY, varName);;

            }
        }
    }

    model2.update();



    // 约束

    // （76）
    GRBLinExpr cons76;
    for(int i =0 ; i<inum;++i)
    {
        for(int j =0 ;j < Times;j++)
        {
            cons76.clear();
            for(int a =0; a< vnum;a++)
            {
                cons76 += gama[a][i][j]-deta[a][i][j]+ retailers[i].yi[j][a];
            }
            model2.addConstr(cons76<=1);
        }
    }
    model2.update();

    //(75)
    GRBLinExpr cons75;
    int beta =1;
    for(int a =0;a<vnum;a++)
    {
        for(int j =0; j< Times;j++)
        {
            cons75.clear();
            for(int i=0;i<inum;i++)
            {
                cons75+= gama[a][i][j]+ deta[a][i][j];
            }
            model2.addConstr(cons75<=beta);
        }
    }

    //(74)

    for(int a =0;a<vnum;a++) {
        for (int i = 0; i < inum; i++) {
            for (int j = 0; j < Times; j++) {
                model2.addConstr(gama[a][i][j]<=zero.y0[j][a]);
            }
        }
    }

    //(73)
    for(int a =0;a<vnum;a++) {
        for (int i = 0; i < inum; i++) {
            for (int j = 0; j < Times; j++) {
                model2.addConstr(deta[a][i][j]<= retailers[i].yi[j][a]);
            }
        }
    }

    //（72）
    for(int a =0;a<vnum;a++) {
        for (int i = 0; i < inum; i++) {
            for (int j = 0; j < Times; j++) {
                model2.addConstr(gama[a][i][j]<=1-retailers[i].yi[j][a]);
            }
        }
    }

    //（71）
    GRBLinExpr cons71;
    for(int a =0;a<vnum;a++) {
        for (int j = 0; j < Times; j++) {

            cons71.clear();
            int Tst2 = min(Times-1, j+s-1) ;
            for(int i =0; i< inum;i++)
            {
                for(int m=j;m<=Tst2+1;m++)
                {
                    cons71+= q[a][i][j][m];
                }
            }
            model2.addConstr(cons71<=zero.y0[j][a]*zero.capacity);
        }
    }
    model2.update();

    // 70
    GRBLinExpr cons70;
    for(int a =0;a<vnum;a++) {
        for (int i = 0; i < inum; i++) {
            for (int j = 0; j < Times; j++) {
                cons70.clear();
                int Tst3 = min(Times-1, j+s-1) ;
                for(int m =j;m<=Tst3+1;m++)
                {
                    cons70+= q[a][i][j][m];
                }
                model2.addConstr(cons70<=retailers[i].maxlevel*(retailers[i].yi[j][a]-deta[a][i][j]+gama[a][i][j]));
            }
        }
    }


    // 5
    GRBLinExpr demand5;
    for(int i =0 ; i <= inum-1;i++) {
        for (int j = 0; j <= Times - 1; j++) {
            demand5.clear();
            for(int k =0; k<=s-1&&k<=j;k++)
                demand5 += W[i][j][k];
            model2.addConstr(demand5 == retailers[i].demand[j]);
        }
    }

    // 19  这个时候 t>s , 初始库存要不使用完，要不烂完了
    GRBLinExpr cons19;

    for(int i =0 ; i <= inum-1;i++) {
        for (int j = 0; j <= Times-1; j++) {
            for(int k=0;k<=s-1&& k<j; k++) // =j的涉及到 I0在约束20里面有提及
            {
                cons19.clear();
                if(j-k>=0)
                {
                    for(int a=0;a<vnum;a++)
                    {
                        int Tst4 = min(Times-1, j-k+s-1) ;// 要对应成 j-k+s-1
                        for(int m=j+1;m<=Tst4+1;m++)
                        {
                            cons19+= q[a][i][j-k][m];
                        }
                    }
                    model2.addConstr(I[i][j][k]==cons19);
                }
            }
        }
    }

    //20   这个约束有点奇怪
    GRBLinExpr cons20,const20;

    for(int i =0 ; i <= inum-1;i++) {
        for (int j = 0; j <= s-1; j++) { //这个是 t
            for(int k=0;k<=s-1; k++)  // for(int k=0;k<=s-1&& j<=k; k++)
            {
                cons20.clear();
                const20.clear();
                if(k==j)
                {

                    for(int tempt =0; tempt<=j;tempt++)
                    {
                        const20 +=b[i][tempt];
                    }

                    for(int a=0;a<vnum;a++)
                    {
                        int Tst4 = min(Times-1, s-1) ;
                        //这里需要用 0时期的 Tst，这是与之前的不一样的
                        for(int m=j+1;m<=Tst4+1;m++)
                        {

                            cons20+= q[a][i][0][m];// 只有 0时候的补货，才会影响这个约束
                        }

                    }

                    model2.addConstr(I[i][j][k]==cons20-const20+retailers[i].I0);

                }
            }

        }

    }


    //21
    GRBLinExpr cons21;
    for(int i =0 ; i <= inum-1;i++) {
        for (int j = 0; j <= Times - 1; j++) {
            for (int k = 0; k <= s - 1 && k < j; k++)
            {
                cons21.clear();
                for(int a =0; a<vnum;a++)
                {
                    cons21 += q[a][i][j-k][j];//这个 -k不知道有没有问题
                }
                model2.addConstr(W[i][j][k]==cons21);
            }
        }
    }

    model2.update();



    //22
    GRBLinExpr cons22;

    for(int i =0 ; i <= inum-1;i++) {
        for (int j = 0; j <= s-1; j++) { //这个是 t
            for(int k=0;k<=s-1; k++)  //
            {
                cons22.clear();
                if(k==j)
                {
                    for(int a=0;a<vnum;a++)
                    {
                        cons22 += q[a][i][0][j];
                    }

                    model2.addConstr(W[i][j][k]==cons22+b[i][j]);
                }

            }
        }
    }



    //23
    GRBLinExpr cons23,consI23;
    for(int i =0 ; i <= inum-1;i++) {
        for (int j = 0; j <= Times - 1; j++) {

            cons23.clear();
            consI23.clear();
            for(int a=0;a<vnum;a++)
            {
                int Tst5 = min(Times-1, j+s-1) ;
                for(int m=j+1;m<=Tst5+1;m++)
                    cons23 += q[a][i][j][m];
            }

            if(j==0)
            {
                model2.addConstr(retailers[i].I0+cons23<=retailers[i].maxlevel);
            }
            else
            {
                for(int k =0; k<=s-2 && k<=j-1;k++) //这里的j-1和j是一样的，感觉
                {
                    consI23 += I[i][j-1][k];
                }
                model2.addConstr(cons23+consI23<=retailers[i].maxlevel);
            }
        }
    }

    model2.update();
    //添加目标函数


    GRBLinExpr obj1,obj2 ;
    for(int i =0 ; i <= inum-1;i++) {
        for (int j = 0; j <= Times - 1; j++) {
            for(int k = 0; k<=s-1&&k<=j;k++)
            {
                obj1 += retailers[i].price[k]*W[i][j][k] - retailers[i].Icost*I[i][j][k];
            }
            for(int a =0; a<vnum;a++)
            {
                obj2 += deta[a][i][j]*retailers[i].remove[j][a]-gama[a][i][j]*retailers[i].insert[j][a];
            }
        }
    }


    model2.setObjective(obj1+obj2,GRB_MAXIMIZE);
    model2.update();



    try{
        model2.optimize();
        //如果目前是最好的，再把模型写进去

        obj0= model2.get(GRB_DoubleAttr_ObjVal);
        if(obj0-trans>best)
        {
            //model2.write("C:\\Users\\Lenovo\\Desktop\\IRP\\src\\lp.lp");
            //model2.write("C:\\Users\\Lenovo\\Desktop\\IRP\\src\\lp.sol");
           // cout<<"SI求解成功,值"<<obj0<<endl;

        }
        //cout<<"SI求解成功,其obj0为"<<obj0<<endl;
    }
    catch (...)
    {
        cout<<"SI求解失败"<<endl;
    }

}

double oneroutetrans(vector<int> route, vector<node> retailers) //t决策时期的trans
{

    double sum =0;
    int nodenum = route.size();

    if (nodenum == 0)
            sum = sum;
    else {
            int a = 0;
            int b = nodenum - 1;
            //两端距离
            sum = sum + retailers[route[a] - 1].distance[0] + retailers[route[b] - 1].distance[0];
            //中间距离
            if (a < b) {
                while (a != b) {
                    sum = sum + retailers[route[a] - 1].distance[route[a + 1]];
                    a++;
                }
            }
        }



    return sum;
}


