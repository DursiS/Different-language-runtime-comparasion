#define TIMING_H
#ifdef TIMING_H

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>

std::vector<double> parse_data(int points, const std::string& path) {
    std::ifstream file(path);  
    std::vector<double> prices;
    std::string line;

    std::getline(file, line);  // skip header
    for (int i = 0; (i < points) && std::getline(file, line); i++) {
        std::stringstream ss(line);
        std::string field;
        std::getline(ss, field, ',');
        std::getline(ss, field, ',');

        std::getline(ss, field, ',');
        double high = std::stod(field);
        
        std::getline(ss, field, ',');
        double low  = std::stod(field);

        double mid = (high + low) / 2.0;
        prices.push_back(mid);
    }
    return prices;                 
}                                     

/*
Return the mean of floats in the array of size <n>.
*/
double get_mean(int points, std::vector<double> prices) {
    if (prices.empty()) { return 0.0; }

    int sum = 0;
    for (double price : prices) { sum += price; }
    return sum / ((double) points);
}

/*
Compute the mean of a .csv file of SPY pricing data and print the result.
*/
void run(int points, const std::string& path) {
    std::vector<double> prices = parse_data(points, path);
    double mean = get_mean(points, prices);
    std::cout << "Mean: " << mean << "\n";
}

#endif