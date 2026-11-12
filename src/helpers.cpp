#include "helpers.h"

#include "implementation1.h"
#include "implementation2.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <iostream>
#include <fstream>
#include <random>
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

schoolRec parseSchoolRecord(istream& input) {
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

    schoolRec record;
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

namespace {
template <typename Records, typename RecordForEntry>
bool isDuplicateSchoolInRecords(const Records& records, const schoolRec& record,
                                istream& input, RecordForEntry recordForEntry) {
    for (const auto& entry : records) {
        const schoolRec& school = recordForEntry(entry);
        if (school.schoolID == record.schoolID) {
            cout << "\nA school with ID " << record.schoolID
                 << " already exists. Record was not added.\n";
            printSchoolRecord(school);
            return true;
        }
    }

    bool matchingName = false;
    bool matchingStreet = false;
    for (const auto& entry : records) {
        const schoolRec& school = recordForEntry(entry);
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
}

bool isDuplicateSchool(const vector<schoolRec>& records, const schoolRec& record,
                       istream& input) {
    return isDuplicateSchoolInRecords(
        records, record, input,
        [](const schoolRec& school) -> const schoolRec& { return school; });
}

bool readUniqueSchoolRecord(const vector<schoolRec>& records, schoolRec& record,
                            istream& input) {
    cout << '\n';
    record = readSchoolRecord(input);
    return !isDuplicateSchool(records, record, input);
}

bool readUniqueSchoolRecord(const implementation1& schools, schoolRec& record,
                            istream& input) {
    cout << '\n';
    record = readSchoolRecord(input);
    return !isDuplicateSchool(schools.getRecords(), record, input);
}

bool readUniqueSchoolRecord(const implementation2& schools, schoolRec& record,
                            istream& input) {
    cout << '\n';
    record = readSchoolRecord(input);
    return !isDuplicateSchoolInRecords(
        schools.getRecords(), record, input,
        [](const auto& entry) -> const schoolRec& { return entry.second; });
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

bool loadRecordsFromFile(implementation2& schools, const string& fileName) {
    try {
        schools.loadRecordsFromFile(fileName);
    } catch (const exception& error) {
        cerr << "Could not load school records: " << error.what() << '\n';
        return false;
    }

    cout << "Loaded school records from " << fileName.substr(8)
         << " into hash map.\n";
    return true;
}

vector<string> createSearchIDs(const vector<schoolRec>& records,
                               size_t searchCount) {
    vector<string> searchIDs;
    if (records.empty()) {
        return searchIDs;
    }

    searchIDs.reserve(searchCount);
    mt19937 generator(random_device{}());
    uniform_int_distribution<size_t> chooseRecord(0, records.size() - 1);
    for (size_t i = 0; i < searchCount; ++i) {
        searchIDs.push_back(records[chooseRecord(generator)].schoolID);
    }
    return searchIDs;
}

vector<string> createSearchIDs(const implementation1& schools,
                               size_t searchCount) {
    return createSearchIDs(schools.getRecords(), searchCount);
}

vector<string> createSearchIDs(const implementation2& schools,
                               size_t searchCount) {
    vector<string> ids;
    ids.reserve(schools.getRecords().size());
    for (const auto& entry : schools.getRecords()) {
        ids.push_back(entry.first);
    }
    if (ids.empty()) {
        return {};
    }

    vector<string> searchIDs;
    searchIDs.reserve(searchCount);
    mt19937 generator(random_device{}());
    uniform_int_distribution<size_t> chooseID(0, ids.size() - 1);
    for (size_t i = 0; i < searchCount; ++i) {
        searchIDs.push_back(ids[chooseID(generator)]);
    }
    return searchIDs;
}

vector<schoolRec> createNewSchools(size_t schoolCount) {
    vector<schoolRec> newSchools;
    newSchools.reserve(schoolCount);
    for (size_t i = 0; i < schoolCount; ++i) {
        schoolRec school;
        school.schoolID = "TEST" + to_string(i);
        school.name = "Test School" + to_string(i);
        newSchools.push_back(school);
    }
    return newSchools;
}

namespace {
template <typename Implementation>
double runSearchBenchmark(Implementation& schools,
                          const vector<string>& searchIDs) {
    vector<double> times;
    for (int trial = 0; trial < 5; ++trial) {
        schoolRec result;
        const auto start = chrono::high_resolution_clock::now();
        for (const string& id : searchIDs) {
            schools.searchByID(id, result);
        }
        const auto end = chrono::high_resolution_clock::now();
        const double elapsed = chrono::duration<double, milli>(end - start).count();
        times.push_back(elapsed);
        cout << "Search Trial " << trial + 1 << ": " << elapsed << " ms\n";
    }

    sort(times.begin(), times.end());
    return times.empty() ? 0.0 : times[times.size() / 2];
}

template <typename Implementation>
double runInsertBenchmark(Implementation& schools,
                          const vector<schoolRec>& newSchools) {
    vector<double> times;
    for (int trial = 0; trial < 5; ++trial) {
        Implementation temporary = schools;
        const auto start = chrono::high_resolution_clock::now();
        for (const schoolRec& school : newSchools) {
            temporary.insertSchool(school);
        }
        const auto end = chrono::high_resolution_clock::now();
        const double elapsed = chrono::duration<double, milli>(end - start).count();
        times.push_back(elapsed);
        cout << "Insert Trial " << trial + 1 << ": " << elapsed << " ms\n";
    }

    sort(times.begin(), times.end());
    return times.empty() ? 0.0 : times[times.size() / 2];
}
}

double benchmarkSearch(implementation1& schools,
                       const vector<string>& searchIDs) {
    return runSearchBenchmark(schools, searchIDs);
}

double benchmarkSearch(implementation2& schools,
                       const vector<string>& searchIDs) {
    return runSearchBenchmark(schools, searchIDs);
}

double benchmarkInsert(implementation1& schools,
                       const vector<schoolRec>& newSchools) {
    return runInsertBenchmark(schools, newSchools);
}

double benchmarkInsert(implementation2& schools,
                       const vector<schoolRec>& newSchools) {
    return runInsertBenchmark(schools, newSchools);
}
