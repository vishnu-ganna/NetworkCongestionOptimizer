#pragma once

#include <algorithm>
#include <deque>
#include <string>

#include "AdaptiveOptimizer.hpp"
#include "CongestionController.hpp"

class AdaptiveController
        : public CongestionController {

private:
    AdaptiveOptimizer optimizer;

    double networkLossRate;
    double networkDelay;

    double observedDelay;
    double queueUtilization;

    int totalAttempts;

    std::deque<bool> recentResults;
    int recentLosses;

    std::string currentStrategy;

public:
    AdaptiveController(
            double networkLossRate,
            double networkDelay) : CongestionController() {

        this->networkLossRate =
                networkLossRate;

        this->networkDelay =
                networkDelay;

        observedDelay =
                networkDelay;

        queueUtilization = 0;

        totalAttempts = 0;

        recentLosses = 0;

        currentStrategy =
                "BALANCED";
    }

    void recordAttempt(
            bool lost) {

        totalAttempts++;

        recentResults.push_back(lost);

        if (lost) {
            recentLosses++;
        }

        /*
         * Keep only the latest 20 results.
         */
        if (recentResults.size() > 20) {

            bool oldestResult =
                    recentResults.front();

            recentResults.pop_front();

            if (oldestResult) {
                recentLosses--;
            }
        }
    }

    void updateNetworkFeedback(
            double measuredDelay,
            double queueUtilization) {

        this->observedDelay =
                measuredDelay;

        this->queueUtilization =
                queueUtilization;
    }

private:
    double getRecentLossRate() const {

        if (recentResults.empty()) {
            return 0;
        }

        return (double) recentLosses
                / recentResults.size();
    }

    void updateStrategy() {

        double recentLossRate =
                getRecentLossRate();

        double effectiveDelay =
                std::max(
                        networkDelay,
                        observedDelay
                );

        if (queueUtilization >= 0.80
                || recentLossRate > 0.10
                || effectiveDelay > 50) {

            currentStrategy =
                    "CONSERVATIVE";

            return;
        }

        if (queueUtilization >= 0.50
                || recentLossRate > 0.05
                || effectiveDelay > 25) {

            currentStrategy =
                    "BALANCED";

            return;
        }

        if (recentLossRate <= 0.02
                && effectiveDelay <= 15
                && queueUtilization < 0.50) {

            currentStrategy =
                    "AGGRESSIVE";

            return;
        }

        currentStrategy =
                optimizer.selectStrategy(
                        networkLossRate,
                        effectiveDelay,
                        recentLossRate
                );
    }

public:
    void onSuccessfulTransmission() {

        updateStrategy();

        int increase =
                optimizer.calculateIncrease(
                        currentStrategy,
                        getCongestionWindow()
                );

        increaseWindowBy(increase);
    }

    void onPacketLoss() {

        updateStrategy();

        int newWindow =
                optimizer.calculateDecrease(
                        currentStrategy,
                        getCongestionWindow()
                );

        decreaseTo(newWindow);
    }

    const std::string& getCurrentStrategy() const {
        return currentStrategy;
    }

    double getObservedDelay() const {
        return observedDelay;
    }

    double getQueueUtilization() const {
        return queueUtilization;
    }

    double getRecentLossRateValue() const {
        return getRecentLossRate();
    }

    int getTotalAttempts() const {
        return totalAttempts;
    }
};
