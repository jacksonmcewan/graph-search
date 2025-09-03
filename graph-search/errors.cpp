
#include <stdio.h>
#include "errors.h"

NoSuchObject::NoSuchObject(std::string msg) : logic_error (msg)
{
    
}

IllegalState::IllegalState(std::string msg) : logic_error (msg)
{
    
}
