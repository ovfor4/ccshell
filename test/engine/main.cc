/* 
SPDX-License-Identifier: AGPL-3.0-or-later 

Copyright (C) _ov4.

This file is part of ccshell.

ccshell is free software; you can redistribute it and/or modify it under
the terms of the GNU Affero General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.  

ccshell is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.  

You should have received a copy of the GNU Affero General Public License
along with ccshell; see the file COPYING.  If not see
<https://www.gnu.org/licenses/>.  
*/

#include <iostream>
#include <cstdlib>
#include <fcntl.h>
#include <unistd.h>
#include <print>
#include <sys/wait.h>

#include "non_interactive.h"
#include "compare.h"
#include "setup.h"
#include "parse.h"

using namespace std;
using namespace test;

void child_test()
{

}

int main([[maybe_unused]] int argc, [[maybe_unused]] char **argv)
{

    cout << "hi" << endl;
    std::vector<std::string> v;
    parse_s2v("sh \"/path/to/ov4\" \"spa ce\" /path/to/myself", v);
    exefile("/tmp/control");
    /* int wait_ret;
    cout << setupprog("./uname", "/tmp/ccshell", wait_ret) << endl; */
    return 0;
}
