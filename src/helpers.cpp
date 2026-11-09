#include "helpers.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <stdexcept>

void printSchoolRecord(const schoolRec& record) {
    cout << "\nExisting school record:\n"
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

bool confirmSameSchool(istream& input) {
    string response;
    while (true) {
        cout << "\nIs this the same school you intend to insert? (y/n): ";
        if (!getline(input, response)) {
            throw runtime_error("Unable to read duplicate-school confirmation");
        }

        transform(response.begin(), response.end(), response.begin(),
                  [](unsigned char character) {
                      return static_cast<char>(tolower(character));
                  });
        if (response == "y" || response == "yes") {
            return true;
        }
        if (response == "n" || response == "no") {
            return false;
        }
        cout << "Please answer yes or no.\n";
    }
}

string readNonEmptyField(istream& input, const string& label) {
    string value;
    while (true) {
        cout << label << ": ";
        if (!getline(input, value)) {
            throw runtime_error("Unable to read school record field: " + label);
        }

        const bool containsNonWhitespace = any_of(
            value.begin(), value.end(),
            [](unsigned char character) { return !isspace(character); });
        if (containsNonWhitespace) {
            return value;
        }

        cout << label << " cannot be empty. Please try again.\n";
    }
}

schoolRec readSchoolRecord(istream& input) {
    schoolRec record;
    record.schoolID = readNonEmptyField(input, "School ID");
    record.districtID = readNonEmptyField(input, "District ID");
    record.name = readNonEmptyField(input, "School name");
    record.street = readNonEmptyField(input, "Street");
    record.city = readNonEmptyField(input, "City");
    record.state = readNonEmptyField(input, "State");
    record.ZIP = readNonEmptyField(input, "ZIP");
    record.county = readNonEmptyField(input, "County");
    record.localeCode = readNonEmptyField(input, "Locale code");
    return record;
}

bool isDuplicateSchool(const vector<schoolRec>& records, const schoolRec& record,
                       istream& input) {
    for (const schoolRec& school : records) {
        if (school.schoolID == record.schoolID) {
            cout << "\nA school with ID " << record.schoolID
                 << " already exists. Record was not added.\n";
            printSchoolRecord(school);
            return true;
        }
    }

    bool matchingName = false;
    bool matchingStreet = false;
    for (const schoolRec& school : records) {
        const bool nameMatches = school.name == record.name;
        const bool streetMatches = school.street == record.street;
        if (!nameMatches && !streetMatches) {
            continue;
        }

        string matchingFields;
        if (nameMatches && streetMatches) {
            matchingFields = "school name and street address";
        } else if (nameMatches) {
            matchingFields = "school name";
        } else {
            matchingFields = "street address";
        }

        cout << "\nA school with a matching " << matchingFields
             << " already exists.\n";
        printSchoolRecord(school);
        if (confirmSameSchool(input)) {
            cout << "Record was not added because it matches an existing school.\n";
            return true;
        }

        matchingName = matchingName || nameMatches;
        matchingStreet = matchingStreet || streetMatches;
    }

    if (matchingName || matchingStreet) {
        cout << "\nCannot insert this school record because the "
             << (matchingName && matchingStreet
                     ? "school name and street address"
                     : matchingName ? "school name" : "street address")
             << " is already associated with an existing school record.\n";
        return true;
    }

    return false;
}
