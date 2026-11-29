// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  FM-Kingtracker instrument bank file format
  Supported file format versions: all
  Filename extension: .fib
  All values are little-endian.

  File structure:
    `header_fib_t'
    `ins_fmk_t[header_fib_t.count]'

*****************************************************************************/

#pragma once

#ifndef FORMATS_FIB_H
#define FORMATS_FIB_H 1

#pragma pack(push, 1)

#define ID_FIB MK_UINT32 ('F', 'I', 'B', '\xF4')

typedef struct {
  uint32_t id;
  uint16_t count;
} header_fib_t;

typedef struct {
  uint16_t capacity;
  uint16_t count;
  ins_fmk_t *list;
} ins_bank_fib_t;

//new_ins_bank_fib()
//free_ins_bank_fib()
//load_ins_bank_fib()

//get_instrument_bank_fib()

#pragma pack(pop)

#endif  // !defined(FORMATS_FIB_H)
