#include "option.h"

#include <string>
#include <iostream>

#include "global.h"
#include "util/io.h"
#include "util/prompt.h"

using namespace std;

namespace ov4::option
{
    
void v(string s)
{
    if (s == "" || s == "true" || s == "1")
    {
        ov4::verbose = true;
        loggerln("v: verbose = true");
        return;
    }
    if (s == "false" || s == "0")
    {
        ov4::verbose = false;
       loggerln("v: verbose = false");
        return;
    }
    loggerln("v: -v: invalid value");
}

void p(string s)
{
    if (s == "" || s == "true" || s == "1")
    {
        ov4::emit_prompt = true;
        loggerln("p: emit_prompt = true");
        return;
    }
    if (s == "false" || s == "0")
    {
        ov4::emit_prompt = false;
        loggerln("p: emit_prompt = false");
        return;
    }
    loggerln("p: -p: invalid value");
}


/*
 * usage - print a help message
 */
void h([[maybe_unused]] string s)
{
    cout << "\
Usage: ccshell [-hvp] \n\
    -h                  print this message \n\
    -v(=<bool>)         print additional diagnostic information \n\
    -p(=<bool>)         do not emit a command prompt \
" << endl;
    exit(0);
}

}
