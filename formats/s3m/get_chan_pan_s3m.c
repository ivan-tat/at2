// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void get_chan_pan_s3m (tFIXED_SONGDATA *song,
                              const uint8_t *set, const uint8_t *pan, unsigned count)
{
  for (unsigned i = 0; i < count; i++)
  {
    uint8_t x;

    if (is_chan_used_s3m (set[i]))
    {
      if (pan[i] & CHAN_PAN_SET_S3M)
      {
        x = pan[i] & CHAN_PAN_MASK_S3M;
        if      (x < 7)   x = 1;  // 0..6 -> left
        else if (x <= 8)  x = 0;  // 7..8 -> center
        else              x = 2;  // 9..15 -> right
      }
      else
      {
        x = set[i] & CHAN_TYPE_MASK_S3M;
        if      (x < 8)   x = 1;  // 8 left sample channels -> left
        else if (x < 16)  x = 2;  // 8 right sample channels -> right
        else              x = 0;  // 14 Adlib channels -> center
      }
    }
    else
      x = 0; // center

    song->lock_flags[i] = (song->lock_flags[i] & ~0x03) | x;
  }
}
