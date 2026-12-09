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

#include "interactive.h"

#include <iostream>
#include <cstdlib>
#include <fcntl.h>
#include <unistd.h>
#include <print>
#include <sys/wait.h>
#include "util/io.h"
#include "util/string.h"

using namespace std;
using namespace ov4;

namespace test
{

int interactive(const char *path, const char * const *argv)
{
    int master_fd;
    const char *tty_p;
    if ((master_fd = posix_openpt(O_RDWR | O_NOCTTY)) < 0) return -1;
    if (grantpt(master_fd) < 0) return -1;
    if (unlockpt(master_fd) < 0) return -1;
    if ((tty_p = ptsname(master_fd)) == nullptr) return -1;

    pid_t pid = fork(); 
    if (pid < 0) return -1;

    /* child */
    if (pid == 0)
    {
        loggerln("child");

        if (setsid() < 0) return -1;

        close(master_fd);
        int slave_fd;
        if ((slave_fd = open(tty_p, O_RDWR)) < 0) return -1;

        if (dup2(slave_fd, STDIN_FILENO) != STDIN_FILENO) return -1;
        if (dup2(slave_fd, STDOUT_FILENO) != STDOUT_FILENO) return -1;
        if (dup2(slave_fd, STDERR_FILENO) != STDERR_FILENO) return -1;


        execve(path, (char**)argv, environ);

        return -1;
    }

    /* parent */
    println("parent ready");

    
    string test_str = "hello\n\n";
    write(master_fd, test_str.c_str(), test_str.size());
    
    sleep(1);
    kill(-pid, SIGINT);
    
    return 0;
}

};
