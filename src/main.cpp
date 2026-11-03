#include "implementation1.h"

#include <exception>
#include <iostream>
#include <string>

using namespace std;

//function prototypes
bool insertSchool(implementation1& schools);
bool searchSchool(const implementation1& schools);
bool exitApplication();
bool selectDataFile(const string dataFiles[], size_t dataFileCount,
                    size_t& selectedIndex);
bool loadRecordsFromFile(implementation1& schools, const string& fileName);
bool chooseMenuItem(string& choice);


int main() {
    const string dataFiles[] = {
        "../data/Public_Schools_Subset_10k.dat",
        "../data/Public_Schools_Subset_50k.dat",
        "../data/Public_Schools_Subset_100k.dat"
    };
    const size_t dataFileCount = sizeof(dataFiles) / sizeof(dataFiles[0]);

    size_t selectedIndex;
    if (!selectDataFile(dataFiles, dataFileCount, selectedIndex)) {
        return 0;
    }

    implementation1 schools;
    if (!loadRecordsFromFile(schools, dataFiles[selectedIndex])) {
        return 1;
    }

    string choice;

    while (true) {
        if (!chooseMenuItem(choice)) {
            break;
        }

        if (choice == "1") {
            if (!insertSchool(schools)) {
                break;
            }
        } else if (choice == "2") {
            if (!searchSchool(schools)) {
                break;
            }
        } else if (choice == "3") {
            exitApplication();
            break;
        } else {
            cout << "Invalid option. Enter 1, 2, or 3.\n";
        }
    }

    return 0;
}

bool loadRecordsFromFile(implementation1& schools, const string& fileName) {
    try {
        schools.loadRecordsFromFile(fileName);
    } catch (const exception& error) {
        cerr << "Could not load school records: " << error.what() << '\n';
        return false;
    }

    cout << "Loaded school records from " << fileName.substr(8) << ".\n";
    return true;
}

bool chooseMenuItem(string& choice) {
    cout << "\nSchool Records\n"
         << "1. Insert a school record\n"
         << "2. Search for a school record\n"
         << "3. Exit\n"
         << "Choose an option: ";
    return static_cast<bool>(getline(cin, choice));
}

bool selectDataFile(const string dataFiles[], size_t dataFileCount,
                    size_t& selectedIndex) {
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

        if (choice.size() == 1 && choice[0] >= '1' &&
            choice[0] <= '0' + dataFileCount) {
            selectedIndex = static_cast<size_t>(choice[0] - '1');
            return true;
        }

        cout << "Invalid option. Enter a number from 1 to "
             << dataFileCount << ".\n";
    }
}

bool insertSchool(implementation1& schools) {
    try {
        if (schools.insertSchool(cin)) {
            cout << "\nSchool record inserted.\n";
        }
    } catch (const exception& error) {
        cerr << "\nCould not read school record: " << error.what() << '\n';
        if (!cin) {
            return false;
        }
    }

    return true;
}

bool searchSchool(const implementation1& schools) {
    string schoolID;
    cout << "\nSchool ID: ";
    if (!getline(cin, schoolID)) {
        return false;
    }

    schoolRec record;
    if (!schools.searchByID(schoolID, record)) {
        cout << "No school found with ID " << schoolID << ".\n";
    } else {
        cout << "\nSchool record found\n"
             << "School ID: " << record.schoolID << '\n'
             << "District ID: " << record.districtID << '\n'
             << "School name: " << record.name << '\n'
             << "Street: " << record.street << '\n'
             << "City: " << record.city << '\n'
             << "State: " << record.state << '\n'
             << "ZIP: " << record.ZIP << '\n'
             << "County: " << record.county << '\n'
             << "Locale code: " << record.localeCode << '\n';
    }

    return true;
}

bool exitApplication() {
    cout << "\nGoodbye.\n";
    return false;
}