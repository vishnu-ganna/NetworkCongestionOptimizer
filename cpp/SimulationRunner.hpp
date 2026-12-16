#pragma once

#include <string>

#include "CongestionController.hpp"
#include "NetworkCondition.hpp"
#include "Receiver.hpp"
#include "Router.hpp"
#include "Sender.hpp"
#include "SimulationResult.hpp"

class SimulationRunner {

public:
    static SimulationResult runSimulation(
            const std::string& algorithmName,
            CongestionController* controller,
            const NetworkCondition& condition,
            int totalPackets,
            long long seed) {

        Receiver receiver;

        Router router(
                condition.getPacketLossRate(),
                condition.getBandwidth(),
                condition.getDelay(),
                &receiver,
                seed
        );

        Sender sender(
                controller,
                &router,
                &receiver,
                seed
        );

        sender.sendPackets(totalPackets);

        long long totalTime =
                router.getTotalSimulatedDelay();

        int receivedPackets =
                receiver.getReceivedPackets();

        int lostPackets =
                router.getLostPackets();

        int totalAttempts =
                receivedPackets + lostPackets;

        double throughput = 0;

        if (totalTime > 0) {

            throughput =
                    (double) receivedPackets
                    / (totalTime / 1000.0);
        }

        double packetLossRate = 0;

        if (totalAttempts > 0) {

            packetLossRate =
                    (double) lostPackets
                    / totalAttempts;
        }

        double averageCongestionWindow =
                sender.getAverageCongestionWindow();

        return SimulationResult(
                algorithmName,
                condition.getName(),
                totalPackets,
                receivedPackets,
                totalAttempts,
                lostPackets,
                totalTime,
                throughput,
                packetLossRate,
                controller->getCongestionWindow(),
                averageCongestionWindow
        );
    }
};
