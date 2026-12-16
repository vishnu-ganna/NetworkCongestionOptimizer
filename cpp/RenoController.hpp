#pragma once

#include "CongestionController.hpp"

class RenoController
        : public CongestionController {

private:
    int slowStartThreshold;

public:
    RenoController() : CongestionController() {

        slowStartThreshold = 16;
    }

    void onSuccessfulTransmission() {

        int currentWindow =
                getCongestionWindow();

        if (currentWindow < slowStartThreshold) {

            // Slow Start
            increaseWindowBy(currentWindow);

        } else {

            // Congestion Avoidance
            increaseWindow();
        }
    }

    void onPacketLoss() {

        int currentWindow =
                getCongestionWindow();

        // Multiplicative decrease
        slowStartThreshold =
                currentWindow / 2;

        if (slowStartThreshold < 1) {
            slowStartThreshold = 1;
        }

        decreaseTo(slowStartThreshold);
    }

    int getSlowStartThreshold() const {
        return slowStartThreshold;
    }
};
