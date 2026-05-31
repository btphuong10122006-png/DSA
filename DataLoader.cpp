#include "DataLoader.h"
#include <fstream>
using namespace std;

bool loadGraph(MaxFlowSolver* &solver, int &n, const std::string &filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) return false;

    int m;
    if (!(file >> n >> m)) return false;

    MaxFlowSolver* newSolver = new MaxFlowSolver(n);

    for (int i = 0; i < m; i++) {
        int u, v;
        ll cap;
        std::string name;
        if (!(file >> u >> v >> cap >> name)) {
            delete newSolver;
            return false;
        }
        newSolver->addEdge(u, v, cap, name);
    }

    if (solver) delete solver;
    solver = newSolver;
    return true;
}