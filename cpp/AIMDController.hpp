#pragma once

#include "CongestionController.hpp"

class AIMDController
        : public CongestionController {

public:
    void onSuccessfulTransmission() {

        increaseWindow();
    }

    void onPacketLoss() {

        int currentWindow =
                getCongestionWindow();

        int newWindow =
                currentWindow / 2;

        if (newWindow < 1) {
            newWindow = 1;
        }

        decreaseTo(newWindow);
    }
};
