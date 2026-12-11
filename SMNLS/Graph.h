#pragma once
#include <vector>
#include <list>
#include <iostream>
#include <fstream>
#include <sstream>
#include <numeric>
#include <cmath>
#include <tuple>
#include <unordered_set>
#include <unordered_map>
#include <utility>
#include <algorithm>
#include <cstdlib>
#include <cstdint>
#include <limits>
using namespace std;
#define None 0
#define ACTIVE 1
#define PASSIVE -1
// 图数据和稀疏相似度缓存。
std::vector<int> sol_vec_a;
std::vector<int> sol_vec_b;
vector<int> perturb_flag;
int minn_LocalSol = 0x3f3f3f3f;
int local_cnt = 0;
int tag1 = 1;
double aver_a = 0, aver_b = 0;
int last_con;
int current_con;
double best_value;
double kkkk = 0;
std::vector<int> sol_vec_c;
int lasta= 0, lastb = 0;
int threshold;
int total_count = 0;
int thre3;
const int SPARSE_MAX_LOCAL_CAND = 1000;
const int SPARSE_MAX_STAT_CAND = 64;
const size_t SPARSE_MAX_SIM_PAIRS = 50000000ULL;
const int SPARSE_MAX_WEDGE_DEG = 2000;
// 图结构。
class Graph {
public:
    string fileaa;
    int Node_Num = 0;
    int Edge_Num = 0;
    int MaxDegree = 0;
    int MinDegree = 0;
    int minn = 0x3f3f3f3f;
    int average = 0;
    int tmp_k = 0;
    double sum = 0;
    double flag_23 = 0;
    std::vector<double> Ft;
    std::vector<double> copy_Ft;
    std::vector<double> Pre_Pt;
    std::vector<int> potens;
    std::vector<int> VertexList;
    std::vector<int> Node_Index;
    std::vector<int> Node_State;
    std::vector<int> Node_Degree;
    std::vector<int> Node_Tabu;
    std::vector<int> Node_Cluster;
    std::vector<std::vector<int> > Adj_List;
    std::vector<int> Gain_In;
    std::vector<int> Gain_Out;
    std::vector<int> MoveGain;
    std::vector<std::vector<int>> Clustering;
    std::vector<int> ClusterNumInASet;
    std::vector<int> ClusterState;
    struct FastUInt64Set {
        std::vector<unsigned long long> keys;
        size_t used = 0;
        static inline unsigned long long mix(unsigned long long x) {
            x += 0x9e3779b97f4a7c15ULL;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
            x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
            return x ^ (x >> 31);
        }
        void clear() { keys.clear(); used = 0; }
        size_t size() const { return used; }
        void reserve(size_t n) {
            size_t cap = 1;
            while (cap < n * 2 + 8) cap <<= 1;
            keys.assign(cap, 0ULL);
            used = 0;
        }
        void rehash(size_t newCap) {
            std::vector<unsigned long long> old;
            old.swap(keys);
            keys.assign(newCap, 0ULL);
            used = 0;
            for (unsigned long long k : old) if (k != 0ULL) insert(k);
        }
        std::pair<bool,bool> insert(unsigned long long key) {
            if (key == 0ULL) key = 1ULL;
            if (keys.empty()) reserve(1024);
            if ((used + 1) * 10 >= keys.size() * 7) rehash(keys.size() << 1);
            size_t mask = keys.size() - 1;
            size_t pos = static_cast<size_t>(mix(key)) & mask;
            while (true) {
                unsigned long long cur = keys[pos];
                if (cur == key) return {true, false};
                if (cur == 0ULL) { keys[pos] = key; ++used; return {true, true}; }
                pos = (pos + 1) & mask;
            }
        }
        bool contains(unsigned long long key) const {
            if (key == 0ULL || keys.empty()) return false;
            size_t mask = keys.size() - 1;
            size_t pos = static_cast<size_t>(mix(key)) & mask;
            while (true) {
                unsigned long long cur = keys[pos];
                if (cur == 0ULL) return false;
                if (cur == key) return true;
                pos = (pos + 1) & mask;
            }
        }
    };
    struct FastUInt64IntMap {
        std::vector<unsigned long long> keys;
        std::vector<int> vals;
        size_t used = 0;
        static inline unsigned long long mix(unsigned long long x) {
            return FastUInt64Set::mix(x);
        }
        void clear() { keys.clear(); vals.clear(); used = 0; }
        size_t size() const { return used; }
        void reserve(size_t n) {
            size_t cap = 1;
            while (cap < n * 2 + 8) cap <<= 1;
            keys.assign(cap, 0ULL);
            vals.assign(cap, 0);
            used = 0;
        }
        void rehash(size_t newCap) {
            std::vector<unsigned long long> oldK;
            std::vector<int> oldV;
            oldK.swap(keys); oldV.swap(vals);
            keys.assign(newCap, 0ULL);
            vals.assign(newCap, 0);
            used = 0;
            for (size_t i = 0; i < oldK.size(); ++i) {
                if (oldK[i] != 0ULL) emplace_or_add(oldK[i], oldV[i], false);
            }
        }
        bool get(unsigned long long key, int &out) const {
            if (key == 0ULL || keys.empty()) return false;
            size_t mask = keys.size() - 1;
            size_t pos = static_cast<size_t>(mix(key)) & mask;
            while (true) {
                unsigned long long cur = keys[pos];
                if (cur == 0ULL) return false;
                if (cur == key) { out = vals[pos]; return true; }
                pos = (pos + 1) & mask;
            }
        }
        bool emplace_or_add(unsigned long long key, int delta, bool allowGrow = true) {
            if (key == 0ULL) key = 1ULL;
            if (keys.empty()) reserve(1024);
            if (allowGrow && (used + 1) * 10 >= keys.size() * 7) rehash(keys.size() << 1);
            size_t mask = keys.size() - 1;
            size_t pos = static_cast<size_t>(mix(key)) & mask;
            while (true) {
                unsigned long long cur = keys[pos];
                if (cur == key) { vals[pos] += delta; return false; }
                if (cur == 0ULL) { keys[pos] = key; vals[pos] = delta; ++used; return true; }
                pos = (pos + 1) & mask;
            }
        }
    };
    FastUInt64Set EdgeSet;
    std::vector<std::vector<int> > LocalCandidate;
    FastUInt64IntMap SparseSimMap;
    bool SparseSimBuildCapped = false;
    long long SparseSimWedgeCentersUsed = 0;
    long long SparseSimWedgeCentersSkipped = 0;
    std::string fname;
    struct SparseRowProxy {
        Graph* G;
        int row;
        int type;
        int operator[](int col) const;
    };
    struct SparseMatrixProxy {
        Graph* G;
        int type;
        SparseMatrixProxy(Graph* g=nullptr, int t=0) : G(g), type(t) {}
        SparseRowProxy operator[](int row) const { return SparseRowProxy{G, row, type}; }
        void resize(size_t) {}
        size_t size() const { return G ? static_cast<size_t>(G->Node_Num + 1) : 0; }
    };
    SparseMatrixProxy Adj_Matrix;
    SparseMatrixProxy Matrix;
    SparseMatrixProxy contrast_Matrix;
    static Graph* GetGraph() {
        static Graph GInstance;
        return &GInstance;
    }
    void GraphInit(char *FileIn);
    void AdjustGain(int node, int toSet);
    ~Graph();
    inline unsigned long long PairKey(int u, int v) const {
        if (u > v) std::swap(u, v);
        return (static_cast<unsigned long long>(static_cast<unsigned int>(u)) << 32)
             | static_cast<unsigned int>(v);
    }
    inline bool IsValidNode(int u) const {
        return u >= 1 && u <= Node_Num;
    }
    inline bool HasEdge(int u, int v) const {
        if (u == v || !IsValidNode(u) || !IsValidNode(v)) return false;
        return EdgeSet.contains(PairKey(u, v));
    }
    int ComputeSimNoCache(int u, int v) const;
    void AddSparseSim(int u, int v, int delta = 1);
    void BuildSparseSimMap(size_t maxPairs = SPARSE_MAX_SIM_PAIRS, int maxWedgeDeg = SPARSE_MAX_WEDGE_DEG);
    int GetSim(int u, int v);
    int GetContrast(int u, int v);
    void BuildLocalCandidates(int maxCand = SPARSE_MAX_LOCAL_CAND);
    const std::vector<int>& GetLocalCandidates(int node) const;
private:
    Graph() : Adj_Matrix(this, 0), Matrix(this, 1), contrast_Matrix(this, 2) {}
    Graph(const Graph&);
    Graph &operator=(const Graph&);
};
inline int Graph::SparseRowProxy::operator[](int col) const {
    if (G == nullptr) return 0;
    if (type == 0) return G->HasEdge(row, col) ? 1 : 0;
    if (type == 1) return G->GetSim(row, col);
    return G->GetContrast(row, col);
}
double calculateDegreeAssortativity(const vector<vector<int>>& adjList, int Node_Num) {
    if (Node_Num <= 1) return 0.0;
    vector<int> degrees(Node_Num + 1, 0);
    for (int i = 1; i <= Node_Num; ++i) degrees[i] = static_cast<int>(adjList[i].size());
    long long m = 0;
    long double sum_jk = 0.0, sum_j = 0.0, sum_k = 0.0, sum_j2 = 0.0, sum_k2 = 0.0;
    for (int u = 1; u <= Node_Num; ++u) {
        for (int v : adjList[u]) {
            if (u < v) {
                long double j = degrees[u], k = degrees[v];
                sum_jk += j * k;
                sum_j += j;
                sum_k += k;
                sum_j2 += j * j;
                sum_k2 += k * k;
                ++m;
            }
        }
    }
    if (m == 0) return 0.0;
    long double numerator = (sum_jk / m) - (sum_j / m) * (sum_k / m);
    long double denominator = sqrt((sum_j2 / m) - pow(sum_j / m, 2)) * sqrt((sum_k2 / m) - pow(sum_k / m, 2));
    if (denominator == 0.0) return 0.0;
    return static_cast<double>(numerator / denominator);
}
int Graph::ComputeSimNoCache(int u, int v) const {
    if (!IsValidNode(u) || !IsValidNode(v)) return 0;
    if (u == v) return 1;
    int cnt = HasEdge(u, v) ? 1 : 0;
    const vector<int>* A = &Adj_List[u];
    const vector<int>* B = &Adj_List[v];
    size_t i = 0, j = 0;
    while (i < A->size() && j < B->size()) {
        int a = (*A)[i], b = (*B)[j];
        if (a == b) { ++cnt; ++i; ++j; }
        else if (a < b) ++i;
        else ++j;
    }
    return cnt;
}
void Graph::AddSparseSim(int u, int v, int delta) {
    if (u == v || !IsValidNode(u) || !IsValidNode(v)) return;
    if (SparseSimMap.size() >= SPARSE_MAX_SIM_PAIRS) {
        int oldVal = 0;
        unsigned long long key = PairKey(u, v);
        if (SparseSimMap.get(key, oldVal)) {
            SparseSimMap.emplace_or_add(key, delta);
        } else {
            SparseSimBuildCapped = true;
        }
        return;
    }
    SparseSimMap.emplace_or_add(PairKey(u, v), delta);
}
void Graph::BuildSparseSimMap(size_t maxPairs, int maxWedgeDeg) {
    SparseSimMap.clear();
    SparseSimBuildCapped = false;
    SparseSimWedgeCentersUsed = 0;
    SparseSimWedgeCentersSkipped = 0;
    size_t reserve_size = std::min<size_t>(maxPairs, std::max<size_t>(EdgeSet.size() * 4ULL + 1024ULL, 1024ULL));
    SparseSimMap.reserve(reserve_size);
    for (int u = 1; u <= Node_Num; ++u) {
        for (int v : Adj_List[u]) {
            if (u < v) AddSparseSim(u, v, 1);
        }
    }
    for (int w = 1; w <= Node_Num; ++w) {
        const auto &nbr = Adj_List[w];
        int d = static_cast<int>(nbr.size());
        if (d < 2) continue;
        if (d > maxWedgeDeg) {
            ++SparseSimWedgeCentersSkipped;
            continue;
        }
        ++SparseSimWedgeCentersUsed;
        for (int i = 0; i < d; ++i) {
            int a = nbr[i];
            for (int j = i + 1; j < d; ++j) {
                AddSparseSim(a, nbr[j], 1);
                if (SparseSimBuildCapped) return;
            }
        }
    }
}
int Graph::GetSim(int u, int v) {
    if (!IsValidNode(u) || !IsValidNode(v)) return 0;
    if (u == v) return 1;
    unsigned long long key = PairKey(u, v);
    int cached = 0;
    if (SparseSimMap.get(key, cached)) return cached;
    int val = ComputeSimNoCache(u, v);
    if (val > 0 && SparseSimMap.size() < SPARSE_MAX_SIM_PAIRS) {
        SparseSimMap.emplace_or_add(key, val);
    }
    return val;
}
int Graph::GetContrast(int u, int v) {
    if (!IsValidNode(u) || !IsValidNode(v)) return Node_Num;
    int sim = GetSim(u, v);
    return (Node_Degree[u] + 1) + (Node_Degree[v] + 1) - 2 * sim;
}
const std::vector<int>& Graph::GetLocalCandidates(int node) const {
    static const std::vector<int> empty;
    if (node < 1 || node > Node_Num || node >= static_cast<int>(LocalCandidate.size())) return empty;
    return LocalCandidate[node];
}
void Graph::BuildLocalCandidates(int maxCand) {
    LocalCandidate.clear();
    LocalCandidate.resize(Node_Num + 1);
    if (Node_Num <= 0 || maxCand <= 0) return;
    vector<int> seen(Node_Num + 1, 0);
    int stamp = 1;
    for (int u = 1; u <= Node_Num; ++u) {
        vector<int>& cand = LocalCandidate[u];
        cand.reserve(std::min(maxCand, static_cast<int>(Adj_List[u].size()) + 16));
        if (++stamp == 0x3f3f3f3f) {
            std::fill(seen.begin(), seen.end(), 0);
            stamp = 1;
        }
        seen[u] = stamp;
        for (int v : Adj_List[u]) {
            if (v < 1 || v > Node_Num || seen[v] == stamp) continue;
            seen[v] = stamp;
            cand.push_back(v);
            if ((int)cand.size() >= maxCand) break;
        }
        if ((int)cand.size() >= maxCand) continue;
        for (int mid : Adj_List[u]) {
            for (int v : Adj_List[mid]) {
                if (v < 1 || v > Node_Num || seen[v] == stamp) continue;
                seen[v] = stamp;
                cand.push_back(v);
                if ((int)cand.size() >= maxCand) break;
            }
            if ((int)cand.size() >= maxCand) break;
        }
    }
}
void Graph::GraphInit(char* FileIn) {
    std::ifstream fin(FileIn);
    if (fin.fail()) {
        std::cout << "Error In reading File!" << FileIn << std::endl;
        exit(-1);
    }
    string line;
    bool gotHeader = false;
    while (std::getline(fin, line)) {
        if (line.empty() || line[0] == '#' || line[0] == '%') continue;
        std::stringstream hs(line);
        if (hs >> Node_Num >> Edge_Num) { gotHeader = true; break; }
    }
    if (!gotHeader) {
        std::cout << "Error: empty or invalid graph file header: " << FileIn << std::endl;
        exit(-1);
    }
    vector<pair<int,int>> raw_edges;
    raw_edges.reserve(std::max(0, Edge_Num));
    int min_id = 0x3f3f3f3f;
    int max_id = 0;
    bool has_zero = false;
    while (std::getline(fin, line)) {
        if (line.empty() || line[0] == '#' || line[0] == '%') continue;
        std::stringstream ss(line);
        int u, v;
        if (!(ss >> u >> v)) continue;
        if (u == v) continue;
        raw_edges.emplace_back(u, v);
        if (u == 0 || v == 0) has_zero = true;
        min_id = std::min(min_id, std::min(u, v));
        max_id = std::max(max_id, std::max(u, v));
    }
    fin.close();
    int offset = has_zero ? 1 : 0;
    int effective_max = max_id + offset;
    if (effective_max > Node_Num) Node_Num = effective_max;
    Node_State.assign(Node_Num + 1, None);
    Node_Index.assign(Node_Num + 1, -1);
    Node_Tabu.assign(Node_Num + 1, 0);
    VertexList.resize(Node_Num);
    Gain_In.assign(Node_Num + 1, 0);
    Gain_Out.assign(Node_Num + 1, 0);
    MoveGain.assign(Node_Num + 1, 0);
    Adj_List.assign(Node_Num + 1, std::vector<int>());
    Node_Cluster.assign(Node_Num + 1, 0);
    Node_Degree.assign(Node_Num + 1, 0);
    EdgeSet.clear();
    EdgeSet.reserve(raw_edges.size() * 2 + 1024);
    int edge = 0;
    for (auto &e : raw_edges) {
        int u = e.first + offset;
        int v = e.second + offset;
        if (u == v || u < 1 || v < 1 || u > Node_Num || v > Node_Num) continue;
        unsigned long long key = PairKey(u, v);
        if (EdgeSet.insert(key).second) {
            Adj_List[u].push_back(v);
            Adj_List[v].push_back(u);
            ++edge;
        }
    }
    Edge_Num = edge;
    MinDegree = Node_Num;
    MaxDegree = 0;
    for (int i = 1; i <= Node_Num; ++i) {
        auto &adj = Adj_List[i];
        std::sort(adj.begin(), adj.end());
        adj.erase(std::unique(adj.begin(), adj.end()), adj.end());
        Node_Degree[i] = static_cast<int>(adj.size());
        Gain_Out[i] = Node_Degree[i];
        VertexList[i - 1] = i;
        Node_Index[i] = i - 1;
        MaxDegree = std::max(MaxDegree, Node_Degree[i]);
        MinDegree = std::min(MinDegree, Node_Degree[i]);
    }
    if (Node_Num == 0) MinDegree = 0;
    BuildLocalCandidates(SPARSE_MAX_LOCAL_CAND);
    BuildSparseSimMap(SPARSE_MAX_SIM_PAIRS, SPARSE_MAX_WEDGE_DEG);
    flag_23 = calculateDegreeAssortativity(Adj_List, Node_Num);
    if (Node_Num > 0 && Edge_Num / std::max(1, Node_Num) > 70) flag_23 = 1;
    best_value = Node_Num;
    minn = 0x3f3f3f3f;
    long long add_sum = 0;
    long long add_sum2 = 0;
    long long cnt = 0;
    long long cntt = 0;
    int two_avg = 0;
    Ft.assign(Node_Num + 1, 0.0);
    copy_Ft.assign(Node_Num + 1, 0.0);
    perturb_flag.assign(Node_Num + 1, 0);
    potens.clear();
    sum = 0;
    for (int u = 1; u <= Node_Num; ++u) {
        int checked = 0;
        for (int v : LocalCandidate[u]) {
            if (u == v) continue;
            int sim = GetSim(u, v);
            int con = (Node_Degree[u] + 1) + (Node_Degree[v] + 1) - 2 * sim;
            add_sum += con;
            add_sum2 += sim;
            copy_Ft[u] += con;
            ++cnt;
            ++checked;
            if (HasEdge(u, v)) {
                if (con < best_value) best_value = con;
                minn = std::min(minn, con);
            }
            if (sim > 0) {
                two_avg += con;
                ++cntt;
            }
            if (checked >= SPARSE_MAX_STAT_CAND) break;
        }
    }
    if (cnt == 0) {
        average = std::max(1, MaxDegree);
        threshold = std::max(2, average);
        thre3 = 1;
        minn = 1;
    } else {
        average = static_cast<int>(add_sum / cnt);
        if (minn == 0x3f3f3f3f) minn = std::max(1, average / 2);
        threshold = std::max(average * 2 / 5, minn + 1);
        int average2 = static_cast<int>(add_sum2 / cnt);
        thre3 = std::max(1, average2 * 3 / 5);
    }
    double maxn = 0;
    for (int node = 1; node <= Node_Num; ++node) {
        bool ok = false;
        int checked = 0;
        for (int v : LocalCandidate[node]) {
            if (v == node) continue;
            int simTmp = GetSim(v, node);
            int conTmp = (Node_Degree[v] + 1) + (Node_Degree[node] + 1) - 2 * simTmp;
            if (conTmp <= threshold) { ok = true; break; }
            if (++checked >= SPARSE_MAX_STAT_CAND) break;
        }
        if (ok || LocalCandidate[node].empty()) {
            potens.push_back(node);
            if (copy_Ft[node] > maxn) maxn = copy_Ft[node];
        }
    }
    if (potens.empty()) {
        potens.reserve(Node_Num);
        for (int node = 1; node <= Node_Num; ++node) potens.push_back(node);
    }
    for (int i = 1; i <= Node_Num; ++i) {
        Ft[i] = std::max(1.0, maxn + 1.0 - copy_Ft[i]);
    }
    Pre_Pt.assign(potens.size() + 1, 0.0);
    for (size_t i = 0; i < potens.size(); ++i) {
        sum += Ft[potens[i]];
        Pre_Pt[i + 1] = Pre_Pt[i] + Ft[potens[i]];
    }
    std::cout << "[SparseGraph] Node_Num=" << Node_Num
              << " Edge_Num=" << Edge_Num
              << " MaxDegree=" << MaxDegree
              << " LocalCandLimit=" << SPARSE_MAX_LOCAL_CAND
              << " SparseSimPairs=" << SparseSimMap.size()
              << " SparseSimPairLimit=" << SPARSE_MAX_SIM_PAIRS
              << " MaxWedgeDeg=" << SPARSE_MAX_WEDGE_DEG
              << " WedgeUsed=" << SparseSimWedgeCentersUsed
              << " WedgeSkipped=" << SparseSimWedgeCentersSkipped
              << " SparseSimCapped=" << (SparseSimBuildCapped ? 1 : 0)
              << std::endl;
}
void Graph::AdjustGain(int node, int toSet) {
    int neighbor;
    std::vector<int>::iterator iter;
    for (iter = Adj_List[node].begin(); iter != Adj_List[node].end(); ++iter) {
        neighbor = *iter;
        Gain_Out[neighbor] -= toSet;
        Gain_In[neighbor] += toSet;
    }
}
Graph::~Graph() {}
