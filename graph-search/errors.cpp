//
//  errors.cpp
//  Project5
//
//  Created by Jackson McEwan on 12/1/21.
//

#include <stdio.h>
#include "errors.h"

NoSuchObject::NoSuchObject(std::string msg) : logic_error (msg)
{
    
}

IllegalState::IllegalState(std::string msg) : logic_error (msg)
{
    
}
