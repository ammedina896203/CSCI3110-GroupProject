#ifndef HELPERS_H
#define HELPERS_H

#include "schoolRec.h"

#include <string>
#include <istream>
#include <vector>

using namespace std;

//Prints an existing school record found during a duplicate check.
void printSchoolRecord(const schoolRec& record);

//Asks the user whether a matching record is the school they intend to insert.
//Returns true for yes and false for no.
bool confirmSameSchool(istream& input);

//Prompts for a field until the user enters a non-empty value.
string readNonEmptyField(istream& input, const string& label);

//Prompts for every field of a new school record.
schoolRec readSchoolRecord(istream& input);

//Checks a new record against existing records for a matching ID, name, or street.
//Asks the user to confirm name/street matches.
//Returns true if the record should not be inserted.
bool isDuplicateSchool(const vector<schoolRec>& records, const schoolRec& record,
                       istream& input);

#endif
