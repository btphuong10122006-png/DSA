#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include "MaxFlowSolver.h"

using namespace std;

// Hàm tự động sinh đồ thị và lưu ra file
void generateLargeGraphData(int V, int E, const string& filename) {
    ofstream file(filename);
    file << V << " " << E << "\n";
    for (int i = 0; i < E; ++i) {
        int u = rand() % V;
        int v = rand() % V;
        while (u == v) v = rand() % V; 
        
        long long cap = (rand() % 500) + 10; // Sức chứa ngẫu nhiên 10 - 500
        string roadName = "Street_Auto_" + to_string(i);
        file << u << " " << v << " " << cap << " " << roadName << "\n";
    }
    file.close();
}

// Hàm chạy kịch bản kiểm thử tự động
void runPerformanceTest(int V, int E, const string& filename) {
    cout << "Testing with " << V << " vertices, " << E << " edges ---\n";
    
    //Sinh dữ liệu mẫu
    generateLargeGraphData(V, E, filename);
    
    //Nạp dữ liệu vào Solver
    MaxFlowSolver solver(V);
    ifstream file(filename);
    int n, m;
    file >> n >> m;
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long cap;
        string name;
        file >> u >> v >> cap >> name;
        solver.addEdge(u, v, cap, name);
    }
    file.close();

    //Performance test
    int source = 0;
    int sink = V - 1;
    
    auto start = chrono::high_resolution_clock::now();
    long long max_flow = solver.maxFlow(source, sink);
    auto end = chrono::high_resolution_clock::now();
    
    double elapsed_ms = chrono::duration<double, milli>(end - start).count();
    
    cout << "=> Result:\n";
    cout << "   - Max Flow: " << max_flow << "\n";
    cout << "   - Execution Time: " << elapsed_ms << " ms\n\n";
}

int main() {
    srand(time(0));
    cout << "Automated Test Script\n\n";
    
    //Mạng lưới small 
    runPerformanceTest(500, 6000, "test_500.txt");
    
    //Mạng lưới medium
    runPerformanceTest(3000, 18000, "test_3000.txt");
    
    //Mạng lưới large
    runPerformanceTest(10000, 50000, "test_10000.txt");
    
    cout << "FINISHED\n";
    return 0;
}