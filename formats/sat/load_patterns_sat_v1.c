// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static bool load_patterns_sat_v1 (tFIXED_SONGDATA *song,
                                  unsigned count, unsigned note_inc,
                                  FILE *f,
                                  char **error)
{
  bool result = true;
  char *result_error = NULL;
  pattern_sat_v1_t *patterns = NULL;
  size_t size = sizeof (pattern_sat_v1_t) * count;
  const pat_event_sat_v1_t *event;

  if ((patterns = malloc (size)) == NULL) goto _err_malloc;
  if (fread (patterns, size, 1, f) == 0) goto _err_fread;

  event = &(*patterns)[0][0];
  for (unsigned pat = 0; pat < count; pat++)
    if (touch_pattern (song, pat))
    {
      tRAW_PATTERN_DATA *pat_data = get_pattern_data (song, pat);

      for (unsigned line = 0; line < PATTERN_LEN_SAT; line++)
        for (unsigned chan = 0; chan < CHANNELS_MAX_SAT; chan++)
        {
          get_pat_event_sat_v1 (&(*pat_data)[chan][line], event, note_inc);
          event++;
        }
    }

  result = false;

_exit:
  if (patterns != NULL) free (patterns);
  if (result && (error != NULL)) *error = result_error;

  return result;

_err_malloc:
  result_error = "Memory allocation failed";
  goto _exit;

_err_fread:
  result_error = "Failed to read input file";
  goto _exit;
}
