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

#pragma once

#include <print>
#include "util/io.h"

#define RETURN_IF(con, ...) \
do { \
if ((con)) \
{ \
    std::println(__VA_ARGS__); \
    return -1; \
} \
} while (0)

#define D_RETURN_IF(con, ...) \
do { \
if ((con)) \
{ \
    ov4::logger(__VA_ARGS__); \
    return -1; \
} \
} while (0)
