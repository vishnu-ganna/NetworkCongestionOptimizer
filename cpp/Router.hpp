#pragma once

#include <algorithm>
#include <cmath>
#include <vector>

#include "JavaCompat.hpp"
#include "Packet.hpp"
#include "Receiver.hpp"
#include "TransmissionResult.hpp"

class Router {

private:
    double packetLossRate;
    double bandwidth;
    double baseDelay;

    Receiver* receiver;

    JavaRandom random;

    int lostPackets;
    long long totalSimulatedDelay;

    double queueOccupancy;
    double queueCapacity;

public:
    Router(
            double packetLossRate,
            double bandwidth,
            double baseDelay,
            Receiver* receiver,
            long long seed) : random(seed) {

        this->packetLossRate =
                packetLossRate;

        this->bandwidth =
                bandwidth;

        this->baseDelay =
                baseDelay;

        this->receiver =
                receiver;

        lostPackets = 0;
        totalSimulatedDelay = 0;

        double bdp =
                bandwidth
                * (baseDelay / 1000.0);

        queueCapacity =
                std::max(
                        2.0,
                        std::ceil(bdp * 1.5)
                );

        queueOccupancy = 0;
    }

    TransmissionResult transmitWindow(
            const std::vector<Packet>& packets,
            int count) {

        std::vector<bool> lost(count, false);

        int acceptedPackets = 0;
        int lostPacketCount = 0;

        for (int i = 0;
                i < count;
                i++) {

            /*
             * Queue overflow.
             */
            if (queueOccupancy
                    + acceptedPackets
                    >= queueCapacity) {

                lost[i] = true;
                lostPacketCount++;
                lostPackets++;

                continue;
            }

            /*
             * Random network loss.
             */
            double randomValue =
                    random.nextDouble();

            if (randomValue
                    < packetLossRate) {

                lost[i] = true;
                lostPacketCount++;
                lostPackets++;

            } else {

                lost[i] = false;
                acceptedPackets++;
            }
        }

        queueOccupancy +=
                acceptedPackets;

        /*
         * Calculate queue utilization.
         */
        double queueUtilization =
                queueOccupancy
                / queueCapacity;

        /*
         * Queueing delay increases
         * as the queue becomes full.
         */
        double queueDelay =
                baseDelay
                * queueUtilization;

        /*
         * Transmission time depends
         * on bandwidth.
         */
        double transmissionDelay =
                (count / bandwidth)
                * 1000.0;

        double measuredDelay =
                baseDelay
                + queueDelay
                + transmissionDelay;

        // Java's Math.round(double) == floor(x + 0.5)
        totalSimulatedDelay +=
                (long long) std::floor(measuredDelay + 0.5);

        /*
         * Packets served by the link.
         */
        double packetsServed =
                bandwidth
                * (measuredDelay / 1000.0);

        queueOccupancy =
                std::max(
                        0.0,
                        queueOccupancy
                        - packetsServed
                );

        return TransmissionResult(
                lost,
                measuredDelay,
                queueUtilization,
                acceptedPackets,
                lostPacketCount
        );
    }

    int getLostPackets() const {
        return lostPackets;
    }

    long long getTotalSimulatedDelay() const {
        return totalSimulatedDelay;
    }

    double getQueueOccupancy() const {
        return queueOccupancy;
    }

    double getQueueCapacity() const {
        return queueCapacity;
    }
};
