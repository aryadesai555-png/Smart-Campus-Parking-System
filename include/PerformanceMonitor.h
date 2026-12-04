
/*
Name : Arya Desai

Subject : Data Structures with Data Science II

Semester : Fall 2026

Description :
This project implements a Smart Campus Parking and Permit Management
System using C++. It manages vehicles, parking permits, parking lots,
parking spaces, violations, and waitlists. It also demonstrates
object-oriented programming, inheritance, polymorphism, templates,
and data structures.

References:
1. ChatGPT - Assistance with debugging
2. Stack Overflow - Troubleshooting references
3. Course Lecture Notes - Concepts and implementation guidance
   covered during lectures.
*/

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
public:
    // Benchmark result structure
    struct BenchmarkResult {
    private:
        string operation;
        int dataSize;
        double elapsedMilliseconds;
        string timestamp;

    public:
        // Default constructor
        BenchmarkResult()
            : operation(""), dataSize(0),
              elapsedMilliseconds(0.0), timestamp("") {}

        // Getters
        string getOperation() const {
            return this->operation;
        }

        int getDataSize() const {
            return this->dataSize;
        }

        double getElapsedMilliseconds() const {
            return this->elapsedMilliseconds;
        }

        string getTimestamp() const {
            return this->timestamp;
        }

        // Setters
        void setOperation(const string& op) {
            this->operation = op;
        }

        void setDataSize(int size) {
            if (size >= 0) {
                this->dataSize = size;
            }
        }

        void setElapsedMilliseconds(double elapsed) {
            if (elapsed >= 0.0) {
                this->elapsedMilliseconds = elapsed;
            }
        }

        void setTimestamp(const string& time) {
            this->timestamp = time;
        }
    };

private:
    vector<BenchmarkResult> results;

    // Generate current date and time
    string getCurrentTimestamp() const {
        auto now = chrono::system_clock::now();

        time_t currentTime =
            chrono::system_clock::to_time_t(now);

        string timestamp = ctime(&currentTime);

        if (!timestamp.empty() && timestamp.back() == '\n') {
            timestamp.pop_back();
        }

        return timestamp;
    }

public:
    // Get results
    const vector<BenchmarkResult>& getResults() const {
        return this->results;
    }

    // Set results
    void setResults(const vector<BenchmarkResult>& newResults) {
        this->results = newResults;
    }

    // Measure execution time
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
        result.setOperation(operation);
        result.setDataSize(dataSize);
        result.setElapsedMilliseconds(elapsed);
        result.setTimestamp(this->getCurrentTimestamp());

        this->results.push_back(result);

        cout << operation << " completed in "
             << fixed << setprecision(4)
             << elapsed << " ms." << endl;

        return elapsed;
    }

    // Display all benchmark results
    void displayResults() const {
        cout << "\n========== PERFORMANCE REPORT =========="
             << endl;

        if (this->results.empty()) {
            cout << "No benchmark results available." << endl;
            return;
        }

        for (const BenchmarkResult& result : this->results) {
            cout << "\nOperation: "
                 << result.getOperation() << endl;

            cout << "Dataset Size: "
                 << result.getDataSize() << endl;

            cout << "Execution Time: "
                 << fixed << setprecision(4)
                 << result.getElapsedMilliseconds()
                 << " ms" << endl;

            cout << "Timestamp: "
                 << result.getTimestamp() << endl;
        }
    }

    // Save benchmark results to CSV
    bool saveResults(
        const string& filename = "data/performance.csv"
    ) const {
        ofstream outputFile(filename);

        if (!outputFile.is_open()) {
            cerr << "Error: Could not save performance results."
                 << endl;
            return false;
        }

        outputFile
            << "Operation,Dataset Size,Execution Time (ms),Timestamp\n";

        for (const BenchmarkResult& result : this->results) {
            outputFile
                << result.getOperation() << ","
                << result.getDataSize() << ","
                << result.getElapsedMilliseconds() << ","
                << "\"" << result.getTimestamp() << "\"\n";
        }

        outputFile.close();

        cout << "Performance results saved to "
             << filename << endl;

        return true;
    }

    // Get number of recorded benchmarks
    int getResultCount() const {
        return static_cast<int>(this->results.size());
    }

    // Clear benchmark history
    void clearResults() {
        this->results.clear();
    }
};

#endif

