
#include "BusSystemIndexer.h"//this one is soooo easy compare with other files
#include <unordered_map>
#include <vector>
#include <algorithm>

struct CBusSystemIndexer::SImplementation {
    std::vector<std::shared_ptr<SStop>> Stops;
    std::vector<std::shared_ptr<SRoute>> Routes;
    std::unordered_map<TNodeID, std::shared_ptr<SStop>> NodeToStopMap;
    std::unordered_map<TNodeID, std::unordered_set<std::shared_ptr<SRoute>>> NodeToRoutesMap;

    SImplementation(std::shared_ptr<CBusSystem> busSystem) {
        // 加载公交站点
        for (std::size_t i = 0; i < busSystem->StopCount(); i++) {
            auto stop = busSystem->StopByIndex(i);
            Stops.push_back(stop);
            NodeToStopMap[stop->NodeID()] = stop;
        }
        // 按 ID 排序
        std::sort(Stops.begin(), Stops.end(), [](const auto &a, const auto &b) {
            return a->ID() < b->ID();
        });

        // 加载公交线路
        for (std::size_t i = 0; i < busSystem->RouteCount(); i++) {
            auto route = busSystem->RouteByIndex(i);
            Routes.push_back(route);
            for (std::size_t j = 0; j < route->StopCount(); j++) {
                NodeToRoutesMap[busSystem->StopByID(route->GetStopID(j))->NodeID()].insert(route);
            }
        }
        // 按名称排序
        std::sort(Routes.begin(), Routes.end(), [](const auto &a, const auto &b) {
            return a->Name() < b->Name();
        });
    }
};

CBusSystemIndexer::CBusSystemIndexer(std::shared_ptr<CBusSystem> busSystem)
    : DImplementation(std::make_unique<SImplementation>(busSystem)) {}

CBusSystemIndexer::~CBusSystemIndexer() = default;

std::size_t CBusSystemIndexer::StopCount() const noexcept {
    return DImplementation->Stops.size();
}

std::size_t CBusSystemIndexer::RouteCount() const noexcept {
    return DImplementation->Routes.size();
}

std::shared_ptr<CBusSystemIndexer::SStop> CBusSystemIndexer::SortedStopByIndex(std::size_t index) const noexcept {
    return (index < DImplementation->Stops.size()) ? DImplementation->Stops[index] : nullptr;
}

std::shared_ptr<CBusSystemIndexer::SRoute> CBusSystemIndexer::SortedRouteByIndex(std::size_t index) const noexcept {
    return (index < DImplementation->Routes.size()) ? DImplementation->Routes[index] : nullptr;
}

std::shared_ptr<CBusSystemIndexer::SStop> CBusSystemIndexer::StopByNodeID(TNodeID id) const noexcept {
    auto it = DImplementation->NodeToStopMap.find(id);
    return (it != DImplementation->NodeToStopMap.end()) ? it->second : nullptr;
}

bool CBusSystemIndexer::RoutesByNodeIDs(TNodeID src, TNodeID dest, std::unordered_set<std::shared_ptr<SRoute>> &routes) const noexcept {
    routes.clear();
    auto itSrc = DImplementation->NodeToRoutesMap.find(src);// at first time I wanna use one letter to be the name for everything, but i guess that will make my partner get headache hahahahah
    auto itDest = DImplementation->NodeToRoutesMap.find(dest);
    if (itSrc != DImplementation->NodeToRoutesMap.end() && itDest != DImplementation->NodeToRoutesMap.end()) {
        for (const auto &route : itSrc->second) {
            if (itDest->second.count(route)) {
                routes.insert(route);
            }
        }
        return !routes.empty();
    }
    return false;
}

bool CBusSystemIndexer::RouteBetweenNodeIDs(TNodeID src, TNodeID dest) const noexcept {
    std::unordered_set<std::shared_ptr<SRoute>> routes;
    return RoutesByNodeIDs(src, dest, routes);
}