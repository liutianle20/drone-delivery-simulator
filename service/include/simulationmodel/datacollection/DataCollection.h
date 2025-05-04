#ifndef DATA_COLLECTION_H
#define DATA_COLLECTION_H

#include <string>
#include <unordered_map>
#include <fstream>

#include "../entity/IEntity.h"
#include "../math/vector3.h"

class DataCollection : public IPublisher{
    public:
        ~DataCollection();

        DataCollection(DataCollection& other) = delete;

        void operator=(const DataCollection &) = delete;

        static DataCollection* GetInstance();

        void AddEntity(const IEntity& entity);

        void UpdateDistance(const IEntity& entity);

        void UpdateDelivery(const IEntity& entity);

        void DownloadCSV(const std::string& path);

        void Shutdown();

        void IncrementUpdateCount() {
            updateCount++;
        }

    private:
        DataCollection();
        int OpenCSV(const std::string& path);
        void UpdateCSV(const IEntity& entity);

        static DataCollection* dataCollection_;
        int updateCount;
        std::ofstream csvFile;
        std::string csvPath;
        std::unordered_map<int, Vector3> positions;
        std::unordered_map<int, double> cumulativeDist;
        std::unordered_map<int, int> packagesDelivered;
};

#endif