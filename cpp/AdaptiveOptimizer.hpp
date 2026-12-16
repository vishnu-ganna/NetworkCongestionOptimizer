#pragma once

#include <algorithm>
#include <string>

class AdaptiveOptimizer {

public:
    std::string selectStrategy(
            double lossRate,
            double delay,
            double recentLossRate) {

        if (recentLossRate <= 0.02
                && lossRate <= 0.02
                && delay <= 15) {

            return "AGGRESSIVE";
        }

        if (recentLossRate <= 0.08
                && lossRate <= 0.10
                && delay <= 30) {

            return "BALANCED";
        }

        return "CONSERVATIVE";
    }

    int calculateIncrease(
            const std::string& strategy,
            int currentWindow) {

        if (strategy == "AGGRESSIVE") {

            return 2;
        }

        if (strategy == "BALANCED") {

            return 1;
        }

        return 1;
    }

    int calculateDecrease(
            const std::string& strategy,
            int currentWindow) {

        if (currentWindow <= 1) {
            return 1;
        }

        if (strategy == "AGGRESSIVE") {

            return std::max(
                    1,
                    (int) (currentWindow * 0.70)
            );
        }

        if (strategy == "BALANCED") {

            return std::max(
                    1,
                    currentWindow / 2
            );
        }

        return std::max(
                1,
                (int) (currentWindow * 0.60)
        );
    }
};
