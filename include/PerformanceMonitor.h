
#ifndef PERFORMANCEMONITOR_H
#define PERFORMANCEMONITOR_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>
#include <ctime>

using namespace std;

class PerformanceMonitor {
private:
    struct BenchmarkResult {
        string operation;
        int dataSize;
        double elapsedMilliseconds;
        string timestamp;
    };

    vector<BenchmarkResult> results;

    // Generate current date and time
    string getCurrentTimestamp() const {
        auto now = chrono::system_clock::now();
        time_t currentTime = chrono::system_clock::to_time_t(now);

        string timestamp = ctime(&currentTime);

        if (!timestamp.empty() && timestamp.back() == '\n') {
            timestamp.pop_back();
        }

        return timestamp;
    }

public:
    // Measure the execution time of an operation
    template <typename Function>
    double measure(const string& operation,
                   int dataSize,
                   Function task) {

        auto start = chrono::high_resolution_clock::now();

        task();

        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double, milli> duration = end - start;

        double elapsed = duration.count();

        BenchmarkResult result;
        result.operation = operation;
        result.dataSize = dataSize;
        result.elapsedMilliseconds = elapsed;
        result.timestamp = getCurrentTimestamp();

        results.push_back(result);

        cout << operation << " completed in "
             << fixed << setprecision(4)
             << elapsed << " ms." << endl;

        return elapsed;
    }

    // Display all benchmark results
    void displayResults() const {
        cout << "\n========== PERFORMANCE REPORT =========="
             << endl;

        if (results.empty()) {
            cout << "No benchmark results available." << endl;
            return;
        }

        for (const BenchmarkResult& result : results) {
            cout << "\nOperation: " << result.operation << endl;
            cout << "Dataset Size: " << result.dataSize << endl;

            cout << "Execution Time: "
                 << fixed << setprecision(4)
                 << result.elapsedMilliseconds << " ms" << endl;

            cout << "Timestamp: " << result.timestamp << endl;
        }
    }

    // Save benchmark results to a CSV file
    bool saveResults(const string& filename =
                     "data/performance.csv") const {

        ofstream outputFile(filename);

        if (!outputFile.is_open()) {
            cerr << "Error: Could not save performance results."
                 << endl;
            return false;
        }

        outputFile
            << "Operation,Dataset Size,Execution Time (ms),Timestamp\n";

        for (const BenchmarkResult& result : results) {
            outputFile << result.operation << ","
                       << result.dataSize << ","
                       << result.elapsedMilliseconds << ","
                       << "\"" << result.timestamp << "\"\n";
        }

        outputFile.close();

        cout << "Performance results saved to "
             << filename << endl;

        return true;
    }

    // Get number of recorded benchmarks
    int getResultCount() const {
        return static_cast<int>(results.size());
    }

    // Clear benchmark history
    void clearResults() {
        results.clear();
    }
};

#endif

