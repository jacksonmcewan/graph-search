//
//  errors.h
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//

#ifndef errors_h
#define errors_h

#include <string>
#include <exception>
#include <stdexcept>
#include <sstream>
#include <iostream>

using std::string;
using std::logic_error;

using namespace std;

class NoSuchObject : public std::logic_error
{
public:
    NoSuchObject(string = "ERROR: object not found!");
};

class IllegalState : public std::logic_error
{
public:
    IllegalState(string = "ERROR: illegal state!");
};


#endif /* errors_h */
