//
//  main.cpp
//  Project5
//
//  Created by Jackson McEwan on 11/14/21.
//

#include "main.h"

using namespace std;

int main(int argc, const char * argv[])
{
        
    
    try
    {
        
        
    }
    
    catch (NoSuchObject &e)
    {
        cout << e.what() << endl << endl;
    }
    
    catch (IllegalState &e)
    {
        cout << e.what() << endl << endl;
    }
    
    catch (...)
    {
        cout << "UNKNOWN ERROR" << endl;
    }

    
}
