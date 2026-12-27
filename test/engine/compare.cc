#include "compare.h"

#include <fstream>

using namespace std;

namespace test
{

/* 
 * compare content of the files
 */
cmp_order cmpfile(const std::string &f1, const std::string &f2)
{
    fstream f1s, f2s;
    f1s.open(f1, ios::in | ios::binary);
    f2s.open(f2, ios::in | ios::binary);

    if (!f1s.good() || !f2s.good()) return cmp_order::ERR;

    while (true)
    {
        if (f1s.eof() && f2s.eof())
            return cmp_order::EQUAL;
        if (f1s.eof())
            return cmp_order::LESS;
        if (f2s.eof())
            return cmp_order::GREATER;

        unsigned short c1 = f1s.get();
        unsigned short c2 = f2s.get();
        if (f1s.bad() || f2s.bad()) return cmp_order::ERR;
        if (c1 > c2)
            return cmp_order::GREATER;
        if (c1 < c2)
            return cmp_order::LESS;
    }
}
    
}
