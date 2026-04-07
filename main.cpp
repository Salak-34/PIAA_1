#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>

#include "Movie.h"
#include "sorting.h"
#include "data_loader.h"

int main() {
    std::string ratingsPath = "title.ratings.tsv/title.ratings.tsv";
    std::string basicsPath = "title.basics.tsv/title.basics.tsv";

    std::cout << "=== Projekt PIAA: Analiza efektywnosci algorytmow sortowania ===" << std::endl;

    double filterTime = 0;
    auto ratings = loadRatings(ratingsPath, filterTime);
    std::cout << "Czas filtrowania: " << std::fixed << std::setprecision(2)
              << filterTime << " ms" << std::endl;

    auto titles = loadTitles(basicsPath);
    std::cout << "Wczytano " << titles.size() << " tytulow" << std::endl;

    auto allMovies = joinData(ratings, titles);
    std::cout << "Polaczono " << allMovies.size() << " rekordow" << std::endl;

    size_t n = std::min((size_t)10000, allMovies.size());
    std::vector<Movie> subset(allMovies.begin(), allMovies.begin() + n);

    std::cout << "\n--- HeapSort (n = " << n << ") ---" << std::endl;
    auto start = std::chrono::high_resolution_clock::now();
    heapSort(subset);
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "Czas: " << std::fixed << std::setprecision(2) << ms << " ms" << std::endl;

    // TODO: dodac reszte

    std::cout << "\n=== Koniec ===" << std::endl;
    return 0;
}
