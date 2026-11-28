// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_ins_data_bnk (tADTRACK2_INS *ins, const ins_data_bnk_t *src)
{
  get_ins_fm_data_bnk (&ins->fm_data, &src->fm_data);
  ins->panning    = 0; // N/A
  ins->fine_tune  = 0; // N/A
  ins->perc_voice = (src->voice_num >= 6) && (src->voice_num <= 10) ? src->voice_num - 6 + 1 : 0;
}
