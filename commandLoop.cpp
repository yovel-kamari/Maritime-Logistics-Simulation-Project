#include <iostream>
#include <sstream>
#include <ctime>
#include <vector>
#include <string>
#include <cstdio>
#include "ContainerGraph.h"
#include "TimeGraph.h"
#include "ShippingLog.h"
#include "Loader.h"

void commandLoop(ContainerGraph& containersGraph, TimeGraph& timesGraph, ShippingLog& log, std::ostream& fileOut) {
    std::string command;


    while (true) {
        std::getline(std::cin, command);
        // Remove '\r' to trim Windows input
        if (!command.empty() && command.back() == '\r') {
            command.pop_back();
        }

        // Split command into tokens by ',' or by whitespace
        std::vector<std::string> tokens;
        if (command.find(',') != std::string::npos) {
            std::stringstream ss(command);
            std::string token;
            while (std::getline(ss, token, ',')) {
                tokens.push_back(token);
            }
        } else {
            std::stringstream ss(command);
            std::string word;
            while (ss >> word) {
                tokens.push_back(word);
            }
        }

        if (tokens.empty()) continue;
        const std::string& cmd = tokens[0];

        if (cmd == "exit") break;

        if (cmd == "print") {
            containersGraph.print(fileOut);
            fileOut << "\n";
            timesGraph.print(fileOut);
            continue;
        }
        // Load a file using Loader
        if (cmd == "load" && tokens.size() == 2) {
            bool success = Loader::loadFile(tokens[1], containersGraph, timesGraph, log, std::cerr);
            if (success) {
                std::cout << "Update was successful.\n";
            }
            continue;
        }
        // Inbound: show ports that have edges leading to the target port
        if (tokens.size() == 2 && tokens[1] == "inbound") {
            const std::string& target = tokens[0];
            std::vector<std::pair<std::string, int>> results;

            for (const std::string& from : timesGraph.getPortNames()) {
                std::vector<std::pair<std::string, int>> outs = timesGraph.directOutbound(from);
                for (auto & out : outs) {
                    if (out.first == target) {
                        results.emplace_back(from, out.second);
                    }
                }
            }

            if (results.empty()) {
                std::cout << target << ": no inbound ports\n";
            } else {
                for (auto & result : results) {
                    std::cout << result.first << "," << result.second << "\n";
                }
            }
            continue;
        }

        // Outbound: show direct edges from the given port
        if (tokens.size() == 2 && tokens[1] == "outbound") {
            if (!timesGraph.portExists(tokens[0])) {
                std::cout << tokens[0] << " does not exist in the database.\n";
                continue;
            }

            std::vector<std::pair<std::string, int>> out = timesGraph.directOutbound(tokens[0]);
            if (out.empty()) {
                std::cout << tokens[0] << ": no outbound ports\n";
            } else {
                for (auto & i : out) {
                    std::cout << i.first << "," << i.second << "\n";
                }
            }
            continue;
        }

        // Balance: compute container balance at a port until a given time
        if (tokens.size() == 3 && tokens[1] == "balance") {
            int d, m, h, min;
            std::tm queryTime = {};
            // Parse input format: dd/mm HH:MM
            if (sscanf(tokens[2].c_str(), "%d/%d %d:%d", &d, &m, &h, &min) != 4) {
                std::cout << "Invalid input time format.\n";
                continue;
            }
            queryTime.tm_mday = d;
            queryTime.tm_mon = m - 1;
            queryTime.tm_year = 2023 - 1900;
            queryTime.tm_hour = h;
            queryTime.tm_min = min;

            int balance = log.calculateBalance(tokens[0], queryTime);
            std::cout << balance << "\n";
            continue;
        }

        std::cout << "USAGE:  ‘load’ <file> *or*\n";
        std::cout << "\t\t<node>,'inbound' *or*\n";
        std::cout << "\t\t<node>,’outbound’ *or*\n";
        std::cout << "\t\t<node>,’balance’,dd/mm HH:mm *or*\n";
        std::cout << "\t\t‘print’ *or*\n";
        std::cout << "\t\t‘exit’ *to terminate*\n";
    }
}
