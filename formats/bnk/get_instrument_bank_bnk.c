// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// In:
//   * `error' may be NULL.
//
// On success:
//   * Returns a pointer to allocated structure.
//   * `*error' is untouched.
// On error:
//   * Returns NULL.
//   * `*error' (if `error' is set) is set to error description.
static instrument_bank_bnk_t *get_instrument_bank_bnk (const ins_bank_bnk_t *src, char **error)
{
  bool result = true; // `false' on success, `true' on error
  instrument_bank_bnk_t *dst = NULL;

  DBG_ENTER ("get_instrument_bank_bnk");

  if ((dst = new_instrument_bank_bnk (src->capacity, error)) == NULL) goto _exit;

  dst->count = 0;

  for (uint_least16_t i = 0; i < src->capacity; i++)
  {
    dst->list[i].available = src->names[i].usage_flag != false;

    // instrument name
    strncpy (dst->list[i].name, src->names[i].name, min (sizeof (dst->list[0].name) - 1, sizeof (src->names[0].name)));
    dst->list[i].name[sizeof (dst->list[0].name) - 1] = '\0'; // terminate string

    if (dst->list[i].available)
    {
      // data
      memset (&dst->list[i].ins, 0, sizeof (dst->list[0].ins));
      get_ins_data_bnk (&dst->list[i].ins, &src->data[i]);

      dst->count++;
    }
  }

  result = false;

_exit:
  if (result && (dst != NULL))
  {
    free_instrument_bank_bnk (dst);
    dst = NULL;
  }

  DBG_LEAVE (); //EXIT //get_instrument_bank_bnk
  return dst;
}
