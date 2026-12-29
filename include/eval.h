#pragma once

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
int eval_node(const T_lexer &lexer, size_t i);
int eval_body(const T_lexer &lexer, size_t i);
int eval_cmd(const std::string &s);
int fork_foreground(const std::string &cmdline);
void eval_err(int err);

}
