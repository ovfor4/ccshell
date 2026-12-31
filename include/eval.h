#pragma once

#include "ground.h"
#include "all.h"
#include "lang_analysis/lexer_class.h"

namespace ov4
{

struct T_pipe
{
    enum class T_pipe_type
    {
        NOT_PIPE,
        WRITE_PIPE,
        READ_PIPE,
    };
    T_pipe_type pipe_type =T_pipe_type::NOT_PIPE;
    int fd = -1; 
};
inline T_pipe T_pipe_not_pipe;

void eval(const std::string &s);
int eval_node(const T_lexer &lexer, size_t i, ground_t ground);
int eval_body(const T_lexer &lexer, size_t i, ground_t ground);
int eval_cmd(const std::string &s, ground_t ground);
int fork_n_job(const std::string &cmdline, ground_t ground);
void eval_err(int err);

}
