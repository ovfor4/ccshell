#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.73])
AC_INIT([ccshtest], [1], [ov4@ov4.org])
AC_CONFIG_SRCDIR([engine/main.cc])
AX_ENABLE_BUILDDIR([build])
AM_INIT_AUTOMAKE([foreign subdir-objects])
AC_CONFIG_HEADERS([engine/config.h])

# find all .cc's
m4_syscmd([
  find engine -name '*.cc' |
    LC_ALL=C sort |
    sed 's/^/ccshtest_SOURCES += /' > sources.mk

  find engine -name '*.h' ! -path include/config.h |
    LC_ALL=C sort |
    sed 's/^/noinst_HEADERS += /' >> sources.mk
])

# debug/release
AC_ARG_ENABLE([debug], [AS_HELP_STRING([--enable-debug], [debug build])])
AS_IF([test "x$enable_debug" = xyes],
      [OPTFLAGS="-O0 -ggdb3 -fno-omit-frame-pointer -fno-inline -D_GLIBCXX_ASSERTIONS"],
      [OPTFLAGS="-O3 -DNDEBUG -flto=auto"])
AC_SUBST([OPTFLAGS])
: ${CXXFLAGS=}

# Checks for programs.
AC_PROG_CXX
AC_PROG_AR
AC_PROG_CC

# Checks for libraries.

# Checks for header files.
AC_CHECK_HEADERS([fcntl.h unistd.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_CHECK_HEADER_STDBOOL
AC_C_INLINE
AC_TYPE_PID_T
AC_TYPE_SIZE_T

# Checks for library functions.
AC_FUNC_FORK
AC_CHECK_FUNCS([dup2])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
