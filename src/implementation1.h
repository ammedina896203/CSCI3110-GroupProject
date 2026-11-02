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

        //Reads the fields of one school record from the provided input stream.
        //Pass cin for terminal input or an open file stream for file input.
        //Input must contain one field per line in schoolRec field order.
        schoolRec buildSchoolRecord(istream& input) const;

        //Reads and inserts a school record from an input stream.
        //Pass cin for terminal input or an open file stream for file input.
        //Output: N/A
        //Sorts the vector by school ID after insertion.
        void insertSchool(istream& input);

        //Loads records from a file with nine lines per record, in schoolRec field order.
        //Input: file name
        //Output: N/A
        //Replaces the current vector and sorts it by school ID.
        void loadRecordsFromFile(const string& fileName);
};

#endif
