// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

/*****************************************************************************

  SGI instrument file format
  Supported file format versions: all
  Filename extension: .sgi
  Warning: no file signature available - use file extension instead.

  File structure:
    `ins_fm_data_sgi_t'

*****************************************************************************/

#pragma once

#ifndef FORMATS_SGI_H
#define FORMATS_SGI_H 1

#pragma pack(push, 1)

typedef struct {
  struct {
    uint8_t
      attack,   // bits 3..0
      decay,    // bits 3..0
      sustain,  // bits 3..0
      release,  // bits 3..0
      waveform, // bits 1..0
      mfmult,   // bits 3..0
      ksl,      // bits 1..0
      volume,   // bits 5..0
      ksr,      // bit  0
      tremolo,  // bit  0
      vibrato,  // bit  0
      eg_type;  // bit  0
  } m, c;
  uint8_t
    feedback,   // bits 2..0
    fm;         // bit  0
} ins_fm_data_sgi_t;

//get_ins_fm_data_sgi()
//get_ins_data_sgi()
//load_instrument_sgi()

#pragma pack(pop)

#endif  //!defined(FORMATS_SGI_H)
