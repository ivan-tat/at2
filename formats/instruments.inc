// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

// This file is included in "adt2ext3.pas" in interface section

function load_instrument_a2i (var dst: temp_instrument_t; fname: String; swap_ins: Boolean; progress: progress_callback_p; var error: PChar): Shortint; cdecl; external;
function load_instrument_a2f (var dst: temp_instrument_t; fname: String; swap_ins: Boolean; progress: progress_callback_p; var error: PChar): Shortint; cdecl; external;
function load_instrument_cif (var dst: temp_instrument_t; fname: String; progress: progress_callback_p; var error: PChar): Shortint; cdecl; external;
function load_instrument_fin (var dst: temp_instrument_t; fname: String; progress: progress_callback_p; var error: PChar): Shortint; cdecl; external;
function load_instrument_ins (var dst: temp_instrument_t; fname: String; progress: progress_callback_p; var error: PChar): Shortint; cdecl; external;
function load_instrument_sbi (var dst: temp_instrument_t; fname: String; progress: progress_callback_p; var error: PChar): Shortint; cdecl; external;
function load_instrument_sgi (var dst: temp_instrument_t; fname: String; progress: progress_callback_p; var error: PChar): Shortint; cdecl; external;
