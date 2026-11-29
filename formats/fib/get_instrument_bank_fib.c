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
static instrument_bank_fib_t *get_instrument_bank_fib (const ins_bank_fib_t *src, char **error)
{
  bool result = true; // `false' on success, `true' on error
  instrument_bank_fib_t *dst = NULL;

  DBG_ENTER ("get_instrument_bank_fib");

  if ((dst = new_instrument_bank_fib (src->capacity, error)) == NULL) goto _exit;

  dst->count = 0; // do not rely on `src->count' - it's undefined

  for (uint_least16_t i = 0; i < src->capacity; i++)
  {
    dst->list[i].available = !Empty (&src->list[i].fm_data, sizeof (src->list[0].fm_data));

    // DOS file name
    strncpy (dst->list[i].dos_name, src->list[i].dos_name, min (sizeof (dst->list[0].dos_name) - 1, sizeof (src->list[0].dos_name)));
    dst->list[i].dos_name[sizeof (dst->list[0].dos_name) - 1] = '\0'; // terminate string

    // instrument name
    strncpy (dst->list[i].name, src->list[i].name, min (sizeof (dst->list[0].name) - 1, sizeof (src->list[0].name)));
    dst->list[i].name[sizeof (dst->list[0].name) - 1] = '\0'; // terminate string

    if (dst->list[i].available)
    {
      // data
      memset (&dst->list[i].ins, 0, sizeof (dst->list[0].ins));
      get_ins_data_fmk (&dst->list[i].ins, &src->list[i].fm_data);

      dst->count++;
    }
  }

  result = false;

_exit:
  if (result && (dst != NULL))
  {
    free_instrument_bank_fib (dst);
    dst = NULL;
  }

  DBG_LEAVE (); //EXIT //get_instrument_bank_fib
  return dst;
}
