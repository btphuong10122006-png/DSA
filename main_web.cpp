#include "crow_all.h"
#include "MaxFlowSolver.h"  
#include "DataLoader.h"       
#include <fstream>
#include <vector>
#include <chrono>

using namespace std;

int main() {
    crow::SimpleApp app;
    MaxFlowSolver* solver = nullptr;
    int n = 0;

    // 1. Route trả về giao diện chính
    CROW_ROUTE(app, "/")([](){
        auto page = crow::mustache::load_text("index.html");
        return page;
    });

    // 2. API tính toán Max Flow
    CROW_ROUTE(app, "/api/solve").methods("POST"_method)([&](const crow::request& req){
        auto x = crow::json::load(req.body);
        if (!x) return crow::response(400);

        int source = x["source"].i();
        int sink = x["sink"].i();

        // Kiểm tra nếu source hoặc sink là số âm
        if (source < 0 || sink < 0) {
            crow::json::wvalue err;
            err["error"] = "LỖI SINK or SOURCE LÀ SỐ ÂM";
            return crow::response(400, err);
        }

        // Load lại đồ thị để reset luồng trước khi tính và cập nhật số đỉnh n
        if (!loadGraph(solver, n)) {
            crow::json::wvalue err;
            err["error"] = "LỖI LOAD MAP";
            return crow::response(500, err);
        }

        // Kiểm tra nếu SINK vượt quá kích thước của map (Index chạy từ 0 đến n-1)
        if (sink >= n) {
            crow::json::wvalue err;
            err["error"] = "LỖI SINK VƯỢT QUÁ KÍCH THƯỚC MAP";
            return crow::response(400, err);
        }

        // Đo thời gian thực thi thuật toán
        auto t_start = std::chrono::high_resolution_clock::now();
        ll max_flow = solver->maxFlow(source, sink); 
        auto t_end = std::chrono::high_resolution_clock::now();

        double elapsed_us = std::chrono::duration<double, std::micro>(t_end - t_start).count();
        double elapsed_ms = elapsed_us / 1000.0;

        // Lưu kết quả ra file txt
        solver->saveData(solver, max_flow, "result.txt");

        // Lấy danh sách đường ùn tắc 
        crow::json::wvalue res;
        res["max_flow"] = max_flow;
        res["exec_time_us"]  = elapsed_us;  
        res["exec_time_ms"]  = elapsed_ms;   
        // Trích xuất dữ liệu đường bị nghẽn
        int count = 0;
        for (int u = 0; u < n; u++) {
            for (auto &e : solver->getGraph()[u]) { 
                if (!e.name.empty() && e.capacity > 0 && e.flow > 0) {
                    res["congested"][count]["name"] = e.name;
                    res["congested"][count]["flow"] = e.flow;
                    res["congested"][count]["cap"] = e.capacity;
                    count++;
                }
            }
        }
        return crow::response(200, res);
    });

    app.port(18080).multithreaded().run();
}