#include "implementation1.h"

#include <algorithm>
#include <chrono>
#include <exception>
#include <iostream>
#include <string>
#include <ctime>

using namespace std;

//function prototypes
bool insertSchool(implementation1& schools);
bool searchSchool(const implementation1& schools);
bool exitApplication();
bool selectDataFile(const string dataFiles[], size_t dataFileCount,
                    size_t& selectedIndex);
bool loadRecordsFromFile(implementation1& schools, const string& fileName);
bool chooseMenuItem(string& choice);
double benchmarkSearch(implementation1& schools, const vector<string>& searchIDs);
double benchmarkInsert(implementation1& schools, const vector<schoolRec>& newSchools);
void createSearchIDs(implementation1& schools, vector<string>& searchIDs);
void createNewSchools(vector<schoolRec>& newSchools);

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

    vector<string> searchIDs;
    createSearchIDs(schools, searchIDs);
    vector<schoolRec> newSchools;
    createNewSchools(newSchools);

    char continuing;
    cout << "Continue? (Y/N)";
    cin >> continuing;
    if(continuing == 'N'){
        return 1;
    }

    double searchMedian = benchmarkSearch(schools, searchIDs);
    double insertMedian = benchmarkInsert(schools, newSchools);
    
    cout << "Median Search Time: " << searchMedian << " ms\n";
    cout << "Median Insert Time: " << insertMedian << " ms\n";

    cout << "Continue? (Y/N)";
    cin >> continuing;
    if(continuing == 'N'){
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

void createSearchIDs(implementation1& schools, vector<string>& searchIDs){
    srand(static_cast<unsigned int>(time(nullptr)));

    const vector<schoolRec>& records = schools.getRecords();

    for (int i = 0; i < 10000; ++i) {
        const int index = rand() % static_cast<int>(records.size());
        searchIDs.push_back(records[index].schoolID);
    }
}

void createNewSchools(vector<schoolRec>& newSchools) {
    for (int i = 0; i < 1000; ++i) {
        schoolRec school;
        school.schoolID = "TEST" + to_string(i);
        school.name = "Test School" + to_string(i);
        newSchools.push_back(school);
    }
}

double benchmarkSearch(implementation1& schools, const vector<string>& searchIDs){
    vector<double> times;
    for(int trial{}; trial < 5; trial++){
        schoolRec result;
        auto start = chrono::high_resolution_clock::now();

        for(const string& id : searchIDs){
            schools.searchByID(id, result);
        }
        
        auto end =  chrono::high_resolution_clock::now();

        double elapsed = chrono::duration<double, milli>(end - start).count();

        times.push_back(elapsed);

        cout << "Search Trial "
             << trial + 1 
             << ": "
             << elapsed
             << "ms\n";
    }

    sort(times.begin(), times.end());

    return times[2];
}

double benchmarkInsert(implementation1& schools, const vector<schoolRec>& newSchools){
    vector<double> times;
    for (int trials = 0; trials < 5; ++trials) {
        implementation1 temp = schools;

        auto start = chrono::high_resolution_clock::now();

        for (const schoolRec& school : newSchools) {
            temp.insertSchool(school);
        }

        auto end = chrono::high_resolution_clock::now();

        double elapsed = chrono::duration<double, milli>(end - start).count();

        times.push_back(elapsed);

        cout << "Insert Trial "
             << trials + 1
             << ": "
             << elapsed
             << "ms\n";
    }

    sort(times.begin(), times.end());
    return times[2];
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

        if (choice.size() == 1) {
            const int selected = choice[0] - '0';
            if (selected >= 1 && selected <= static_cast<int>(dataFileCount)) {
                selectedIndex = static_cast<size_t>(selected - 1);
                return true;
            }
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