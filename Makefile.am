AM_CPPFLAGS = -I$(top_srcdir)/include -I$(top_srcdir)/third_party/magic_enum/include
AM_CXXFLAGS = -std=c++23 -Wall -Wextra $(OPTFLAGS)

noinst_LIBRARIES = libccshell.a
bin_PROGRAMS = ccshell

libccshell_a_SOURCES =
noinst_HEADERS =
include $(srcdir)/sources.mk

ccshell_SOURCES = src/main.cc
ccshell_LDADD = libccshell.a
