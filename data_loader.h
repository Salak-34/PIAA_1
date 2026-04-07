#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <string>
#include <vector>
#include <unordered_map>
#include "Movie.h"

std::vector<std::pair<std::string, double>> loadRatings(const std::string& path, double& filterTime);
std::unordered_map<std::string, std::string> loadTitles(const std::string& path);
std::vector<Movie> joinData(const std::vector<std::pair<std::string, double>>& ratings,
                            const std::unordered_map<std::string, std::string>& titles);

#endif
