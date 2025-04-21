#ifndef DATA_COLLECTION_H
#define DATA_COLLECTION_H

#include <string>
#include <unordered_map>
#include <fstream>

#include "../entity/IEntity.h"
#include "../math/vector3.h"

class DataCollection {
    public:
        ~DataCollection();

        DataCollection(DataCollection &other) = delete;

        void operator=(const DataCollection &) = delete;

        static DataCollection* GetInstance();

        void AddEntity(const IEntity& entity);

        void UpdateDistance(const IEntity& entity);

        void updateDelivery(const IEntity& entity);

    private:
        DataCollection();
        int OpenCSV(const std::string &path);
        void updateCSV(int entityID);

        static DataCollection* dataCollection_;
        std::ofstream csvFile;
        std::string csvPath;
        std::unordered_map<int, Vector3> positions;
        std::unordered_map<int, double> cumulativeDist;
        std::unordered_map<int, int> packagesDelivered;
};

#endif