#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include "ContainerGraph.h"
#include "TimeGraph.h"
#include "Loader.h"
#include "ShippingLog.h"
#include "commandLoop.h"

int main(int argc, char *argv[]) {
    // Create main data structures
    ContainerGraph containersGraph;
    TimeGraph timesGraph;
    ShippingLog log;

    std::ostream *outputStream = nullptr;
    std::ofstream outFile;
    std::vector<std::string> inputFiles;
    std::string outputFileName = "EG_output.dat";

    // No arguments provided
    if (argc == 1) {
        std::cerr << "[args] No command line arguments provided.\n";
        return 1;
    }
    // Flatten argv to a vector of tokens
    std::vector<std::string> argTokens;
    for (int i = 1; i < argc; ++i) {
        argTokens.emplace_back(argv[i]);
    }

    // Parse arguments: -i <files...> and -o <outputFile>
    for (size_t i = 0; i < argTokens.size(); ++i) {
        const std::string &arg = argTokens[i];
        // Input files list
        if (arg == "-i") {
            ++i;
            while (i < argTokens.size() && argTokens[i][0] != '-') {
                inputFiles.push_back(argTokens[i]);
                ++i;
            }
            --i;
            // Output file name
        } else if (arg == "-o") {
            if (i + 1 < argTokens.size()) {
                outputFileName = argTokens[++i];
            } else {
                std::cerr << "[output] Missing output file name after -o\n";
                return 1;
            }
        }
    }

    if (inputFiles.empty()) {
        std::cerr << "[input] No input files provided.\n";
        return 1;
    }

    outFile.open(outputFileName);
    if (!outFile.is_open()) {
        std::cerr << "[output] Failed to open output file: " << outputFileName << "\n";
        return 1;
    }
    outputStream = &outFile;

    // Load all input files
    for (const auto& file : inputFiles) {
        bool success = Loader::loadFile(file, containersGraph, timesGraph, log, std::cerr);
        // If only one file and failed — exit immediately
        if (!success && inputFiles.size() == 1) {
            return 1;
        }
    }
    // Enter the interactive command loop
    commandLoop(containersGraph, timesGraph, log, *outputStream);

    outFile.close();
    return 0;
}
