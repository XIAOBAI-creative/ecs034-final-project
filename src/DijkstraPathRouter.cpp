#include "DijkstraPathRouter.h"
#include "PathRouter.h"
#include <any>
#include <vector>
#include <limits>
#include <queue>
#include <chrono>
#include <algorithm>
#include <memory>
#include <sstream>
#include <iomanip>
#include <cmath>
//actually we do have a lot comment in this file and planner file at fisrt, but we update too many version, and one time I accidently delete a part of code, so add many comment again will lower the speed, since it is close to final we do not have much time, then we do not add comment again and again in these easy place
using TVertexID = std::size_t;
const double NoPathExists = 1.0;

struct Edge {
    TVertexID dest;
    double weight;
};

struct CDijkstraPathRouter::SImplementation {
    std::vector<std::any> vertices_;
    std::vector<std::vector<Edge>> adjList_;
};

CDijkstraPathRouter::CDijkstraPathRouter() {
    DImplementation = std::make_unique<SImplementation>();
}

CDijkstraPathRouter::~CDijkstraPathRouter() = default;

std::size_t CDijkstraPathRouter::VertexCount() const noexcept {
    return DImplementation->vertices_.size();
}

TVertexID CDijkstraPathRouter::AddVertex(std::any tag) noexcept {
    TVertexID id = DImplementation->vertices_.size();
    DImplementation->vertices_.push_back(tag);
    DImplementation->adjList_.push_back(std::vector<Edge>());
    return id;
}

std::any CDijkstraPathRouter::GetVertexTag(TVertexID id) const noexcept {
    if (id < DImplementation->vertices_.size())
        return DImplementation->vertices_[id];
    return std::any();
}

bool CDijkstraPathRouter::AddEdge(TVertexID src, TVertexID dest, double weight, bool bidir) noexcept {
    if (src >= DImplementation->vertices_.size() || dest >= DImplementation->vertices_.size() || weight < 0)
        return false;
    DImplementation->adjList_[src].push_back({dest, weight});
    if (bidir)
        DImplementation->adjList_[dest].push_back({src, weight});
    return true;
}

bool CDijkstraPathRouter::Precompute(std::chrono::steady_clock::time_point deadline) noexcept {
    (void)deadline;
    return true;
}

/*
INF: 定义无穷大，表示初始时所有点都不可达。
dist: 记录从 src 到每个节点的最短距离，初始值为 INF。
prev: 记录路径上的前驱节点，初始值 -1 表示无前驱。


*/
double CDijkstraPathRouter::FindShortestPath(TVertexID src, TVertexID dest, std::vector<TVertexID> &path) noexcept {
    const double INF = std::numeric_limits<double>::max();
    std::vector<double> dist(DImplementation->vertices_.size(), INF);
    std::vector<int> prev(DImplementation->vertices_.size(), -1);
    using PQElement = std::pair<double, TVertexID>;
    std::priority_queue<PQElement, std::vector<PQElement>, std::greater<PQElement>> pq;

    //如果 src 或 dest 超出了图的范围，说明输入无效，直接返回 NoPathExists。
    if(src >= DImplementation->vertices_.size() || dest >= DImplementation->vertices_.size()){
        path.clear();
        return NoPathExists;
    }
    dist[src] = 0.0;
    //pq 是 最小堆（基于 std::priority_queue 实现），
    //其中 {0.0, src} 表示当前的 最短距离 为 0.0，当前节点为 src。

    pq.push({0.0, src});//每次从 优先队列 pq 取出 当前最短距离的节点 u。
    while (!pq.empty()){
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u])//如果 d 大于当前 dist[u]，说明 u 已有更短路径，不再处理
            continue;
        if (u == dest)//如果 u == dest，说明找到了 dest，提前结束。
            break;
        for (const Edge &edge : DImplementation->adjList_[u]){
            double newDist = dist[u] + edge.weight;
            if (newDist < dist[edge.dest]){
                dist[edge.dest] = newDist;
                prev[edge.dest] = u;
                pq.push({newDist, edge.dest});
            }
        }
    }
    if (dist[dest] == INF){
        path.clear();
        return NoPathExists;
    }
    path.clear();
    for (int at = static_cast<int>(dest); at != -1; at = prev[at])
        path.push_back(static_cast<TVertexID>(at));
    std::reverse(path.begin(), path.end());
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(15) << dist[dest];
    double precise = std::stod(oss.str());
    return precise;
}







//wait, I have a question, does professor and TA can understand chinese commnet?