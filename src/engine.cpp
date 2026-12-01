#include <engine.hpp>
#include <iostream>
#include <filesystem>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>

namespace fs = std::filesystem;

Engine::Engine() {
    loadSpecsFromCSV();  
}

void Engine::loadSpecsFromCSV() {
    fs::path data_dir;
    if (fs::exists("data") && fs::is_directory("data")) {
        data_dir = "data";
    } else if (fs::exists("../data") && fs::is_directory("../data")) {
        data_dir = "../data";
    } else {
        std::cerr << "Error: Could not find 'data/' directory. Keeping default specs.\n";
        return;
    }


    std::vector<fs::path> csv_files;
    for (const auto& entry : fs::directory_iterator(data_dir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".csv") {
            csv_files.push_back(entry.path());
        }
    }

    if (csv_files.empty()) {
        std::cout << "No .csv files found. Keeping default specs (" << specs.name << ").\n";
        return;
    }

    std::sort(csv_files.begin(), csv_files.end());

    std::cout << "Available Engine CSV files:\n";
    for (size_t i = 0; i < csv_files.size(); ++i) {
        std::cout << "  [" << (i + 1) << "] " << csv_files[i].filename().string() << '\n';
    }

    size_t choice = 0;
    while (true) {
        std::cout << "\nSelect engine file (1-" << csv_files.size() << "): ";
        if (std::cin >> choice && choice >= 1 && choice <= csv_files.size()) {
            break;
        }
        std::cout << "Invalid input. Please try again.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    fs::path selected_file = csv_files[choice - 1];
    std::ifstream file(selected_file);
    if (!file.is_open()) {
        std::cerr << "Error: Failed to open " << selected_file << ". Keeping default specs.\n";
        return;
    }

    std::string line;
    if (!std::getline(file, line)) return;

    if (std::getline(file, line) && !line.empty()) {
        std::stringstream ss(line);
        std::string cell;

        try {
            if (std::getline(ss, cell, ',')) specs.name = cell;
            if (std::getline(ss, cell, ',')) specs.power = std::stoi(cell);
            if (std::getline(ss, cell, ',')) specs.efficiency = static_cast<uint8_t>(std::stoi(cell));
            if (std::getline(ss, cell, ',')) specs.weight = std::stoi(cell);
            if (std::getline(ss, cell, ',')) specs.fuelConsumption = std::stoi(cell);
            if (std::getline(ss, cell, ',')) specs.waterConsumption = std::stoi(cell);

            std::cout << "Loaded engine: " << specs.name << " (" << specs.power << " W)\n";
        } catch (const std::exception& e) {
            std::cerr << "Error parsing CSV values: " << e.what() << "\n";
        }
    }

    for (int i = 0; i < 10; ++i) {
        std::cout << (i % 2 == 0 ? "." : " ") << "\b" << std::flush;
        
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
    }
    std::cout << "\033[2J\033[H" << std::flush;
}
