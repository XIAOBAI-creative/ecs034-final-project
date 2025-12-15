
#include "OpenStreetMap.h"
#include "XMLReader.h"
#include "StreetMap.h"
#include <memory>
#include <vector>
#include <string>

struct COpenStreetMap::SImplementation {//struct for node and way
    std::vector<std::shared_ptr<CStreetMap::SNode>> nodes;
    std::vector<std::shared_ptr<CStreetMap::SWay>> ways;

    class SNodeImpl : public CStreetMap::SNode {
    public:
        SNodeImpl(CStreetMap::TNodeID id, CStreetMap::TLocation loc)
        : mID(id), mLocation(loc) {}
        CStreetMap::TNodeID ID() const noexcept override { return mID; }
        CStreetMap::TLocation Location() const noexcept override { return mLocation; }
        std::size_t AttributeCount() const noexcept override { return attributes.size(); }
        std::string GetAttributeKey(std::size_t index) const noexcept override {
            return (index < attributes.size()) ? attributes[index].first : "";
        
        
}
        bool HasAttribute(const std::string &key) const noexcept override {
            for (const auto &attr : attributes)
                if (attr.first == key)
                    return true;
            return false;}
        std::string GetAttribute(const std::string &key) const noexcept override {
            for (const auto &attr : attributes)
                if (attr.first == key)
                    return attr.second;
            return "";
        }
        void AddAttribute(const std::string &key, const std::string &value) {
            attributes.push_back({key, value});//i think this case the compile problem
        }
    private:
        CStreetMap::TNodeID mID;
        CStreetMap::TLocation mLocation;
        std::vector<std::pair<std::string, std::string>> attributes;};

    class SWayImpl : public CStreetMap::SWay {//sway stuff
    public:
        SWayImpl(CStreetMap::TWayID id)
            : mID(id) {}
        CStreetMap::TWayID ID() const noexcept override { return mID; }
        std::size_t NodeCount() const noexcept override { return nodeIDs.size(); }
        CStreetMap::TNodeID GetNodeID(std::size_t index) const noexcept override {
            return (index < nodeIDs.size()) ? nodeIDs[index] : CStreetMap::InvalidNodeID;
        }
        std::size_t AttributeCount() const noexcept override { return attributes.size(); }
        std::string GetAttributeKey(std::size_t index) const noexcept override {
            return (index < attributes.size()) ? attributes[index].first : "";
        }
        bool HasAttribute(const std::string &key) const noexcept override {
            for (const auto &attr : attributes)
                if (attr.first == key)
                    return true;
            return false;
        }
        std::string GetAttribute(const std::string &key) const noexcept override {
            for (const auto &attr : attributes)
                if (attr.first == key)
                    return attr.second;
            return "";
        }
        void AddAttribute(const std::string &key, const std::string &value) {
            attributes.push_back({key, value});
        }
        void AddNodeID(TNodeID id) {
            nodeIDs.push_back(id);
        }
    private:
        CStreetMap::TWayID mID;
        std::vector<CStreetMap::TNodeID> nodeIDs;
        std::vector<std::pair<std::string, std::string>> attributes;
    };
};

COpenStreetMap::COpenStreetMap(std::shared_ptr<CXMLReader> src)
    : DImplementation(std::make_unique<SImplementation>())
{
    std::shared_ptr<SImplementation::SNodeImpl> currentNode = nullptr;//set pointer for node and way
    std::shared_ptr<SImplementation::SWayImpl> currentWay = nullptr;
    SXMLEntity entity;//i forgot to add this, it literllay waste me 2 hour to figure out
    while (src->ReadEntity(entity, true)) {//same as before but switch to entity
        if (entity.DType == SXMLEntity::EType::StartElement) {
            if (entity.DNameData == "node") {
                std::string idStr, latStr, lonStr;
                for (auto &attr : entity.DAttributes) {
                    if (attr.first == "id") idStr = attr.second;
                    else if (attr.first == "lat") latStr = attr.second;
                    else if (attr.first == "lon") lonStr = attr.second;
                }
                if (!idStr.empty() && !latStr.empty() && !lonStr.empty()) {
                    TNodeID id = std::stoull(idStr);
                    double lat = std::stod(latStr);
                    double lon = std::stod(lonStr);
                    currentNode = std::make_shared<SImplementation::SNodeImpl>(id, std::make_pair(lat, lon));
                }
            } else if (entity.DNameData == "way") {
                std::string idStr;
                for (auto &attr : entity.DAttributes) {
                    if (attr.first == "id") idStr = attr.second;
                }
                if (!idStr.empty()) {
                    TWayID id = std::stoull(idStr);
                    currentWay = std::make_shared<SImplementation::SWayImpl>(id);
                }
            } else if (entity.DNameData == "tag") {
                std::string k, v;
                for (auto &attr : entity.DAttributes) {
                    if (attr.first == "k") k = attr.second;
                    else if (attr.first == "v") v = attr.second;
                }
                if (currentNode)
                    currentNode->AddAttribute(k, v);
                else if (currentWay)
                    currentWay->AddAttribute(k, v);
            } else if (entity.DNameData == "nd" && currentWay) {
                std::string refStr;
                for (auto &attr : entity.DAttributes) {
                    if (attr.first == "ref") refStr = attr.second;
                }
                if (!refStr.empty()) {
                    TNodeID refID = std::stoull(refStr);
                    currentWay->AddNodeID(refID);
                }
            }
        } else if (entity.DType == SXMLEntity::EType::EndElement) {
            if (entity.DNameData == "node" && currentNode) {
                DImplementation->nodes.push_back(currentNode);
                currentNode = nullptr;
            } else if (entity.DNameData == "way" && currentWay) {
                DImplementation->ways.push_back(currentWay);
                currentWay = nullptr;
            }
        }
    }
}

COpenStreetMap::~COpenStreetMap() = default;
std::size_t COpenStreetMap::NodeCount() const noexcept {
    return DImplementation->nodes.size();
}
std::size_t COpenStreetMap::WayCount() const noexcept {
    return DImplementation->ways.size();
}
std::shared_ptr<CStreetMap::SNode> COpenStreetMap::NodeByIndex(std::size_t index) const noexcept {
    return (index < DImplementation->nodes.size()) ? DImplementation->nodes[index] : nullptr;
}
std::shared_ptr<CStreetMap::SNode> COpenStreetMap::NodeByID(TNodeID id) const noexcept {
    for (const auto &node : DImplementation->nodes)
        if (node->ID() == id)
            return node;
    return nullptr;
}
std::shared_ptr<CStreetMap::SWay> COpenStreetMap::WayByIndex(std::size_t index) const noexcept {
    return (index < DImplementation->ways.size()) ? DImplementation->ways[index] : nullptr;
}
std::shared_ptr<CStreetMap::SWay> COpenStreetMap::WayByID(TWayID id) const noexcept {
    for (const auto &way : DImplementation->ways)
        if (way->ID() == id)
            return way;
    return nullptr;
}















//first version: this one looks not that hard, but i forgot to save before submit, so I stuck in gradescope for thinking why my file are empty. I probabaly need sone sleep hahahahhaha


//second version: it makes me remember our 32b homework, we do something in similar idea but 32b is very easy since teacher provide a lot base function in the original file