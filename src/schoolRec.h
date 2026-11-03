#ifndef SCHOOLREC_H
#define SCHOOLREC_H

#include <string>

struct schoolRec {
    std::string schoolID;
    std::string districtID;
    std::string name;
    std::string street;
    std::string city;
    std::string state;
    std::string ZIP;
    std::string county;
    std::string localeCode;
};

#endif