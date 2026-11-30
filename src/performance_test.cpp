#include <iostream>
#include <vector>
#include <algorithm>
#include "PerformanceMonitor.h"

using namespace std;

int main() {
    PerformanceMonitor monitor;

    vector<int> smallData(1000);
    vector<int> mediumData(10000);
    vector<int> largeData(100000);

    for (int i = 0; i < 1000; i++)
        smallData[i] = i;

    for (int i = 0; i < 10000; i++)
        mediumData[i] = i;

    for (int i = 0; i < 100000; i++)
        largeData[i] = i;

    cout << "--- Performance Benchmarks ---" << endl;

    monitor.measure("Small Dataset Search", 1000, [&]() {
        auto it = find(smallData.begin(), smallData.end(), 999);
        (void)it;
    });

    monitor.measure("Medium Dataset Search", 10000, [&]() {
        auto it = find(mediumData.begin(), mediumData.end(), 9999);
        (void)it;
    });

    monitor.measure("Large Dataset Search", 100000, [&]() {
        auto it = find(largeData.begin(), largeData.end(), 99999);
        (void)it;
    });

    monitor.measure("Large Dataset Sorting", 100000, [&]() {
        sort(largeData.begin(), largeData.end(), greater<int>());
    });

    cout << "\n--- Benchmark Summary ---" << endl;

    monitor.displayResults();

    cout << "\n--- Saving Results ---" << endl;

    monitor.saveResults();

    cout << "\nTotal benchmarks recorded: "
         << monitor.getResultCount() << endl;

    return 0;
}
