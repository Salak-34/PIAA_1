#include "chart.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <iomanip>

static std::string formatNumber(double val) {
    std::ostringstream oss;
    if (val >= 1000000)
        oss << std::fixed << std::setprecision(1) << val / 1000000.0 << "M";
    else if (val >= 1000)
        oss << std::fixed << std::setprecision(0) << val / 1000.0 << "k";
    else if (val == (int)val)
        oss << (int)val;
    else
        oss << std::fixed << std::setprecision(1) << val;
    return oss.str();
}

void generateChart(const std::string& filename,
                   const std::string& title,
                   const std::string& xLabel,
                   const std::string& yLabel,
                   const std::vector<ChartSeries>& series) {

    const int width = 800, height = 500;
    const int marginLeft = 80, marginRight = 150;
    const int marginTop = 50, marginBottom = 60;
    const int plotW = width - marginLeft - marginRight;
    const int plotH = height - marginTop - marginBottom;

    double xMin = 1e18, xMax = -1e18;
    double yMin = 0, yMax = -1e18;
    for (auto& s : series) {
        for (double v : s.xValues) { xMin = std::min(xMin, v); xMax = std::max(xMax, v); }
        for (double v : s.yValues) { yMax = std::max(yMax, v); }
    }
    yMax *= 1.1;

    auto mapX = [&](double v) -> double {
        return marginLeft + (v - xMin) / (xMax - xMin) * plotW;
    };
    auto mapY = [&](double v) -> double {
        return marginTop + plotH - (v - yMin) / (yMax - yMin) * plotH;
    };

    std::ofstream out(filename);
    out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width << "\" height=\"" << height << "\" "
        << "style=\"background:white;font-family:Arial,sans-serif\">\n";

    // Tytul
    out << "<text x=\"" << width / 2 << "\" y=\"30\" text-anchor=\"middle\" "
        << "font-size=\"16\" font-weight=\"bold\">" << title << "</text>\n";

    // Siatka i etykiety osi Y
    int yTicks = 5;
    for (int i = 0; i <= yTicks; i++) {
        double val = yMin + (yMax - yMin) * i / yTicks;
        double y = mapY(val);
        out << "<line x1=\"" << marginLeft << "\" y1=\"" << y
            << "\" x2=\"" << marginLeft + plotW << "\" y2=\"" << y
            << "\" stroke=\"#ddd\" stroke-width=\"1\"/>\n";
        out << "<text x=\"" << marginLeft - 10 << "\" y=\"" << y + 4
            << "\" text-anchor=\"end\" font-size=\"11\">" << formatNumber(val) << "</text>\n";
    }

    // Etykiety osi X
    if (!series.empty()) {
        for (size_t i = 0; i < series[0].xValues.size(); i++) {
            double x = mapX(series[0].xValues[i]);
            double y = marginTop + plotH;
            out << "<line x1=\"" << x << "\" y1=\"" << y
                << "\" x2=\"" << x << "\" y2=\"" << y + 6
                << "\" stroke=\"#999\" stroke-width=\"1\"/>\n";
            out << "<text x=\"" << x << "\" y=\"" << y + 20
                << "\" text-anchor=\"middle\" font-size=\"11\">"
                << formatNumber(series[0].xValues[i]) << "</text>\n";
        }
    }

    // Osie
    out << "<line x1=\"" << marginLeft << "\" y1=\"" << marginTop
        << "\" x2=\"" << marginLeft << "\" y2=\"" << marginTop + plotH
        << "\" stroke=\"#333\" stroke-width=\"2\"/>\n";
    out << "<line x1=\"" << marginLeft << "\" y1=\"" << marginTop + plotH
        << "\" x2=\"" << marginLeft + plotW << "\" y2=\"" << marginTop + plotH
        << "\" stroke=\"#333\" stroke-width=\"2\"/>\n";

    // Etykiety osi
    out << "<text x=\"" << width / 2 << "\" y=\"" << height - 10
        << "\" text-anchor=\"middle\" font-size=\"13\">" << xLabel << "</text>\n";
    out << "<text x=\"15\" y=\"" << height / 2
        << "\" text-anchor=\"middle\" font-size=\"13\" "
        << "transform=\"rotate(-90,15," << height / 2 << ")\">" << yLabel << "</text>\n";

    // Serie danych
    for (size_t si = 0; si < series.size(); si++) {
        auto& s = series[si];

        // Linia
        out << "<polyline fill=\"none\" stroke=\"" << s.color
            << "\" stroke-width=\"2.5\" points=\"";
        for (size_t i = 0; i < s.xValues.size(); i++) {
            if (i > 0) out << " ";
            out << mapX(s.xValues[i]) << "," << mapY(s.yValues[i]);
        }
        out << "\"/>\n";

        // Punkty
        for (size_t i = 0; i < s.xValues.size(); i++) {
            out << "<circle cx=\"" << mapX(s.xValues[i]) << "\" cy=\"" << mapY(s.yValues[i])
                << "\" r=\"4\" fill=\"" << s.color << "\"/>\n";
        }

        // Legenda
        double ly = marginTop + 20 + si * 22;
        out << "<line x1=\"" << marginLeft + plotW + 15 << "\" y1=\"" << ly
            << "\" x2=\"" << marginLeft + plotW + 35 << "\" y2=\"" << ly
            << "\" stroke=\"" << s.color << "\" stroke-width=\"2.5\"/>\n";
        out << "<circle cx=\"" << marginLeft + plotW + 25 << "\" cy=\"" << ly
            << "\" r=\"3\" fill=\"" << s.color << "\"/>\n";
        out << "<text x=\"" << marginLeft + plotW + 40 << "\" y=\"" << ly + 4
            << "\" font-size=\"12\">" << s.name << "</text>\n";
    }

    out << "</svg>\n";
    out.close();
}
