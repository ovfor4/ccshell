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

#pragma once

#include <vector>
#include <functional>
#include <unordered_map>
#include <string>
#include <vector>

#define TEST_PARSE_VERBOSE
#ifdef TEST_PARSE_VERBOSE
#include "util/io.h"
#define TEST_PARSE_LOGGERLN(fmt, ...) (ov4::loggerln(fmt __VA_OPT__(,) __VA_ARGS__),0)
#else
#define TEST_PARSE_LOGGERLN(fmt, ...) (0)
#endif

#define TEST_PARSE_DIE(con, msg) \
do { \
if ((con)) \
{ \
    TEST_PARSE_LOGGERLN((msg)); \
    return -1; \
} \
} while (0)

namespace test
{

typedef int (thandler_t)(const std::vector<std::string> &);

thandler_t handle_set;
thandler_t handle_declare;

inline const std::unordered_map<std::string, std::function<thandler_t>> thandler_map = 
{
    {"set", handle_set},
    {"declare", handle_declare},
};

inline std::unordered_map<std::string, std::string> var;

int parse_s2v(const std::string &s, std::vector<std::string> &v);

};
