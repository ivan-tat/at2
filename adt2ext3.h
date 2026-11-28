// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#ifndef ADT2EXT3_H
#define ADT2EXT3_H 1

#include "defines.h"
#include <stdbool.h>
#include <stdint.h>
#include "adt2unit.h"
#include "adt2keyb.h"

// HINT: (FPC) PACKRECORDS 1: Alignment of record elements (1)
#pragma pack(push, 1)

#include "formats/common.h"
#include "formats/songs.h"
#if !ADT2PLAY
#include "formats/patterns.h"

void set_default_ins_name_if_needed (temp_instrument_t *dst, const String *fname);

#include "formats/instruments.h"
#include "iloadins.h"

void apply_instrument (uint8_t idx, temp_instrument_t *src);

void test_instrument_alt (uint8_t chan, ExtKeyCode fkey,
                          bool loadMacros, bool bankSelector, bool loadArpVib,
                          uint8_t test_ins1, uint8_t test_ins2);
void test_instrument_alt2 (temp_instrument_t *src, uint8_t chan, ExtKeyCode fkey);
#endif // !ADT2PLAY

#pragma pack(pop)

#endif // !defined(ADT2EXT3_H)
