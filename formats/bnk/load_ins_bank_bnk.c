// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// In:
//   * `error' may be NULL.
//
// On success:
//   * Returns 0.
//   * `*dst' holds the data.
//   * `error' is untouched.
// On error:
//   * Returns:
//     -1: open/read error.
//     -2: unknown file format.
//     -3: unsupported file format version.
//     -4: format is supported.
//   * `dst' is untouched.
//   * `error' (if set) is set to error description.
static int8_t load_ins_bank_bnk (ins_bank_bnk_t **dst, const String *_fname, char **error)
{
  bool result = -1;
  char *result_error = NULL;
  ins_bank_bnk_t *ins_bank = NULL;
  FILE *f = NULL;
  size_t names_size;
  header_bnk_t header;
  uint16_t capacity;
  char fname[255+1];

  DBG_ENTER ("load_ins_bank_bnk");

  StringToStr (fname, _fname, sizeof (fname) - 1);
  if ((f = fopen (fname, "rb")) == NULL) goto _err_fopen;

  if (fread (&header, sizeof (header), 1, f) == 0) goto _err_fread;

  result = -2;

  if (memcmp (header.id, id_bnk, sizeof (header.id)) != 0) goto _err_format;

  result = -3;

  if ((header.fver_major != 1) || (header.fver_minor != 0)) goto _err_version;
  //header.entries_used = uint16_LE (header.entries_used);
  header.total_entries = uint16_LE (header.total_entries);
  header.name_offset = uint32_LE (header.name_offset);
  header.data_offset = uint32_LE (header.data_offset);

  result = -2;

  if (header.total_entries < header.entries_used) goto _err_header;
  if (header.total_entries == 0) goto _err_empty;

  result = -4;

  capacity = header.total_entries <= MAX_TIMBRES ? header.total_entries : MAX_TIMBRES;
  if ((ins_bank = new_ins_bank_bnk (capacity, error)) == NULL) goto _exit;

  if (fseek (f, header.name_offset, SEEK_SET) != 0) goto _err_fread;
  names_size = sizeof (ins_name_bnk_t) * capacity;
  if (fread (ins_bank->names, names_size, 1, f) == 0) goto _err_fread;

  ins_bank->count = 0;
  for (uint_least16_t i = 0; i < capacity; i++)
  {
    if (fseek (f, header.data_offset + sizeof (ins_data_bnk_t) * ins_bank->names[i].data_index, SEEK_SET) != 0) goto _err_fread;
    if (fread (&ins_bank->data[i], sizeof (ins_data_bnk_t), 1, f) == 0) goto _err_fread;

    if (ins_bank->names[i].usage_flag) ins_bank->count++;
  }

  result = 0;

_exit:
  if (f != NULL) fclose (f);
  if (!result) *dst = ins_bank;
  else
  {
    if (ins_bank != NULL)
    {
      free_ins_bank_bnk (ins_bank);
      ins_bank = NULL;
    }
    if (error != NULL) *error = result_error;
  }

  DBG_LEAVE (); //EXIT //load_ins_bank_bnk
  return result;

_err_fopen:
  result_error = "Failed to open input file";
  goto _exit;

_err_fread:
  result_error = "Failed to read input file";
  goto _exit;

_err_format:
  result_error = "Unknown file format";
  goto _exit;

_err_version:
  result_error = "Unknown file format version";
  goto _exit;

_err_header:
  result_error = "Bad file header";
  goto _exit;

_err_empty:
  result_error = "No instruments in file";
  goto _exit;
}
