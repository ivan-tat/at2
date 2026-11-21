// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_ins_name_s3m (tINSTR_NAME *dst, ins_title_s3m_t *src_title, ins_dosname_s3m_t *src_dosname)
{
  String_t s;

  if (Length (*dst) > 9) SetLength (*dst, 9); // skip first 9 characters
  s = truncate_string (StrToString ((String *)&s, (char *)src_title, sizeof (*src_title) - 1));
  if (s.len == 0)
    s = truncate_string (StrToString ((String *)&s, (char *)src_dosname, sizeof (*src_dosname)/*-1*/));
  AppendString ((String *)dst, (String *)&s, sizeof (*dst) - 1);
}
