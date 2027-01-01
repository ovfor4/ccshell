#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.73])
AC_INIT([ccshell], [1], [ov4@ov4.org])

# find all .cc's
m4_syscmd([
  find src -name '*.cc' ! -path src/main.cc |
    LC_ALL=C sort |
    sed 's/^/libccshell_a_SOURCES += /' > sources.mk

  find include -name '*.h' ! -path include/config.h |
    LC_ALL=C sort |
    sed 's/^/noinst_HEADERS += /' >> sources.mk
])

AC_CONFIG_SRCDIR([src/main.cc])
AX_ENABLE_BUILDDIR([build])
AM_INIT_AUTOMAKE([foreign subdir-objects])
AC_CONFIG_HEADERS([include/config.h])

# debug/release
AC_ARG_ENABLE([debug], [AS_HELP_STRING([--enable-debug], [debug build])])
AS_IF([test "x$enable_debug" = xyes],
      [OPTFLAGS="-O0 -ggdb3 -fno-omit-frame-pointer -fno-inline -D_GLIBCXX_ASSERTIONS -DGLOBAL_DEBUG"],
      [OPTFLAGS="-O3 -DNDEBUG -flto=auto"])
AC_SUBST([OPTFLAGS])
: ${CXXFLAGS=}

# Checks for programs.
AC_PROG_CXX
AC_PROG_AR
AC_PROG_RANLIB
AC_PROG_CC

# Checks for libraries.

# Checks for header files.
AC_CHECK_HEADERS([fcntl.h sys/ioctl.h sys/time.h termios.h unistd.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_CHECK_HEADER_STDBOOL
AC_C_INLINE
AC_TYPE_INT16_T
AC_TYPE_INT32_T
AC_TYPE_INT64_T
AC_TYPE_INT8_T
AC_TYPE_MODE_T
AC_TYPE_PID_T
AC_TYPE_SIZE_T
AC_TYPE_UINT16_T
AC_TYPE_UINT32_T
AC_TYPE_UINT64_T
AC_TYPE_UINT8_T
AC_CHECK_TYPES([ptrdiff_t])

# Checks for library functions.
AC_FUNC_FORK
AC_FUNC_MALLOC
AC_CHECK_FUNCS([atexit dup2 getcwd gethostname gettimeofday memmove select strerror strrchr strstr pipe2])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
