#pragma once

class CongestionController {

private:
    int congestionWindow;

public:
    CongestionController() {
        congestionWindow = 1;
    }

    virtual ~CongestionController() = default;

    int getCongestionWindow() const {
        return congestionWindow;
    }

    void increaseWindow() {

        congestionWindow++;
    }

    void increaseWindowBy(int amount) {

        for (int i = 0; i < amount; i++) {

            increaseWindow();
        }
    }

    void decreaseTo(int newWindow) {

        if (newWindow < 1) {
            newWindow = 1;
        }

        while (congestionWindow > newWindow) {

            congestionWindow--;
        }
    }
};
