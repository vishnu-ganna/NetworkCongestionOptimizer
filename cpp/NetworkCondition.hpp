#pragma once

#include <string>

class NetworkCondition {

private:
    std::string name;

    double packetLossRate;

    double bandwidth;

    double delay;

public:
    NetworkCondition(
            const std::string& name,
            double packetLossRate,
            double bandwidth,
            double delay) {

        this->name = name;

        this->packetLossRate =
                packetLossRate;

        this->bandwidth =
                bandwidth;

        this->delay =
                delay;
    }

    const std::string& getName() const {

        return name;
    }

    double getPacketLossRate() const {

        return packetLossRate;
    }

    double getBandwidth() const {

        return bandwidth;
    }

    double getDelay() const {

        return delay;
    }
};
