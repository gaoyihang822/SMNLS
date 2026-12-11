#include <iostream>
#include "Graph.h"
#include "Solution.h"
#include "AGENS.h"
#include "file.h"
#include "iostream"
#include <fstream>
#include <cstdlib>
#include <filesystem>
using namespace std;
const string ALGORITHM_NAME = "SMNLS";
const int FIXED_TIME_LIMIT_SECONDS = 100;
int main(int argc, char** argv) {
    // 读取运行参数。
    if (argc < 4) {
        cout << "用法: " << argv[0] << " <实例文件> <种子> <时间限制> [输出目录]" << endl;
        cout << "示例: " << argv[0] << " /path/to/494_bus.mtx.rnd 1 3600 output" << endl;
        return 1;
    }
    string instance_file = argv[1];
    int seed = atoi(argv[2]);
    const int time_limit = FIXED_TIME_LIMIT_SECONDS;
    string output_dir = (argc >= 5) ? argv[4] : "output";
    // 准备输出目录。
    std::error_code mkdir_error;
    std::filesystem::create_directories(output_dir, mkdir_error);
    if (mkdir_error) {
        cerr << "无法创建输出目录: " << output_dir << ": " << mkdir_error.message() << endl;
        return 1;
    }
    char fixed_time_arg[] = "100";
    char* solver_argv[] = {argv[0], argv[1], argv[2], fixed_time_arg};
    Param Parameters(4, solver_argv);
    // 读取图实例。
    Graph* G = Graph::GetGraph();
    G->GraphInit(Parameters.File_In);
    G->fname = Parameters.File_Name;
    // 初始化搜索对象。
    srand(Parameters.rseed);
    Solution Sol(Parameters, Parameters.rseed);
    file = Parameters.File_Name;
    if (Parameters.InitMethod == "HCluster") Sol.Timer->StartClock();
    AGENS A(20);
    string full_path = Parameters.File_Name;
    string instance_name = full_path.substr(full_path.find_last_of("/\\") + 1);
    string debug_file = output_dir + "/" + instance_name + "_debug.txt";
    Sol.InitDebugFile(debug_file);
    // 构造初始解。
    if (Parameters.InitMethod != "HCluster")Sol.Timer->StartClock();
    if (Parameters.InitMethod == "Random")Sol.GenerateInitSol_Random();
    else if (Parameters.InitMethod == "Greedy")Sol.GenerateInitSol_Greedy();
    else if (Parameters.InitMethod == "C1")Sol.GenerateInitSol_C1(Parameters.alpha);
    else if (Parameters.InitMethod == "C2")Sol.GenerateInitSol_C2(Parameters.alpha);
    else if (Parameters.InitMethod == "HCluster") {
        Sol.GenerateInitSol_HCluster();
    }
    else if (Parameters.InitMethod == "Check") {
        if (Sol.CheckBestSolution()) {
            std::cout << "Right Solution" << std::endl;
            std::cout << "---------------------------------------" << std::endl;
            return 0;
        }
        else {
            std::cout << "Wrong Solution" << std::endl;
            std::cout << "---------------------------------------" << std::endl;
            return -1;
        }
    }
    else {
        std::cout << "Error In InitMethod!" << std::endl;
        exit(-1);
    }
    Sol.Timer->RunTime();
    Sol.InitSol = Sol.CurSol;
    // 主搜索过程。
    Sol.RLS();
    string output_file = output_dir + "/" + instance_name + "_result.txt";
    // 写出结果。
    {
        std::ofstream ofs(output_file, std::ios::out);
        if (!ofs) {
            std::cerr << "无法打开输出文件: " << output_file << std::endl;
            return 1;
        }
        ofs << "============" << ALGORITHM_NAME << "开始============" << '\n';
        ofs << "算法名称: " << ALGORITHM_NAME << '\n';
        ofs << "实例文件: " << instance_name << '\n';
        ofs << "种子: " << seed << '\n';
        ofs << "时间限制: " << time_limit << "秒" << '\n';
        ofs << "============结果开始============" << '\n';
        ofs << "File name: " << Parameters.File_Name << '\n';
        ofs << "Best sol: " << Sol.BestSol << '\n';
        ofs << "The best time is: " << Sol.Timer->GetTime() << '\n';
        ofs << "============结果结束============" << '\n';
        ofs << "============最终划分============" << '\n';
        // 小实例输出完整划分。
        if (G->Node_Num <= 10000) {
            Sol.OutputPartition(ofs);
        } else {
            ofs << "大图哈希稀疏矩阵模式: 顶点数=" << G->Node_Num
                << "，跳过完整划分输出，仅保留 BestSol/BestTime。" << '\n';
        }
        ofs << "============" << ALGORITHM_NAME << "结束============" << '\n';
        ofs.close();
        cout << "结果已输出到: " << output_file << endl;
    }
    if (Sol.fDebug.is_open()) {
        Sol.fDebug.close();
    }
    return 0;
}
