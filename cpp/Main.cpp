#include <iostream>
#include <vector>

#include "ExperimentRunner.hpp"
#include "NetworkCondition.hpp"

int main() {

    int totalPackets = 1000;
    int repetitions = 5;

    std::vector<NetworkCondition> conditions = {

            NetworkCondition(
                    "Good Network",
                    0.01,
                    1000,
                    5
            ),

            NetworkCondition(
                    "Normal Network",
                    0.05,
                    500,
                    15
            ),

            NetworkCondition(
                    "Congested Network",
                    0.10,
                    200,
                    30
            ),

            NetworkCondition(
                    "Highly Congested Network",
                    0.20,
                    100,
                    50
            )
    };

    std::cout <<
            "========================================" << "\n";

    std::cout <<
            " ADAPTIVE NETWORK CONGESTION OPTIMIZER" << "\n";

    std::cout <<
            "========================================" << "\n";

    std::cout << "\n";

    std::cout <<
            "Packets per experiment: "
            << totalPackets << "\n";

    std::cout <<
            "Repetitions per condition: "
            << repetitions << "\n";

    std::cout <<
            "Algorithms: AIMD, TCP Reno, Adaptive" << "\n";

    std::cout <<
            "Network conditions: "
            << conditions.size() << "\n";

    ExperimentRunner runner(
            totalPackets,
            repetitions,
            conditions
    );

    runner.runExperiments();

    std::cout << "\n";

    std::cout <<
            "========================================" << "\n";

    std::cout <<
            "          EXPERIMENT COMPLETE" << "\n";

    std::cout <<
            "========================================" << "\n";

    return 0;
}
