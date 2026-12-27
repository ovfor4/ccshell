#pragma once

#include <string>

namespace test
{

enum class cmp_order
{
    GREATER,
    LESS,
    EQUAL,
    ERR,
};
    
cmp_order cmpfile(const std::string &f1, const std::string &f2);

}
