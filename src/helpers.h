#ifndef HELPERS_H
#define HELPERS_H

#include "schoolRec.h"

#include <string>
#include <istream>
#include <vector>

using namespace std;

class implementation1;
class implementation2;

//Prints an existing school record found during a duplicate check.
void printSchoolRecord(const schoolRec& record);

//Asks the user whether a matching record is the school they intend to insert.
//Returns true for yes and false for no.
bool confirmSameSchool(istream& input);

//Prompts for a field until the user enters a non-empty value.
string readNonEmptyField(istream& input, const string& label);

//Prompts for every field of a new school record.
schoolRec readSchoolRecord(istream& input);

//Parses one comma-separated data-file line into a school record.
schoolRec buildSchoolRecord(istream& input);

//Reads a new record and checks it against the current records.
bool readUniqueSchoolRecord(const implementation1& schools, schoolRec& record,
                            istream& input);
bool readUniqueSchoolRecord(const implementation2& schools, schoolRec& record,
                            istream& input);

//Loads records and reports file errors consistently for either implementation.
bool loadRecordsFromFile(implementation1& schools, const string& fileName);
bool loadRecordsFromFile(implementation2& schools, const string& fileName);

//Creates shared benchmark inputs and reports median timings in milliseconds.
vector<string> createSearchIDs(const vector<schoolRec>& records,
                               size_t searchCount = 10000);
vector<string> createSearchIDs(const implementation2& schools,
                               size_t searchCount = 10000);
vector<schoolRec> createNewSchools(size_t schoolCount = 1000);
template <typename Implementation>
double benchmarkSearch(Implementation& schools, const vector<string>& searchIDs);
template <typename Implementation>
double benchmarkInsert(Implementation& schools, const vector<schoolRec>& newSchools);

extern template double benchmarkSearch<implementation1>(
    implementation1& schools, const vector<string>& searchIDs);
extern template double benchmarkSearch<implementation2>(
    implementation2& schools, const vector<string>& searchIDs);
extern template double benchmarkInsert<implementation1>(
    implementation1& schools, const vector<schoolRec>& newSchools);
extern template double benchmarkInsert<implementation2>(
    implementation2& schools, const vector<schoolRec>& newSchools);

#endif
