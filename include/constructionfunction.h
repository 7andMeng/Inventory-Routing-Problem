//
// Created by Lenovo on 2024/4/10.
//

#ifndef CLION1_CONSTRUCTIONFUNCTION_H
#define CLION1_CONSTRUCTIONFUNCTION_H

#include "node.h"
#include "route.h"
#include "supplier.h"
#include <math.h>
#include <iostream>
#include <fstream>

bool initial(const string& path, supplier& zero, vector<node>& retailers);
void LEVEL0construction(supplier& zero, vector<node>& retailers); //可以归到类里面其实，但是先这样写
int determineq(supplier zero, node retailer, int t, double ratio_demand);
void  determineratio(supplier zero, vector<node> &retailers,solution &hope);

#endif //CLION1_CONSTRUCTIONFUNCTION_H
