#pragma once

#include <algorithm>
#include <vector>

#include "AIMDController.hpp"
#include "Acknowledgement.hpp"
#include "AdaptiveController.hpp"
#include "CongestionController.hpp"
#include "Packet.hpp"
#include "Receiver.hpp"
#include "RenoController.hpp"
#include "Router.hpp"
#include "TransmissionResult.hpp"

class Sender {

private:
    CongestionController* controller;
    Router* router;
    Receiver* receiver;

    long long totalCongestionWindow;
    int congestionWindowSamples;

public:
    Sender(
            CongestionController* controller,
            Router* router,
            Receiver* receiver,
            long long seed) {

        this->controller = controller;
        this->router = router;
        this->receiver = receiver;

        totalCongestionWindow = 0;
        congestionWindowSamples = 0;
    }

    void sendPackets(int totalPackets) {

        std::vector<bool> delivered(totalPackets, false);

        int successfullyReceived = 0;

        while (successfullyReceived
                < totalPackets) {

            int window =
                    controller->getCongestionWindow();

            int packetsToSend =
                    std::min(
                            window,
                            totalPackets
                    );

            std::vector<Packet> packets;
            packets.reserve(packetsToSend);

            std::vector<int> packetIndexes(packetsToSend, 0);

            int selectedPackets = 0;

            for (int i = 0;
                    i < totalPackets
                    && selectedPackets < packetsToSend;
                    i++) {

                if (!delivered[i]) {

                    packets.push_back(Packet(i + 1));

                    packetIndexes[selectedPackets] =
                            i;

                    selectedPackets++;
                }
            }

            if (selectedPackets == 0) {
                break;
            }

            totalCongestionWindow +=
                    selectedPackets;

            congestionWindowSamples++;

            /*
             * Router now returns complete
             * network feedback.
             */
            TransmissionResult result =
                    router->transmitWindow(
                            packets,
                            selectedPackets
                    );

            const std::vector<bool>& lost =
                    result.getLostPackets();

            int successfulThisRound = 0;
            int lostThisRound = 0;

            /*
             * Process packets.
             */
            for (int i = 0;
                    i < selectedPackets;
                    i++) {

                if (lost[i]) {

                    lostThisRound++;

                } else {

                    Acknowledgement acknowledgement =
                            receiver->receivePacket(
                                    packets[i]
                            );

                    // (Java version checks acknowledgement != null;
                    //  an Acknowledgement is always produced.)
                    {
                        int packetIndex =
                                packetIndexes[i];

                        if (!delivered[packetIndex]) {

                            delivered[packetIndex] =
                                    true;

                            successfullyReceived++;

                            successfulThisRound++;
                        }
                    }
                }
            }

            /*
             * Send network feedback to
             * the Adaptive controller.
             */
            if (dynamic_cast<AdaptiveController*>(controller)
                    != nullptr) {

                AdaptiveController* adaptive =
                        dynamic_cast<AdaptiveController*>(
                                controller);

                for (int i = 0;
                        i < lostThisRound;
                        i++) {

                    adaptive->recordAttempt(
                            true
                    );
                }

                for (int i = 0;
                        i < successfulThisRound;
                        i++) {

                    adaptive->recordAttempt(
                            false
                    );
                }

                adaptive->updateNetworkFeedback(
                        result.getMeasuredDelay(),
                        result.getQueueUtilization()
                );
            }

            /*
             * Congestion control decision.
             */
            if (lostThisRound > 0) {

                if (AIMDController* aimd =
                        dynamic_cast<AIMDController*>(controller)) {

                    aimd->onPacketLoss();

                } else if (RenoController* reno =
                        dynamic_cast<RenoController*>(controller)) {

                    reno->onPacketLoss();

                } else if (AdaptiveController* adaptive =
                        dynamic_cast<AdaptiveController*>(controller)) {

                    adaptive->onPacketLoss();
                }

            } else {

                if (AIMDController* aimd =
                        dynamic_cast<AIMDController*>(controller)) {

                    aimd->onSuccessfulTransmission();

                } else if (RenoController* reno =
                        dynamic_cast<RenoController*>(controller)) {

                    reno->onSuccessfulTransmission();

                } else if (AdaptiveController* adaptive =
                        dynamic_cast<AdaptiveController*>(controller)) {

                    adaptive->onSuccessfulTransmission();
                }
            }
        }
    }

    double getAverageCongestionWindow() const {

        if (congestionWindowSamples == 0) {
            return 0;
        }

        return (double)
                totalCongestionWindow
                / congestionWindowSamples;
    }
};
