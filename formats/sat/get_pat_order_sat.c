// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_pat_order_sat (tFIXED_SONGDATA *song,
                               const uint8_t *order, unsigned len, unsigned restart)
{
  unsigned i;

  if (len > PATTERN_ORDER_LEN) len = PATTERN_ORDER_LEN;

  for (i = 0; i < len; i++)
  {
    unsigned pat = order[i];

    if ((pat >= PATTERNS_MAX_SAT) || (pat >= PATTERNS_MAX))
      pat = PATTERN_ORDER_JUMP + 0; // acts as `stop'

    song->pattern_order[i] = pat;
  }

  if (i + 1 < len)
    song->pattern_order[i + 1] = PATTERN_ORDER_JUMP + (restart < len ? restart : 0);
}
