// Định nghĩa
#include <bits/stdc++.h>
#include "MaxFlowSolver.h"

using namespace std;

MaxFlowSolver::MaxFlowSolver(int n) {
    V = n;
    graph.resize(V);
}

const vector<vector<Edge>>& MaxFlowSolver::getGraph() const {
    return graph;
}

void MaxFlowSolver::addEdge(int u, int v, ll cap, string roadName) {
    Edge a = {v, cap, 0, (int)graph[v].size(), roadName};
    Edge b = {u, 0, 0, (int)graph[u].size(), ""};
    graph[u].push_back(a);
    graph[v].push_back(b);
}

bool MaxFlowSolver::bfs(int s, int t, vector<pair<int,int>>& parent) {
    vector<bool> visited(V, false);
    queue<int> q;
    q.push(s);
    visited[s] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int i = 0; i < graph[u].size(); i++) {
            Edge &e = graph[u][i];
            if (!visited[e.to] && e.capacity - e.flow > 0) {
                visited[e.to] = true;
                parent[e.to] = {u, i};
                if (e.to == t) return true;
                q.push(e.to);
            }
        }
    }
    return false;
}

void MaxFlowSolver::saveData(MaxFlowSolver* solver, long long max_flow, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << "===== KẾT QUẢ LUỒNG CỰC ĐẠI =====\n";
    file << "Max Flow: " << max_flow << "\n\n";

    file << "===== CHI TIẾT CÁC CẠNH =====\n";
    file << std::left
         << std::setw(25) << "Tên đường"
         << std::setw(10) << "Luồng"
         << std::setw(12) << "Sức chứa"
         << "Trạng thái\n";
    file << std::string(60, '-') << "\n";

    const auto& g = solver->getGraph();
    for (int u = 0; u < (int)g.size(); u++) {
        for (const auto& e : g[u]) {
            if (e.name.empty() || e.capacity == 0) continue;
            std::string status = (e.flow >= e.capacity) ? "ÙN TẮC" : "Bình thường";
            file << std::left
                 << std::setw(25) << e.name
                 << std::setw(10) << e.flow
                 << std::setw(12) << e.capacity
                 << status << "\n";
        }
    }

    file << "\n===== ĐƯỜNG BỊ ÙN TẮC =====\n";
    bool found = false;
    for (int u = 0; u < (int)g.size(); u++) {
        for (const auto& e : g[u]) {
            if (!e.name.empty() && e.capacity > 0 && e.flow >= e.capacity) {
                file << "- " << e.name
                     << " (Luồng: " << e.flow
                     << " / Sức chứa: " << e.capacity << ")\n";
                found = true;
            }
        }
    }
    if (!found) file << "Không có đường nào bị ùn tắc.\n";
}

ll MaxFlowSolver::maxFlow(int s, int t) {   
    ll totalFlow = 0;
    vector<pair<int,int>> parent(V);
    while (bfs(s, t, parent)) {
        ll path_flow = LLONG_MAX;
        int v = t;
        while (v != s) {
            int u = parent[v].first;
            int idx = parent[v].second;
            path_flow = min(path_flow, graph[u][idx].capacity - graph[u][idx].flow);
            v = u;
        }
        v = t;
        while (v != s) {
            int u = parent[v].first;
            int idx = parent[v].second;
            graph[u][idx].flow += path_flow;
            int rev_idx = graph[u][idx].rev;
            graph[v][rev_idx].flow -= path_flow;
            v = u;
        }
        totalFlow += path_flow;
    }
    return totalFlow;
}