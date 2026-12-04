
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
        filesystem::create_directories(this->dataFolder);
    }

    // Getter
    string getDataFolder() const {
        return this->dataFolder;
    }

    // Setter
    bool setDataFolder(const string& folder) {
        if (folder.empty()) {
            cerr << "Error: Data folder cannot be empty." << endl;
            return false;
        }

        try {
            filesystem::create_directories(folder);
            this->dataFolder = folder;
            return true;
        }
        catch (const filesystem::filesystem_error& error) {
            cerr << "Error creating data folder: "
                 << error.what() << endl;
            return false;
        }
    }

    // Save records to a file
    bool saveRecords(const string& filename,
                     const vector<string>& records) const {
        string path = this->dataFolder + "/" + filename;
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
        string path = this->dataFolder + "/" + filename;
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
        string path = this->dataFolder + "/" + filename;
        return filesystem::exists(path);
    }

    // Create a backup of an existing file
    bool backupFile(const string& filename) const {
        string source = this->dataFolder + "/" + filename;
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
        string path = this->dataFolder + "/" + filename;

        if (filesystem::exists(path)) {
            cout << filename << ": Available" << endl;
        }
        else {
            cout << filename << ": Not found" << endl;
        }
    }
};

#endif

