#include "DataCollection.h"

/*
Citation:
Search string on Google: timestamp in C++
https://www.w3schools.com/cpp/cpp_date.asp
*/

#include <chrono>
#include <ctime>

DataCollection* DataCollection::dataCollection_ = nullptr;

DataCollection::DataCollection() {
    int err = OpenCSV("simulation_log.csv");

    if (!err) {
        csvPath = "simulation_log.csv";
        // TODO Write to front end that opening the CSV succeeded
    } else {
        // TODO Write to front end that opening the CSV failed
    }
}

DataCollection::~DataCollection() {
    if (csvFile.is_open()) {
        csvFile.close();
    }
}

DataCollection* DataCollection::GetInstance() {
    if (dataCollection_ == nullptr) {
        dataCollection_ = new DataCollection();
    }

    return dataCollection_;
}

int DataCollection::OpenCSV(const std::string &path) {
    csvFile.open(path);
    if (!csvFile.is_open()) {
        return -1;
    }

    csvFile << "EntityID,TimeStamp,X Pos,Y Pos, Z Pos,Total Distance Traveled,Packages Delivered\n";
    return 0;
}

void DataCollection::AddEntity(const IEntity& entity) {
    int entityID = entity.getId();
    Vector3 pos = entity.getPosition();

    auto it = positions.find(entityID);
    if (it == positions.end()) {
        positions[entityID] = pos;
        cumulativeDist[entityID] = 0.0;
        packagesDelivered[entityID] = 0;
    }
}

void DataCollection::UpdateDistance(const IEntity& entity) {
    int entityID = entity.getId();
    Vector3 pos = entity.getPosition();
    
    auto it = positions.find(entityID);
    if (it == positions.end()) {
        AddEntity(entity);
    }

    Vector3 lastPos = positions[entityID];
    cumulativeDist[entityID] += (pos - lastPos).magnitude();
    positions[entityID] = pos;

    updateCSV(entityID);
}

void DataCollection::updateDelivery(const IEntity& entity) {
    int entityID = entity.getId();

    auto it = positions.find(entityID);
    if (it == positions.end()) {
        AddEntity(entity);
        return;
    }

    packagesDelivered[entityID] += 1;

    updateCSV(entityID);
}


void DataCollection::updateCSV(int entityID) {
    Vector3 &pos = positions[entityID];
    std::time_t now = std::time(nullptr);
    std::string timestamp  = std::ctime(&now);  
    timestamp.pop_back(); // '\n' was causing issues in CSV

    csvFile << entityID << ',' << timestamp << ',' << pos.x << ',' 
            << pos.y << ',' << pos.z << ',' << cumulativeDist[entityID] << ',' 
            << packagesDelivered[entityID] << '\n';

    csvFile.flush();
}