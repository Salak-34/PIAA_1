#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <functional>
#include <cmath>

#include "Movie.h"
#include "sorting.h"
#include "data_loader.h"
#include "avl.h"
#include "chart.h"

struct SortResult {
    std::string algorithm;
    size_t n;
    double timeMs;
    double mean;
    double median;
};

static double computeMean(const std::vector<Movie>& arr) {
    double sum = 0;
    for (const auto& m : arr) sum += m.rating;
    return arr.empty() ? 0 : sum / arr.size();
}

static double computeMedian(const std::vector<Movie>& arr) {
    if (arr.empty()) return 0;
    size_t n = arr.size();
    if (n % 2 == 1)
        return arr[n / 2].rating;
    else
        return (arr[n / 2 - 1].rating + arr[n / 2].rating) / 2.0;
}

static SortResult runSort(const std::string& name, std::function<void(std::vector<Movie>&)> sortFn,
                           const std::vector<Movie>& source, size_t n) {
    std::vector<Movie> data(source.begin(), source.begin() + std::min(n, source.size()));

    auto start = std::chrono::high_resolution_clock::now();
    sortFn(data);
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();

    double mean = computeMean(data);
    double median = computeMedian(data);

    return {name, data.size(), ms, mean, median};
}

int main() {
    std::string ratingsPath = "title.ratings.tsv/title.ratings.tsv";
    std::string basicsPath = "title.basics.tsv/title.basics.tsv";

    std::cout << "=== Projekt PIAA: Analiza efektywnosci algorytmow sortowania ===" << std::endl;
    std::cout << "Algorytmy (ocena 5): mergeSort, quickSort, introSort\n" << std::endl;

    double filterTime = 0;
    auto ratings = loadRatings(ratingsPath, filterTime);
    std::cout << "Czas filtrowania: " << std::fixed << std::setprecision(2)
              << filterTime << " ms" << std::endl;

    auto titles = loadTitles(basicsPath);
    std::cout << "Wczytano " << titles.size() << " tytulow" << std::endl;

    auto allMovies = joinData(ratings, titles);
    std::cout << "Polaczono " << allMovies.size() << " rekordow\n" << std::endl;

    std::vector<size_t> sizes = {10000, 100000, 500000, 1000000, allMovies.size()};

    struct AlgoDef {
        std::string name;
        std::function<void(std::vector<Movie>&)> fn;
    };

    std::vector<AlgoDef> algorithms = {
        {"MergeSort",  mergeSort},
        {"QuickSort",  quickSort},
        {"IntroSort",  introSort}
    };

    std::vector<SortResult> results;

    for (size_t n : sizes) {
        if (n > allMovies.size()) continue;
        std::cout << "========== n = " << n << " ==========" << std::endl;
        for (auto& algo : algorithms) {
            auto res = runSort(algo.name, algo.fn, allMovies, n);
            results.push_back(res);
            std::cout << algo.name << ": " << std::fixed << std::setprecision(2)
                      << res.timeMs << " ms | srednia = " << std::setprecision(4)
                      << res.mean << " | mediana = " << res.median << std::endl;
        }
        std::cout << std::endl;
    }

    std::cout << "\n=================== TABELA ZBIORCZA ===================\n";
    std::cout << std::left << std::setw(14) << "Algorytm"
              << std::right << std::setw(12) << "n"
              << std::setw(14) << "Czas [ms]"
              << std::setw(12) << "Srednia"
              << std::setw(12) << "Mediana" << std::endl;
    std::cout << std::string(64, '-') << std::endl;

    for (const auto& r : results) {
        std::cout << std::left << std::setw(14) << r.algorithm
                  << std::right << std::setw(12) << r.n
                  << std::setw(14) << std::fixed << std::setprecision(2) << r.timeMs
                  << std::setw(12) << std::setprecision(4) << r.mean
                  << std::setw(12) << r.median << std::endl;
    }
    std::cout << "========================================================\n" << std::endl;

    {
        std::vector<double> xVals;
        for (size_t n : sizes) {
            if (n <= allMovies.size()) xVals.push_back((double)n);
        }

        auto getTimesFor = [&](const std::string& algoName) -> std::vector<double> {
            std::vector<double> times;
            for (auto& r : results) {
                if (r.algorithm == algoName) times.push_back(r.timeMs);
            }
            return times;
        };

        generateChart("wykres_czas.svg",
            "Czas sortowania vs rozmiar danych",
            "Rozmiar zbioru (n)", "Czas [ms]",
            {
                {"MergeSort", "#e74c3c", xVals, getTimesFor("MergeSort")},
                {"QuickSort", "#2ecc71", xVals, getTimesFor("QuickSort")},
                {"IntroSort", "#3498db", xVals, getTimesFor("IntroSort")}
            });
        std::cout << "Wygenerowano wykres: wykres_czas.svg" << std::endl;

        auto normalize = [](const std::vector<double>& x, const std::vector<double>& y) {
            std::vector<double> norm;
            for (size_t i = 0; i < x.size(); i++) {
                double nlogn = x[i] * std::log2(x[i]);
                norm.push_back(y[i] / nlogn * 1e6);
            }
            return norm;
        };

        generateChart("wykres_nlogn.svg",
            "Czas / (n * log2(n)) - weryfikacja zlozonosci O(n log n)",
            "Rozmiar zbioru (n)", "T(n) / (n log n) [us]",
            {
                {"MergeSort", "#e74c3c", xVals, normalize(xVals, getTimesFor("MergeSort"))},
                {"QuickSort", "#2ecc71", xVals, normalize(xVals, getTimesFor("QuickSort"))},
                {"IntroSort", "#3498db", xVals, normalize(xVals, getTimesFor("IntroSort"))}
            });
        std::cout << "Wygenerowano wykres: wykres_nlogn.svg" << std::endl;
    }

    std::cout << "Sortowanie pelnego zbioru (introSort) do zapisu AVL..." << std::endl;
    std::vector<Movie> toSave(allMovies.begin(), allMovies.end());
    introSort(toSave);
    saveWithAVL(toSave, "sorted_output.tsv");

    std::cout << "\n=== Koniec ===" << std::endl;
    return 0;
}
