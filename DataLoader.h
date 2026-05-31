//Khai báo
#pragma once
#include "MaxFlowSolver.h"
#include <string>

bool loadGraph(MaxFlowSolver* &solver, int &n, const std::string &filepath = "map_data.txt");