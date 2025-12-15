#include "TransportationPlannerConfig.h"

STransportationPlannerConfig::STransportationPlannerConfig(
    std::shared_ptr<CStreetMap> streetmap,
    std::shared_ptr<CBusSystem> bussystem,
    double walkspeed,
    double bikespeed,
    double speedlimit,
    double busstoptime,
    int precompute) 
    : DStreetMap(streetmap),
      DBusSystem(bussystem),
      DWalkSpeed(walkspeed),
      DBikeSpeed(bikespeed),
      DDefaultSpeedLimit(speedlimit),
      DBusStopTime(busstoptime),
      DPrecomputeTime(precompute) {}

std::shared_ptr<CStreetMap> STransportationPlannerConfig::StreetMap() const noexcept {
    return DStreetMap;
}

std::shared_ptr<CBusSystem> STransportationPlannerConfig::BusSystem() const noexcept {
    return DBusSystem;
}

double STransportationPlannerConfig::WalkSpeed() const noexcept {
    return DWalkSpeed;
}

double STransportationPlannerConfig::BikeSpeed() const noexcept {
    return DBikeSpeed;
}

double STransportationPlannerConfig::DefaultSpeedLimit() const noexcept {
    return DDefaultSpeedLimit;
}

double STransportationPlannerConfig::BusStopTime() const noexcept {
    return DBusStopTime;
}

int STransportationPlannerConfig::PrecomputeTime() const noexcept {
    return DPrecomputeTime;
}



//finallyヾ(≧O≦)〃






//appreciate to be Tianzuo partner, he helps me alot, I take about 20 hours to do ever work, without him I probably need 25hours more to get full credit and all bonus. And thank you prof. Feng, you defineitly a good professor, everything in class in clear, and we have a webiste which collect all we learned and we even have recording for each lecture, that's really help me a lot to understand knowledge in this class.