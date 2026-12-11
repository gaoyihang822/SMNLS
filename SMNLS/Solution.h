#pragma once
#include <fstream>
#include "Graph.h"
#include "Bucket.h"
#include "tool.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <cstring>
#include "file.h"
#include "AGENS.h"
const bool DEBUG_MODE = false;
#include <cmath>
const int FAST_LABEL_SEED_LIMIT = 200;
const int FAST_LABEL_MIN_NODE = 40;
const int FAST_LABEL_TRIGGER_PERCENT = 70;
const int DIRECT_LIMIT = 10;
const int DIRECT_PROB = 10;
const int SHAKE_RANDOM4_PROB = 5;
const int SHAKE_RANDOM20_PROB = 5;
// 搜索参数。
class Param {
public:
	int argc;
	char **argv;
	char *File_Name;
	char *File_In = NULL;
	bool owns_File_In = false;
	const char* InPath = "Instancias/";
	int cutoffTime;
	int MaxBatch;
	int unbetterBound;
	int test_time;
	double alpha;
	std::string InitMethod;
	std::string SelectMethod;
	std::string PerturbMethod;
	unsigned int rseed = 0;
	std::string outPutDir;
	bool debug;
	Param(int paramNum, char **params);
	static unsigned int getRandSeed();
	~Param();
};
Param::Param(int paramNum, char **params) {
	argc = paramNum;
	argv = params;
	debug = DEBUG_MODE;
	if (argc == 10) {
		File_Name = argv[1];
		cutoffTime = atoi(argv[2]);
		MaxBatch = atoi(argv[3]);
		unbetterBound = atoi(argv[4]);
		test_time = atoi(argv[5]);
		InitMethod = argv[6];
		alpha = atof(argv[7]);
		SelectMethod = argv[8];
		PerturbMethod = argv[9];
	}
	else if (argc == 6) {
		File_Name = argv[1];
		cutoffTime = atoi(argv[5]);
		MaxBatch = 10000;
		unbetterBound = 150;
		test_time = 0;
		InitMethod = argv[4];
		alpha = 0.5;
		SelectMethod = "First";
		PerturbMethod = argv[3];
		rseed = atoi(argv[2]);
	}
	else if (paramNum == 4) {
		File_Name = argv[1];
		cutoffTime = atoi(argv[3]);
		MaxBatch = 10000;
		unbetterBound = 250;
		test_time = atoi(argv[3]);
		InitMethod = "HCluster";
		alpha = 0.5;
		SelectMethod = "First";
		PerturbMethod = "HCluster";
		outPutDir = "1";
		rseed = atoi(argv[2]);
		File_In = File_Name;
		owns_File_In = false;
	}
	else if (argc == 2) {
		File_Name = argv[1];
		cutoffTime = 100;
		MaxBatch = 10000;
		unbetterBound = 250;
		test_time = 0;
		InitMethod = "HCluster";
		alpha = 0.5;
		SelectMethod = "First";
		PerturbMethod = "HCluster";
		rseed = getRandSeed();;
	}
	else if (argc == 3) {
		File_Name = argv[1];
		cutoffTime = 100;
		MaxBatch = 10000;
		unbetterBound = atoi(argv[2]);
		test_time = 0;
		InitMethod = "HCluster";
		alpha = 0.5;
		SelectMethod = "First";
		PerturbMethod = "HCluster";
		rseed = getRandSeed();;
	}
	else {
		std::cout << "Error in parameters!" << std::endl;
		exit(-1);
	}
	if (File_In == NULL) {
		preFileName(File_Name);
		File_In = (char*)malloc((strlen(InPath) + strlen(File_Name) + 1) * sizeof(char));
		owns_File_In = true;
		getFilePath(File_In, InPath, File_Name);
	}
}
unsigned int Param::getRandSeed() {
	FILE *fs_p = NULL;
	unsigned int seed = 0;
	fs_p = fopen("/dev/urandom", "r");
	if (NULL == fs_p)
	{
		printf("Can not open /dev/urandom\n");
	}
	else {
		fread(&seed, sizeof(int), 1, fs_p);
		fclose(fs_p);
	}
	return seed;
}
Param::~Param() {
	if (owns_File_In && File_In != NULL) free(File_In);
}
// 解和局部搜索。
class Solution{
public:
    std::vector<int> Solutions;
    std::vector<int> BestSolutions;
    std::vector<int> LocalBestSolutions;
    long long TotalIter;
    int CurSol,BestSol,LocalBestSol,InitSol;
    int CurIter,BestIter;
    int CurBatch,BestBatch;
    int CurEpoch,BestEpoch;
    int SolutionNum,CurSolutionNum;
    int Max_Batch;
    int PerTurbNum;
    int UnBetterBound;
    int AMoveNodeNum;
    int BMoveNodeNum;
    int compound_cooldown;
    std::vector<double> compound_mab_sum_rewards;
    std::vector<int> compound_mab_counts;
    int compound_mab_total;
    std::vector<int> pair_mab_arm_window;
    std::vector<double> pair_mab_reward_window;
    double pair_mab_reward_sum[2] = {0.0, 0.0};
    int pair_mab_count[2] = {0, 0};
    int pair_mab_head = 0;
    int pair_mab_size = 0;
    long long pair_mab_decisions = 0;
	vector <int> freqq;
	long long total_tabu = 0;
	long long total_cur_sol = 0;
	long long	 stepp = 0;
    std::string SelectMethod,InitMethod;
    timeTool *Timer;
    randTool *Rand;
    Bucket *Bk_Head;
    Bucket *BK_Tail_A;
    Bucket *BK_Tail_B;
    Graph *G;
	AGENS *A;
    std::ofstream fMonitor;
    std::ofstream fDebug;
    std::string PerturbMethod;
    int testNum;
    bool debug;
    explicit Solution(Param &param);
    Solution(Param &param,unsigned int rseed);
    ~Solution();
    bool CheckCurSol();
    bool CheckBucket();
    bool CheckGainOut();
	bool checkAMoveNodeNum(int a,int b);
	int SelectMoveNodePair(int TabuStep);
	int CalPairScore(int v1, int v2);
    bool CheckBestSolution();
    void StoreInitSolutions();
    void StoreSolutions();
    void StoreLocalSolutions();
    void AnalyzeHopClassification(int maxHop);
    void InitBucket();
    void GenerateInitSol_Random();
    void GenerateInitSol_Greedy();
    void GenerateInitSol_C1(double a);
    void GenerateInitSol_C2(double a);
    void GenerateInitSol_HCluster();
    void MoveBucketNode(Bucket *point,int node,int direction);
    void AdjustBucket(int set,int direction,int movecount);
    void AdjustVertexList(int node);
    int SelectMoveNode(int direct);
	void SelectMoveNode3(int direct);
	int SelectMoveNode1(int direct);
	int SelectMoveNode2(int direct);
    void DropNode(int dropnode);
    void AddNode(int addnode);
    bool RemoveNodeFromBucketList(int node);
    bool IsLegalDropNode(int node);
    bool IsLegalAddNode(int node);
    std::vector<int> CollectMoveCandidates(int direct, int limit);
    int SelectMoveNodePairRecord(int TabuStep, int &outDrop, int &outAdd, std::vector<int> *seedNeighbors = NULL);
    void ApplyOriginalSourceMove(int TabuStep);
    void ApplyOriginalRepairBlock(int TabuStep, int steps);
    bool ApplyPairMoveManual(int dropnode, int addnode, int TabuStep);
    bool ApplyNeighborFollowPairMove(int TabuStep);
    int EstimateDirect2PairDelta(int d1, int d2, int a1, int a2);
    bool ApplyDirect2PairMove(int TabuStep);
    bool MyChooseDirectAtPairOpportunity();
    void MyUpdatePairMAB(int arm, int beforeCur, int beforeBest, int afterCur, bool success = true);
    int SelectCompoundActionMAB();
    void UpdateCompoundMAB(int action, int beforeCur, int beforeBest, int afterCur);
    void CollectOneTwoHopNodes(int seed, std::vector<int> &oneHop, std::vector<int> &twoHop, int maxTwoHop = 500);
    bool LabelIslandStats(int seed, int &oneSame, int &oneOpp, int &twoSame, int &twoOpp, int maxTwoHop = 500);
    bool IsLabelIslandVertex(int node, bool strictMode = true);
    int SelectBestLabelIslandSeed(bool strictMode = true);
    int FindBestIslandMate(int seed, bool strictMode = false);
    int SelectBestLegalAddExcept(int ex1 = -1, int ex2 = -1);
    int SelectBestLegalDropExcept(int ex1 = -1, int ex2 = -1);
    bool MoveActiveToPassiveSingle(int node, int TabuStep);
    bool MovePassiveToActiveSingle(int node, int TabuStep);
    bool ApplyLabelIsland1PairMove(int TabuStep);
    bool ApplyLabelIsland2PairMove(int TabuStep);
    void ClearNodeTabu();
    void ResetClusterLocksForFastRandom();
    void RecomputeMovableCountsByLocksFast();
    bool IsMoveAllowedNoTabu(int node, int side);
    bool FastLabelStats(int seed, int fromSide, int &oneSame, int &oneOpp, int &twoSame, int &twoOpp, int maxTwoHop = 500);
    bool IsFastIslandVertex(int node, int fromSide);
    bool TryBuildFastIslandPlan(int seed, int fromSide, std::vector<int> &group, std::vector<int> &comp);
    bool SelectCompensationNoTabu(int compSide, int need, const std::vector<int> &forbid, std::vector<int> &comp);
    bool ApplyFastIslandPlan(int fromSide, const std::vector<int> &group, const std::vector<int> &comp, int TabuStep);
    bool ApplyFastBucketLabelIslandMove(int TabuStep);
    bool PerTurbRandomFixedVertices(int totalVertices);
    void TabuSearch();
    void PerTurbMultiDA();
    void PerTurbHCluster();
    void RLS();
	void testbug();
    void OutputPartition(std::ostream& out);
    void InitDebugFile(const std::string& filename);
};
void Solution::testbug() {
	for (int i = 1; i < G->Clustering.size(); ++i) {
		if (G->ClusterState[i] == ACTIVE)continue;
		if (G->ClusterNumInASet[i] != G->Clustering[i].size() && G->ClusterNumInASet[i] != 0 && perturb_flag[G->Clustering[i][0]] == 0) {
			std::cout << file << " G->ClusterNumInASet[i] != G->Clustering[i].size() && G->ClusterNumInASet[i] != 0 "<< G->ClusterNumInASet[i] <<" " << G->Clustering[i].size() << std::endl;
		}
	}
}
bool cmp_degree(int a, int b) {
	Graph *G = Graph::GetGraph();
	return G->Node_Degree[a] < G->Node_Degree[b];
}
bool cmp_MoveGain(int a, int b) {
	Graph *G = Graph::GetGraph();
	return G->MoveGain[a] < G->MoveGain[b];
}
bool cmp_ClusterNum(int a, int b) {
	Graph *G = Graph::GetGraph();
	return G->Clustering[a].size() < G->Clustering[b].size();
}
bool cmp_GainIn(int a, int b) {
	Graph *G = Graph::GetGraph();
	return G->Gain_In[a] > G->Gain_In[b];
}
bool cmp_GainOut(int a, int b) {
	Graph *G = Graph::GetGraph();
	return G->Gain_Out[a] < G->Gain_Out[b];
}
Solution::~Solution() {
	delete Timer;
	delete Rand;
	delete A;
	while (Bk_Head->pre != NULL) {
		delete Bk_Head->pre;
	}
	while (Bk_Head->next != NULL) {
		delete Bk_Head->next;
	}
	delete Bk_Head;
}
Solution::Solution(Param &param) {
	G = Graph::GetGraph();
	Timer = new timeTool(param.cutoffTime);
	Rand = new randTool();
	Bk_Head = new Bucket(None);
	BK_Tail_A = new Bucket(G->Node_Num);
	BK_Tail_B = new Bucket(-G->Node_Num);
	A = new AGENS(100);
	Bk_Head->next = BK_Tail_A;
	BK_Tail_A->pre = Bk_Head;
	Bk_Head->pre = BK_Tail_B;
	BK_Tail_B->next = Bk_Head;
	Max_Batch = param.MaxBatch;
	UnBetterBound = param.unbetterBound;
	testNum = param.test_time;
	Solutions.resize(G->Node_Num + 1, -1);
	BestSolutions.resize(G->Node_Num + 1);
	LocalBestSolutions.resize(G->Node_Num + 1);
	TotalIter = 0;
	PerTurbNum = 0;
	SolutionNum = G->Node_Num / 2;
	CurSolutionNum = 0;
	CurIter = 0;
	CurBatch = 0;
	CurEpoch = 0;
	InitMethod = param.InitMethod;
	SelectMethod = param.SelectMethod;
	PerturbMethod = param.PerturbMethod;
	debug = param.debug;
	compound_cooldown = 0;
	compound_mab_sum_rewards.assign(2, 0.0);
	compound_mab_counts.assign(2, 1);
	compound_mab_sum_rewards[0] = 1.0;
	compound_mab_sum_rewards[1] = -0.5;
	compound_mab_total = 2;
}
Solution::Solution(Param &param, unsigned int rseed) {
	G = Graph::GetGraph();
	Timer = new timeTool(param.cutoffTime);
	Rand = new randTool(rseed);
	Bk_Head = new Bucket(None);
	BK_Tail_A = new Bucket(G->Node_Num);
	BK_Tail_B = new Bucket(-G->Node_Num);
	Bk_Head->next = BK_Tail_A;
	BK_Tail_A->pre = Bk_Head;
	Bk_Head->pre = BK_Tail_B;
	BK_Tail_B->next = Bk_Head;
	Max_Batch = param.MaxBatch;
	testNum = param.test_time;
	Solutions.resize(G->Node_Num + 1, -1);
	BestSolutions.resize(G->Node_Num + 1, 0);
	LocalBestSolutions.resize(G->Node_Num + 1);
	TotalIter = 0;
	PerTurbNum = 0;
	SolutionNum = G->Node_Num / 2;
	UnBetterBound = SolutionNum;
	CurSolutionNum = 0;
	CurIter = 0;
	CurBatch = 0;
	CurEpoch = 0;
	InitMethod = param.InitMethod;
	SelectMethod = param.SelectMethod;
	PerturbMethod = param.PerturbMethod;
	debug = param.debug;
	compound_cooldown = 0;
	compound_mab_sum_rewards.assign(2, 0.0);
	compound_mab_counts.assign(2, 1);
	compound_mab_sum_rewards[0] = 1.0;
	compound_mab_sum_rewards[1] = -0.5;
	compound_mab_total = 2;
}
void Solution::StoreInitSolutions() {
	int i;
	for (i = 1; i <= G->Node_Num; ++i) {
		BestSolutions[i] = Solutions[i];
	}
	BestSol = CurSol;
	BestEpoch = CurEpoch;
	BestBatch = CurBatch;
	BestIter = CurIter;
	Timer->FinishClock();
}
void Solution::StoreSolutions() {
	int i;
	for (i = 1; i <= G->Node_Num; ++i) {
		BestSolutions[i] = Solutions[i];
	}
	BestSol = CurSol;
	BestEpoch = CurEpoch;
	BestBatch = CurBatch;
	BestIter = CurIter;
	Timer->FinishClock();
	if (debug && fDebug.is_open()) {
		fDebug << "[DEBUG] Best solution updated at iteration " << TotalIter
			<< " | Time: " << Timer->GetTime() << "s"
			<< " | BestSol: " << BestSol << std::endl;
	}
}
void Solution::StoreLocalSolutions() {
	int i;
	for (i = 1; i <= G->Node_Num; ++i) {
		LocalBestSolutions[i] = Solutions[i];
	}
	LocalBestSol = CurSol;
	if (LocalBestSol < BestSol) {
		BestIter = CurIter;
		Timer->FinishClock();
	}
}
void Solution::AnalyzeHopClassification(int maxHop) {
	if (G->Node_Num <= 0 || maxHop <= 0) return;
	int startNode = Rand->RandInt(0, G->Node_Num - 1);
	std::string startClass = (BestSolutions[startNode] == ACTIVE) ? "ACTIVE" : "PASSIVE";
	std::vector<int> hop_active(maxHop + 1, 0), hop_passive(maxHop + 1, 0);
	std::vector<int> visited(G->Node_Num + 1, 0);
	std::vector<int> current_hop;
	visited[startNode] = 1;
	for (int neighbor : G->Adj_List[startNode]) {
		if (visited[neighbor]) continue;
		visited[neighbor] = 1;
		current_hop.push_back(neighbor);
		if (BestSolutions[neighbor] == ACTIVE) hop_active[1]++;
		else hop_passive[1]++;
	}
	for (int hop = 2; hop <= maxHop; hop++) {
		hop_active[hop] = hop_active[hop - 1];
		hop_passive[hop] = hop_passive[hop - 1];
		std::vector<int> next_hop;
		for (int node : current_hop) {
			for (int neighbor : G->Adj_List[node]) {
				if (visited[neighbor]) continue;
				visited[neighbor] = 1;
				next_hop.push_back(neighbor);
				if (BestSolutions[neighbor] == ACTIVE) hop_active[hop]++;
				else hop_passive[hop]++;
			}
		}
		current_hop = next_hop;
		if (current_hop.empty()) break;
	}
	std::cout << "=== Hop Classification Analysis (Cumulative) ===" << std::endl;
	std::cout << "Start Node: " << startNode << " (MoveGain=" << G->MoveGain[startNode]
			 << ", Classification: " << startClass << ")" << std::endl;
	for (int hop = 1; hop <= maxHop; hop++) {
		if (hop_active[hop] == 0 && hop_passive[hop] == 0) break;
		std::cout << hop << "-hop: ACTIVE=" << hop_active[hop]
			 << ", PASSIVE=" << hop_passive[hop]
			 << ", Total=" << hop_active[hop] + hop_passive[hop] << std::endl;
	}
	std::cout << "=================================================" << std::endl;
}
void Solution::InitBucket() {
	int i, node, neighbor;
	std::vector<int>::iterator iter;
	Bucket *point = Bk_Head;
	CurSol = 0;
	for (i = 0; i < SolutionNum; ++i) {
		node = G->VertexList[i];
		if (Solutions[node] != ACTIVE) {
			std::cout << "Error IN Solutions" << "InitBucket" << std::endl;
			exit(-1);
		}
		if (G->Node_Index[node] != i) {
			std::cout << "Error IN NodeIndex" << std::endl;
			exit(-1);
		}
		G->Node_State[i] = node;
		if (G->Gain_Out[node] != 0) {
			--G->MoveGain[node];
			++CurSol;
		}
		if (G->Gain_Out[node] == 0) {
			for (iter = G->Adj_List[node].begin(); iter != G->Adj_List[node].end(); ++iter) {
				neighbor = *iter;
				++G->MoveGain[neighbor];
			}
		}
		else if (G->Gain_Out[node] == 1) {
			for (iter = G->Adj_List[node].begin(); iter != G->Adj_List[node].end(); ++iter) {
				neighbor = *iter;
				if (Solutions[neighbor] == PASSIVE) {
					--G->MoveGain[neighbor];
					break;
				}
			}
		}
		else {
			continue;
		}
	}
	for (; i < G->Node_Num; i++) {
		node = G->VertexList[i];
		if (Solutions[node] != PASSIVE) {
			std::cout << "Error IN Solutions" << std::endl;
			exit(-1);
		}
		if (G->Node_Index[node] != i) {
			std::cout << "Error IN NodeIndex" << std::endl;
			exit(-1);
		}
		G->Node_State[i] = node;
		if (G->Gain_Out[node] != 0)++G->MoveGain[node];
	}
	std::sort(G->Node_State.begin(), G->Node_State.begin() + SolutionNum, cmp_MoveGain);
	std::sort(G->Node_State.begin() + SolutionNum, G->Node_State.begin() + G->Node_Num, cmp_MoveGain);
	for (i = 0; i < SolutionNum; ++i) {
		node = G->Node_State[i];
		G->Node_State[i] = None;
		if (G->MoveGain[node] + 2 > point->BucketId) {
			point = new Bucket(point, G->MoveGain[node] + 2);
			point->BucketList.push_back(node);
		}
		else if (G->MoveGain[node] + 2 == point->BucketId) {
			point->BucketList.push_back(node);
		}
		else {
			std::cout << "Error In InitBucket!" << std::endl;
			exit(-1);
		}
	}
	point = Bk_Head;
	for (i = G->Node_Num - 1; i >= SolutionNum; --i) {
		node = G->Node_State[i];
		G->Node_State[i] = None;
		if (G->MoveGain[node] - 2 < point->BucketId) {
			point = new Bucket(G->MoveGain[node] - 2, point);
			point->BucketList.push_back(node);
		}
		else if (G->MoveGain[node] - 2 == point->BucketId) {
			point->BucketList.push_back(node);
		}
		else {
			std::cout << "Error In InitBucket!" << std::endl;
			exit(-1);
		}
	}
}
void Solution::GenerateInitSol_Random() {
	int i, node, neighbor;
	while (CurSolutionNum < SolutionNum) {
		i = Rand->RandInt(CurSolutionNum, G->Node_Num - 1);
		node = G->VertexList[i];
		G->VertexList[i] = G->VertexList[CurSolutionNum];
		G->Node_Index[G->VertexList[i]] = i;
		G->VertexList[CurSolutionNum] = node;
		G->Node_Index[node] = CurSolutionNum++;
		Solutions[node] = ACTIVE;
		G->AdjustGain(node, 1);
	}
	InitBucket();
	StoreInitSolutions();
}
void Solution::GenerateInitSol_Greedy() {
	int i = 0, j, node, neighbor;
	std::vector<int>::iterator iter;
	std::sort(G->VertexList.begin(), G->VertexList.begin() + G->Node_Num, cmp_degree);
	while (CurSolutionNum < SolutionNum) {
		node = G->VertexList[i++];
		if (Solutions[node] == PASSIVE) {
			Solutions[node] = ACTIVE;
			++CurSolutionNum;
			if (CurSolutionNum == SolutionNum) {
				for (iter = G->Adj_List[node].begin(); iter != G->Adj_List[node].end(); ++iter) {
					neighbor = *iter;
					++G->Gain_In[neighbor];
					--G->Gain_Out[neighbor];
				}
				break;
			}
			for (iter = G->Adj_List[node].begin(); iter != G->Adj_List[node].end(); ++iter) {
				neighbor = *iter;
				++G->Gain_In[neighbor];
				--G->Gain_Out[neighbor];
				if (Solutions[neighbor] == ACTIVE || CurSolutionNum == SolutionNum)continue;
				Solutions[neighbor] = ACTIVE;
				G->AdjustGain(neighbor, 1);
				++CurSolutionNum;
			}
		}
		else {
			for (iter = G->Adj_List[node].begin(); iter != G->Adj_List[node].end(); ++iter) {
				neighbor = *iter;
				if (Solutions[neighbor] == ACTIVE)continue;
				Solutions[neighbor] = ACTIVE;
				G->AdjustGain(neighbor, 1);
				++CurSolutionNum;
				if (CurSolutionNum == SolutionNum)break;
			}
		}
	}
	i = 0;
	j = G->Node_Num - 1;
	for (node = 1; node <= G->Node_Num; ++node) {
		if (Solutions[node] == ACTIVE) {
			G->VertexList[i] = node;
			G->Node_Index[node] = i++;
		}
		else {
			G->VertexList[j] = node;
			G->Node_Index[node] = j--;
		}
	}
	InitBucket();
	StoreInitSolutions();
}
void Solution::GenerateInitSol_C1(double a) {
	int i, node, index;
	int maxGainIn, minGainIn, th, RCLnum;
	i = Rand->RandInt(0, G->Node_Num - 1);
	node = G->VertexList[i];
	G->VertexList[i] = G->VertexList[CurSolutionNum];
	G->Node_Index[G->VertexList[i]] = i;
	G->VertexList[CurSolutionNum] = node;
	G->Node_Index[node] = CurSolutionNum++;
	Solutions[node] = ACTIVE;
	G->AdjustGain(node, 1);
	while (CurSolutionNum < SolutionNum) {
		maxGainIn = 0;
		minGainIn = G->Node_Num;
		for (i = CurSolutionNum; i < G->Node_Num; ++i) {
			node = G->VertexList[i];
			if (G->Gain_In[node] > maxGainIn)maxGainIn = G->Gain_In[node];
			if (G->Gain_In[node] < minGainIn)minGainIn = G->Gain_In[node];
		}
		th = minGainIn + static_cast<int>(a*(maxGainIn - minGainIn));
		RCLnum = 0;
		for (i = CurSolutionNum; i < G->Node_Num; ++i) {
			node = G->VertexList[i];
			if (G->Gain_In[node] >= th)G->Node_State[RCLnum++] = node;
		}
		i = Rand->RandInt(0, RCLnum - 1);
		node = G->Node_State[i];
		index = G->Node_Index[node];
		G->VertexList[index] = G->VertexList[CurSolutionNum];
		G->Node_Index[G->VertexList[index]] = index;
		G->VertexList[CurSolutionNum] = node;
		G->Node_Index[node] = CurSolutionNum++;
		Solutions[node] = ACTIVE;
		G->AdjustGain(node, 1);
	}
	InitBucket();
	StoreInitSolutions();
}
void Solution::GenerateInitSol_C2(double a) {
	int i, node, num, tmp;
	int RCLnum, index, minGainIn, canNode;
	i = Rand->RandInt(0, G->Node_Num - 1);
	node = G->VertexList[i];
	G->VertexList[i] = G->VertexList[CurSolutionNum];
	G->Node_Index[G->VertexList[i]] = i;
	G->VertexList[CurSolutionNum] = node;
	G->Node_Index[node] = CurSolutionNum++;
	Solutions[node] = ACTIVE;
	G->AdjustGain(node, 1);
	while (CurSolutionNum < SolutionNum) {
		tmp = static_cast<int>(a*(G->Node_Num - CurSolutionNum));
		num = tmp > 1 ? tmp : 1;
		minGainIn = G->Node_Num;
		canNode = 0;
		for (i = 0; i < num; ++i) {
			index = Rand->RandInt(CurSolutionNum, G->Node_Num - 1);
			if (minGainIn > G->Gain_In[G->VertexList[index]]) {
				minGainIn = G->Gain_In[G->VertexList[index]];
				canNode = G->VertexList[index];
			}
		}
		index = G->Node_Index[canNode];
		G->VertexList[index] = G->VertexList[CurSolutionNum];
		G->Node_Index[G->VertexList[index]] = index;
		G->VertexList[CurSolutionNum] = canNode;
		G->Node_Index[canNode] = CurSolutionNum++;
		Solutions[canNode] = ACTIVE;
		G->AdjustGain(canNode, 1);
	}
	InitBucket();
	StoreInitSolutions();
}
void Solution::GenerateInitSol_HCluster() {
	Graph* G = Graph::GetGraph();
	int i, j, node, neighbor, num;
	int clusterNo, index, curSolNum;
	std::vector<int> ClusterOrder;
	std::vector<int>::iterator iter;
	for (i = 1; i < G->Clustering.size(); ++i) {
		std::sort(G->Clustering[i].begin(), G->Clustering[i].end(), cmp_degree);
		G->ClusterNumInASet[i] = 0;
	}
	for (i = 1; i <= 3; ++i) {
		if (G->Clustering[i].size() == 0)
			continue;
		ClusterOrder.push_back(G->Clustering[i][0]);
	}
	std::sort(ClusterOrder.begin(), ClusterOrder.end(), cmp_degree);
	for (iter = ClusterOrder.begin(); iter != ClusterOrder.end(); ++iter) {
		node = *iter;
		clusterNo = G->Node_Cluster[node];
		num = G->Clustering[clusterNo].size() - G->ClusterNumInASet[clusterNo];
		if (num + CurSolutionNum > SolutionNum)continue;
		else {
			G->ClusterNumInASet[clusterNo] = G->Clustering[clusterNo].size();
			for (i = 0; i < G->Clustering[clusterNo].size(); ++i) {
				node = G->Clustering[clusterNo][i];
				if (Solutions[node] == ACTIVE)continue;
				else {
					Solutions[node] = ACTIVE;
					G->AdjustGain(node, 1);
					index = G->Node_Index[node];
					G->VertexList[index] = G->VertexList[CurSolutionNum];
					G->Node_Index[G->VertexList[index]] = index;
					G->VertexList[CurSolutionNum] = node;
					G->Node_Index[node] = CurSolutionNum++;
				}
			}
			if (CurSolutionNum == SolutionNum)break;
			for (i = 0; i < G->Clustering[clusterNo].size(); ++i) {
				node = G->Clustering[clusterNo][i];
				if (G->Gain_In[node] == G->Node_Degree[node])continue;
				else {
					for (j = 0; j < G->Adj_List[node].size(); ++j) {
						neighbor = G->Adj_List[node][j];
						if (Solutions[neighbor] == ACTIVE)continue;
						++G->ClusterNumInASet[G->Node_Cluster[neighbor]];
						Solutions[neighbor] = ACTIVE;
						G->AdjustGain(neighbor, 1);
						index = G->Node_Index[neighbor];
						G->VertexList[index] = G->VertexList[CurSolutionNum];
						G->Node_Index[G->VertexList[index]] = index;
						G->VertexList[CurSolutionNum] = neighbor;
						G->Node_Index[neighbor] = CurSolutionNum++;
						if (CurSolutionNum == SolutionNum)break;
					}
				}
				if (CurSolutionNum == SolutionNum)break;
			}
		}
	}
	if (CurSolutionNum < SolutionNum) {
		std::sort(G->VertexList.begin() + CurSolutionNum, G->VertexList.end(), cmp_GainIn);
		for (i = CurSolutionNum; i < SolutionNum; ++i) {
			node = G->VertexList[i];
			++G->ClusterNumInASet[G->Node_Cluster[node]];
			Solutions[node] = ACTIVE;
			G->AdjustGain(node, 1);
			G->Node_Index[node] = i;
		}
		for (; i < G->Node_Num; ++i) {
			node = G->VertexList[i];
			G->Node_Index[node] = i;
		}
		CurSolutionNum = SolutionNum;
	}
	if (PerturbMethod == "HCluster") {
		AMoveNodeNum = G->ClusterNumInASet[0];
		BMoveNodeNum = G->Clustering[0].size() - AMoveNodeNum;
		for (i = 1; i <= 3;  ++i) {
			if (G->ClusterNumInASet[i] == 0 || G->Clustering[i].size() == G->ClusterNumInASet[i])G->ClusterState[i] = PASSIVE;
			else {
				AMoveNodeNum += G->ClusterNumInASet[i];
				BMoveNodeNum += G->Clustering[i].size() - G->ClusterNumInASet[i];
			}
		}
	}
	int ta = SolutionNum;
	int tb = G->Node_Num - SolutionNum;
	for (int node = 1; node <= G->Node_Num; node++) {
		if (G->ClusterState[G->Node_Cluster[node]] == PASSIVE && perturb_flag[node] == 0) {
			if (Solutions[node] == ACTIVE)ta--;
			else tb--;
		}
	}
	AMoveNodeNum = ta;
	BMoveNodeNum = tb;
	InitBucket();
	StoreInitSolutions();
}
void Solution::AdjustVertexList(int node) {
	int tmp;
	if (Solutions[node] == ACTIVE) {
		tmp = G->VertexList[CurSolutionNum];
		G->VertexList[CurSolutionNum] = node;
		G->VertexList[G->Node_Index[node]] = tmp;
		G->Node_Index[tmp] = G->Node_Index[node];
		G->Node_Index[node] = CurSolutionNum++;
	}
	else {
		tmp = G->VertexList[CurSolutionNum - 1];
		G->VertexList[CurSolutionNum - 1] = node;
		G->VertexList[G->Node_Index[node]] = tmp;
		G->Node_Index[tmp] = G->Node_Index[node];
		G->Node_Index[node] = --CurSolutionNum;
	}
}
void Solution::MoveBucketNode(Bucket *point, int node, int direction) {
	int MG_index = G->MoveGain[node] + Solutions[node] * 2;
	if (direction == 1) {
		while (point->BucketId < MG_index) {
			point = point->next;
		}
		if (point->BucketId == MG_index)point->BucketList.push_back(node);
		else {
			point = new Bucket(MG_index, point);
			point->BucketList.push_back(node);
		}
	}
	else {
		while (point->BucketId > MG_index) {
			point = point->pre;
		}
		if (point->BucketId == MG_index)point->BucketList.push_back(node);
		else {
			point = new Bucket(point, MG_index);
			point->BucketList.push_back(node);
		}
	}
}
void Solution::AdjustBucket(int set, int direction, int movecount) {
	Bucket *point;
	int node, offset, end;
	std::vector<int>::iterator iter;
	if (set == ACTIVE) {
		offset = 2;
		if (direction == 1) {
			point = Bk_Head->next;
			end = G->Node_Num;
		}
		else {
			point = BK_Tail_A->pre;
			end = None;
		}
	}
	else {
		offset = -2;
		if (direction == 1) {
			point = BK_Tail_B->next;
			end = None;
		}
		else {
			point = Bk_Head->pre;
			end = -G->Node_Num;
		}
	}
	if (direction == 1) {
		while (point->BucketId != end) {
			iter = point->BucketList.begin();
			while (iter != point->BucketList.end()) {
				node = *iter;
				if (G->MoveGain[node] + offset != point->BucketId) {
					iter = point->BucketList.erase(iter);
					MoveBucketNode(point->next, node, direction);
					movecount -= G->MoveGain[node] + offset - point->BucketId;
					if (movecount == 0) {
						if (point->BucketList.empty()) {
							point = point->next;
							delete point->pre;
						}
						return;
					}
				}
				else {
					++iter;
				}
			}
			if (point->BucketList.empty()) {
				point = point->next;
				delete point->pre;
			}
			else {
				point = point->next;
			}
		}
	}
	else {
		while (point->BucketId != end) {
			iter = point->BucketList.begin();
			while (iter != point->BucketList.end()) {
				node = *iter;
				if (G->MoveGain[node] + offset != point->BucketId) {
					iter = point->BucketList.erase(iter);
					MoveBucketNode(point->pre, node, direction);
					movecount -= point->BucketId - G->MoveGain[node] - offset;
					if (movecount == 0) {
						if (point->BucketList.empty()) {
							point = point->pre;
							delete point->next;
						}
						return;
					}
				}
				else {
					++iter;
				}
			}
			if (point->BucketList.empty()) {
				point = point->pre;
				delete point->next;
			}
			else {
				point = point->pre;
			}
		}
	}
}
void Solution::PerTurbMultiDA() {
	int i, node, addnode, dropnode;
	std::vector<int> MoveNodes;
	for (i = 0; i < G->Node_Num; ++i) {
		node = G->VertexList[i];
		G->Node_Tabu[node] = 0;
	}
	for (i = 0; i < PerTurbNum; ++i) {
		dropnode = SelectMoveNode(1);
		G->Node_Tabu[dropnode] = CurIter + 1;
		MoveNodes.push_back(dropnode);
		DropNode(dropnode);
		AdjustVertexList(dropnode);
	}
	for (i = 0; i < PerTurbNum; ++i) {
		addnode = SelectMoveNode(0);
		AddNode(addnode);
		AdjustVertexList(addnode);
	}
	for (i = 0; i < PerTurbNum; ++i) {
		node = MoveNodes[i];
		G->Node_Tabu[node] = 0;
	}
}
void Solution::PerTurbHCluster() {
	Graph* G = Graph::GetGraph();
	std::vector<int> ASetClusters;
	std::vector<int> BSetClusters;
	std::vector<int> ActiveClusters;
	int i, node;
	int clusterNo;
	int NodesInAset, NodesInBset;
	int  tag, count = 0;
	int m;
	for (node = 1; node <= G->Node_Num; ++node) {
		G->Node_Tabu[node] = 0;
		G->Node_Cluster[node] = 0;
	}
	for (i = 1; i < G->Clustering.size(); ++i) {
		G->ClusterNumInASet[i] = 0;
		for(int j = 0; j < G->Clustering[i].size(); j++) {
			node = G->Clustering[i][j];
			G->Node_Cluster[node] = 0;
			if (G->ClusterState[i] == PASSIVE) {
				if (Solutions[node] == ACTIVE && perturb_flag[node] == 0) {
					AMoveNodeNum++;
				}
				else if (Solutions[node] == PASSIVE && perturb_flag[node] == 0) {
					BMoveNodeNum++;
				}
			}
		}
		G->ClusterState[i] = ACTIVE;
	}
	for (int i = 0; i < record_large.size(); i++) {
		perturb_flag[record_large[i]] = 0;
	}
	record_large.clear();
	int generate_times = 3;
	A->set_0_clique_flag();
	lockvec1.clear();
	lockvec2.clear();
	lockvec3.clear();
	for (m = 1; m <= generate_times; m++) {
		int ccc = rand() % 10;
		int iniver;
		if (ccc < 5) {
			iniver = SelectMoveNode1(1);
			if(iniver = -1)
				iniver = SelectMoveNode1(0);
		}
		else {
			iniver = SelectMoveNode1(0);
			if (iniver = -1)
				iniver = SelectMoveNode1(1);
		}
		if (iniver == -1)
			return;
		if (rand() % 10 < 5 || iniver == -1) {
			int selectini = rand() % G->Node_Num + 1;
			do {
				selectini = rand() % G->Node_Num + 1;
			} while (clique_flag[selectini] != 0);
			iniver = selectini;
		}
		freqq[iniver]++;
		if (G->flag_23 < 0){
			if (A->findcontrast_kRandom(m, iniver)) {
				break;
			}
		}
		else {
			if (A->findcontrast_kRandom1(m, iniver)) {
				break;
			}
		}
		count = 0;
		for (int j = 0; j < G->Clustering[m].size(); j++) {
			node = G->Clustering[m][j];
			G->Node_Cluster[node] = m;
		}
		NodesInAset = 0;
		NodesInBset = 0;
		for (int n = 0; n < G->Clustering[m].size(); n++) {
			if (Solutions[G->Clustering[m][n]] == ACTIVE && perturb_flag[G->Clustering[m][n]] == 0) {
				NodesInAset++;
			}
			if (Solutions[G->Clustering[m][n]] == PASSIVE && perturb_flag[G->Clustering[m][n]] == 0) {
				NodesInBset++;
			}
		}
		if (G->Clustering[m].size() <= BMoveNodeNum && G->Clustering[m].size() <= AMoveNodeNum) {
			tag = Rand->RandInt(0, 1);
		}
		else if (G->Clustering[m].size() <= BMoveNodeNum) {
			tag = 0;
		}
		else  if (G->Clustering[m].size() <= AMoveNodeNum) {
			tag = 1;
		}
		else {
			return;
		}
		AMoveNodeNum -= NodesInAset;
		BMoveNodeNum -= NodesInBset;
		G->ClusterNumInASet[m] = NodesInAset;
		G->ClusterState[m] = PASSIVE;
		if (flag2 == 1 && m == 2) {
			if (Solutions[G->Clustering[1][0]] == PASSIVE && G->Clustering[m].size() <= BMoveNodeNum) {
				tag = 0;
			}
			else if (Solutions[G->Clustering[1][0]] == ACTIVE && G->Clustering[m].size() <= AMoveNodeNum)
			{
				tag = 1;
			}
		}
		if (flag3 == 1 && m == 3) {
			if (Solutions[G->Clustering[1][0]] == PASSIVE && G->Clustering[m].size() <= BMoveNodeNum) {
				tag = 0;
			}
			else if (Solutions[G->Clustering[1][0]] == ACTIVE && G->Clustering[m].size() <= AMoveNodeNum)
			{
				tag = 1;
			}
		}
		if (flag3 == 2 && m == 3) {
			if (Solutions[G->Clustering[2][0]] == PASSIVE && G->Clustering[m].size() <= BMoveNodeNum) {
				tag = 0;
			}
			else if (Solutions[G->Clustering[2][0]] == ACTIVE && G->Clustering[m].size() <= AMoveNodeNum)
			{
				tag = 1;
			}
		}
		switch (tag) {
		case 0:
			for (i = 0; i < G->Clustering[m].size(); ++i) {
				node = G->Clustering[m][i];
				if (Solutions[node] == ACTIVE) {
					++count;
					Bk_Head->DeleteNode(node, G->MoveGain[node] + 2, 1);
					DropNode(node);
					AdjustVertexList(node);
					--G->ClusterNumInASet[m];
					if (perturb_flag[node] == 1) {
						--AMoveNodeNum;
						++BMoveNodeNum;
					}
				}
			}
			for (i = 0; i < count; ++i) {
				node = SelectMoveNode(0);
				if (Solutions[node] == ACTIVE) {
					cout << "error" << endl;
				}
				AddNode(node);
				AdjustVertexList(node);
				++G->ClusterNumInASet[G->Node_Cluster[node]];
				++AMoveNodeNum;
				--BMoveNodeNum;
			}
			break;
		case 1:
			for (i = 0; i < G->Clustering[m].size(); ++i) {
				node = G->Clustering[m][i];
				if (Solutions[node] == PASSIVE) {
					++count;
					Bk_Head->DeleteNode(node, G->MoveGain[node] - 2, -1);
					AddNode(node);
					AdjustVertexList(node);
					++G->ClusterNumInASet[m];
					if (perturb_flag[node] == 1) {
						++AMoveNodeNum;
						--BMoveNodeNum;
					}
				}
			}
			for (i = 0; i < count; ++i) {
				node = SelectMoveNode(1);
				if (Solutions[node] == PASSIVE) {
					cout << "error" << endl;
				}
				DropNode(node);
				AdjustVertexList(node);
				--G->ClusterNumInASet[G->Node_Cluster[node]];
				--AMoveNodeNum;
				++BMoveNodeNum;
			}
			break;
		default:
			std::cout << "Error In Switch!" << std::endl;
			break;
		}
	}
}
void Solution::DropNode(int dropnode) {
	int neighbor, neighbor2;
	int movecountA = 0, movecountB = 0;
	std::vector<int>::iterator iter, iter2;
	CurSol += G->MoveGain[dropnode];
	G->MoveGain[dropnode] = -G->MoveGain[dropnode];
	Solutions[dropnode] = PASSIVE;
	MoveBucketNode(Bk_Head->pre, dropnode, -1);
	for (iter = G->Adj_List[dropnode].begin(); iter != G->Adj_List[dropnode].end(); ++iter) {
		neighbor = *iter;
		--G->Gain_In[neighbor];
		++G->Gain_Out[neighbor];
		if (Solutions[neighbor] == ACTIVE) {
			if (G->Gain_Out[dropnode] == 0) {
				--G->MoveGain[neighbor];
				++movecountA;
			}
			if (G->Gain_Out[neighbor] == 1) {
				--G->MoveGain[neighbor];
				++movecountA;
				for (iter2 = G->Adj_List[neighbor].begin(); iter2 != G->Adj_List[neighbor].end(); ++iter2) {
					neighbor2 = *iter2;
					if (neighbor2 != dropnode) {
						--G->MoveGain[neighbor2];
						++movecountA;
					}
				}
			}
			else if (G->Gain_Out[neighbor] == 2) {
				for (iter2 = G->Adj_List[neighbor].begin(); iter2 != G->Adj_List[neighbor].end(); ++iter2) {
					neighbor2 = *iter2;
					if (Solutions[neighbor2] == PASSIVE && neighbor2 != dropnode) {
						++G->MoveGain[neighbor2];
						++movecountB;
						break;
					}
				}
			}
		}
		else {
			if (G->Gain_Out[dropnode] == 1) {
				++G->MoveGain[neighbor];
				++movecountB;
			}
			if (G->Gain_Out[neighbor] == 1) {
				++G->MoveGain[neighbor];
				++movecountB;
			}
		}
	}
	if (movecountA != 0) {
		AdjustBucket(1, -1, movecountA);
	}
	if (movecountB != 0) {
		AdjustBucket(-1, 1, movecountB);
	}
}
void Solution::AddNode(int addnode) {
	int neighbor, neighbor2;
	int movecountA = 0, movecountB = 0;
	std::vector<int>::iterator iter, iter2;
	CurSol += G->MoveGain[addnode];
	G->MoveGain[addnode] = -G->MoveGain[addnode];
	Solutions[addnode] = ACTIVE;
	MoveBucketNode(BK_Tail_A->pre, addnode, -1);
	for (iter = G->Adj_List[addnode].begin(); iter != G->Adj_List[addnode].end(); ++iter) {
		neighbor = *iter;
		++G->Gain_In[neighbor];
		--G->Gain_Out[neighbor];
		if (Solutions[neighbor] == ACTIVE) {
			if (G->Gain_Out[addnode] == 0) {
				++G->MoveGain[neighbor];
				++movecountA;
			}
			if (G->Gain_Out[neighbor] == 0) {
				++G->MoveGain[neighbor];
				++movecountA;
				for (iter2 = G->Adj_List[neighbor].begin(); iter2 != G->Adj_List[neighbor].end(); ++iter2) {
					neighbor2 = *iter2;
					if (neighbor2 != addnode) {
						++G->MoveGain[neighbor2];
						++movecountA;
					}
				}
			}
			else if (G->Gain_Out[neighbor] == 1) {
				for (iter2 = G->Adj_List[neighbor].begin(); iter2 != G->Adj_List[neighbor].end(); ++iter2) {
					neighbor2 = *iter2;
					if (Solutions[neighbor2] == PASSIVE && neighbor2 != addnode) {
						--G->MoveGain[neighbor2];
						++movecountB;
						break;
					}
				}
			}
		}
		else {
			if (G->Gain_Out[addnode] == 1) {
				--G->MoveGain[neighbor];
				++movecountB;
			}
			if (G->Gain_Out[neighbor] == 0) {
				--G->MoveGain[neighbor];
				++movecountB;
			}
		}
	}
	if (movecountA != 0) {
		AdjustBucket(1, 1, movecountA);
	}
	if (movecountB != 0) {
		AdjustBucket(-1, -1, movecountB);
	}
}
int Solution::SelectMoveNode2(int direct) {
	Bucket* Point;
	int finish;
	std::vector<int>::iterator iter, tmp_iter;
	std::vector<int> CandNode;
	std::vector<int>::iterator bestiter;
	double Maxprob = -1;
	int bestnode = -1;
	int movenode = -1, i;
	bool tag = false;
	if (direct == 1) {
		Point = Bk_Head->next;
		finish = G->Node_Num;
	}
	else {
		Point = BK_Tail_B->next;
		finish = 0;
	}
	int cnt1 = 0;
	int cnt2 = 0;
	bool st = false;
	int localbestnode = 0;
	int localNode_Tabu = 0x3f3f3f3f;
	int outercount = 0;
	int bbbbbbbbbb = 0;
	while (Point->BucketId < finish) {
		for (iter = Point->BucketList.begin(); iter != Point->BucketList.end(); ++iter) {
			movenode = *iter;
			if(Point->BucketList.size() != 0)
				bbbbbbbbbb++;
			if (clique_flag[movenode] == 1) {
				continue;
			}
			if (1) {
				tag = true;
				CandNode.push_back(movenode);
			}
		}
		if (tag) {
			outercount++;
		}
		else {
			Point = Point->next;
		}
		if (outercount == 2)
			break;
	}
	if (1) {
		if (CandNode.size() == 0) {
			return -1;
		}
		bestnode = CandNode[0];
		for (int i = 1; i < CandNode.size(); i++) {
			if (freqq[bestnode] > freqq[CandNode[i]]) {
				bestnode = CandNode[i];
			}
		}
	}
	return bbbbbbbbbb;
}
int Solution::SelectMoveNode1(int direct) {
	Bucket* Point;
	int finish;
	std::vector<int>::iterator iter, tmp_iter;
	std::vector<int> CandNode;
	std::vector<int>::iterator bestiter;
	double Maxprob = -1;
	int bestnode = -1;
	int movenode = -1, i;
	bool tag = false;
	if (direct == 1) {
		Point = Bk_Head->next;
		finish = G->Node_Num;
	}
	else {
		Point = BK_Tail_B->next;
		finish = 0;
	}
	int cnt1 = 0;
	int cnt2 = 0;
	bool st = false;
	int localbestnode = 0;
	int localNode_Tabu = 0x3f3f3f3f;
	int outercount = 0;
	int counttttt = 0;
	while (Point->BucketId < finish) {
		for (iter = Point->BucketList.begin(); iter != Point->BucketList.end(); ++iter) {
			movenode = *iter;
			counttttt++;
			if (clique_flag[movenode] == 1) {
				continue;
			}
			if (1) {
				tag = true;
				CandNode.push_back(movenode);
			}
		}
		if (tag) {
			outercount++;
		}
		else {
			Point = Point->next;
		}
		if (outercount == 2)
			break;
	}
	if (1) {
		if (CandNode.size() == 0) {
			return -1;
		}
		bestnode = CandNode[0];
		for (int i = 1; i < CandNode.size(); i++) {
			if (freqq[bestnode] > freqq[CandNode[i]]) {
				bestnode = CandNode[i];
			}
		}
	}
	return bestnode;
}
int Solution::SelectMoveNode(int direct) {
	Bucket* Point;
	int finish;
	std::vector<int>::iterator iter, tmp_iter;
	std::vector<int> CandNode;
	std::vector<int>::iterator bestiter;
	double Maxprob = -1;
	int bestnode = -1;
	int movenode = -1, i;
	bool tag = false;
	if (direct == 1) {
		Point = Bk_Head->next;
		finish = G->Node_Num;
	}
	else {
		Point = BK_Tail_B->next;
		finish = 0;
	}
	int cnt1 = 0;
	int cnt2 = 0;
	bool st = false;
	int localbestnode = 0;
	int localNode_Tabu = 0x3f3f3f3f;
	while (Point->BucketId < finish) {
		for (iter = Point->BucketList.begin(); iter != Point->BucketList.end(); ++iter) {
			movenode = *iter;
			if (direct == 1 && Solutions[movenode] != ACTIVE)
				cout << "SSSSSS1" << endl;
			if (direct == 0 && Solutions[movenode] != PASSIVE)
				cout << "SSSSSS2" << endl;
			if (G->Node_Tabu[movenode] > CurIter || (G->ClusterState[G->Node_Cluster[movenode]] == PASSIVE && perturb_flag[movenode] == 0)) {
				continue;
			}
			if (SelectMethod == "First") {
				Point->BucketList.erase(iter);
				return movenode;
			}
			else {
				tag = true;
				CandNode.push_back(movenode);
			}
		}
		if (tag) {
			break;
		}
		else {
			Point = Point->next;
		}
	}
	auto fallbackSelectMoveNode = [&](const char* reason)->int {
		int target_state = (direct == 1 ? ACTIVE : PASSIVE);
		int fallback_node = -1;
		int max_random_try = G->Node_Num * 5;
		if (max_random_try < 10) max_random_try = 10;
		for (int t = 0; t < max_random_try; ++t) {
			int node = Rand->RandInt(1, G->Node_Num);
			if (node < 1 || node > G->Node_Num) continue;
			if (Solutions[node] != target_state) continue;
			if (G->ClusterState[G->Node_Cluster[node]] == PASSIVE && perturb_flag[node] == 0) continue;
			fallback_node = node;
			break;
		}
		if (fallback_node == -1) {
			for (int node = 1; node <= G->Node_Num; ++node) {
				if (Solutions[node] != target_state) continue;
				if (G->ClusterState[G->Node_Cluster[node]] == PASSIVE && perturb_flag[node] == 0) continue;
				fallback_node = node;
				break;
			}
		}
		if (fallback_node == -1) {
			for (int t = 0; t < max_random_try; ++t) {
				int node = Rand->RandInt(1, G->Node_Num);
				if (node < 1 || node > G->Node_Num) continue;
				if (Solutions[node] == target_state) {
					fallback_node = node;
					break;
				}
			}
		}
		if (fallback_node == -1) {
			for (int node = 1; node <= G->Node_Num; ++node) {
				if (Solutions[node] == target_state) {
					fallback_node = node;
					break;
				}
			}
		}
		if (fallback_node == -1) {
			std::cout << "Fatal Error IN SelectMoveNode fallback! direct=" << direct
				      << " target_state=" << target_state << std::endl;
			exit(-1);
		}
		if (direct == 1) {
			Bk_Head->DeleteNode(fallback_node, G->MoveGain[fallback_node] + 2, 1);
		}
		else {
			Bk_Head->DeleteNode(fallback_node, G->MoveGain[fallback_node] - 2, -1);
		}
		static long long fallback_print_count = 0;
		if (fallback_print_count < 20) {
			std::cout << "Warning IN SelectMoveNode fallback: reason=" << reason
				      << " node=" << fallback_node
				      << " direct=" << direct
				      << " CurIter=" << CurIter
				      << " tabu=" << G->Node_Tabu[fallback_node]
				      << " cluster=" << G->Node_Cluster[fallback_node]
				      << std::endl;
		}
		++fallback_print_count;
		return fallback_node;
	};
	if (SelectMethod == "Random") {
		if (CandNode.size() == 0) {
			return fallbackSelectMoveNode("empty-random-candidate");
		}
		i = Rand->RandInt(0, CandNode.size() - 1);
		bestnode = CandNode[i];
		for (bestiter = Point->BucketList.begin(); bestiter != Point->BucketList.end(); ++bestiter) {
			if (bestnode == *bestiter)break;
		}
		Point->BucketList.erase(bestiter);
	}
	else {
		if (Point->BucketId == finish) {
			return fallbackSelectMoveNode("bucket-finish");
		}
	}
	return bestnode;
}
int Solution::CalPairScore(int v1, int v2) {
	Graph *G = Graph::GetGraph();
	std::vector<int>::iterator iter;
	if (Solutions[v1] != ACTIVE)
		cout << "NMSL" << endl;
	if (Solutions[v2] != PASSIVE)
		cout << "NMSL" << endl;
	int additional_minus = 0;
	if (G->Adj_Matrix[v1][v2] == 1 && G->Gain_Out[v2] == 0) {
		additional_minus++;
	}
	for (iter = G->Adj_List[v2].begin(); iter != G->Adj_List[v2].end(); ++iter) {
		int neighbor = *iter;
		if ((G->Adj_Matrix[v1][neighbor] == 1 || neighbor == v1) && G->Gain_Out[neighbor] == 1 && Solutions[neighbor] == ACTIVE) {
			additional_minus++;
		}
	}
	return  additional_minus;
}
int Solution::SelectMoveNodePair(int TabuStep) {
	Bucket* Point;
	Bucket* Point1;
	int finish = G->Node_Num;
	int finish1 = 0;;
	std::vector<int> CandNode;
	std::vector<int> CandNode1;
	Point = Bk_Head->next;
	Point1 = BK_Tail_B->next;
	std::vector<int>::iterator iter, tmp_iter;
	std::vector<int>::iterator bestiter;
	double Maxprob = -1;
	int bestnode = -1;
	int bestnode1 = -1;
	int movenode = -1, i;
	bool tag = false;
	vector<pair<int, int> > best_cand_ver;
	int PreCurSol = CurSol;
	while (Point->BucketId < finish) {
		for (iter = Point->BucketList.begin(); iter != Point->BucketList.end(); ++iter) {
			movenode = *iter;
			if (Solutions[movenode] != ACTIVE)
				cout << " if(Solutions[movenode] != ACTIVE) " << endl;
			if (G->Node_Tabu[movenode] > CurIter || (G->ClusterState[G->Node_Cluster[movenode]] == PASSIVE && perturb_flag[movenode] == 0)) {
				continue;
			}
			tag = true;
			CandNode.push_back(movenode);
		}
		if (tag) {
			break;
		}
		else {
			Point = Point->next;
		}
	}
	int kkkkkk = 0;
	tag = false;
	while (Point1->BucketId < finish1) {
		for (iter = Point1->BucketList.begin(); iter != Point1->BucketList.end(); ++iter) {
			movenode = *iter;
			kkkkkk++;
			if (Solutions[movenode] != PASSIVE)
				cout << " if(Solutions[movenode] != PASSIVE) " << endl;
			if ((G->ClusterState[G->Node_Cluster[movenode]] == PASSIVE && perturb_flag[movenode] == 0)) {
				continue;
			}
			tag = true;
			CandNode1.push_back(movenode);
		}
		if (tag) {
			break;
		}
		else {
			Point1 = Point1->next;
		}
	}
	if(CandNode1.size() == 0)
		cout << kkkkkk << endl;
	int best_result = G->Node_Num;
	if (CandNode.size() > 4) {
		CandNode.resize(4);
	}
	if (CandNode1.size() > 4) {
		CandNode1.resize(4);
	}
	if (CandNode.size() == 1 && CandNode1.size() == 1) {
		bestnode = CandNode[0];
		bestnode1 = CandNode1[0];
	}
	else {
		int can;
		int can1;
		best_result = G->Node_Num * 2;
		for (int i = 0; i < CandNode.size(); i++) {
			can = CandNode[i];
			for (int j = 0; j < CandNode1.size(); j++) {
				can1 = CandNode1[j];
				int curtwo_result = G->MoveGain[can] + G->MoveGain[can1] + CalPairScore(can, can1);
				if (curtwo_result < best_result) {
					best_result = curtwo_result;
					best_cand_ver.clear();
					best_cand_ver.push_back(make_pair(can, can1));
				}
				else if (curtwo_result == best_result) {
					best_cand_ver.push_back(make_pair(can, can1));
				}
			}
		}
		pair<int, int> vvvv = best_cand_ver[rand() % best_cand_ver.size()];
		bestnode = vvvv.first;
		bestnode1 = vvvv.second;
	}
	if (CandNode.size() == 0 || CandNode1.size() == 0) {
		std::cout << "Error IN SelectMoveNode! " << CandNode.size() << " " << CandNode1.size() << std::endl;
		exit(-1);
	}
	for (bestiter = Point->BucketList.begin(); bestiter != Point->BucketList.end(); ++bestiter) {
		if (bestnode == *bestiter)break;
	}
	Point->BucketList.erase(bestiter);
	for (bestiter = Point1->BucketList.begin(); bestiter != Point1->BucketList.end(); ++bestiter) {
		if (bestnode1 == *bestiter)break;
	}
	Point1->BucketList.erase(bestiter);
	--G->ClusterNumInASet[G->Node_Cluster[bestnode]];
	DropNode(bestnode);
	AdjustVertexList(bestnode);
	if (TabuStep > 2) {
		G->Node_Tabu[bestnode] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
	}
	else {
		G->Node_Tabu[bestnode] = CurIter + TabuStep;
	}
	++G->ClusterNumInASet[G->Node_Cluster[bestnode1]];
	AddNode(bestnode1);
	AdjustVertexList(bestnode1);
	if (TabuStep > 2) {
		G->Node_Tabu[bestnode1] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
	}
	else {
		G->Node_Tabu[bestnode1] = CurIter + TabuStep;
	}
	if (best_result != G->Node_Num && PreCurSol + best_result != CurSol)
		cout << file << "score wrong" << endl;
	return bestnode;
}
void Solution::SelectMoveNode3(int direct) {
	Bucket* Point;
	int finish;
	std::vector<int>::iterator iter, tmp_iter;
	std::vector<int> CandNode;
	std::vector<int>::iterator bestiter;
	double Maxprob = -1;
	int bestnode = -1;
	int movenode = -1, i;
	bool tag = false;
	if (direct == 1) {
		Point = Bk_Head->next;
		finish = G->Node_Num;
	}
	else {
		Point = BK_Tail_B->next;
		finish = 0;
	}
	int cnt1 = 0;
	int cnt2 = 0;
	bool st = false;
	int localbestnode = 0;
	int localNode_Tabu = 0x3f3f3f3f;
	while (Point->BucketId < finish) {
		for (iter = Point->BucketList.begin(); iter != Point->BucketList.end(); ++iter) {
			movenode = *iter;
			if(Point->BucketList.size() > 0)
				CandNode.push_back(movenode);
			if (G->Node_Tabu[movenode] > CurIter || (G->ClusterState[G->Node_Cluster[movenode]] == PASSIVE && perturb_flag[movenode] == 0)) {
				continue;
			}
			if (CurEpoch == 10042) {
				cout << clique_flag[movenode] << " ";
			}
		}
		Point = Point->next;
	}
	cout << endl;
	cout << CandNode.size() << " " << endl;
}
bool Solution::checkAMoveNodeNum(int a, int b) {
	Graph* G = Graph::GetGraph();
	int ta = SolutionNum;
	int tb = G->Node_Num - SolutionNum;
	for (int node = 1; node <= G->Node_Num; node++) {
		if (G->ClusterState[G->Node_Cluster[node]] == PASSIVE && perturb_flag[node] == 0) {
			if (Solutions[node] == ACTIVE)ta--;
			else tb--;
		}
	}
	if (a != ta || b != tb) {
		cout << G->fname << " " << CurSolutionNum << " " << a << " " << ta << " " << b << " " << tb << endl;
		exit(-1);
		return false;
	}
	else return true;
}
bool Solution::CheckCurSol() {
	int testSol = 0;
	int node, i, neighbor;
	std::vector<int>::iterator iter;
	for (node = 1; node <= G->Node_Num; ++node) {
		iter = G->Adj_List[node].begin();
		G->Node_State[node] = 0;
		while (iter != G->Adj_List[node].end()) {
			neighbor = *iter++;
			if (Solutions[neighbor] == PASSIVE) {
				++G->Node_State[node];
			}
		}
		if (Solutions[node] == ACTIVE && G->Node_State[node] != 0)++testSol;
		if (G->Node_State[node] != G->Gain_Out[node]) {
			std::cout << "Error Gain_Out:" << node << "(" << G->Node_State[node] << "," << G->Gain_Out[node] << ")" << std::endl;
			return false;
		}
		G->Node_State[node] = 0;
	}
	if (testSol != CurSol) {
		return false;
	}
	else {
		return true;
	}
}
bool Solution::CheckGainOut() {
	int i, node, neighbor, count;
	std::vector<int>::iterator iter;
	for (node = 1; node < G->Node_Num; ++node) {
		count = 0;
		for (iter = G->Adj_List[node].begin(); iter != G->Adj_List[node].end(); ++iter) {
			neighbor = *iter;
			if (Solutions[neighbor] == PASSIVE) {
				++count;
			}
		}
		if (count != G->Gain_Out[node]) {
			std::cout << "Error In GainOut:" << node << std::endl;
			return false;
		}
	}
	return true;
}
bool Solution::CheckBucket() {
	Bucket *Point;
	std::vector<int>::iterator iter;
	int node;
	for (node = 1; node <= G->Node_Num; ++node) {
		G->Node_State[node] = 0;
	}
	Point = Bk_Head->next;
	int aaaaa = 0;
	int bbbbb = 0;
	while (Point != BK_Tail_A) {
		for (iter = Point->BucketList.begin(); iter != Point->BucketList.end(); ++iter) {
			node = *iter;
			aaaaa++;
			if (Solutions[node] == PASSIVE || Solutions[node] != ACTIVE) {
				std::cout << "Error In BK" << std::endl;
				return false;
			}
			if (G->MoveGain[node] + 2 != Point->BucketId) {
				std::cout << "Error In BKid" << std::endl;
				return false;
			}
		}
		Point = Point->next;
	}
	Point = Bk_Head->pre;
	while (Point != BK_Tail_B) {
		for (iter = Point->BucketList.begin(); iter != Point->BucketList.end(); ++iter) {
			node = *iter;
			bbbbb++;
			if (Solutions[node] == ACTIVE || Solutions[node] != PASSIVE) {
				std::cout << "Error In BK" << std::endl;
				return false;
			}
			if (G->MoveGain[node] - 2 != Point->BucketId) {
				std::cout << "Error In BKid" << std::endl;
				return false;
			}
		}
		Point = Point->pre;
	}
	return true;
}
bool Solution::CheckBestSolution() {
	int i, node, neighbor;
	int star, finish;
	int solNum, CheckSol;
	int StoreBestSolution = 2;
	std::string Sol = "3,9,11,14,16,17,18,20,21,22,24,26,29,30,34,35,36,39,40,41,42,43,45,46,47,49,54,55,56,";
	std::string words;
	for (node = 1; node <= G->Node_Num; ++node) {
		if (Solutions[node] == ACTIVE) {
			std::cout << "Error in Solutions" << std::endl;
			return false;
		}
	}
	solNum = 0;
	star = 0;
	while (star < Sol.size()) {
		for (finish = star + 1; finish < Sol.size(); ++finish) {
			if (Sol[finish] == ',')break;
		}
		words = Sol.substr(star, finish - star);
		node = std::stoi(words, 0);
		Solutions[node] = ACTIVE;
		++solNum;
		star = finish + 1;
	}
	if (solNum != SolutionNum) {
		std::cout << "Error in SolutionNum" << std::endl;
		return false;
	}
	CheckSol = 0;
	for (node = 1; node <= G->Node_Num; ++node) {
		if (Solutions[node] == PASSIVE)continue;
		for (i = 0; i < G->Adj_List[node].size(); ++i) {
			neighbor = G->Adj_List[node][i];
			if (Solutions[neighbor] == PASSIVE) {
				++CheckSol;
				break;
			}
		}
	}
	std::cout << "BestSol:" << CheckSol << std::endl;
	if (CheckSol != StoreBestSolution) {
		return false;
	}
	return true;
}
bool Solution::RemoveNodeFromBucketList(int node) {
    Bucket *point;
    std::vector<int>::iterator iter;
    point = Bk_Head->next;
    while (point != BK_Tail_A) {
        for (iter = point->BucketList.begin(); iter != point->BucketList.end(); ++iter) {
            if (*iter == node) {
                point->BucketList.erase(iter);
                return true;
            }
        }
        point = point->next;
    }
    point = Bk_Head->pre;
    while (point != BK_Tail_B) {
        for (iter = point->BucketList.begin(); iter != point->BucketList.end(); ++iter) {
            if (*iter == node) {
                point->BucketList.erase(iter);
                return true;
            }
        }
        point = point->pre;
    }
    return false;
}
bool Solution::IsLegalDropNode(int node) {
    if (node <= 0 || node > G->Node_Num) return false;
    if (Solutions[node] != ACTIVE) return false;
    if (G->Node_Tabu[node] > CurIter) return false;
    if (G->ClusterState[G->Node_Cluster[node]] == PASSIVE && perturb_flag[node] == 0) return false;
    return true;
}
bool Solution::IsLegalAddNode(int node) {
    if (node <= 0 || node > G->Node_Num) return false;
    if (Solutions[node] != PASSIVE) return false;
    if (G->ClusterState[G->Node_Cluster[node]] == PASSIVE && perturb_flag[node] == 0) return false;
    return true;
}
std::vector<int> Solution::CollectMoveCandidates(int direct, int limit) {
    std::vector<int> cand;
    Bucket *Point;
    int finish;
    std::vector<int>::iterator iter;
    if (direct == 1) {
        Point = Bk_Head->next;
        finish = G->Node_Num;
    }
    else {
        Point = BK_Tail_B->next;
        finish = 0;
    }
    while (Point->BucketId < finish && (int)cand.size() < limit) {
        for (iter = Point->BucketList.begin(); iter != Point->BucketList.end() && (int)cand.size() < limit; ++iter) {
            int node = *iter;
            if (direct == 1) {
                if (IsLegalDropNode(node)) cand.push_back(node);
            }
            else {
                if (IsLegalAddNode(node)) cand.push_back(node);
            }
        }
        Point = Point->next;
    }
    return cand;
}
int Solution::SelectMoveNodePairRecord(int TabuStep, int &outDrop, int &outAdd, std::vector<int> *seedNeighbors) {
    Bucket* Point;
    Bucket* Point1;
    int finish = G->Node_Num;
    int finish1 = 0;
    std::vector<int> CandNode;
    std::vector<int> CandNode1;
    Point = Bk_Head->next;
    Point1 = BK_Tail_B->next;
    std::vector<int>::iterator iter;
    std::vector<int>::iterator bestiter;
    int bestnode = -1;
    int bestnode1 = -1;
    int movenode = -1;
    bool tag = false;
    vector<pair<int, int> > best_cand_ver;
    int PreCurSol = CurSol;
    while (Point->BucketId < finish) {
        for (iter = Point->BucketList.begin(); iter != Point->BucketList.end(); ++iter) {
            movenode = *iter;
            if (!IsLegalDropNode(movenode)) continue;
            tag = true;
            CandNode.push_back(movenode);
        }
        if (tag) break;
        else Point = Point->next;
    }
    tag = false;
    while (Point1->BucketId < finish1) {
        for (iter = Point1->BucketList.begin(); iter != Point1->BucketList.end(); ++iter) {
            movenode = *iter;
            if (!IsLegalAddNode(movenode)) continue;
            tag = true;
            CandNode1.push_back(movenode);
        }
        if (tag) break;
        else Point1 = Point1->next;
    }
    if (CandNode.size() > 4) CandNode.resize(4);
    if (CandNode1.size() > 4) CandNode1.resize(4);
    if (CandNode.size() == 0 || CandNode1.size() == 0) {
        return -1;
    }
    int best_result = G->Node_Num * 2;
    if (CandNode.size() == 1 && CandNode1.size() == 1) {
        bestnode = CandNode[0];
        bestnode1 = CandNode1[0];
        best_result = G->MoveGain[bestnode] + G->MoveGain[bestnode1] + CalPairScore(bestnode, bestnode1);
    }
    else {
        for (int i = 0; i < (int)CandNode.size(); i++) {
            int can = CandNode[i];
            for (int j = 0; j < (int)CandNode1.size(); j++) {
                int can1 = CandNode1[j];
                int curtwo_result = G->MoveGain[can] + G->MoveGain[can1] + CalPairScore(can, can1);
                if (curtwo_result < best_result) {
                    best_result = curtwo_result;
                    best_cand_ver.clear();
                    best_cand_ver.push_back(make_pair(can, can1));
                }
                else if (curtwo_result == best_result) {
                    best_cand_ver.push_back(make_pair(can, can1));
                }
            }
        }
        pair<int, int> vvvv = best_cand_ver[Rand->RandInt(0, (int)best_cand_ver.size() - 1)];
        bestnode = vvvv.first;
        bestnode1 = vvvv.second;
    }
    if (seedNeighbors != NULL) {
        seedNeighbors->clear();
        for (int x : G->Adj_List[bestnode]) seedNeighbors->push_back(x);
        for (int x : G->Adj_List[bestnode1]) seedNeighbors->push_back(x);
    }
    outDrop = bestnode;
    outAdd = bestnode1;
    for (bestiter = Point->BucketList.begin(); bestiter != Point->BucketList.end(); ++bestiter) {
        if (bestnode == *bestiter) break;
    }
    if (bestiter != Point->BucketList.end()) Point->BucketList.erase(bestiter);
    for (bestiter = Point1->BucketList.begin(); bestiter != Point1->BucketList.end(); ++bestiter) {
        if (bestnode1 == *bestiter) break;
    }
    if (bestiter != Point1->BucketList.end()) Point1->BucketList.erase(bestiter);
    --G->ClusterNumInASet[G->Node_Cluster[bestnode]];
    DropNode(bestnode);
    AdjustVertexList(bestnode);
    if (TabuStep > 2) G->Node_Tabu[bestnode] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[bestnode] = CurIter + TabuStep;
    ++G->ClusterNumInASet[G->Node_Cluster[bestnode1]];
    AddNode(bestnode1);
    AdjustVertexList(bestnode1);
    if (TabuStep > 2) G->Node_Tabu[bestnode1] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[bestnode1] = CurIter + TabuStep;
    return bestnode;
}
bool Solution::MyChooseDirectAtPairOpportunity() {
    return Rand->RandInt(1, 100) <= DIRECT_PROB;
}
void Solution::MyUpdatePairMAB(int arm, int beforeCur, int beforeBest, int afterCur, bool success) {
    (void)arm; (void)beforeCur; (void)beforeBest; (void)afterCur; (void)success;
}
void Solution::ApplyOriginalSourceMove(int TabuStep) {
    int dropnode, addnode;
    if (CurSol <= BestSol) {
        int beforeCur = CurSol;
        int beforeBest = BestSol;
        bool chooseDirect = MyChooseDirectAtPairOpportunity();
        if (chooseDirect) {
            bool ok = ApplyDirect2PairMove(TabuStep);
            if (ok) {
                MyUpdatePairMAB(1, beforeCur, beforeBest, CurSol, true);
                return;
            }
            MyUpdatePairMAB(1, beforeCur, beforeBest, beforeCur, false);
        }
        SelectMoveNodePair(TabuStep);
        MyUpdatePairMAB(0, beforeCur, beforeBest, CurSol, true);
    }
    else {
        dropnode = SelectMoveNode(1);
        --G->ClusterNumInASet[G->Node_Cluster[dropnode]];
        DropNode(dropnode);
        AdjustVertexList(dropnode);
        if (TabuStep > 2) G->Node_Tabu[dropnode] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
        else G->Node_Tabu[dropnode] = CurIter + TabuStep;
        addnode = SelectMoveNode(0);
        ++G->ClusterNumInASet[G->Node_Cluster[addnode]];
        AddNode(addnode);
        AdjustVertexList(addnode);
    }
}
void Solution::ApplyOriginalRepairBlock(int TabuStep, int steps) {
    for (int r = 0; r < steps; ++r) {
        if (Timer->OverCutoff()) return;
        ++TotalIter;
        ++CurIter;
        ApplyOriginalSourceMove(TabuStep);
        if (CurSol < LocalBestSol) LocalBestSol = CurSol;
        if (CurSol < BestSol) StoreSolutions();
    }
}
bool Solution::ApplyPairMoveManual(int dropnode, int addnode, int TabuStep) {
    if (!IsLegalDropNode(dropnode) || !IsLegalAddNode(addnode)) return false;
    RemoveNodeFromBucketList(dropnode);
    RemoveNodeFromBucketList(addnode);
    --G->ClusterNumInASet[G->Node_Cluster[dropnode]];
    DropNode(dropnode);
    AdjustVertexList(dropnode);
    if (TabuStep > 2) G->Node_Tabu[dropnode] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[dropnode] = CurIter + TabuStep;
    ++G->ClusterNumInASet[G->Node_Cluster[addnode]];
    AddNode(addnode);
    AdjustVertexList(addnode);
    if (TabuStep > 2) G->Node_Tabu[addnode] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[addnode] = CurIter + TabuStep;
    return true;
}
bool Solution::ApplyNeighborFollowPairMove(int TabuStep) {
    int beforeCur = CurSol;
    int beforeBest = BestSol;
    int drop1 = -1, add1 = -1;
    std::vector<int> seedNeighbors;
    if (SelectMoveNodePairRecord(TabuStep, drop1, add1, &seedNeighbors) == -1) {
        return false;
    }
    if (seedNeighbors.empty()) return true;
    std::vector<int> seen(G->Node_Num + 1, 0);
    int bestNode = -1;
    int bestGain = G->Node_Num * 4;
    for (int x : seedNeighbors) {
        if (x <= 0 || x > G->Node_Num || seen[x]) continue;
        seen[x] = 1;
        if (G->Node_Tabu[x] > CurIter) continue;
        if (Solutions[x] == ACTIVE && !IsLegalDropNode(x)) continue;
        if (Solutions[x] == PASSIVE && !IsLegalAddNode(x)) continue;
        if (G->MoveGain[x] < bestGain) {
            bestGain = G->MoveGain[x];
            bestNode = x;
        }
    }
    if (bestNode == -1) return true;
    bool ok = false;
    if (Solutions[bestNode] == ACTIVE) {
        if (!IsLegalDropNode(bestNode)) return true;
        RemoveNodeFromBucketList(bestNode);
        --G->ClusterNumInASet[G->Node_Cluster[bestNode]];
        DropNode(bestNode);
        AdjustVertexList(bestNode);
        if (TabuStep > 2) G->Node_Tabu[bestNode] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
        else G->Node_Tabu[bestNode] = CurIter + TabuStep;
        int add2 = SelectMoveNode(0);
        ++G->ClusterNumInASet[G->Node_Cluster[add2]];
        AddNode(add2);
        AdjustVertexList(add2);
        ok = true;
    }
    else if (Solutions[bestNode] == PASSIVE) {
        if (!IsLegalAddNode(bestNode)) return true;
        RemoveNodeFromBucketList(bestNode);
        int drop2 = SelectMoveNode(1);
        --G->ClusterNumInASet[G->Node_Cluster[drop2]];
        DropNode(drop2);
        AdjustVertexList(drop2);
        if (TabuStep > 2) G->Node_Tabu[drop2] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
        else G->Node_Tabu[drop2] = CurIter + TabuStep;
        ++G->ClusterNumInASet[G->Node_Cluster[bestNode]];
        AddNode(bestNode);
        AdjustVertexList(bestNode);
        if (TabuStep > 2) G->Node_Tabu[bestNode] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
        else G->Node_Tabu[bestNode] = CurIter + TabuStep;
        ok = true;
    }
    if (ok && BestSol >= beforeBest && CurSol > beforeCur + 5) {
        compound_cooldown = 500;
    }
    return true;
}
int Solution::EstimateDirect2PairDelta(int d1, int d2, int a1, int a2) {
    if (d1 == d2 || a1 == a2) return G->Node_Num * 10;
    int p1 = G->MoveGain[d1] + G->MoveGain[a1] + CalPairScore(d1, a1)
           + G->MoveGain[d2] + G->MoveGain[a2] + CalPairScore(d2, a2);
    int p2 = G->MoveGain[d1] + G->MoveGain[a2] + CalPairScore(d1, a2)
           + G->MoveGain[d2] + G->MoveGain[a1] + CalPairScore(d2, a1);
    int best = std::min(p1, p2);
    if (G->Adj_Matrix[d1][d2]) best += 1;
    if (G->Adj_Matrix[a1][a2]) best += 1;
    if (G->Adj_Matrix[d1][a2]) best -= 1;
    if (G->Adj_Matrix[d2][a1]) best -= 1;
    return best;
}
bool Solution::ApplyDirect2PairMove(int TabuStep) {
    const int LIMIT = DIRECT_LIMIT;
    std::vector<int> drops = CollectMoveCandidates(1, LIMIT);
    std::vector<int> adds = CollectMoveCandidates(0, LIMIT);
    if (drops.size() < 2 || adds.size() < 2) return false;
    int bestD1 = -1, bestD2 = -1, bestA1 = -1, bestA2 = -1;
    int bestDelta = G->Node_Num * 10;
    for (int i = 0; i < (int)drops.size(); ++i) {
        for (int j = i + 1; j < (int)drops.size(); ++j) {
            for (int p = 0; p < (int)adds.size(); ++p) {
                for (int q = p + 1; q < (int)adds.size(); ++q) {
                    int delta = EstimateDirect2PairDelta(drops[i], drops[j], adds[p], adds[q]);
                    if (delta < bestDelta) {
                        bestDelta = delta;
                        bestD1 = drops[i]; bestD2 = drops[j];
                        bestA1 = adds[p]; bestA2 = adds[q];
                    }
                }
            }
        }
    }
    if (bestD1 == -1 || bestDelta > 1) return false;
    int beforeCur = CurSol;
    int beforeBest = BestSol;
    RemoveNodeFromBucketList(bestD1);
    RemoveNodeFromBucketList(bestD2);
    RemoveNodeFromBucketList(bestA1);
    RemoveNodeFromBucketList(bestA2);
    --G->ClusterNumInASet[G->Node_Cluster[bestD1]];
    DropNode(bestD1);
    AdjustVertexList(bestD1);
    if (TabuStep > 2) G->Node_Tabu[bestD1] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[bestD1] = CurIter + TabuStep;
    --G->ClusterNumInASet[G->Node_Cluster[bestD2]];
    DropNode(bestD2);
    AdjustVertexList(bestD2);
    if (TabuStep > 2) G->Node_Tabu[bestD2] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[bestD2] = CurIter + TabuStep;
    ++G->ClusterNumInASet[G->Node_Cluster[bestA1]];
    AddNode(bestA1);
    AdjustVertexList(bestA1);
    if (TabuStep > 2) G->Node_Tabu[bestA1] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[bestA1] = CurIter + TabuStep;
    ++G->ClusterNumInASet[G->Node_Cluster[bestA2]];
    AddNode(bestA2);
    AdjustVertexList(bestA2);
    if (TabuStep > 2) G->Node_Tabu[bestA2] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[bestA2] = CurIter + TabuStep;
    if (BestSol >= beforeBest && CurSol > beforeCur + 5) {
        compound_cooldown = 5000;
    }
    return true;
}
void Solution::CollectOneTwoHopNodes(int seed, std::vector<int> &oneHop, std::vector<int> &twoHop, int maxTwoHop) {
    oneHop.clear();
    twoHop.clear();
    if (seed <= 0 || seed > G->Node_Num) return;
    std::vector<int> seen(G->Node_Num + 1, 0);
    seen[seed] = 1;
    for (int x : G->Adj_List[seed]) {
        if (x <= 0 || x > G->Node_Num || seen[x]) continue;
        seen[x] = 1;
        oneHop.push_back(x);
    }
    for (int x : oneHop) {
        for (int y : G->Adj_List[x]) {
            if (y <= 0 || y > G->Node_Num || seen[y]) continue;
            seen[y] = 1;
            twoHop.push_back(y);
            if ((int)twoHop.size() >= maxTwoHop) return;
        }
    }
}
bool Solution::LabelIslandStats(int seed, int &oneSame, int &oneOpp, int &twoSame, int &twoOpp, int maxTwoHop) {
    oneSame = oneOpp = twoSame = twoOpp = 0;
    if (seed <= 0 || seed > G->Node_Num) return false;
    int state = Solutions[seed];
    if (state != ACTIVE && state != PASSIVE) return false;
    std::vector<int> oneHop, twoHop;
    CollectOneTwoHopNodes(seed, oneHop, twoHop, maxTwoHop);
    for (int x : oneHop) {
        if (Solutions[x] == state) oneSame++;
        else if (Solutions[x] == -state) oneOpp++;
    }
    for (int x : twoHop) {
        if (Solutions[x] == state) twoSame++;
        else if (Solutions[x] == -state) twoOpp++;
    }
    return true;
}
bool Solution::IsLabelIslandVertex(int node, bool strictMode) {
    if (node <= 0 || node > G->Node_Num) return false;
    if (Solutions[node] == ACTIVE) {
        if (!IsLegalDropNode(node)) return false;
    }
    else if (Solutions[node] == PASSIVE) {
        if (!IsLegalAddNode(node)) return false;
    }
    else return false;
    int oneSame, oneOpp, twoSame, twoOpp;
    if (!LabelIslandStats(node, oneSame, oneOpp, twoSame, twoOpp)) return false;
    int oneTotal = oneSame + oneOpp;
    int twoTotal = twoSame + twoOpp;
    if (oneTotal == 0) return false;
    if (strictMode) {
        bool one_ok = (oneOpp >= oneSame) || (oneOpp * 100 >= 65 * std::max(1, oneTotal));
        bool two_ok = (twoTotal == 0) || (twoOpp >= twoSame) || (twoSame <= 2) || (twoOpp * 100 >= 70 * std::max(1, twoTotal));
        return one_ok && two_ok;
    }
    else {
        bool one_ok = (oneOpp >= oneSame) || (oneOpp * 100 >= 55 * std::max(1, oneTotal));
        bool two_ok = (twoTotal == 0) || (twoOpp >= twoSame) || (twoSame <= 4) || (twoOpp * 100 >= 60 * std::max(1, twoTotal));
        return one_ok && two_ok;
    }
}
int Solution::SelectBestLabelIslandSeed(bool strictMode) {
    int bestNode = -1;
    int bestGain = G->Node_Num * 10;
    int bestOppScore = -1;
    for (int node = 1; node <= G->Node_Num; ++node) {
        if (!IsLabelIslandVertex(node, strictMode)) continue;
        if (G->MoveGain[node] > 0) continue;
        int oneSame, oneOpp, twoSame, twoOpp;
        LabelIslandStats(node, oneSame, oneOpp, twoSame, twoOpp);
        int oppScore = oneOpp + twoOpp;
        if (G->MoveGain[node] < bestGain || (G->MoveGain[node] == bestGain && oppScore > bestOppScore)) {
            bestGain = G->MoveGain[node];
            bestOppScore = oppScore;
            bestNode = node;
        }
    }
    return bestNode;
}
int Solution::FindBestIslandMate(int seed, bool strictMode) {
    if (seed <= 0 || seed > G->Node_Num) return -1;
    int state = Solutions[seed];
    if (state != ACTIVE && state != PASSIVE) return -1;
    std::vector<int> oneHop, twoHop;
    CollectOneTwoHopNodes(seed, oneHop, twoHop, 800);
    std::vector<int> cand;
    cand.insert(cand.end(), oneHop.begin(), oneHop.end());
    cand.insert(cand.end(), twoHop.begin(), twoHop.end());
    std::sort(cand.begin(), cand.end());
    cand.erase(std::unique(cand.begin(), cand.end()), cand.end());
    int bestNode = -1;
    int bestGain = G->Node_Num * 10;
    int bestOppScore = -1;
    for (int x : cand) {
        if (x == seed) continue;
        if (Solutions[x] != state) continue;
        if (!IsLabelIslandVertex(x, strictMode)) continue;
        int oneSame, oneOpp, twoSame, twoOpp;
        LabelIslandStats(x, oneSame, oneOpp, twoSame, twoOpp);
        int oppScore = oneOpp + twoOpp;
        if (G->MoveGain[x] < bestGain || (G->MoveGain[x] == bestGain && oppScore > bestOppScore)) {
            bestGain = G->MoveGain[x];
            bestOppScore = oppScore;
            bestNode = x;
        }
    }
    return bestNode;
}
int Solution::SelectBestLegalAddExcept(int ex1, int ex2) {
    std::vector<int> cand = CollectMoveCandidates(0, 80);
    int best = -1;
    int bestGain = G->Node_Num * 10;
    for (int x : cand) {
        if (x == ex1 || x == ex2) continue;
        if (!IsLegalAddNode(x)) continue;
        if (G->MoveGain[x] < bestGain) {
            bestGain = G->MoveGain[x];
            best = x;
        }
    }
    return best;
}
int Solution::SelectBestLegalDropExcept(int ex1, int ex2) {
    std::vector<int> cand = CollectMoveCandidates(1, 80);
    int best = -1;
    int bestGain = G->Node_Num * 10;
    for (int x : cand) {
        if (x == ex1 || x == ex2) continue;
        if (!IsLegalDropNode(x)) continue;
        if (G->MoveGain[x] < bestGain) {
            bestGain = G->MoveGain[x];
            best = x;
        }
    }
    return best;
}
bool Solution::MoveActiveToPassiveSingle(int node, int TabuStep) {
    if (!IsLegalDropNode(node)) return false;
    RemoveNodeFromBucketList(node);
    --G->ClusterNumInASet[G->Node_Cluster[node]];
    DropNode(node);
    AdjustVertexList(node);
    if (TabuStep > 2) G->Node_Tabu[node] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[node] = CurIter + TabuStep;
    return true;
}
bool Solution::MovePassiveToActiveSingle(int node, int TabuStep) {
    if (!IsLegalAddNode(node)) return false;
    RemoveNodeFromBucketList(node);
    ++G->ClusterNumInASet[G->Node_Cluster[node]];
    AddNode(node);
    AdjustVertexList(node);
    if (TabuStep > 2) G->Node_Tabu[node] = CurIter + 1 + Rand->RandInt(1, TabuStep - 1);
    else G->Node_Tabu[node] = CurIter + TabuStep;
    return true;
}
bool Solution::ApplyLabelIsland1PairMove(int TabuStep) {
    int seed = SelectBestLabelIslandSeed(true);
    if (seed == -1) return false;
    if (Solutions[seed] == ACTIVE) {
        if (!MoveActiveToPassiveSingle(seed, TabuStep)) return false;
        int add = SelectBestLegalAddExcept(seed, -1);
        if (add == -1) return false;
        return MovePassiveToActiveSingle(add, TabuStep);
    }
    else if (Solutions[seed] == PASSIVE) {
        if (!MovePassiveToActiveSingle(seed, TabuStep)) return false;
        int drop = SelectBestLegalDropExcept(seed, -1);
        if (drop == -1) return false;
        return MoveActiveToPassiveSingle(drop, TabuStep);
    }
    return false;
}
bool Solution::ApplyLabelIsland2PairMove(int TabuStep) {
    int seed = SelectBestLabelIslandSeed(true);
    if (seed == -1) return false;
    int mate = FindBestIslandMate(seed, false);
    if (mate == -1) return false;
    if (Solutions[seed] != Solutions[mate]) return false;
    if (Solutions[seed] == ACTIVE) {
        if (!MoveActiveToPassiveSingle(seed, TabuStep)) return false;
        if (!MoveActiveToPassiveSingle(mate, TabuStep)) return false;
        int add1 = SelectBestLegalAddExcept(seed, mate);
        if (add1 == -1) return false;
        if (!MovePassiveToActiveSingle(add1, TabuStep)) return false;
        int add2 = SelectBestLegalAddExcept(seed, mate);
        if (add2 == -1) return false;
        return MovePassiveToActiveSingle(add2, TabuStep);
    }
    else if (Solutions[seed] == PASSIVE) {
        if (!MovePassiveToActiveSingle(seed, TabuStep)) return false;
        if (!MovePassiveToActiveSingle(mate, TabuStep)) return false;
        int drop1 = SelectBestLegalDropExcept(seed, mate);
        if (drop1 == -1) return false;
        if (!MoveActiveToPassiveSingle(drop1, TabuStep)) return false;
        int drop2 = SelectBestLegalDropExcept(seed, mate);
        if (drop2 == -1) return false;
        return MoveActiveToPassiveSingle(drop2, TabuStep);
    }
    return false;
}
void Solution::ClearNodeTabu() {
    for (int node = 1; node <= G->Node_Num; ++node) G->Node_Tabu[node] = 0;
}
void Solution::RecomputeMovableCountsByLocksFast() {
    int ta = 0, tb = 0;
    for (int node = 1; node <= G->Node_Num; ++node) {
        int cid = G->Node_Cluster[node];
        bool locked = (cid >= 0 && cid < (int)G->ClusterState.size() && G->ClusterState[cid] == PASSIVE && perturb_flag[node] == 0);
        if (locked) continue;
        if (Solutions[node] == ACTIVE) ++ta;
        else if (Solutions[node] == PASSIVE) ++tb;
    }
    AMoveNodeNum = ta;
    BMoveNodeNum = tb;
}
void Solution::ResetClusterLocksForFastRandom() {
    for (int node = 1; node <= G->Node_Num; ++node) {
        G->Node_Tabu[node] = 0;
        G->Node_Cluster[node] = 0;
    }
    for (size_t i = 0; i < G->ClusterState.size(); ++i) G->ClusterState[i] = ACTIVE;
    for (size_t i = 0; i < G->ClusterNumInASet.size(); ++i) G->ClusterNumInASet[i] = 0;
    for (size_t i = 1; i < G->Clustering.size(); ++i) G->Clustering[i].clear();
    for (int x : record_large) {
        if (x >= 0 && x < (int)perturb_flag.size()) perturb_flag[x] = 0;
    }
    record_large.clear();
    RecomputeMovableCountsByLocksFast();
}
bool Solution::IsMoveAllowedNoTabu(int node, int side) {
    if (node <= 0 || node > G->Node_Num) return false;
    if (Solutions[node] != side) return false;
    if (G->ClusterState[G->Node_Cluster[node]] == PASSIVE && perturb_flag[node] == 0) return false;
    return true;
}
bool Solution::FastLabelStats(int seed, int fromSide, int &oneSame, int &oneOpp, int &twoSame, int &twoOpp, int maxTwoHop) {
    oneSame = oneOpp = twoSame = twoOpp = 0;
    if (seed <= 0 || seed > G->Node_Num || Solutions[seed] != fromSide) return false;
    std::vector<int> seen(G->Node_Num + 1, 0);
    seen[seed] = 1;
    std::vector<int> oneHop;
    for (int x : G->Adj_List[seed]) {
        if (x <= 0 || x > G->Node_Num || seen[x]) continue;
        seen[x] = 1;
        oneHop.push_back(x);
        if (Solutions[x] == fromSide) ++oneSame; else ++oneOpp;
    }
    int twoScanned = 0;
    for (int x : oneHop) {
        for (int y : G->Adj_List[x]) {
            if (y <= 0 || y > G->Node_Num || seen[y]) continue;
            seen[y] = 1;
            if (Solutions[y] == fromSide) ++twoSame; else ++twoOpp;
            if (++twoScanned >= maxTwoHop) return true;
        }
    }
    return true;
}
bool Solution::IsFastIslandVertex(int node, int fromSide) {
    if (!IsMoveAllowedNoTabu(node, fromSide)) return false;
    int oneSame, oneOpp, twoSame, twoOpp;
    if (!FastLabelStats(node, fromSide, oneSame, oneOpp, twoSame, twoOpp)) return false;
    int oneTotal = oneSame + oneOpp;
    int twoTotal = twoSame + twoOpp;
    if (oneTotal <= 0 || twoTotal <= 0) return false;
    bool one_ok = (oneOpp >= oneSame + 1) || (oneOpp * 100 >= 55 * std::max(1, oneTotal));
    bool two_ok = (twoOpp >= twoSame) || (twoOpp * 100 >= 55 * std::max(1, twoTotal));
    return one_ok && two_ok;
}
bool Solution::SelectCompensationNoTabu(int compSide, int need, const std::vector<int> &forbid, std::vector<int> &comp) {
    comp.clear();
    if (need <= 0) return true;
    std::vector<int> banned(G->Node_Num + 1, 0);
    for (int x : forbid) if (x >= 1 && x <= G->Node_Num) banned[x] = 1;
    Bucket *Point;
    int finish;
    if (compSide == ACTIVE) {
        Point = Bk_Head->next;
        finish = G->Node_Num;
    } else {
        Point = BK_Tail_B->next;
        finish = 0;
    }
    while (Point->BucketId < finish && (int)comp.size() < need) {
        for (int node : Point->BucketList) {
            if ((int)comp.size() >= need) break;
            if (node <= 0 || node > G->Node_Num) continue;
            if (banned[node]) continue;
            if (!IsMoveAllowedNoTabu(node, compSide)) continue;
            banned[node] = 1;
            comp.push_back(node);
        }
        Point = Point->next;
    }
    return (int)comp.size() == need;
}
bool Solution::TryBuildFastIslandPlan(int seed, int fromSide, std::vector<int> &group, std::vector<int> &comp) {
    group.clear(); comp.clear();
    if (!IsFastIslandVertex(seed, fromSide)) return false;
    std::vector<int> seen(G->Node_Num + 1, 0);
    seen[seed] = 1;
    group.push_back(seed);
    std::vector<int> oneHop;
    for (int x : G->Adj_List[seed]) {
        if (x <= 0 || x > G->Node_Num || seen[x]) continue;
        seen[x] = 1;
        oneHop.push_back(x);
        if (Solutions[x] == fromSide && IsFastIslandVertex(x, fromSide)) group.push_back(x);
    }
    for (int x : oneHop) {
        for (int y : G->Adj_List[x]) {
            if (y <= 0 || y > G->Node_Num || seen[y]) continue;
            seen[y] = 1;
            if (Solutions[y] == fromSide && IsFastIslandVertex(y, fromSide)) group.push_back(y);
        }
    }
    int compSide = (fromSide == ACTIVE ? PASSIVE : ACTIVE);
    if (!SelectCompensationNoTabu(compSide, (int)group.size(), group, comp)) return false;
    return true;
}
bool Solution::ApplyFastIslandPlan(int fromSide, const std::vector<int> &group, const std::vector<int> &comp, int TabuStep) {
    if (group.empty() || comp.size() != group.size()) return false;
    for (int x : group) if (!IsMoveAllowedNoTabu(x, fromSide)) return false;
    int compSide = (fromSide == ACTIVE ? PASSIVE : ACTIVE);
    for (int y : comp) if (!IsMoveAllowedNoTabu(y, compSide)) return false;
    for (int x : group) RemoveNodeFromBucketList(x);
    for (int y : comp) RemoveNodeFromBucketList(y);
    auto write_tabu = [&](int node) {
        int labelTabuStep = TabuStep;
        if (labelTabuStep > 2) G->Node_Tabu[node] = CurIter + 1 + Rand->RandInt(1, labelTabuStep - 1);
        else G->Node_Tabu[node] = CurIter + labelTabuStep;
    };
    if (fromSide == ACTIVE) {
        for (int x : group) {
            --G->ClusterNumInASet[G->Node_Cluster[x]];
            DropNode(x);
            AdjustVertexList(x);
            write_tabu(x);
        }
        for (int y : comp) {
            ++G->ClusterNumInASet[G->Node_Cluster[y]];
            AddNode(y);
            AdjustVertexList(y);
            write_tabu(y);
        }
    } else {
        for (int x : group) {
            ++G->ClusterNumInASet[G->Node_Cluster[x]];
            AddNode(x);
            AdjustVertexList(x);
            write_tabu(x);
        }
        for (int y : comp) {
            --G->ClusterNumInASet[G->Node_Cluster[y]];
            DropNode(y);
            AdjustVertexList(y);
            write_tabu(y);
        }
    }
    RecomputeMovableCountsByLocksFast();
    return true;
}
bool Solution::ApplyFastBucketLabelIslandMove(int TabuStep) {
    if (G->Node_Num < FAST_LABEL_MIN_NODE) return false;
    Bucket *dropPoint = Bk_Head->next;
    Bucket *addPoint = BK_Tail_B->next;
    int checked = 0;
    while (checked < FAST_LABEL_SEED_LIMIT) {
        bool dropDone = (dropPoint->BucketId >= G->Node_Num);
        bool addDone = (addPoint->BucketId >= 0);
        if (dropDone && addDone) break;
        bool chooseDrop = false;
        if (addDone) chooseDrop = true;
        else if (dropDone) chooseDrop = false;
        else chooseDrop = (dropPoint->BucketId <= addPoint->BucketId);
        Bucket *Point = chooseDrop ? dropPoint : addPoint;
        int fromSide = chooseDrop ? ACTIVE : PASSIVE;
        bool advanced = false;
        for (int seed : Point->BucketList) {
            if (checked >= FAST_LABEL_SEED_LIMIT) break;
            if (Solutions[seed] != fromSide) continue;
            ++checked;
            std::vector<int> group, comp;
            if (TryBuildFastIslandPlan(seed, fromSide, group, comp)) {
                return ApplyFastIslandPlan(fromSide, group, comp, TabuStep);
            }
        }
        if (chooseDrop) dropPoint = dropPoint->next;
        else addPoint = addPoint->next;
        advanced = true;
        if (!advanced) break;
    }
    return false;
}
bool Solution::PerTurbRandomFixedVertices(int totalVertices) {
    if (totalVertices <= 0) return false;
    ResetClusterLocksForFastRandom();
    int TabuStep = std::max(1, std::min(AMoveNodeNum, BMoveNodeNum));
    int pairs = std::max(1, totalVertices / 2);
    pairs = std::min(pairs, std::min(AMoveNodeNum, BMoveNodeNum));
    std::vector<int> used(G->Node_Num + 1, 0);
    int applied = 0;
    for (int t = 0; t < pairs; ++t) {
        int drop = -1, add = -1;
        int attempts = std::max(200, std::min(G->Node_Num * 2, 2000));
        for (int s = 0; s < attempts && drop == -1; ++s) {
            int x = Rand->RandInt(1, G->Node_Num);
            if (!used[x] && Solutions[x] == ACTIVE && IsMoveAllowedNoTabu(x, ACTIVE)) drop = x;
        }
        for (int s = 0; s < attempts && add == -1; ++s) {
            int x = Rand->RandInt(1, G->Node_Num);
            if (!used[x] && x != drop && Solutions[x] == PASSIVE && IsMoveAllowedNoTabu(x, PASSIVE)) add = x;
        }
        if (drop == -1 || add == -1) break;
        if (!MoveActiveToPassiveSingle(drop, TabuStep)) break;
        used[drop] = 1;
        if (!MovePassiveToActiveSingle(add, TabuStep)) break;
        used[add] = 1;
        ++applied;
    }
    RecomputeMovableCountsByLocksFast();
    ClearNodeTabu();
    return applied > 0;
}
int Solution::SelectCompoundActionMAB() {
    const double exploration_c = 0.60;
    int best_action = 0;
    double best_ucb = -1e100;
    for (int a = 0; a <= 1; ++a) {
        double avg = compound_mab_sum_rewards[a] / std::max(1, compound_mab_counts[a]);
        double explore = exploration_c * sqrt(log((double)compound_mab_total + 2.0) / std::max(1, compound_mab_counts[a]));
        double ucb = avg + explore;
        if (a == 1) ucb -= 0.25;
        if (ucb > best_ucb) {
            best_ucb = ucb;
            best_action = a;
        }
    }
    return best_action;
}
void Solution::UpdateCompoundMAB(int action, int beforeCur, int beforeBest, int afterCur) {
    double reward = 0.0;
    if (afterCur < beforeBest) reward = 4.0;
    else if (afterCur < beforeCur) reward = 2.0;
    else if (afterCur <= beforeCur + 2) reward = 0.5;
    else reward = -1.0;
    if (action == 1) reward -= 0.5;
    if (reward > 4.0) reward = 4.0;
    if (reward < -2.0) reward = -2.0;
    compound_mab_sum_rewards[action] += reward;
    compound_mab_counts[action]++;
    compound_mab_total++;
}
void Solution::TabuSearch() {
    int unbetter = 0;
    int TabuStep;
    CurIter = 0;
    LocalBestSol = G->Node_Num;
    if (PerturbMethod == "HCluster") {
        TabuStep = AMoveNodeNum < BMoveNodeNum ? AMoveNodeNum : BMoveNodeNum;
        if (TabuStep == 0) return;
        total_cur_sol += CurSol; total_tabu += TabuStep; stepp++;
    } else { TabuStep = CurSol; if (TabuStep <= 0) TabuStep = 1; }
    int raw_bound = AMoveNodeNum + BMoveNodeNum;
    int ratio_bound = (int)(0.85 * G->Node_Num);
    if (ratio_bound < 1) ratio_bound = 1;
    if (raw_bound < 1) raw_bound = ratio_bound;
    UnBetterBound = std::min(raw_bound, ratio_bound);
    bool label_tried_this_round = false;
    bool best_updated_this_round = false;
    while (unbetter <= UnBetterBound) {
        if (Timer->OverCutoff()) return;
        ++TotalIter; ++CurIter;
        bool did_label = false;
        bool allow_label_trigger = (!label_tried_this_round && G->Node_Num >= FAST_LABEL_MIN_NODE &&
            unbetter * 100 >= FAST_LABEL_TRIGGER_PERCENT * std::max(1, UnBetterBound));
        if (allow_label_trigger) {
            did_label = ApplyFastBucketLabelIslandMove(TabuStep);
            label_tried_this_round = true;
        }
        if (!did_label) ApplyOriginalSourceMove(TabuStep);
        if (CurSol < LocalBestSol) { LocalBestSol = CurSol; unbetter = 0; }
        else ++unbetter;
        if (CurSol < BestSol) { StoreSolutions(); best_updated_this_round = true; }
    }
}
void Solution::OutputPartition(std::ostream& out) {
	std::vector<int> setA, setB;
	for (int i = 1; i <= G->Node_Num; ++i) {
		if (BestSolutions[i] == ACTIVE) {
			setA.push_back(i);
		} else {
			setB.push_back(i);
		}
	}
	out << "A:";
	for (size_t i = 0; i < setA.size(); ++i) {
		out << " " << setA[i];
	}
	out << std::endl;
	out << "B:";
	for (size_t i = 0; i < setB.size(); ++i) {
		out << " " << setB[i];
	}
	out << std::endl;
}
void Solution::InitDebugFile(const std::string& filename) {
	if (debug) {
		fDebug.open(filename, std::ios::out);
	}
}
void Solution::RLS() {
    freqq.resize(G->Node_Num + 1);
    while (true) {
        ++CurEpoch;
        total_count++;
        if (!CheckBucket()) std::cout << "Error IN BUcket" << std::endl;
        if (Timer->OverCutoff()) return;
        TabuSearch();
        if (Timer->OverCutoff()) return;
        if (PerturbMethod == "Random") {
            PerTurbNum = Rand->RandInt(1, G->Node_Num / 2);
            PerTurbMultiDA();
            ClearNodeTabu();
        }
        else if (PerturbMethod == "HCluster") {
            static int adaptiveRandomProb = 10;
            static int lastShiftEpoch = -1000000;
            int stagnation = CurEpoch - BestEpoch;
            if (stagnation <= 2) {
                adaptiveRandomProb = 5;
            }
            else if (stagnation >= 1000 && CurEpoch - lastShiftEpoch >= 200) {
                int shift = Rand->RandInt(-5, 10);
                adaptiveRandomProb += shift;
                if (adaptiveRandomProb < 0) adaptiveRandomProb = 0;
                if (adaptiveRandomProb > 20) adaptiveRandomProb = 20;
                lastShiftEpoch = CurEpoch;
            }
            int p = Rand->RandInt(1, 100);
            if (p <= adaptiveRandomProb) {
                int maxPairs = std::min(10, std::max(1, (G->Node_Num - 1) / 2));
                int minPairs = std::min(2, maxPairs);
                int pairs = Rand->RandInt(minPairs, maxPairs);
                int totalVertices = 2 * pairs;
                if (totalVertices >= G->Node_Num) {
                    pairs = std::max(1, (G->Node_Num - 1) / 2);
                    totalVertices = 2 * pairs;
                }
                PerTurbRandomFixedVertices(totalVertices);
            }
            else {
                PerTurbHCluster();
                ClearNodeTabu();
            }
        }
        else {
            std::cout << "Error PurTurbMethod" << std::endl;
            exit(-1);
        }
        if (CurSolutionNum != SolutionNum) cout << "error" << endl;
    }
}
