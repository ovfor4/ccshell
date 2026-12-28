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
#include <utility>


namespace test
{

constexpr size_t HANDLE_SHELL_BUFFER_SIZE = 1024;

bool is_var(const std::string &s);
bool is_valid_var(const std::string &s, 
    std::pair<const std::string, std::string> **pp = nullptr);
bool str2int(const std::string &s, int *dest);

int setvar(const std::string &s, const std::string &content);
int getvar(const std::string &s, std::string &content);

typedef int (thandler_t)(const std::vector<std::string> &);

thandler_t handle_mov;
thandler_t handle_decl;
thandler_t handle_print;
thandler_t handle_print_ascii;
thandler_t handle_sh;
thandler_t handle_cmp;

inline const std::unordered_map<std::string, std::function<thandler_t>> thandler_map = 
{
    {"mov", handle_mov},
    {"decl", handle_decl},
    {"print", handle_print},
    {"print_ascii", handle_print_ascii},
    {"sh", handle_sh},
    {"cmp", handle_cmp},
};

inline std::unordered_map<std::string, std::string> var;

int exefile(const std::string &path);

int parse_s2v(const std::string &s, std::vector<std::string> &v);

};
