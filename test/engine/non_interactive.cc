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

#include "non_interactive.h"

#include <iostream>
#include <cstdlib>
#include <fcntl.h>
#include <unistd.h>
#include <print>
#include <sys/wait.h>
#include "util/io.h"
#include "util/string.h"
#include "util/file.h"

using namespace std;
using namespace ov4;

namespace test
{

int non_interactive(const char *path, const char * const *argv, 
    const char *stdin_file, 
    const char *stdout_file, 
    const char *stderr_file)
{
    __attribute__((cleanup(fd_cleaner))) 
        int stdin_fd = -1, stdout_fd = -1, stderr_fd = -1;

    if (stdin_file == nullptr)
        stdin_fd = STDIN_FILENO;
    else
        if ((stdin_fd = open(stdin_file, O_RDONLY)) < 0) return -1;
    
    if (stdout_file == nullptr)
        stdin_fd = STDOUT_FILENO;
    else
        if ((stdout_fd = open(stdout_file, O_WRONLY|O_CREAT)) < 0) return -1;

    if (stderr_file == nullptr)
        stderr_fd = STDERR_FILENO;
    else
        if ((stderr_fd = open(stderr_file, O_WRONLY|O_CREAT)) < 0) return -1;


    pid_t pid = fork(); 
    if (pid < 0) return -1;

    /* child */
    if (pid == 0)
    {
        loggerln("child");

        if (setsid() < 0) return -1;

        if (dup2(stdin_fd, STDIN_FILENO) != STDIN_FILENO) return -1;
        if (dup2(stdout_fd, STDOUT_FILENO) != STDOUT_FILENO) return -1;
        if (dup2(stderr_fd, STDERR_FILENO) != STDERR_FILENO) return -1;

        loggerln("ready to execve");
        execve(path, (char**)argv, environ);

        return -1;
    }

    /* parent */
    println("parent ready");
    
    sleep(1);
    kill(-pid, SIGINT);
    
    return 0;
}

};
