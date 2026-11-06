#ifndef IMPLEMENTATION1_H
#define IMPLEMENTATION1_H

#include "schoolRec.h"

#include <string>
#include <istream>
#include <vector>

using namespace std;

//Operation 1: Sorted vector w/ binary search

class implementation1 {
    private:
        vector<schoolRec> records;

    public:
        //Search by ID and copy the matching record into result.
        //Returns true if a record was found.
        bool searchByID(const string& schoolID, schoolRec& result) const;

        //Reads one school from cin prompts or a comma-separated data-file line.
        schoolRec buildSchoolRecord(istream& input) const;

        //Reads and inserts a school record from an input stream.
        //Pass cin for terminal input or an open file stream for file input.
        //Checks terminal entries for duplicate IDs, names, and street addresses.
        bool insertSchool(istream& input);

        //Inserts a validated school record into the sorted vector.
        bool insertSchool(const schoolRec& record);

        //Loads records from a file with one comma-separated school record per line.
        //Input: file name
        //Output: N/A
        //Replaces the current vector and sorts it by school ID.
        void loadRecordsFromFile(const string& fileName);

        //Gets school records
        const vector<schoolRec>& getRecords() const{return records;}
};

#endif
