#include "implementation1.h"
#include "helpers.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>

schoolRec implementation1::buildSchoolRecord(istream& input) const {
    return parseSchoolRecord(input);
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

bool implementation1::insertSchool(const schoolRec& record) {
    auto it = lower_bound(records.begin(), records.end(), record.schoolID,
                          [](const schoolRec& school, const string& schoolID) {
                              return school.schoolID < schoolID;
                          });

    if (it != records.end() && it->schoolID == record.schoolID) {
        cout << "\nA school with ID " << record.schoolID
             << " already exists. Record was not added.\n";
        printSchoolRecord(*it);
        return false;
    }

    records.insert(it, record);
    return true;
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
