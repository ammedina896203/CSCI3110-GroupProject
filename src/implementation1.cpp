#include "implementation1.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>

schoolRec implementation1::buildSchoolRecord(istream& input) const {
    schoolRec record;
    const bool terminalInput = &input == &cin;

    const auto readField = [&input, terminalInput](const string& label, string& value) {
        if (terminalInput) {
            cout << label << ": ";
        }
        if (!getline(input, value)) {
            throw runtime_error("Unable to read school record field: " + label);
        }
    };

    readField("School ID", record.schoolID);
    readField("School name", record.name);
    readField("District ID", record.districtID);
    readField("Street", record.street);
    readField("City", record.city);
    readField("State", record.state);
    readField("ZIP", record.ZIP);
    readField("County", record.county);
    readField("Locale code", record.localeCode);

    return record;
}

void implementation1::loadRecordsFromFile(const string& fileName) {
    ifstream input(fileName);
    if (!input) {
        throw runtime_error("Unable to open school records file: " + fileName);
    }

    vector<schoolRec> loadedRecords;
    while (input.peek() != char_traits<char>::eof()) {
        loadedRecords.push_back(buildSchoolRecord(input));
    }

    if (input.bad()) {
        throw runtime_error("Error while reading school records file: " + fileName);
    }

    sort(loadedRecords.begin(), loadedRecords.end(),
         [](const schoolRec& a, const schoolRec& b) {
             return a.schoolID < b.schoolID;
         });
    records.swap(loadedRecords);
}

void implementation1::insertSchool(istream& input) {
    records.push_back(buildSchoolRecord(input));

    sort(records.begin(), records.end(), [](const schoolRec& a, const schoolRec& b) {
        return a.schoolID < b.schoolID;
    });
}

bool implementation1::searchByID(const string& schoolID, schoolRec& result) const {
    int low = 0;
    int high = static_cast<int>(records.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (records[mid].schoolID == schoolID) {
            result = records[mid];
            return true;
        }

        if (records[mid].schoolID < schoolID) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return false;
}
