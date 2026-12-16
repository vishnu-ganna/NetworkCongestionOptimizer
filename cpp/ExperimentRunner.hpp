#pragma once

#include <cerrno>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "AIMDController.hpp"
#include "AdaptiveController.hpp"
#include "JavaCompat.hpp"
#include "NetworkCondition.hpp"
#include "RenoController.hpp"
#include "SimulationResult.hpp"
#include "SimulationRunner.hpp"

class ExperimentRunner {

private:
    int totalPackets;
    int repetitions;
    std::vector<NetworkCondition> conditions;

public:
    ExperimentRunner(
            int totalPackets,
            int repetitions,
            const std::vector<NetworkCondition>& conditions) {

        this->totalPackets = totalPackets;
        this->repetitions = repetitions;
        this->conditions = conditions;
    }

    void runExperiments() {

        std::vector<SimulationResult> results;

        std::cout << std::endl;
        std::cout <<
                "========================================" << "\n";

        std::cout <<
                "       RESEARCH EXPERIMENT" << "\n";

        std::cout <<
                "========================================" << "\n";

        for (int c = 0;
                c < (int) conditions.size();
                c++) {

            const NetworkCondition& condition =
                    conditions[c];

            std::cout << "\n";
            std::cout <<
                    "Condition: "
                    << condition.getName() << "\n";

            std::cout <<
                    "Loss Rate: "
                    << javaToString(condition.getPacketLossRate() * 100)
                    << "%" << "\n";

            std::cout <<
                    "Bandwidth: "
                    << javaToString(condition.getBandwidth())
                    << " packets/sec" << "\n";

            std::cout <<
                    "Delay: "
                    << javaToString(condition.getDelay())
                    << " ms" << "\n";

            for (int r = 1;
                    r <= repetitions;
                    r++) {

                long long seed = 100 + r;

                AIMDController aimd;

                results.push_back(
                        SimulationRunner::runSimulation(
                                "AIMD",
                                &aimd,
                                condition,
                                totalPackets,
                                seed
                        )
                );

                RenoController reno;

                results.push_back(
                        SimulationRunner::runSimulation(
                                "TCP Reno",
                                &reno,
                                condition,
                                totalPackets,
                                seed
                        )
                );

                AdaptiveController adaptive(
                        condition.getPacketLossRate(),
                        condition.getDelay()
                );

                results.push_back(
                        SimulationRunner::runSimulation(
                                "Adaptive",
                                &adaptive,
                                condition,
                                totalPackets,
                                seed
                        )
                );
            }
        }

        displayConditionResults(results);

        saveCSV(results);
    }

private:
    void displayConditionResults(
            const std::vector<SimulationResult>& results) {

        std::cout << "\n";
        std::cout <<
                "========================================" << "\n";

        std::cout <<
                "     CONDITION-WISE AVERAGE RESULTS" << "\n";

        std::cout <<
                "========================================" << "\n";

        const std::vector<std::string> algorithms = {
                "AIMD",
                "TCP Reno",
                "Adaptive"
        };

        for (int c = 0;
                c < (int) conditions.size();
                c++) {

            std::string conditionName =
                    conditions[c].getName();

            std::cout << "\n";
            std::cout <<
                    "----------------------------------------" << "\n";

            std::cout <<
                    "Condition: "
                    << conditionName << "\n";

            std::cout <<
                    "----------------------------------------" << "\n";

            for (int a = 0;
                    a < (int) algorithms.size();
                    a++) {

                std::string algorithm =
                        algorithms[a];

                double throughput = 0;
                double packetLossRate = 0;
                double time = 0;
                double averageWindow = 0;
                double finalWindow = 0;

                int count = 0;

                for (int i = 0;
                        i < (int) results.size();
                        i++) {

                    const SimulationResult& result =
                            results[i];

                    if (result.getConditionName()
                            == conditionName
                            && result.getAlgorithmName()
                            == algorithm) {

                        throughput +=
                                result.getThroughput();

                        packetLossRate +=
                                result.getPacketLossRate();

                        time +=
                                result.getTotalTime();

                        averageWindow +=
                                result.getAverageCongestionWindow();

                        finalWindow +=
                                result.getFinalCongestionWindow();

                        count++;
                    }
                }

                if (count > 0) {

                    throughput /= count;
                    packetLossRate /= count;
                    time /= count;
                    averageWindow /= count;
                    finalWindow /= count;
                }

                std::cout << "\n";
                std::cout <<
                        "Algorithm: "
                        << algorithm << "\n";

                std::cout <<
                        "Average Throughput: "
                        << javaFixed(throughput, 2)
                        << " packets/sec\n";

                std::cout <<
                        "Average Packet Loss Rate: "
                        << javaFixed(packetLossRate * 100, 2)
                        << "%\n";

                std::cout <<
                        "Average Completion Time: "
                        << javaFixed(time, 2)
                        << " ms\n";

                std::cout <<
                        "Average Congestion Window: "
                        << javaFixed(averageWindow, 2)
                        << "\n";

                std::cout <<
                        "Average Final Window: "
                        << javaFixed(finalWindow, 2)
                        << "\n";
            }
        }
    }

    void saveCSV(
            const std::vector<SimulationResult>& results) {

        std::ofstream writer(
                "experiment_results.csv",
                std::ios::out | std::ios::binary
        );

        if (!writer.is_open()) {

            std::cout << "\n";
            std::cout <<
                    "Unable to create CSV file." << "\n";

            std::cout <<
                    std::strerror(errno) << "\n";

            return;
        }

        writer <<
                "Algorithm,Condition,"
                "TotalPackets,ReceivedPackets,"
                "TotalAttempts,LostPackets,"
                "PacketLossRate,TimeMs,"
                "Throughput,AverageCWND,"
                "FinalCWND\n";

        for (int i = 0;
                i < (int) results.size();
                i++) {

            const SimulationResult& result =
                    results[i];

            writer
                    << result.getAlgorithmName()
                    << ","
                    << result.getConditionName()
                    << ","
                    << result.getTotalPackets()
                    << ","
                    << result.getReceivedPackets()
                    << ","
                    << result.getTotalAttempts()
                    << ","
                    << result.getLostPackets()
                    << ","
                    << javaToString(result.getPacketLossRate())
                    << ","
                    << result.getTotalTime()
                    << ","
                    << javaToString(result.getThroughput())
                    << ","
                    << javaToString(result.getAverageCongestionWindow())
                    << ","
                    << result.getFinalCongestionWindow()
                    << "\n";
        }

        writer.close();

        std::cout << "\n";
        std::cout <<
                "CSV file created:" << "\n";

        std::cout <<
                "experiment_results.csv" << "\n";
    }
};
