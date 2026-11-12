#ifndef IMPLEMENTATION2_H
#define IMPLEMENTATION2_H

#include "schoolRec.h"

#include <string>
#include <istream>
#include <unordered_map>

using namespace std;

//Operation 2: Hash map (unordered_map) w/ average O(1) lookup

class implementation2 {
    private:
        unordered_map<string, schoolRec> records;

    public:
        //Search by ID and copy the matching record into result.
        //Returns true if a record was found.
        bool searchByID(const string& schoolID, schoolRec& result) const;

        //Parses one comma-separated data-file line into a school record.
        schoolRec buildSchoolRecord(istream& input) const;

        //Inserts a school record into the hash map.
        //Returns false if a school with the same ID already exists.
        bool insertSchool(const schoolRec& record);

        //Loads records from a file with one comma-separated school record per line.
        //Input: file name
        //Output: N/A
        //Replaces the current map contents.
        void loadRecordsFromFile(const string& fileName);

        //Provides read-only access to the stored records.
        const unordered_map<string, schoolRec>& getRecords() const;
};

#endif
