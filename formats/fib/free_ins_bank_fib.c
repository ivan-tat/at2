// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

static void free_ins_bank_fib (ins_bank_fib_t *self)
{
  if (self->list != NULL) free (self->list);
  free (self);
}
