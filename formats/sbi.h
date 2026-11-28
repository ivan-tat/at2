// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  Sound Blaster Instrument file format
  Supported file format versions: all
  Filename extension: .sbi

  File structure:
    `ins_sbi_t'

*****************************************************************************/

#pragma once

#ifndef FORMATS_SBI_H
#define FORMATS_SBI_H 1

#pragma pack(push, 1)

#define ID_SBI MK_UINT32 ('S', 'B', 'I', '\x1A')

#define INSTRUMENT_NAME_MAX_SBI 32

typedef char ins_name_sbi_t[INSTRUMENT_NAME_MAX_SBI];

//get_ins_name_sbi()

typedef struct {
  uint32_t id;
  ins_name_sbi_t name;
  ins_fm_data_standard_t fm_data;
  uint8_t unused[5];
} ins_sbi_t;

//load_instrument_sbi()

#pragma pack(pop)

#endif  //!defined(FORMATS_SBI_H)
