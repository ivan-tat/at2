// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_ins_name_bnk (tINSTR_NAME *dst, ins_name_bnk_t *src)
{
  String_t s, t;

  if (Length (*dst) > 9) SetLength (*dst, 9); // skip first 9 characters
  StrToString ((String *)&s, src->name, sizeof (s) - 1);
  t = asciiz_string ((String *)&s);
  s = CutStr ((String *)&t);
  AppendString ((String *)dst, (String *)&s, sizeof (*dst) - 1);
}
