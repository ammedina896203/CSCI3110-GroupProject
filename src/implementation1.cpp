#include "implementation1.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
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
}

schoolRec implementation1::buildSchoolRecord(istream& input) const {
    schoolRec record;
    if (&input == &cin) {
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

bool implementation1::insertSchool(istream& input) {
    const schoolRec record = buildSchoolRecord(input);
    if (&input == &cin) {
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
                return false;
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
            return false;
        }
    }

    return insertSchool(record);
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
