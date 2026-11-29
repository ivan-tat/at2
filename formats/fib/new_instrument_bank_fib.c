// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// In:
//   `capacity': 1..MAX_TIMBRES
//   * `error' may be NULL.
//
// On success:
//   * Returns a pointer to allocated structure.
//   * `*error' is untouched.
// On error:
//   * Returns NULL.
//   * `*error' (if `error' is set) is set to error description.
instrument_bank_fib_t *new_instrument_bank_fib (uint16_t capacity, char **error)
{
  bool result = true; // `false' on success, `true' on error
  char *result_error = NULL;
  instrument_bank_fib_t *self = NULL;

  if ((self = malloc (sizeof (*self))) == NULL) goto _err_malloc;

  self->capacity = 0;
  self->count = 0;
  self->list = NULL;

  if (capacity != 0)
  {
    if ((self->list = malloc (sizeof (self->list[0]) * capacity)) == NULL) goto _err_malloc;

    self->capacity = capacity;
  }

  result = false;

_exit:
  if (result)
  {
    if (self != NULL)
    {
      free (self);
      self = NULL;
    }
    if (error != NULL) *error = result_error;
  }

  return self;

_err_malloc:
  result_error = "Memory allocation failed";
  goto _exit;
}
