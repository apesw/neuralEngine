#ifndef DATA_CONSTRAINTS_H
#define DATA_CONSTRAINTS_H

#include <QString>
#include <QUrl>

class DataConstraints {
    public:
        // Constructor with default sensible values
        // Max files to load in one batch
        // Delay between batches (ms)
        // -1 = unlimited, otherwise cap total
        // Delay between individual file loads (ms)
        explicit DataConstraints(
            int maxFilesPerBatch = 20,int batchDelayMs = 2000, 
            int maxTotalFiles = -1, int perFileDelayMs =500) 
            : maxFilesPerBatch_(maxFilesPerBatch), batchDelayMs_(batchDelayMs), 
            maxTotalFiles_(maxTotalFiles), perFileDelayMs_(perFileDelayMs), randomizeDelays_(true) 
        {}

        // Getters
        int getMaxFilesPerBatch() const { return maxFilesPerBatch_; }
        int getBatchDelayMs() const { return batchDelayMs_; }
        int getMaxTotalFiles() const { return maxTotalFiles_; }
        int getPerFileDelayMs() const { return perFileDelayMs_; }
        bool isRandomizingDelays() const { return randomizeDelays_; }

        // Setters
        void setMaxFilesPerBatch(int max) {
            if (max > 0) maxFilesPerBatch_ = max;
        }
        
        void setBatchDelayMs(int delayMs) {
            if (delayMs >= 0) batchDelayMs_ = delayMs;
        }
        
        void setMaxTotalFiles(int max) {
            maxTotalFiles_ = max;  // -1 means unlimited
        }
        
        void setPerFileDelayMs(int delayMs) {
            if (delayMs >= 0) perFileDelayMs_ = delayMs;
        }
        
        void setRandomizeDelays(bool randomize) {
            randomizeDelays_ = randomize;
        }

        // Validation and reporting
        QString describe() const {
            QString desc = "DataConstraints:\n";
            desc += QString("  Max files per batch: %1\n").arg(maxFilesPerBatch_);
            desc += QString("  Delay between batches: %1 ms\n").arg(batchDelayMs_);
            desc += QString("  Max total files: %1\n")
                .arg(maxTotalFiles_ < 0 ? "unlimited" : QString::number(maxTotalFiles_));
            desc += QString("  Per-file delay: %1 ms\n").arg(perFileDelayMs_);
            desc += QString("  Randomize delays: %1\n").arg(randomizeDelays_ ? "yes" : "no");
            return desc;
        }

        // Preset configurations for common scenarios
        static DataConstraints conservativeMode() {
            return DataConstraints(10, 5000, -1, 1000);  // Minimal load
        }

        static DataConstraints balancedMode() {
            return DataConstraints(20, 2000, -1, 500);   // Default - good balance
        }

        static DataConstraints aggressiveMode() {
            return DataConstraints(50, 1000, -1, 100);   // Higher throughput
        }

        static DataConstraints testMode() {
            return DataConstraints(20, 100, 20, 50);     // Testing with 20 files only
        }

    private:
        int maxFilesPerBatch_;      // How many files in one batch
        int batchDelayMs_;          // Milliseconds to wait between batches
        int maxTotalFiles_;         // Total file limit (-1 = unlimited)
        int perFileDelayMs_;        // Milliseconds to wait between individual file loads
        bool randomizeDelays_;      // Add randomization to delays to avoid pattern detection
};

#endif // DATA_CONSTRAINTS_H
