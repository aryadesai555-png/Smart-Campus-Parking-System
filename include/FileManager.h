
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>

using namespace std;

class FileManager {
private:
    string dataFolder;

public:
    // Constructor
    FileManager()
        : dataFolder("data") {
        filesystem::create_directories(dataFolder);
    }

    // Save records to a file
    bool saveRecords(const string& filename,
                     const vector<string>& records) const {
        string path = dataFolder + "/" + filename;

        ofstream outputFile(path);

        if (!outputFile.is_open()) {
            cerr << "Error: Could not open file for saving: "
                 << path << endl;
            return false;
        }

        for (const string& record : records) {
            outputFile << record << '\n';
        }

        outputFile.close();

        if (outputFile.fail()) {
            cerr << "Error: Failed while writing to file."
                 << endl;
            return false;
        }

        cout << "Data saved successfully to " << path << endl;
        return true;
    }

    // Load records from a file
    bool loadRecords(const string& filename,
                     vector<string>& records) const {
        string path = dataFolder + "/" + filename;

        ifstream inputFile(path);

        if (!inputFile.is_open()) {
            cerr << "Error: Could not open file for loading: "
                 << path << endl;
            return false;
        }

        records.clear();

        string line;

        while (getline(inputFile, line)) {
            if (!line.empty()) {
                records.push_back(line);
            }
        }

        inputFile.close();

        cout << records.size()
             << " records loaded from " << path << endl;

        return true;
    }

    // Check whether a file exists
    bool fileExists(const string& filename) const {
        string path = dataFolder + "/" + filename;
        return filesystem::exists(path);
    }

    // Create a backup of an existing file
    bool backupFile(const string& filename) const {
        string source = dataFolder + "/" + filename;
        string backup = source + ".bak";

        if (!filesystem::exists(source)) {
            cerr << "Error: Original file does not exist."
                 << endl;
            return false;
        }

        try {
            filesystem::copy_file(
                source,
                backup,
                filesystem::copy_options::overwrite_existing
            );

            cout << "Backup created: " << backup << endl;
            return true;
        }
        catch (const filesystem::filesystem_error& error) {
            cerr << "Backup error: " << error.what() << endl;
            return false;
        }
    }

    // Display file status
    void displayFileStatus(const string& filename) const {
        string path = dataFolder + "/" + filename;

        if (filesystem::exists(path)) {
            cout << filename << ": Available" << endl;
        } else {
            cout << filename << ": Not found" << endl;
        }
    }
};

#endif


