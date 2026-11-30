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
instrument_bank_ibk_t *new_instrument_bank_ibk (char **error)
{
  bool result = true; // `false' on success, `true' on error
  char *result_error = NULL;
  instrument_bank_ibk_t *self = NULL;

  if ((self = malloc (sizeof (*self))) == NULL) goto _err_malloc;

  self->count = 0;
  memset (self->list, 0, sizeof (self->list));
  result = false;

_exit:
  if (result && (error != NULL)) *error = result_error;

  return self;

_err_malloc:
  result_error = "Memory allocation failed";
  goto _exit;
}
