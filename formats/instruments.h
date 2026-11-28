// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in `adt2ext3.h'

#pragma once

#ifndef FORMATS_INSTRUMENTS_H
#define FORMATS_INSTRUMENTS_H 1

int8_t load_instrument_a2i (temp_instrument_t *dst, const String *fname, bool swap_ins, progress_callback_t *progress, char **error);
int8_t load_instrument_a2f (temp_instrument_t *dst, const String *fname, bool swap_ins, progress_callback_t *progress, char **error);
int8_t load_instrument_cif (temp_instrument_t *dst, const String *fname, progress_callback_t *progress, char **error);
int8_t load_instrument_fin (temp_instrument_t *dst, const String *fname, progress_callback_t *progress, char **error);
int8_t load_instrument_ins (temp_instrument_t *dst, const String *fname, progress_callback_t *progress, char **error);
int8_t load_instrument_sbi (temp_instrument_t *dst, const String *fname, progress_callback_t *progress, char **error);
int8_t load_instrument_sgi (temp_instrument_t *dst, const String *fname, progress_callback_t *progress, char **error);

#endif // !defined(FORMATS_INSTRUMENTS_H)
