#include "data_loader.h"
#include <fstream>
#include <iostream>
#include <chrono>

std::vector<std::pair<std::string, double>> loadRatings(const std::string& path, double& filterTime) {
    std::vector<std::pair<std::string, double>> result;
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Nie mozna otworzyc pliku: " << path << std::endl;
        return result;
    }

    std::string line;
    std::getline(file, line);

    auto start = std::chrono::high_resolution_clock::now();

    int total = 0, filtered = 0;
    while (std::getline(file, line)) {
        total++;
        size_t tab1 = line.find('\t');
        size_t tab2 = line.find('\t', tab1 + 1);

        if (tab1 == std::string::npos || tab2 == std::string::npos) {
            filtered++;
            continue;
        }

        std::string tconst = line.substr(0, tab1);
        std::string ratingStr = line.substr(tab1 + 1, tab2 - tab1 - 1);

        if (ratingStr.empty() || ratingStr == "\\N") {
            filtered++;
            continue;
        }

        try {
            double rating = std::stod(ratingStr);
            result.emplace_back(tconst, rating);
        } catch (...) {
            filtered++;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    filterTime = std::chrono::duration<double, std::milli>(end - start).count();

    std::cout << "Ratings: wczytano " << total << " wierszy, odfiltrowano " << filtered
              << " pustych/blednych, pozostalo " << result.size() << std::endl;

    return result;
}

std::unordered_map<std::string, std::string> loadTitles(const std::string& path) {
    std::unordered_map<std::string, std::string> titles;
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Nie mozna otworzyc pliku: " << path << std::endl;
        return titles;
    }

    std::string line;
    std::getline(file, line); // naglowek

    while (std::getline(file, line)) {
        size_t tab1 = line.find('\t');
        size_t tab2 = line.find('\t', tab1 + 1);
        size_t tab3 = line.find('\t', tab2 + 1);

        if (tab1 == std::string::npos || tab2 == std::string::npos || tab3 == std::string::npos)
            continue;

        std::string tconst = line.substr(0, tab1);
        std::string title = line.substr(tab2 + 1, tab3 - tab2 - 1);

        titles[tconst] = title;
    }

    return titles;
}

std::vector<Movie> joinData(const std::vector<std::pair<std::string, double>>& ratings,
                            const std::unordered_map<std::string, std::string>& titles) {
    std::vector<Movie> movies;
    movies.reserve(ratings.size());

    for (const auto& r : ratings) {
        auto it = titles.find(r.first);
        std::string title = (it != titles.end()) ? it->second : "Unknown";
        movies.push_back({r.first, title, r.second});
    }
    return movies;
}
