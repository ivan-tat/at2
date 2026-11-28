// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  INS instrument file format
  Supported file format versions: all
  Filename extension: .ins
  Warning: no file signature available - use file extension instead.

  File structure:
    `ins_ins_t' (member `.name' is optional)

*****************************************************************************/

#pragma once

#ifndef FORMATS_INS_H
#define FORMATS_INS_H 1

#pragma pack(push, 1)

#define INSTRUMENT_NAME_MAX_INS 15

typedef char ins_name_ins_t[INSTRUMENT_NAME_MAX_INS];  // ASCIIZ

//get_ins_name_ins()

typedef struct {
  union {
    ins_fm_data_standard_t ins_fm_data_standard;
    ins_fm_data_sat_t ins_fm_data_sat;
    ins_data_hsc_t ins_data_hsc;
  } data;
  ins_name_ins_t name;  // optional
} ins_ins_t;

//load_instrument_ins()

#pragma pack(pop)

#endif // !DEFINED(FORMATS_INS_H)
