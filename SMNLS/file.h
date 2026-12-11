#pragma once
#include <fstream>
#include "Solution.h"
#include <cstring>
#include <iostream>
#include <ctime>
#include "Graph.h"
using namespace std;
// 文件名处理。
void preFileName(char *FileName);
void getFilePath(char *File_Path, const char *Path, char *FileName);
void preFileName(char *FileName) {
    int i, j = 0;
    int len = strlen(FileName);
    for (i = len - 1; i >= 0; --i) {
        if (FileName[i] == '/')break;
    }
    if (i == 0)return;
    for (++i; i < len; ++i) {
        FileName[j++] = FileName[i];
    }
    FileName[j] = '\0';
}
void getFilePath(char *File_Path, const char *Path, char *FileName) {
    strcpy(File_Path, Path);
    strcat(File_Path, FileName);
}
