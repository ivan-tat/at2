// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_ins_data_standard (tADTRACK2_INS *dst, const ins_fm_data_standard_t *src)
{
  get_ins_fm_data_standard (&dst->fm_data, src);
  dst->panning    = 0; // N/A
  dst->fine_tune  = 0; // N/A
}
