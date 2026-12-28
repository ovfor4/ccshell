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
#include <exception>
#include <cstdio>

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

bool 
is_var(const std::string &s)
{
    if (s.empty()) return false;
    if (s[0] != '%') return false;
    return true;
}

bool 
is_valid_var(const std::string &s, 
    std::pair<const std::string, std::string> **pp)
{
    if (!is_var(s)) return false;

    auto it = var.find(s);
    if (it == var.end()) 
    {
        if (pp != nullptr) *pp = nullptr;
        return false;
    }
    if (pp != nullptr) *pp = &(*it);
    return true;
}

bool
str2int(const std::string &s, int *dest)
{
    if (dest != nullptr) *dest = 0;
    try 
    {
        size_t pos = 0;
        int num = stoi(s, &pos);
        if (pos != s.size()) return -1;
        if (dest != nullptr) *dest = num;
    } catch (exception &e)
    {
        /* println(stderr, "{}", e.what()); */
        return -1;
    }
    return 0;
}

int 
setvar(const std::string &s, const std::string &content)
{
    if (s.empty()) return -1;
    if (s[0] != '%') return -1;
    std::pair<const std::string, std::string> *varp = nullptr;
    if (!is_valid_var(s, &varp)) return -1;
    varp -> second = content;
    return 0;
}


int 
getvar(const std::string &s, std::string &content)
{
    if (s.empty() || s[0] != '%')
    {
        content = s;
        return 0;
    }
    content.clear();
    if (!is_valid_var(s)) return -1;
    std::pair<const std::string, std::string> *varp = nullptr;
    if (!is_valid_var(s, &varp)) return -1;
    content = varp -> second;
    return 0;
}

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

/*
 * move from source to dest
 * syntax: mov <source> <dest>
 * Upon successful completion, non-negative is returned
 */
int 
handle_mov(const std::vector<std::string> &v)
{
    /* 
     * v[0] mov
     * v[1] source
     * v[2] dest
     */
    RETURN_IF(v.size() != 3 || v[0] != "mov", "mov: error");
    RETURN_IF(v[1].empty() || v[2].empty(), "mov: cannot be empty");
    RETURN_IF(v[2][0] != '%', "mov: dest must be a valid variable");
    RETURN_IF(var.find(v[2]) == var.end(), "mov: dest variable not exists");

    string source_content;
    RETURN_IF(getvar(v[1], source_content) < 0, "mov: is not a valid variable");

    var[v[2]] = source_content;
    TEST_PARSE_LOGGERLN("set: {} = {}", v[2], source_content);

    return 0;
}

/* 
 * declare and initialize a variable
 * Upon successful completion, non-negative is returned
 */
int 
handle_decl(const std::vector<std::string> &v)
{
    RETURN_IF(v.size() != 2 || v[0] != "decl", "decl: error");
    RETURN_IF(v[1][0] != '%', "decl: must be a valid identifier");

    RETURN_IF(is_valid_var(v[1]), "decl: already exists");

    var[v[1]].clear();
    TEST_PARSE_LOGGERLN("decl: {}", v[1]);
    
    return 0;
}

/* 
 * print a variable or a string
 * syntax: print <variable>
 * Upon successful completion, non-negative is returned
 */
int 
handle_print(const std::vector<std::string> &v)
{
    RETURN_IF(v.size() != 2 || v[0] != "print", "print: error");

    string content;
    RETURN_IF(getvar(v[1], content) < 0, "print: is not a valid variable");
    print("{}", content);
    return 0;
}

/*
 * print ascii to stdout
 * syntax: print_ascii <ascii in dec>
 */
int
handle_print_ascii(const std::vector<std::string> &v)
{
    RETURN_IF(v.size() != 2 || v[0] != "print_ascii", "print_ascii: error");
    int num = 0;
    RETURN_IF(!str2int(v[1], &num), "handle_print_ascii: invalid number");
    RETURN_IF(num < 0 || num >= 128, "print_ascii: not valid ASCII");
    print("{}", (char)(num));
    return 0;
}

inline void
pclose_cleaner(FILE **stream_p)
{
    if (stream_p != nullptr) pclose(*stream_p);
    *stream_p = nullptr;
}

/*
 * run a shell command, and store stdout to given variable
 * syntax: shell <command> <variable>
 */
int
handle_sh(const std::vector<std::string> &v)
{
    /*
     * v[0] sh
     * v[1] command
     * v[2] variable
     */
    RETURN_IF(v.size() != 3 || v[0] != "sh", "sh: error");
    RETURN_IF(v[1].empty(), "sh: command is empty");
    RETURN_IF(!is_valid_var(v[2]), "sh: not a valid variable");

    __attribute__((cleanup(pclose_cleaner))) FILE *fp = nullptr;
    RETURN_IF((fp = popen(v[1].c_str(), "r")) == nullptr, 
        "shell: fail to popen");
    
    string out;
    char buf[HANDLE_SHELL_BUFFER_SIZE];
    while (fgets(buf, HANDLE_SHELL_BUFFER_SIZE, fp) != nullptr)
        out += buf;

    RETURN_IF(ferror(fp) != 0, "sh: fgets error");

    var[v[2]] = out;
    return 0;
}

/* 
 * compare 2 items, text/number/variable
 */
int
handle_cmp(const std::vector<std::string> &v)
{
    /*
     * v[0] cmp
     * v[1] num|str
     * v[2] x
     * v[3] y
     * v[4] res
     */
    RETURN_IF(v.size() != 5 || v[0] != "cmp", "cmp: error");
    RETURN_IF(v[1] != "num" && v[1] != "str", "cmp: unvalid mode");
    RETURN_IF(!is_valid_var(v[4]), "cmp: result must be variable");

    return 0;
}

}
