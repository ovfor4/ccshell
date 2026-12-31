#include "eval.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <iostream>
#include <vector>
#include <string>

#include "magic_enum/magic_enum.hpp"

#include "error.h"
#include "lang_analysis/lexer_class.h"
#include "lang_analysis/ast.h"
#include "lang_analysis/token.h"
#include "lang_analysis/parseline.h"
#include "memory.h"
#include "signal_handler.h"
#include "util/die.h"
#include "ground.h"

using namespace std;

namespace ov4
{
    
/* 
 * eval - Evaluate the command line that the user has just typed in
 * 
 * If the user has requested a built-in command (quit, jobs, bg or fg)
 * then execute it immediately. Otherwise, fork a child process and
 * run the job in the context of the child. If the job is running in
 * the foreground, wait for it to terminate and then return.  Note:
 * each child process must have a unique process group ID so that our
 * background children don't receive SIGINT (SIGTSTP) from the kernel
 * when we type ctrl-c (ctrl-z) at the keyboard.  
*/
void 
eval(const string &s) 
{
    T_lexer lexer_instance;

    try
    {
        lexer_instance.tokenizer(s);
        lexer_instance.parse(0, lexer_instance.token.size(), lexer_instance.alloc_ast());
    }
    catch(const T_error &e)
    {
        cerr << "Error: " << magic_enum::enum_name(e.code) << endl;
        cerr << "what: " << e.what() << endl;
        return;
    }

    ground = ground_t::FORE;
    eval_node(lexer_instance, 0);
    return;
}

/*
 * fork and register job
 */
int 
fork_n_job(const std::string &cmdline)
{
    loggerln("fork_n_job: {}", cmdline);

    /* 
     * block_io signals can stop shell
     * when child is at foreground, parent shell is at background 
     */
    sigprocmask(SIG_BLOCK, &block_io, nullptr);   

    sigset_t prev;
    block_all(&prev);
    
    shell_pgid = getpgid(0);
    
    pid_t pid = fork();

    /* 
     * child returns to caller,
     * and caller determines what to execute
     */
    if (pid == 0)
    {
        setpgid(0, 0);
        /* TODO */
        if (ground == ground_t::FORE) tcsetpgrp(tty_fd, getpgrp());
        sigprocmask(SIG_SETMASK, &prev, nullptr);

        /* 
         * program inside execve may use SIGTTIN/SIGTTOU
         * so just restore in child
         */
        sigprocmask(SIG_UNBLOCK, &block_io, nullptr);

        return pid;
    }

    /* 
     * parent 
     * waits for child to be terminated/stopped
     */
    if (pid < 0)
    {
        sigprocmask(SIG_SETMASK, &prev, NULL); 
        sigprocmask(SIG_UNBLOCK, &block_io, nullptr);
        loggerln("fork_n_job: fail to fork");
        return -1;
    }

    exit_required_pid = pid;

    addjob(pid, FG, cmdline.c_str());

    /* async background task returns immediately */
    if (ground == ground_t::FORE) 
    {
        sigset_t prev_with_sigchld_blocked = prev;
        sigaddset(&prev_with_sigchld_blocked, SIGCHLD);
        sigprocmask(SIG_SETMASK, &prev_with_sigchld_blocked, NULL);
        waitfg(pid);
    }
    else
    {
        /* 
         * async can be "used" once only,
         * because only 1 should be waited
         */
        ground = ground_t::FORE;
    }

    /* restore signals */
    sigprocmask(SIG_SETMASK, &prev, NULL); 
    sigprocmask(SIG_UNBLOCK, &block_io, nullptr);

    return pid;
}

/*
 * create a subshell or recur eval_body()
 * returns return value of command
 */
int 
eval_node(const T_lexer &lexer, size_t i)
{
    /* subshell */
    if (lexer.ast[i].subshell)
    {
        pid_t pid = fork_n_job("__SUBSHELL__");

        /* child */
        if (pid == 0)
        {
            /* don't flush again */
            _exit(eval_body(lexer, i));
        }

        /* parent */
        RETURN_IF(pid < 0, "eval_node: fail to fork_n_job");

        return exit_code;
    }

    /* normal */
    return eval_body(lexer, i);
}

/*
 * traverse AST,
 * and check token types
 */
int 
eval_body(const T_lexer &lexer, size_t i)
{
    auto &cur = lexer.ast[i];
    if (cur.token_type == TEXT)
    {
        return eval_cmd(cur.command_text);
    }
    
    if (cur.token_type == ASYNC)
    {
        loggerln("eval_body: ASYNC");
        ground = ground_t::BACK;
        eval_node(lexer, cur.left);
        /* async always returns 0 */
        return 0;
    }

    int ret = -1;
    if (cur.left != string::npos)
    {
        ret = eval_node(lexer, cur.left);
    }
    if (cur.right != string::npos)
    {
        if (
            (cur.token_type == LOGIC_AND && ret == 0) || 
            (cur.token_type == LOGIC_OR && ret != 0) ||
            (cur.token_type == SEMICOLON))
            return eval_node(lexer, cur.right);
        
        /* if right child isn't executed, left return value is returned */
        return ret;
    }
    return ret;
}

/*
 * execve command
 * return value of child ("actual command") is returned
 */
int 
eval_cmd(const std::string &s)
{
    __attribute__((cleanup(cleanup_free_argv))) char **argv = parseline(s);
    if (argv == nullptr || argv[0] == nullptr)
    {
        loggerln("eval_cmd: nullptr");
        return 0;
    }
    if (exe_bultin_command(argv)) return 0;

    /* external command */
    pid_t pid = fork_n_job(s);

    /* child */
    if (pid == 0)
    {
        
        string unified_cmd = find_cmd(argv[0]);
        execve(unified_cmd.c_str(), argv, environ);
        eval_err(errno);
        exit(-1);
    }

    /* parent */
    RETURN_IF(pid < 0, "eval_cmd: fail to fork_n_job");
    return exit_code;
}

}
