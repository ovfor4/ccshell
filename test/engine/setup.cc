#include "setup.h"

#include <iostream>
#include <cstdlib>
#include <filesystem>
#include <system_error>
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


/*
 * run a program to setup
 * Upon successful completion, non-negative is returned, 
 * and wait_ret is the exit status of the shell as returned by waitpid(2)
 */
int setupprog(const std::string &f, const std::string &dir, int &wait_ret)
{
    wait_ret = -1;
    std::error_code ec;
    string cwd = filesystem::current_path(ec).string();
    if (ec) return -1;

    if (chdir(dir.c_str()) < 0)
    {
        chdir(cwd.c_str());
        return -1;
    }

    wait_ret = system(f.c_str());

    if (chdir(cwd.c_str()) < 0)
    {
        return -1;
    }

    return 0;
}
    
}
