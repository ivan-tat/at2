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
static instrument_bank_ibk_t *get_instrument_bank_ibk (const ins_bank_ibk_t *src, char **error)
{
  bool result = true; // `false' on success, `true' on error
  instrument_bank_ibk_t *dst = NULL;

  DBG_ENTER ("get_instrument_bank_ibk");

  if ((dst = new_instrument_bank_ibk (error)) == NULL) goto _exit;

  dst->count = 0;

  for (uint_least8_t i = 0; i < INSTRUMENT_BANK_CAPACITY_IBK; i++)
  {
    dst->list[i].available = !Empty (&src->data[i], sizeof (src->data[0]));

    // instrument name
    strncpy (dst->list[i].name, src->names[i], sizeof (dst->list[0].name));
    dst->list[i].name[sizeof (dst->list[0].name) - 1] = '\0'; // terminate string

    if (dst->list[i].available)
    {
      // data
      memset (&dst->list[i].ins, 0, sizeof (dst->list[0].ins));
      get_ins_data_standard (&dst->list[i].ins, &src->data[i].fm_data);

      dst->count++;
    }
  }

  result = false;

_exit:
  if (result && (dst != NULL))
  {
    free_instrument_bank_ibk (dst);
    dst = NULL;
  }

  DBG_LEAVE (); //EXIT //get_instrument_bank_ibk
  return dst;
}
