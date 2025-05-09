#include "DataCollection.h"

/*
Citation:
Search string on Google: timestamp in C++
https://www.w3schools.com/cpp/cpp_date.asp

Search string on Google: copying a csv file in c++
Google generative AI response

ChatGPT 4 prompt: how to strip surrounding quotes from a string in C++.
*/

#include <ctime>
#include <iostream>
#include <filesystem>
#include <string>

#include "../../../include/simulationmodel/entity/Package.h"

DataCollection* DataCollection::dataCollection_ = nullptr;

DataCollection::DataCollection() {
    int err = OpenCSV("sim_log.csv");
    if (!err) {
        csvPath = "sim_log.csv";
    } else {
        std::string message = csvPath + " failed to open. No stats will be tracked for this run.";
        this->notifyObservers(message);
    }

    err = OpenSummaryStats("summary_stats.csv");
    if (err) {
        std::string message = "summary_stats.csv failed to open. No summary stats will be tracked for this run.";
        this->notifyObservers(message);
    }
}

void DataCollection::Shutdown() {

    DownloadSummaryStats();

    if (csvFile.is_open()) {
        csvFile.close();
    }
    if (std::filesystem::exists(csvPath)) {
        std::filesystem::remove(csvPath);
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

    csvFile << "EntityID,Entity Name,TimeStamp,X Pos,Y Pos, Z Pos,Total Distance Traveled,"
            << "Durability,Packages Picked Up,Packages Delivered,Sky Reaper Packages Cracked,"
            << "Sky Reaper Packages Escaped,Shipping Priority\n";

    return 0;
}

int DataCollection::OpenSummaryStats(const std::string &path) {
    summaryStats.open(path);
    if (!summaryStats.is_open()) {
        return -1;
    }

    summaryStats << "EntityID,Entity Name,Total Distance Traveled,Durability,"
                 << "Packages Picked Up,Packages Delivered,Sky Reaper Packages Cracked,"
                 << "Sky Reaper Packages Escaped,Shipping Priority,Result\n";

    return 0;
}

void DataCollection::AddEntity(const IEntity& entity) {
    int entityID = entity.getId();
    activeEntities[entityID] = &entity;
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

    UpdateCSV(entity);
}

void DataCollection::UpdateDeliveryAttempt(const IEntity& entity) {
    int entityID = entity.getId();

    auto it = positions.find(entityID);
    if (it == positions.end()) {
        AddEntity(entity);
        return;
    }

    packagesPickedUp[entityID] += 1;

    UpdateCSV(entity);
}

void DataCollection::UpdateDeliveryCompletion(const IEntity& entity) {
    int entityID = entity.getId();

    auto it = positions.find(entityID);
    if (it == positions.end()) {
        AddEntity(entity);
        return;
    }

    packagesDelivered[entityID] += 1;

    UpdateCSV(entity);
}

void DataCollection::UpdateCSV(const IEntity& entity) {
    JsonObject details = entity.getDetails();
    std::string type = details["type"].toString();

    if (!type.empty() && type.front() == '"' && type.back() == '"') {
        type = type.substr(1, type.size() - 2);
    }

    if (type == "robot") {
        return; // robot stats not very interesting
    }

    if (updateCount % 100 != 0) {
        return;
    }

    int id = entity.getId();
    Vector3 &pos = positions[entity.getId()];

    std::time_t now = std::time(nullptr);
    std::string timestamp  = std::ctime(&now);  
    timestamp.pop_back(); // remove '\n'

    csvFile << id << ',' << entity.getName() << ',' << timestamp << ',' << pos.x << ',' 
            << pos.y << ',' << pos.z << ',' << cumulativeDist[id] << ',' 
            << entity.getDurability() << ',' << packagesPickedUp[id] << ',' 
            << packagesDelivered[id] << ',';
            
    if (type == "skyreaper") {
        csvFile << skyReaperPackageCracked << ',' << skyReaperPackageEscaped << ',';
    } else {
        csvFile << "N/A,N/A,";
    }

    if (type == "package") {
        int priority = static_cast<const Package&>(entity).getPriority();
        if (priority == 1) {
            csvFile << "No Rush";
        } else if (priority == 2) {
            csvFile << "Standard";
        } else if (priority == 3) {
            csvFile << "Expedited";
        }
    } else {
        csvFile << "N/A";
    }

    csvFile << '\n';
}

void DataCollection::WriteSummaryRow(const IEntity& entity) {
    JsonObject details = entity.getDetails();
    std::string type = details["type"].toString();

    if (!type.empty() && type.front() == '"' && type.back() == '"') {
        type = type.substr(1, type.size() - 2);
    }

    if (type == "robot") {
        return; // robot stats not very interesting
    }

    int id = entity.getId();

    summaryStats << id << ',' << entity.getName() << ',' << cumulativeDist[id] << ',' 
            << entity.getDurability() << ',' << packagesPickedUp[id] << ',' 
            << packagesDelivered[id] << ',';
            
    if (type == "skyreaper") {
        summaryStats << skyReaperPackageCracked << ',' << skyReaperPackageEscaped << ',';
    } else {
        summaryStats << "N/A,N/A,";
    }

    if (type == "package") {
        int priority = static_cast<const Package&>(entity).getPriority();
        if (priority == 1) {
            summaryStats << "No Rush,";
        } else if (priority == 2) {
            summaryStats << "Standard,";
        } else if (priority == 3) {
            summaryStats << "Expedited,";
        }
    } else {
        summaryStats << "N/A,";
    }

    // Result Section
    if (type == "package") {
        if (static_cast<const Package&>(entity).isDelivered()) {
            summaryStats << "Delivered,";
        } else {
            summaryStats << "Lost,";
        }
    } else if (type == "drone") {
        if (entity.getDurability() < 0) {
            summaryStats << "Crashed";
        } else {
            summaryStats << "Alive";
        }
    } else {
        summaryStats << "N/A";
    }

    summaryStats << '\n';

    writtenIds.insert(id);
    summaryStats.flush();  
}

void DataCollection::DownloadSummaryStats() {
    if (summaryStats.is_open()) {
        summaryStats.flush();
    } else {
        OpenSummaryStats("summary_stats.csv");
    }

    for (const auto& [id, entPtr] : activeEntities) {
        if (writtenIds.count(id)) {
            continue;
        }
        WriteSummaryRow(*entPtr);
    }
}

void DataCollection::DownloadCSV(const std::string& path) {
    if (csvFile.is_open()) {
        csvFile.flush();
    }

    std::ifstream src(csvPath, std::ios::binary);
    std::ofstream dst(path, std::ios::binary);

    if (!src || !dst) {
        std::cerr << "Failed to copy " << csvPath << " to " << path << "\n";
        return;
    }

    dst << src.rdbuf();

    std::cout << "CSV log copied to " << path << "\n";
    std::string message = "Simulation stats successfully downloaded to " + path + "!";
    this->notifyObservers(message);
}