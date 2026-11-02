#include "implementation1.h"

#include <exception>
#include <iostream>
#include <string>

using namespace std;

//function prototypes
bool insertSchool(implementation1& schools);
bool searchSchool(const implementation1& schools);
bool exitApplication();


int main() {
    implementation1 schools;
    string choice;

    while (true) {
        cout << "\nSchool Records\n"
             << "1. Insert a school record\n"
             << "2. Search for a school record\n"
             << "3. Exit\n"
             << "Choose an option: ";

        if (!getline(cin, choice)) {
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


bool insertSchool(implementation1& schools) {
    try {
        schools.insertSchool(cin);
        cout << "\nSchool record inserted.\n";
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
        cout << "\nSchool record found:\n"
             << "School ID: " << record.schoolID << '\n'
             << "School name: " << record.name << '\n'
             << "District ID: " << record.districtID << '\n'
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