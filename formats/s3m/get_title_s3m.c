// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_title_s3m (tFIXED_SONGDATA *dst, title_s3m_t *src)
{
  String_t s, t;

  t = asciiz_string (StrToString ((String *)&s, (char *)src, sizeof (*src) - 1));
  s = truncate_string ((String *)&t);
  CopyString (dst->songname, (String *)&s, sizeof (dst->songname) - 1);
}
