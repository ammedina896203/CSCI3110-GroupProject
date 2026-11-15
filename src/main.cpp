#include "implementation1.h"
#include "implementation2.h"
#include "helpers.h"

#include <exception>
#include <iostream>
#include <string>

using namespace std;

//function prototypes
bool exitApplication();
bool selectImplementation(size_t& selectedImplementation);
bool selectDataFile(string& selectedFile);
bool chooseMenuItem(string& choice);

template <typename Implementation>
void runSchoolMenu(Implementation& schools, const string& implementationName);
bool runVectorImplementation(const string& dataFile);
bool runHashMapImplementation(const string& dataFile);

int main() {
    //Select Implementation
    size_t selectedImplementation;
    if (!selectImplementation(selectedImplementation)) {
        return 0;
    }

    //Select data file size
    string selectedFile;
    if (!selectDataFile(selectedFile)) {
        return 0;
    }

    //Run Vector or HashMap
    if (selectedImplementation == 1) {
        if (!runVectorImplementation(selectedFile)) {
            return 1;
        }
    } else {
        if (!runHashMapImplementation(selectedFile)) {
            return 1;
        }
    }

    return 0;
}

bool chooseMenuItem(string& choice) {
    cout << "\nSchool Records\n"
         << "1. Insert a school record\n"
         << "2. Search for a school record\n"
         << "3. Exit\n"
         << "Choose an option: ";
    return static_cast<bool>(getline(cin, choice));
}

bool selectImplementation(size_t& selectedImplementation) {
    string choice;
    while (true) {
        cout << "\nSelect an implementation:\n"
             << "1. Sorted vector\n"
             << "2. Hash map\n"
             << "Choose an option: ";
        if (!getline(cin, choice)) {
            return false;
        }

        if (choice == "1" || choice == "2") {
            selectedImplementation = static_cast<size_t>(choice[0] - '0');
            return true;
        }
        cout << "Invalid option. Enter 1 or 2.\n";
    }
}

bool selectDataFile(string& selectedFile) {
    const string dataFiles[] = {
        "../data/Public_Schools_Subset_10k.dat",
        "../data/Public_Schools_Subset_50k.dat",
        "../data/Public_Schools_Subset_100k.dat"
    };
    const size_t dataFileCount = sizeof(dataFiles) / sizeof(dataFiles[0]);

    string choice;
    while (true) {
        cout << "\nSelect a school data file:\n";
        for (size_t i = 0; i < dataFileCount; ++i) {
            cout << i + 1 << ". " << dataFiles[i].substr(8) << '\n';
        }
        cout << "Choose an option: ";

        if (!getline(cin, choice)) {
            return false;
        }

        if (choice.size() == 1) {
            const int selected = choice[0] - '0';
            if (selected >= 1 && selected <= static_cast<int>(dataFileCount)) {
                selectedFile = dataFiles[selected - 1];
                return true;
            }
        }

        cout << "Invalid option. Enter a number from 1 to "
             << dataFileCount << ".\n";
    }
}

bool exitApplication() {
    cout << "\nGoodbye.\n";
    return false;
}

bool runVectorImplementation(const string& dataFile) {
    implementation1 schools;
    if (!loadRecordsFromFile(schools, dataFile)) {
        return false;
    }

    const vector<schoolRec> newSchools = createNewSchools();
    const vector<string> searchIDs = createSearchIDs(schools.getRecords());
    cout << "\nRunning sorted-vector trials for "
         << dataFile.substr(8) << "...\n";
    const double searchMedian = benchmarkSearch(schools, searchIDs);
    const double insertMedian = benchmarkInsert(schools, newSchools);
    cout << "Median Search Time: " << searchMedian << " ms\n"
         << "Median Insert Time: " << insertMedian << " ms\n";
    runSchoolMenu(schools, "sorted vector");
    return true;
}

bool runHashMapImplementation(const string& dataFile) {
    implementation2 schools;
    if (!loadRecordsFromFile(schools, dataFile)) {
        return false;
    }

    const vector<schoolRec> newSchools = createNewSchools();
    const vector<string> searchIDs = createSearchIDs(schools);
    cout << "\nRunning hash-map trials for "
         << dataFile.substr(8) << "...\n";
    const double searchMedian = benchmarkSearch(schools, searchIDs);
    const double insertMedian = benchmarkInsert(schools, newSchools);
    cout << "Median Search Time: " << searchMedian << " ms\n"
         << "Median Insert Time: " << insertMedian << " ms\n";
    runSchoolMenu(schools, "hash map");
    return true;
}

template <typename Implementation>
void runSchoolMenu(Implementation& schools, const string& implementationName) {
    string choice;
    while (true) {
        if (!chooseMenuItem(choice)) {
            return;
        }

        if (choice == "1") {
            schoolRec record;
            try {
                if (!readUniqueSchoolRecord(schools, record, cin)) {
                    continue;
                }
            } catch (const exception& error) {
                cerr << "\nCould not read school record: " << error.what() << '\n';
                return;
            }
            if (schools.insertSchool(record)) {
                cout << "School record inserted into " << implementationName << ".\n";
            }
        } else if (choice == "2") {
            string schoolID;
            cout << "\nSchool ID: ";
            if (!getline(cin, schoolID)) {
                return;
            }
            schoolRec record;
            if (!schools.searchByID(schoolID, record)) {
                cout << "No school found in " << implementationName
                     << " with ID " << schoolID << ".\n";
            } else {
                printSchoolRecord(record);
            }
        } else if (choice == "3") {
            exitApplication();
            return;
        } else {
            cout << "Invalid option. Enter 1, 2, or 3.\n";
        }
    }
}
