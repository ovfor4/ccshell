AM_CPPFLAGS = -I$(top_srcdir)/../include -I$(top_srcdir)/../third_party/magic_enum/include
AM_CXXFLAGS = -std=c++23 -Wall -Wextra $(OPTFLAGS) -Werror

bin_PROGRAMS = ccshtest

noinst_HEADERS =
ccshtest_SOURCES =
#include sources.mk

ccshtest_SOURCES += engine/compare.cc
ccshtest_SOURCES += engine/interactive.cc
ccshtest_SOURCES += engine/main.cc
ccshtest_SOURCES += engine/non_interactive.cc
ccshtest_SOURCES += engine/parse.cc
ccshtest_SOURCES += engine/setup.cc
noinst_HEADERS += engine/compare.h
noinst_HEADERS += engine/interactive.h
noinst_HEADERS += engine/non_interactive.h
noinst_HEADERS += engine/parse.h
noinst_HEADERS += engine/setup.h
