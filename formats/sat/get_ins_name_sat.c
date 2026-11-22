// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// idx: 0..INSTRUMENTS_MAX_SAT-1
static void get_ins_name_sat (tINSTR_NAME *dst, ins_names_sat_t *ins_names, unsigned idx)
{
  String_t s; // at most INS_NAME_LEN_SAT characters
  unsigned cur_ins = 0;
  mem_stream_t stream;

  if (Length (*dst) > 9) SetLength (*dst, 9); // keep first 9 characters

  s.len = 0;
  set_mem_stream (&stream, ins_names, sizeof (*ins_names));

  while (stream.curptr < stream.endptr)
  {
    uint8_t c;

    if (read_bytes (&c, sizeof (c), &stream)) break;
    if (c == 16) cur_ins++;
    if (cur_ins == idx + 1)
    {
      if (stream.curptr < stream.endptr)
      {
        do
        {
          if (read_bytes (&c, sizeof (c), &stream)) break;
          if (c >= '\x20') s.str[s.len++] = c;
        } while ((stream.curptr < stream.endptr) && (c >= '\x20') && (s.len < INS_NAME_LEN_SAT));
      }
      break;
    }
  }

  s = truncate_string ((String *)&s);
  AppendString ((String *)dst, (String *)&s, sizeof (*dst) - 1);
}
