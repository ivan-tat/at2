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

#endif // !DEFINED(FORMATS_PATTERNS_H)
