// 车辆类，也代表每一条路径
#ifndef CLION1_ROUTE_H
#define CLION1_ROUTE_H


class route {

    int id; //车辆编号
    int capacity;//车辆容量
    // list<int> R; // 路径



    void exchange(); //交换节点
    //void delete(); //删除节点
    void add(); //插入节点
};

#endif