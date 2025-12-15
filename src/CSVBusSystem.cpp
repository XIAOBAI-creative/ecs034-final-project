#include "CSVBusSystem.h"
#include "BusSystem.h"
#include "DSVReader.h"
#include "StreetMap.h"
#include <memory>
#include <vector>
#include <string>
#include <cstdlib>

struct CCSVBusSystem::SImplementation {
    std::vector<std::shared_ptr<CBusSystem::SStop>> stops;
    std::vector<std::shared_ptr<CBusSystem::SRoute>> routes;
    
    class SStopImpl : public CBusSystem::SStop {
    public:
        SStopImpl(TStopID id, CStreetMap::TNodeID nodeId)
            : mID(id), mNodeID(nodeId) {}
        TStopID ID() const noexcept override { return mID; }
        CStreetMap::TNodeID NodeID() const noexcept override { return mNodeID; }
    private:
        TStopID mID;
        CStreetMap::TNodeID mNodeID;
    };
    
    class SRouteImpl : public CBusSystem::SRoute {
    public:
        SRouteImpl(const std::string &name)
            : mName(name) {}
        std::string Name() const noexcept override { return mName; }
        std::size_t StopCount() const noexcept override { return stopIDs.size(); }
        TStopID GetStopID(std::size_t index) const noexcept override {
            return (index < stopIDs.size()) ? stopIDs[index] : CBusSystem::InvalidStopID;
        }
        void AddStopID(TStopID id) { stopIDs.push_back(id); }
    private:
        std::string mName;
        std::vector<TStopID> stopIDs;
    };
};

CCSVBusSystem::CCSVBusSystem(std::shared_ptr<CDSVReader> stopsrc,
                             std::shared_ptr<CDSVReader> routesrc)
    : DImplementation(std::make_unique<SImplementation>())
{
    std::vector<std::string> row;
    bool firstRow = true;
    // 处理 stops CSV：跳过表头
    while (stopsrc->ReadRow(row)) {
        if (firstRow) {
            firstRow = false;
            if (!row.empty() && row[0] == "stop_id")
                continue;
        }

        TStopID stopId = std::stoull(row[0]);
        CStreetMap::TNodeID nodeId = std::stoull(row[1]);
        auto stop = std::make_shared<SImplementation::SStopImpl>(stopId, nodeId);
        DImplementation->stops.push_back(stop);
    }
    
    // 处理 routes CSV：跳过表头并合并重复路线
    firstRow = true;
    while (routesrc->ReadRow(row)) {
        if (firstRow) {
            firstRow = false;
            if (!row.empty() && (row[0] == "route" || row[0] == "route_name"))
                continue;
        }
        if (row.size() < 2)
            continue;  // 至少需要一个停靠站
        std::string routeName = row[0];
        // 检查是否已经存在同名路线
        std::shared_ptr<SImplementation::SRouteImpl> routeImpl = nullptr;
        for (auto &r : DImplementation->routes) {
            if (r->Name() == routeName) {
                routeImpl = std::dynamic_pointer_cast<SImplementation::SRouteImpl>(r);
                break;
            }
        }
        if (!routeImpl) {
            routeImpl = std::make_shared<SImplementation::SRouteImpl>(routeName);
            DImplementation->routes.push_back(routeImpl);
        }
        // 从该行第2个元素开始，添加停靠站ID
        for (size_t i = 1; i < row.size(); i++) {
            TStopID stopId = std::stoull(row[i]);
            routeImpl->AddStopID(stopId);
        }
    }
}

CCSVBusSystem::~CCSVBusSystem() = default;

std::size_t CCSVBusSystem::StopCount() const noexcept {
    return DImplementation->stops.size();
}

std::size_t CCSVBusSystem::RouteCount() const noexcept {
    return DImplementation->routes.size();
}

std::shared_ptr<CBusSystem::SStop> CCSVBusSystem::StopByIndex(std::size_t index) const noexcept {
    return (index < DImplementation->stops.size()) ? DImplementation->stops[index] : nullptr;
}

std::shared_ptr<CBusSystem::SStop> CCSVBusSystem::StopByID(TStopID id) const noexcept {
    for (const auto &stop : DImplementation->stops)
        if (stop->ID() == id)
            return stop;
    return nullptr;
}

std::shared_ptr<CBusSystem::SRoute> CCSVBusSystem::RouteByIndex(std::size_t index) const noexcept {
    return (index < DImplementation->routes.size()) ? DImplementation->routes[index] : nullptr;
}

std::shared_ptr<CBusSystem::SRoute> CCSVBusSystem::RouteByName(const std::string &name) const noexcept {
    for (const auto &route : DImplementation->routes)
        if (route->Name() == name)
            return route;
    return nullptr;
}













//victor: i feel so tired to adjust indents at the end everytime, I  should to remove this bad habit when I writing the code