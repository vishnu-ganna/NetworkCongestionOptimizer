#pragma once

#include <string>

class SimulationResult {

private:
    std::string algorithmName;
    std::string conditionName;

    int totalPackets;
    int receivedPackets;

    int totalAttempts;
    int lostPackets;

    long long totalTime;

    double throughput;
    double packetLossRate;

    int finalCongestionWindow;
    double averageCongestionWindow;

public:
    SimulationResult(
            const std::string& algorithmName,
            const std::string& conditionName,
            int totalPackets,
            int receivedPackets,
            int totalAttempts,
            int lostPackets,
            long long totalTime,
            double throughput,
            double packetLossRate,
            int finalCongestionWindow,
            double averageCongestionWindow) {

        this->algorithmName = algorithmName;
        this->conditionName = conditionName;

        this->totalPackets = totalPackets;
        this->receivedPackets = receivedPackets;

        this->totalAttempts = totalAttempts;
        this->lostPackets = lostPackets;

        this->totalTime = totalTime;

        this->throughput = throughput;
        this->packetLossRate = packetLossRate;

        this->finalCongestionWindow =
                finalCongestionWindow;

        this->averageCongestionWindow =
                averageCongestionWindow;
    }

    const std::string& getAlgorithmName() const {
        return algorithmName;
    }

    const std::string& getConditionName() const {
        return conditionName;
    }

    int getTotalPackets() const {
        return totalPackets;
    }

    int getReceivedPackets() const {
        return receivedPackets;
    }

    int getTotalAttempts() const {
        return totalAttempts;
    }

    int getLostPackets() const {
        return lostPackets;
    }

    long long getTotalTime() const {
        return totalTime;
    }

    double getThroughput() const {
        return throughput;
    }

    double getPacketLossRate() const {
        return packetLossRate;
    }

    int getFinalCongestionWindow() const {
        return finalCongestionWindow;
    }

    double getAverageCongestionWindow() const {
        return averageCongestionWindow;
    }
};
