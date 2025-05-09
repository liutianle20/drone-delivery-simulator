#ifndef DATA_COLLECTION_H
#define DATA_COLLECTION_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <fstream>

#include "../entity/IEntity.h"
#include "../math/vector3.h"

/**
 * @class DataCollection
 * @brief Collects data for a run of the simulation.
 *
 * DataCollection is implemented as a singleton, meaning there is only one 
 * instance of this class available to the simulation. Data that is collected 
 * can be downloaded to stats.csv by clicking the "Download CSV" button on the
 * front end.
 */
class DataCollection : public IPublisher{
    public:
        /**
         * @brief Destructor for DataCollection.
         */
        ~DataCollection();

        /**
         * @brief Deleted copy-constructor because DataCollection is a singleton.
         */
        DataCollection(DataCollection& other) = delete;

        /**
         * @brief Deleted assignment operator because DataCollection is a singleton.
         */
        void operator=(const DataCollection &) = delete;

        /**
         * @brief Returns the single DataCollection instance. Creates the 
         * instance if it does not yet exist.
         * @return Pointer to the DataCollection instance
         */
        static DataCollection* GetInstance();

        /**
         * @brief Adds an entity to the positions map.
         * @param IEntity Entity to track.
         */
        void AddEntity(const IEntity& entity);

        /**
         * @brief Updates the cumulative distance traveled by an entity.
         * @param IEntity Entity whose distance is to be updated.
         */
        void UpdateDistance(const IEntity& entity);

        /**
         * @brief Updated the packages pciked up counter for an entity.
         * @param IEntity Entity who has picked up a package to attempt a delivery.
         */
        void UpdateDeliveryAttempt(const IEntity& entity);

        /**
         * @brief Updates the package delivery counter for an entity.
         * @param IEntity Entity who delivered a package.
         */
        void UpdateDeliveryCompletion(const IEntity& entity);

        /**
         * @brief Increments SkyReaper package cracked count.
         */
        void SkyReaperPackageCracked() { skyReaperPackageCracked++; }

        /**
         * @brief Increments SkyReaper package escaped count.
         */
        void SkyReaperPackageEscaped() { skyReaperPackageEscaped++; }

        /**
         * @brief When an entity is removed, it writes its final summary stats to the sheet. 
         */
        void WriteSummaryRow(const IEntity& entity);

        /**
         * @brief Copies simulation log to a CSV file.
         * @param path Path to where the CSV should be saved. 
         */
        void DownloadCSV(const std::string& path);

        /**
         * @brief Stops data collection and closes csv files. Deletes the simulation log.
         */
        void Shutdown();

        /**
         * @brief Increments update counter. CSV file is updated every 100 'ticks'.
         */
        void IncrementUpdateCount() { updateCount++; }

    private:
        /**
         * @brief Private constructor to maintain singleton.
         */
        DataCollection();

        /**
         * @brief Downloads summary statistics for the entities in the simulation.
         */
        void DownloadSummaryStats();

        /**
         * @brief Opens the CSV log and initializes headers for data collection.
         * @param path Path of the simulation log. 
         */
        int OpenCSV(const std::string& path);

        /**
         * @brief Opens the summary stats and initializes its headers.
         * @param path Path of the summary stats log.
         */
        int OpenSummaryStats(const std::string& path);

        /**
         * @brief Add a row of updated stats for an entity.
         * @param IEntity Entity whose stats are to be updated. 
         * 
         */
        void UpdateCSV(const IEntity& entity);

        static DataCollection* dataCollection_;
        int updateCount;
        int skyReaperPackageCracked;
        int skyReaperPackageEscaped;
        std::ofstream csvFile;
        std::ofstream summaryStats;
        std::string csvPath;
        std::unordered_map<int, Vector3> positions;
        std::unordered_map<int, double> cumulativeDist;
        std::unordered_map<int, int> packagesPickedUp;
        std::unordered_map<int, int> packagesDelivered;
        std::unordered_map<int, const IEntity*> activeEntities;
        std::unordered_set<int> writtenIds; 
};

#endif