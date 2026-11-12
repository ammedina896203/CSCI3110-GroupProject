#include "implementation2.h"
#include "helpers.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

schoolRec implementation2::buildSchoolRecord(istream& input) const {
    return parseSchoolRecord(input);
}

void implementation2::loadRecordsFromFile(const string& fileName) {
    ifstream input(fileName);
    if (!input) {
        throw runtime_error("Unable to open school records file: " + fileName);
    }

    unordered_map<string, schoolRec> loadedRecords;
    while (input.peek() != char_traits<char>::eof()) {
        schoolRec record = buildSchoolRecord(input);
        loadedRecords[record.schoolID] = record;
    }

    if (input.bad()) {
        throw runtime_error("Error while reading school records file: " + fileName);
    }

    records.swap(loadedRecords);
}

bool implementation2::insertSchool(const schoolRec& record) {
    auto it = records.find(record.schoolID);
    if (it != records.end()) {
        cout << "\nA school with ID " << record.schoolID
             << " already exists. Record was not added.\n";
        printSchoolRecord(it->second);
        return false;
    }

    records[record.schoolID] = record;
    return true;
}

bool implementation2::searchByID(const string& schoolID, schoolRec& result) const {
    auto it = records.find(schoolID);
    if (it == records.end()) {
        return false;
    }

    result = it->second;
    return true;
}

const unordered_map<string, schoolRec>& implementation2::getRecords() const {
    return records;
}