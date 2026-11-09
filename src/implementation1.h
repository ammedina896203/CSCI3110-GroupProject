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

        //Parses one comma-separated data-file line into a school record.
        schoolRec buildSchoolRecord(istream& input) const;

        //Inserts a school record into the sorted vector.
        //Returns false if a school with the same ID already exists.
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
