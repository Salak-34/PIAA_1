#ifndef CHART_H
#define CHART_H

#include <string>
#include <vector>

struct ChartSeries {
    std::string name;
    std::string color;
    std::vector<double> xValues;
    std::vector<double> yValues;
};

void generateChart(const std::string& filename,
                   const std::string& title,
                   const std::string& xLabel,
                   const std::string& yLabel,
                   const std::vector<ChartSeries>& series);

#endif
