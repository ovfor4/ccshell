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
#include <fstream>

#include "util/die.h"

#define TEST_PARSE_VERBOSE
#ifdef TEST_PARSE_VERBOSE
#include "util/io.h"
#define TEST_PARSE_LOGGERLN(fmt, ...) (ov4::loggerln(fmt __VA_OPT__(,) __VA_ARGS__),0)
#else
#define TEST_PARSE_LOGGERLN(fmt, ...) (0)
#endif


using namespace std;

namespace test
{

/* 
 * parse and execute instruction file
 */
int 
exefile(const std::string &path)
{
    fstream f(path, ios::in);

    RETURN_IF(!f.good(), "exefile: file is not good");

    while (true)
    {
        if (f.eof()) return 0;
        string line;
        getline(f, line);
        RETURN_IF(f.bad(), "exefile: file is bad");
        if (line.empty()) continue;

        vector<string> v;
        RETURN_IF(parse_s2v(line, v) < 0, "exefile: parse error");
        if (v.empty()) continue;
        auto it = thandler_map.find(v[0]);
        RETURN_IF(it == thandler_map.end(), "exefile: unknown command");
        RETURN_IF((it->second)(v) < 0, "exefile: error in thandler_map\'s functions");
    }
}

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

/* 
 * declare and initialize a var
 * Upon successful completion, non-negative is returned
 */
int handle_declare(const std::vector<std::string> &v)
{
    RETURN_IF(v.size() != 2 || v[0] != "declare" || v[1].size() <= 1, "declare: error");
    RETURN_IF(v[1][0] != '%', "declare: must be a valid identifier");

    RETURN_IF(var.find(v[1]) != var.end(), "declare: already exists");

    TEST_PARSE_LOGGERLN("declare: {}", v[1]);
    var[v[1]].clear();
    
    return 0;
}

}
