#pragma once
#include "Graph.h"
#include <ctime>
#include <random>
#include <cstdlib>
// 随机数工具。
class randTool {
public:
    std::default_random_engine randomE;
    unsigned int timeseed;
    randTool();
    explicit randTool(unsigned int rseed);
    ~randTool() = default;
    int RandInt(int low, int high);
    double RandDouble(double low, double high);
};
// 搜索计时工具。
class timeTool {
public:
    clock_t SearchStart;
    clock_t SearchFinish;
    double run_time;
    double CutoffTime;
    explicit timeTool(int cutoff);
    ~timeTool() = default;
    void StartClock();
    void FinishClock();
    bool OverCutoff();
    void RunTime();
    double GetTime();
    double GetCurTime();
};
randTool::randTool() {
    timeseed = time(nullptr);
    randomE.seed(timeseed);
}
randTool::randTool(unsigned int rseed) {
    timeseed = rseed;
    randomE.seed(rseed);
}
timeTool::timeTool(int cutoff) {
    CutoffTime = static_cast<double>(cutoff);
}
void timeTool::StartClock() {
    SearchStart = clock();
    SearchFinish = clock();
}
void timeTool::FinishClock() {
    SearchFinish = clock();
}
bool timeTool::OverCutoff() {
    return GetCurTime() > CutoffTime;
}
void timeTool::RunTime() {
    run_time = static_cast<double>(SearchFinish - SearchStart) / CLOCKS_PER_SEC;
}
double timeTool::GetTime() {
    return static_cast<double>(SearchFinish - SearchStart) / CLOCKS_PER_SEC;
}
double timeTool::GetCurTime() {
    return static_cast<double>(clock() - SearchStart) / CLOCKS_PER_SEC;
}
int randTool::RandInt(int low, int high) {
    std::uniform_int_distribution<int> U(low, high);
    return U(randomE);
}
double randTool::RandDouble(double low, double high) {
    std::uniform_real_distribution<double > U(low, high);
    return U(randomE);
}
