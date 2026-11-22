// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_pat_event_sat_v1 (tCHUNK *dst, const pat_event_sat_v1_t *ev, unsigned note_inc)
{
  unsigned note, ins;

  memset (dst, 0, sizeof (*dst));

  note = ev->note;
  if ((note >= NOTE_PACK_SAT (0)) && (note <= NOTE_PACK_SAT (NOTE_MAX_SAT)))
  {
    note = NOTE_UNPACK_SAT (note) + note_inc;
    dst->note = note <= NOTE_MAX ? NOTE_PACK (note) : NOTE_EMPTY;
  }

  ins = ev->ins;
  if ((ins >= INS_PACK_SAT (0)) && (ins <= INS_PACK_SAT (INSTRUMENTS_MAX_SAT)))
  {
    ins = INS_UNPACK_SAT (ins);
    dst->instr_def = ins < INSTRUMENTS_MAX ? INS_PACK (ins) : INS_EMPTY;
  }

  get_pat_event_effect_sat (dst, ev->effect, ev->def1, ev->def2);
}
