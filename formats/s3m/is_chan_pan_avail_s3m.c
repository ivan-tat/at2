// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static bool is_chan_pan_avail_s3m (uint8_t *set, uint8_t *pan, unsigned count)
{
  for (unsigned i = 0; i < count; i++)
    if (is_chan_used_s3m (set[i]))
    {
      if ((set[i] & CHAN_TYPE_MASK_S3M) < 16) return true;  // left or right sample channel
      else if (pan[i] & CHAN_PAN_SET_S3M) return true;
    }

  return false;
}
