// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in `adt2ext3.h'

#pragma once

#ifndef FORMATS_PATTERNS_H
#define FORMATS_PATTERNS_H 1

int8_t load_pattern_a2p (const String *_fname, progress_callback_t *progress, uint8_t *state, char **error);

#if !ADT2PLAY
int8_t save_pattern_a2p (const String *_fname, tFIXED_SONGDATA *song, unsigned idx, progress_callback_t *progress, char **error);
#endif // !ADT2PLAY

#endif // !DEFINED(FORMATS_PATTERNS_H)
