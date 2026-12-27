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

#include "parse.h"

#include <print>

using namespace std;

namespace test
{

/* 
 * parse string to vector
 * Upon successful completion, non-negative is returned
 */
int parse_s2v(const std::string &s, std::vector<std::string> &v)
{
    if (s.empty())  return -1;

    bool guard = false;
    string prev_s;
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] == '\"')
        {
            guard = !guard;
            if (!prev_s.empty())
            {
                v.push_back(prev_s);
                prev_s.clear();
            }
            continue;
        }
        if (s[i] == ' ' && !guard)
        {
            if (!prev_s.empty())
            {
                v.push_back(prev_s);
                prev_s.clear();
            }
            continue;
        }
        prev_s += s[i];
    }
    if (!prev_s.empty())
    {
        v.push_back(prev_s);
        prev_s.clear();
    }
    if (guard)
    {
        v.clear();
        return -1;
    }
    return 0;
}

int handle_set(const std::vector<std::string> &v)
{
    return false;
}

int handle_declare(const std::vector<std::string> &v)
{
    TEST_PARSE_DIE(v.size() != 2 || v[0] != "declare" || v[1].empty(), "declare: error");

    /* if alr exists */
    if (var.find(v[1]) != var.end())
        return -1;

    
}

}
