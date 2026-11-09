#include "implementation2.h"
#include "helpers.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

schoolRec implementation2::buildSchoolRecord(istream& input) const {
    schoolRec record;
    string line;
    if (!getline(input, line)) {
        throw runtime_error("Unable to read school record line");
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    vector<string> fields;
    string field;
    bool insideQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        const char current = line[i];
        if (insideQuotes) {
            if (current == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field += '"';
                    ++i;
                } else {
                    insideQuotes = false;
                }
            } else {
                field += current;
            }
        } else if (current == ',') {
            fields.push_back(field);
            field.clear();
        } else if (current == '"' && field.empty()) {
            insideQuotes = true;
        } else if (current == '"') {
            throw runtime_error("Invalid quote in school record line");
        } else {
            field += current;
        }
    }

    if (insideQuotes) {
        throw runtime_error("Unterminated quoted field in school record line");
    }
    fields.push_back(field);

    if (fields.size() != 9) {
        throw runtime_error("School record line must contain exactly nine comma-separated fields");
    }

    record.schoolID = fields[0];
    record.districtID = fields[1];
    record.name = fields[2];
    record.street = fields[3];
    record.city = fields[4];
    record.state = fields[5];
    record.ZIP = fields[6];
    record.county = fields[7];
    record.localeCode = fields[8];
    return record;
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