#pragma once
#include <vector>
#include <list>
#include <string>
#include "Graph.h"
#include <iostream>
#include <assert.h>
#include <set>
using namespace std;
const double eps = 1e-10;
// 聚类构造的临时数据。
vector<int> nonlockvec;
vector<int> lockvec1;
vector<int> lockvec2;
vector<int> lockvec3;
int flag2;
int flag3;
int iter_time;
int** Neighbor_Table1;
int* Neighbor_Table1_Degree;
int** Weight_Table1;
int* group_w_inside_degree;
int* grouping_Map;
int* ori_compact_map;
int super_node_num;
int* ver_degree;
int* group_size;
int* mark;
int** Edge_Weight1;
vector<int> lock_clique;
vector<int> record_thre_cri;
vector<int> record_large;
int last_record_thre;
string file;
int* clique_flag;
struct three_ele {
	int v1;
	int v2;
	int weight;
};
// 聚类初始化与扰动。
class AGENS {
public:
	AGENS();
	AGENS(int n);
	~AGENS() = default;
	int ClusterNum;
	double MaxSim;
	double ThSim;
	int cnt;
	std::vector<std::vector<float> > SimilarMatrix;
	std::vector<std::vector<int> > Clusters;
	int CC = 0;
	int sum_m;
	bool mod_inc;
	void check_sum();
	void check_EDGE_degree();
	void check1();
	void check2();
	void check3(int group, int inside_num);
	void check4(int kin, int ps_ver, int group);
	void check5(int tmp_pos, int result_inside);
	void check6(int tmp_pos, int kj);
	void InitCluster();
	void HierarchicalCluster_Min();
	void HierarchicalCluster_Max();
	void HierarchicalCluster_Avg();
	void StoreCluster();
	void findMaximalCliqueRandom(int x);
	void findMaximal2PlexRandom(int x);
	bool findcontrast_kRandom(int x, int iniver);
	bool findcontrast_kRandom2(int x, int iniver, const std::vector<int>& part);
	double connectivity(const std::vector<int>& c1, const std::vector<int>& c2);
	bool findcontrast_kRandom1(int x, int iniver);
	void addToCluster(int v, int x);
	int get_initvertex();
	int getRandomElementFromSet(const set<int>& s);
	int getMinmaxElementFromSet(const set<int>& s, int best_ttt, int x);
	int getMax_minElementFromSet(const set<int>& s, int best_ttt, int x);
	int getdouble_ElementFromSet(const set<int>& s);
	void StoreCluster_louvain();
	double cal_modularity();
	void init();
	void louvain();
	void Structural_Diagram();
	void Point_Grouping();
	void set_0_clique_flag();
	void set_1_clique_flag();
};
AGENS::AGENS() {
	ClusterNum = 5;
	InitCluster();
}
AGENS::AGENS(int n) :ClusterNum(n) {
	InitCluster();
}
void AGENS::set_0_clique_flag(){
	Graph *G = Graph::GetGraph();
	for (int i = 0; i <= G->Node_Num; i++) {
		clique_flag[i] = 0;
	}
}
void AGENS::set_1_clique_flag() {
	Graph *G = Graph::GetGraph();
	for (int i = 0; i <= G->Node_Num; i++) {
		clique_flag[i] = 1;
	}
}
void AGENS::InitCluster() {
	Graph *G = Graph::GetGraph();
	clique_flag = new int[G->Node_Num + 1];
	for (int i = 0; i <= G->Node_Num; i++) {
		clique_flag[i] = 0;
		G->Node_Cluster[i] = 0;
	}
	int ClusterCount = 4;
	int i, j, node;
	G->ClusterNumInASet.resize(ClusterCount + 1);
	G->ClusterState.resize(ClusterCount + 1);
	G->Clustering.resize(ClusterCount + 1);
	Clusters.resize(ClusterCount + 1);
	for (int i = 0; i <= ClusterCount; i++) {
		G->ClusterState[i] = ACTIVE;
	}
	for (i = 1; i <= 3; i++) {
		int selectini = rand() % G->Node_Num + 1;
		do {
			selectini = rand() % G->Node_Num + 1;
		} while (clique_flag[selectini] != 0);
		if(G->flag_23 < 0)
			findcontrast_kRandom(i, selectini);
		else {
			findcontrast_kRandom1(i, selectini);
		}
		G->ClusterNumInASet[i] = 0;
		for (j = 0; j < G->Clustering[i].size(); j++) {
			node = G->Clustering[i][j];
			G->Node_Cluster[node] = i;
		}
	}
	for (int i = 1; i <= G->Node_Num; i++) {
		if (G->Node_Cluster[i] == 0)G->Clustering[0].push_back(i);
	}
}
void AGENS::HierarchicalCluster_Min() {
	StoreCluster();
}
void AGENS::HierarchicalCluster_Max() {
}
void AGENS::HierarchicalCluster_Avg() {
}
int AGENS::getRandomElementFromSet(const set<int>& s) {
	if (s.empty()) {
		return -1;
	}
	int randomIndex = rand() % s.size();
	auto it = s.begin();
	advance(it, randomIndex);
	return *it;
}
int AGENS::getdouble_ElementFromSet(const set<int>& s) {
	Graph* G = Graph::GetGraph();
	int maxn = 0;
	vector<int> candidate;
	for (int a : s) {
		if (a >= 1 && a <= G->Node_Num) {
		}
		else {
			cout << "error int a s" << endl;
			exit(-1);
		}
		int minn = 0x3f3f3f3f;
		for (int i = 0; i < lock_clique.size(); i++) {
			int b = lock_clique[i];
			if (a >= 1 && a <= G->Node_Num && b >= 1 && b <= G->Node_Num) {
				if (G->Matrix[a][b] < minn) {
					minn = G->Matrix[a][b];
				}
			}
			else {
				cout << "error int a and b" << endl;
				exit(-1);
			}
		}
		if (minn > maxn) {
			candidate.clear();
			candidate.push_back(a);
			maxn = minn;
		}
		else if (minn == maxn) {
			candidate.push_back(a);
		}
	}
	if (candidate.size() == 1)return candidate[0];
	vector<int> res;
	int minn = 0x3f3f3f3f;
	for (int i = 0; i < candidate.size(); i++) {
		int a = candidate[i];
		if (a >= 1 && a <= G->Node_Num) {
		}
		else {
			cout << "error int a s" << endl;
			exit(-1);
		}
		int maxn = 0;
		for (int j = 0; j < lock_clique.size(); j++) {
			int b = lock_clique[j];
			if (a >= 1 && a <= G->Node_Num && b >= 1 && b <= G->Node_Num) {
				if (G->contrast_Matrix[a][b] > maxn) {
					maxn = G->contrast_Matrix[a][b];
				}
			}
			else {
				cout << "error int a and b" << endl;
				exit(-1);
			}
		}
		if (maxn < minn) {
			res.clear();
			res.push_back(a);
			minn = maxn;
		}
		else if (maxn == minn) {
			res.push_back(a);
		}
	}
	if (res.size() == 1)return res[0];
	else {
		int seed = rand() % res.size();
		return res[seed];
	}
}
int AGENS::get_initvertex() {
	Graph* G = Graph::GetGraph();
	long long add_sum = 0;
	for (int i = 0; i < G->potens.size(); i++) {
		int node = G->potens[i];
		if (clique_flag[node] == 0) {
			add_sum += G->Ft[node];
		}
	}
	if (add_sum == 0)return 0;
	bool flag = false;
	while (!flag) {
		long long seed = rand() % add_sum + 1;
		long long l = 1, r = 0;
		for (int i = 0; i < G->potens.size(); i++) {
			int node = G->potens[i];
			if (clique_flag[node] != 0)continue;
			r += G->Ft[node];
			if (seed >= l && seed <= r) {
				return node;
				flag = true;
				break;
			}
			l += G->Ft[node];
		}
	}
	return 0;
}
int AGENS::getMinmaxElementFromSet(const set<int>& s, int best_ttt, int x) {
	Graph* G = Graph::GetGraph();
	int max = 0;
	int max_node = 0;
	vector<int> res;
	for (int a : s) {
		if (a >= 1 && a <= G->Node_Num) {
		}
		else {
			cout << "error int a s" << endl;
			exit(-1);
		}
		int minn = 0x3f3f3f3f;
		for (int i = 0; i < lock_clique.size(); i++) {
			int b = lock_clique[i];
			if (a >= 1 && a <= G->Node_Num && b >= 1 && b <= G->Node_Num) {
				if (G->Matrix[a][b] < minn) {
					minn = G->Matrix[a][b];
				}
			}
			else {
				cout << "error int a and b" << endl;
				exit(-1);
			}
		}
		if (minn > max) {
			max = minn;
			res.clear();
			res.push_back(a);
		}
		else if (max == minn) {
			res.push_back(a);
		}
	}
	if (res.size() == 0)return -1;
	if (res.size() == 1) {
		if (best_ttt != max) {
			nonlockvec.push_back(res[0]);
		}
		if (x == 1 && best_ttt == max) {
			lockvec1.push_back(res[0]);
		}
		if (x == 2 && best_ttt == max) {
			lockvec2.push_back(res[0]);
		}
		if (x == 3 && best_ttt == max) {
			lockvec3.push_back(res[0]);
		}
		return res[0];
	}
	else {
		int seed = rand() % res.size();
		if (best_ttt != max) {
			nonlockvec.push_back(res[seed]);
		}
		if (x == 1 && best_ttt == max) {
			lockvec1.push_back(res[seed]);
		}
		if (x == 2 && best_ttt == max) {
			lockvec2.push_back(res[seed]);
		}
		if (x == 3 && best_ttt == max) {
			lockvec3.push_back(res[seed]);
		}
		return res[seed];
	}
	return max_node;
}
int AGENS::getMax_minElementFromSet(const set<int>& s, int best_ttt, int x) {
	Graph* G = Graph::GetGraph();
	int minn = 0x3f3f3f3f;
	int min_node = 0;
	current_con = 10;
	vector<int> res;
	int max = G->Node_Num;
	for (int a : s) {
		if (a >= 1 && a <= G->Node_Num) {
		}
		else {
			cout << "error int a s" << endl;
			cout << a << endl;
			exit(-1);
		}
		if (clique_flag[a] != 0)continue;
		int maxn = 0;
		for (int i = 0; i < lock_clique.size(); i++) {
			int b = lock_clique[i];
			if (a >= 1 && a <= G->Node_Num && b >= 1 && b <= G->Node_Num) {
				if (G->contrast_Matrix[a][b] > maxn) {
					maxn = G->contrast_Matrix[a][b];
				}
			}
			else {
				cout << "error int a and b" << endl;
				exit(-1);
			}
		}
		if (maxn < minn) {
			minn = maxn;
			res.clear();
			res.push_back(a);
		}
		else if (maxn == minn) {
			res.push_back(a);
		}
	}
	if (minn != last_record_thre) {
		record_thre_cri.push_back(lock_clique.size() + 1);
		last_record_thre = minn;
	}
	max = minn;
	if (res.size() == 0)return -1;
	if (res.size() == 1) {
		if (best_ttt != max) {
			nonlockvec.push_back(res[0]);
		}
		if (x == 1 && best_ttt == max) {
			lockvec1.push_back(res[0]);
		}
		if (x == 2 && best_ttt == max) {
			lockvec2.push_back(res[0]);
		}
		if (x == 3 && best_ttt == max) {
			lockvec3.push_back(res[0]);
		}
		return res[0];
	}
	else {
		int seed = rand() % res.size();
		if (best_ttt != max) {
			nonlockvec.push_back(res[seed]);
		}
		if (x == 1 && best_ttt == max) {
			lockvec1.push_back(res[seed]);
		}
		if (x == 2 && best_ttt == max) {
			lockvec2.push_back(res[seed]);
		}
		if (x == 3 && best_ttt == max) {
			lockvec3.push_back(res[seed]);
		}
		return res[seed];
	}
}
bool AGENS::findcontrast_kRandom(int x, int iniver) {
	Graph* G = Graph::GetGraph();
	lock_clique.clear();
	G->Clustering[x].clear();
	record_thre_cri.clear();
	int initialVertex = iniver;
	lock_clique.push_back(initialVertex);
	G->Clustering[x].push_back(initialVertex);
	clique_flag[initialVertex] = 1;
	nonlockvec.clear();
	int best_ttt = G->Node_Num;
	set<int> potentialVertices;
	for (int a : G->GetLocalCandidates(initialVertex)) {
		if (a < 1 || a > G->Node_Num || a == initialVertex) continue;
		if (clique_flag[a] == 0 ) {
			potentialVertices.insert(a);
			int con = G->contrast_Matrix[initialVertex][a];
			if (con < best_ttt) best_ttt = con;
		}
	}
	last_record_thre = best_ttt;
	record_thre_cri.push_back(lock_clique.size());
	last_con = best_ttt;
	int thre1 = max(threshold, best_ttt + 1);
	if (potentialVertices.empty()) {
		return true;
	}
	while (!potentialVertices.empty()) {
		int locak_vertex = getMax_minElementFromSet(potentialVertices, best_ttt, x);
		if (locak_vertex == -1) {
			cout << G->fname << "error in vetex" << endl;
			break;
		}
		potentialVertices.erase(locak_vertex);
		lock_clique.push_back(locak_vertex);
		G->Clustering[x].push_back(locak_vertex);
		clique_flag[locak_vertex] = 1;
		auto it = potentialVertices.begin();
		while (it != potentialVertices.end()) {
			int v = *it;
			if (G->contrast_Matrix[v][locak_vertex] > thre1 || G->Matrix[v][locak_vertex] == 0) {
				it = potentialVertices.erase(it);
			}
			else {
				++it;
			}
		}
	}
	for (int i = 0; i < nonlockvec.size(); i++) {
		record_large.push_back(nonlockvec[i]);
		perturb_flag[nonlockvec[i]] = 1;
	}
	for (int i = 0; i < lock_clique.size(); i++) {
		int a = lock_clique[i];
		if (G->Clustering[x][i] != lock_clique[i]) {
			cout << "error in lock_clique" << endl;
			exit(-1);
		}
	}
	for (int i = 0; i < lock_clique.size(); i++) {
		int a = lock_clique[i];
		for (int j = i; j < lock_clique.size(); j++) {
			bool flag = false;
			if (i == j)continue;
			int b = lock_clique[j];
			if (a == b) {
				cout << "error in common" << endl;
				exit(-1);
			}
		}
	}
	if (x == 2) {
		flag2 = -1;
		for (int i = 0; i < lockvec1.size(); i++) {
			for (int j = 0; j < lockvec2.size(); j++) {
				if (G->contrast_Matrix[lockvec1[i]][lockvec2[j]] == best_ttt) {
					flag2 = 1;
				}
			}
		}
	}
	if (x == 3) {
		flag3 = -1;
		int a = -1;
		int b = -1;
		for (int i = 0; i < lockvec1.size(); i++) {
			for (int j = 0; j < lockvec3.size(); j++) {
				if (G->contrast_Matrix[lockvec1[i]][lockvec3[j]] == best_ttt) {
					a = 1;
				}
			}
		}
		for (int i = 0; i < lockvec2.size(); i++) {
			for (int j = 0; j < lockvec3.size(); j++) {
				if (G->contrast_Matrix[lockvec2[i]][lockvec3[j]] == best_ttt) {
					b = 1;
				}
			}
		}
		if (a == 1 && b == -1) {
			flag3 = 1;
		}
		if (a == -1 && b == 1) {
			flag3 = 2;
		}
	}
	if (lock_clique.size() == 1) {
		clique_flag[lock_clique[0]] = 0;
		return true;
	}
	else
		return false;
}
double AGENS::connectivity(const std::vector<int>& c1, const std::vector<int>& c2) {
    Graph* G = Graph::GetGraph();
    int edges = 0;
    for (int a : c1)
        for (int b : c2)
            if (G->Matrix[a][b] == 1) edges++;
    return c1.empty() || c2.empty() ? 0.0 : (double)edges / (c1.size() * c2.size());
}
bool AGENS::findcontrast_kRandom2(int x, int iniver, const std::vector<int>& part) {
    Graph* G = Graph::GetGraph();
    int max_cluster_size = G->Node_Num / 3;
	max_cluster_size = 10;
    lock_clique.clear();
    G->Clustering[x].clear();
    record_thre_cri.clear();
    nonlockvec.clear();
    int initialVertex = iniver;
    int seed_type = part[initialVertex];
    lock_clique.push_back(initialVertex);
    G->Clustering[x].push_back(initialVertex);
    clique_flag[initialVertex] = 1;
    std::unordered_set<int> visited;
    visited.insert(initialVertex);
    std::unordered_set<int> frontier;
    for (int nb : G->Adj_List[initialVertex]) {
        if (clique_flag[nb] == 0 && visited.find(nb) == visited.end()) {
            frontier.insert(nb);
            visited.insert(nb);
        }
    }
    int k = 1;
    while (!frontier.empty()) {
        int opposite_count = 0;
        std::vector<int> target_nodes, opposite_nodes;
        for (int v : frontier) {
            if (part[v] != seed_type) {
                ++opposite_count;
                opposite_nodes.push_back(v);
            } else {
                target_nodes.push_back(v);
            }
        }
        int max_opposite = k;
        if (opposite_count <= max_opposite) {
            for (int v : frontier) {
                if (lock_clique.size() >= max_cluster_size) break;
                addToCluster(v, x);
            }
        } else {
            std::unordered_set<int> bad_opposite;
            for (int o_node : opposite_nodes) {
                int next_opposite = 0;
                for (int nb : G->Adj_List[o_node]) {
                    if (visited.find(nb) == visited.end() && part[nb] != seed_type) {
                        ++next_opposite;
                    }
                }
                if (next_opposite >= 2) {
                    bad_opposite.insert(o_node);
                    visited.insert(o_node);
                    for (int nb : G->Adj_List[o_node]) {
                        if (visited.find(nb) == visited.end()) {
                            visited.insert(nb);
                        }
                    }
                }
            }
            std::vector<int> reserved;
            for (int t : target_nodes) reserved.push_back(t);
            int reserved_opposite = 0;
            for (int o_node : opposite_nodes) {
                if (bad_opposite.find(o_node) == bad_opposite.end()) {
                    if (reserved_opposite < max_opposite) {
                        reserved.push_back(o_node);
                        ++reserved_opposite;
                    } else {
                        visited.insert(o_node);
                        nonlockvec.push_back(o_node);
                    }
                }
            }
            if (reserved.empty()) break;
            for (int v : reserved) {
                if (lock_clique.size() >= max_cluster_size) break;
                addToCluster(v, x);
            }
        }
        if (lock_clique.size() >= max_cluster_size) break;
        std::unordered_set<int> next_frontier;
        for (int v : frontier) {
            if (clique_flag[v] == 1) {
                for (int nb : G->Adj_List[v]) {
                    if (clique_flag[nb] == 0 && visited.find(nb) == visited.end()) {
                        next_frontier.insert(nb);
                        visited.insert(nb);
                    }
                }
            }
        }
        frontier = std::move(next_frontier);
        ++k;
    }
    for (int v : nonlockvec) {
        record_large.push_back(v);
        perturb_flag[v] = 1;
    }
    if (lock_clique.size() == 1) {
        clique_flag[lock_clique[0]] = 0;
        G->Clustering[x].clear();
        lock_clique.clear();
        return true;
    }
    return false;
}
void AGENS::addToCluster(int v, int x) {
    lock_clique.push_back(v);
    Graph::GetGraph()->Clustering[x].push_back(v);
    clique_flag[v] = 1;
}
bool AGENS::findcontrast_kRandom1(int x, int iniver) {
	Graph* G = Graph::GetGraph();
	lock_clique.clear();
	G->Clustering[x].clear();
	record_thre_cri.clear();
	int initialVertex = iniver;
	lock_clique.push_back(initialVertex);
	G->Clustering[x].push_back(initialVertex);
	clique_flag[initialVertex] = 1;
	nonlockvec.clear();
	int best_ttt = 0;
	int top_unadj = 0;
	set<int> potentialVertices;
	for (int a : G->GetLocalCandidates(initialVertex)) {
		if (a < 1 || a > G->Node_Num || a == initialVertex) continue;
		if (clique_flag[a] == 0) {
			int sim = G->Matrix[initialVertex][a];
			int con = G->contrast_Matrix[initialVertex][a];
			if (sim > best_ttt) best_ttt = sim;
			if (con > top_unadj) top_unadj = con;
		}
	}
	for (int a : G->GetLocalCandidates(initialVertex)) {
		if (a < 1 || a > G->Node_Num || a == initialVertex) continue;
		if (clique_flag[a] == 0) {
			potentialVertices.insert(a);
			int sim = G->Matrix[initialVertex][a];
			int con = G->contrast_Matrix[initialVertex][a];
			if (sim > best_ttt && con < top_unadj) best_ttt = sim;
		}
	}
	last_record_thre = best_ttt;
	record_thre_cri.push_back(lock_clique.size());
	last_con = best_ttt;
	int thre1;
	if (best_ttt < thre3) {
		thre1 = best_ttt;
	}
	else {
		thre1 = thre3;
	}
	if (thre1 < 2)
		thre1 = 2;
	if (potentialVertices.empty()) {
		return true;
	}
	while (!potentialVertices.empty()) {
		int locak_vertex = getMinmaxElementFromSet(potentialVertices, best_ttt, x);
		if (locak_vertex == -1) {
			cout << G->fname << "error in vetex" << endl;
			break;
		}
		potentialVertices.erase(locak_vertex);
		lock_clique.push_back(locak_vertex);
		G->Clustering[x].push_back(locak_vertex);
		clique_flag[locak_vertex] = 1;
		auto it = potentialVertices.begin();
		while (it != potentialVertices.end()) {
			int v = *it;
			if (G->Matrix[v][locak_vertex] < thre1 || G->contrast_Matrix[v][locak_vertex] >= top_unadj) {
				it = potentialVertices.erase(it);
			}
			else {
				++it;
			}
		}
	}
	for (int i = 0; i < nonlockvec.size(); i++) {
		record_large.push_back(nonlockvec[i]);
		perturb_flag[nonlockvec[i]] = 1;
	}
	for (int i = 0; i < lock_clique.size(); i++) {
		int a = lock_clique[i];
		if (G->Clustering[x][i] != lock_clique[i]) {
			cout << "error in lock_clique" << endl;
			exit(-1);
		}
	}
	for (int i = 0; i < lock_clique.size(); i++) {
		int a = lock_clique[i];
		for (int j = i; j < lock_clique.size(); j++) {
			bool flag = false;
			if (i == j)continue;
			int b = lock_clique[j];
			if (a == b) {
				cout << "error in common" << endl;
				exit(-1);
			}
		}
	}
	if (x == 2) {
		flag2 = -1;
		for (int i = 0; i < lockvec1.size(); i++) {
			for (int j = 0; j < lockvec2.size(); j++) {
				if (G->Matrix[lockvec1[i]][lockvec2[j]] == best_ttt) {
					flag2 = 1;
				}
			}
		}
	}
	if (x == 3) {
		flag3 = -1;
		int a = -1;
		int b = -1;
		for (int i = 0; i < lockvec1.size(); i++) {
			for (int j = 0; j < lockvec3.size(); j++) {
				if (G->Matrix[lockvec1[i]][lockvec3[j]] == best_ttt) {
					a = 1;
				}
			}
		}
		for (int i = 0; i < lockvec2.size(); i++) {
			for (int j = 0; j < lockvec3.size(); j++) {
				if (G->Matrix[lockvec2[i]][lockvec3[j]] == best_ttt) {
					b = 1;
				}
			}
		}
		if (a == 1 && b == -1) {
			flag3 = 1;
		}
		if (a == -1 && b == 1) {
			flag3 = 2;
		}
	}
	if (lock_clique.size() == 1) {
		clique_flag[lock_clique[0]] = 0;
		return true;
	}
	else
		return false;
}
void AGENS::StoreCluster() {
}
