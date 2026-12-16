#pragma once

#include <vector>

class TransmissionResult {

private:
    std::vector<bool> lostPackets;

    double measuredDelay;
    double queueUtilization;

    int acceptedPackets;
    int lostPacketCount;

public:
    TransmissionResult(
            const std::vector<bool>& lostPackets,
            double measuredDelay,
            double queueUtilization,
            int acceptedPackets,
            int lostPacketCount) {

        this->lostPackets = lostPackets;

        this->measuredDelay =
                measuredDelay;

        this->queueUtilization =
                queueUtilization;

        this->acceptedPackets =
                acceptedPackets;

        this->lostPacketCount =
                lostPacketCount;
    }

    const std::vector<bool>& getLostPackets() const {
        return lostPackets;
    }

    double getMeasuredDelay() const {
        return measuredDelay;
    }

    double getQueueUtilization() const {
        return queueUtilization;
    }

    int getAcceptedPackets() const {
        return acceptedPackets;
    }

    int getLostPacketCount() const {
        return lostPacketCount;
    }
};
