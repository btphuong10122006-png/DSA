//Khai báo
#pragma once
#include <bits/stdc++.h>
typedef long long ll;

struct Edge {
    int to;
    ll capacity, flow;
    int rev;
    std::string name;
};

class MaxFlowSolver {
private:
    int V;
    std::vector<std::vector<Edge>> graph;
public:
    MaxFlowSolver(int n);
    void addEdge(int u, int v, ll cap, std::string roadName);
    void saveData(MaxFlowSolver* solver, long long max_flow, const std::string& filename);
    bool bfs(int s, int t, std::vector<std::pair<int,int>>& parent);
    ll maxFlow(int s, int t);    
    const std::vector<std::vector<Edge>>& getGraph() const;
};