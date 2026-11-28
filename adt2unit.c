// This file is part of Adlib Tracker II (AT2).
//
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: 2014-2026 The Adlib Tracker 2 Authors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "defines.h"
#include "platform.h"
#include "debug.h"
#include <inttypes.h>
#include <math.h>
#if !ADT2PLAY
#include <stdio.h>
#endif // !ADT2PLAY
#include <string.h>
#include <time.h>
#if GO32
#include <stdlib.h>
#include <dos.h>
#include "go32/adt2dpmi.h"
#include "go32/iss_tim.h"
#if !ADT2PLAY
#include "go32/mouse.h"
#endif // !ADT2PLAY
#else // !GO32
#include <SDL/SDL_timer.h>
#if USE_FPC
#include "SDL/SDL_timer_fix.h"
#endif // USE_FPC
#endif // !GO32
#include "go32/PIT/PIT_consts.h"
#include "stringio.h"
#include "adt2keyb.h"
#include "adt2opl3.h"
#if !ADT2PLAY
#include "adt2sys.h"
#include "adt2ext2.h"
#include "adt2extn.h"
#include "parserio.h"
#include "txtscrio.h"
#include "dialogio.h"
#endif // !ADT2PLAY
#include "adt2unit.h"

// HINT: (FPC) S-: Stack checking (off)
// HINT: (FPC) Q-: Overflow checking (off)
// HINT: (FPC) R-: Range checking (off)
// HINT: (FPC) V-: Var-string checking (off)
// HINT: (FPC) B-: Complete boolean evaluation (off)
// HINT: (FPC) X+: Extended syntax (ON)
// HINT: (FPC) PACKRECORDS 1: Alignment of record elements (1)
#pragma pack(push, 1)

#if GO32
#define PAREA ADT2UNIT
PAREA_START (CONST)
PAREA_START (DATA)
PAREA_START (BSS)
PAREA_START (CODE)
#endif // !GO32

#include "typcons1.c"
#if !ADT2PLAY
#include "typcons2.c"
#endif // !ADT2PLAY

uint16_t IRQ_freq          = MIN_IRQ_FREQ;
int16_t  IRQ_freq_shift    = 0;
uint8_t  tempo             = 50;
uint8_t  speed             = 6;
uint16_t macro_speedup     = 1;
bool     timer_initialized = false;
#if GO32
static void (*timer_poll_proc_ptr) (void) = NULL;
#else // !GO32
/*static*/ void (*timer_handler) (void) = NULL;
/*static*/ SDL_TimerID TimerID = NULL;
/*static*/ int32_t _interval = 1000 / 50; // 1000 ms / Hz
#endif // !GO32
#if !ADT2PLAY
bool     repeat_pattern    = false;
#endif // !ADT2PLAY
bool     fast_forward      = false;
#if !ADT2PLAY
bool     _rewind           = false;
#endif // !ADT2PLAY
bool     pattern_break     = false;
#if ADT2PLAY
bool     pattern_break_loop = false;
bool     pattern_break_docmd = false;
uint8_t  pattern_break_oldord = BYTE_NULL;
#endif // ADT2PLAY
bool     pattern_delay     = false;
uint8_t  next_line         = 0;
#if !ADT2PLAY
uint8_t  start_order       = BYTE_NULL;
uint8_t  start_pattern     = BYTE_NULL;
uint8_t  start_line        = BYTE_NULL;
#endif // !ADT2PLAY
bool     replay_forbidden  = true;
#if !ADT2PLAY
bool     single_play       = false;
bool     calibrating       = false;
bool     no_status_refresh = false;
bool     do_synchronize    = false;
bool     space_pressed     = false;
bool     module_archived   = false;
bool     force_scrollbars  = false;
bool     no_sync_playing   = false;
bool     no_step_debugging = false;
bool     play_single_patt  = false;
bool     no_trace_pattord  = false;
bool     skip_macro_flag   = false;
#endif // !ADT2PLAY
uint8_t  max_patterns      = 128;
#if !ADT2PLAY
bool     jump_mark_mode    = false;
#endif // !ADT2PLAY
bool     force_macro_keyon = false;
#if !ADT2PLAY
bool     ins_trailing_flag = false;
#endif // !ADT2PLAY

const uint8_t def_vibtrem_speed_factor = 1;
const uint8_t def_vibtrem_table_size = 32;
const uint8_t def_vibtrem_table[256] = {
    0,  24,  49,  74,  97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253,
  255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120,  97,  74,  49,  24,
    0,  24,  49,  74,  97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253,
  255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120,  97,  74,  49,  24,
    0,  24,  49,  74,  97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253,
  255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120,  97,  74,  49,  24,
    0,  24,  49,  74,  97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253,
  255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120,  97,  74,  49,  24,
    0,  24,  49,  74,  97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253,
  255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120,  97,  74,  49,  24,
    0,  24,  49,  74,  97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253,
  255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120,  97,  74,  49,  24,
    0,  24,  49,  74,  97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253,
  255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120,  97,  74,  49,  24,
    0,  24,  49,  74,  97, 120, 141, 161, 180, 197, 212, 224, 235, 244, 250, 253,
  255, 253, 250, 244, 235, 224, 212, 197, 180, 161, 141, 120,  97,  74,  49,  24
};

uint8_t vibtrem_speed_factor;
uint8_t vibtrem_table_size; // FIXME: 256 is truncated to 0
uint8_t vibtrem_table[256];

tVIBRATO_TREMOLO_TABLE vibr_table;
tVIBRATO_TREMOLO_TABLE vibr_table2;
tVIBRATO_TREMOLO_TABLE trem_table;
tVIBRATO_TREMOLO_TABLE trem_table2;

#if !ADT2PLAY
void (*macro_preview_indic_proc) (uint8_t state) = NULL;

int32_t seconds_counter = 0;
int32_t hundereds_counter = 0;
bool    really_no_status_refresh = false;
#endif // !ADT2PLAY

tFM_PARAMETER_TABLE
           fmpar_table  [20];
bool       volume_lock  [20];
bool       vol4op_lock  [20];
uint16_t   volume_table [20];
uint16_t   vscale_table [20];
bool       peak_lock    [20];
bool       pan_lock     [20];
uint8_t    modulator_vol[20];
uint8_t    carrier_vol  [20];
#if ADT2PLAY
tDECAY_BAR decay_bar    [DECAY_BARS];
#else // !ADT2PLAY
tDECAY_BAR decay_bar    [20];
tVOLUM_BAR volum_bar    [20];
bool       channel_flag [20];
#endif // !ADT2PLAY
tCHUNK     event_table  [20];
uint8_t    voice_table  [20];
uint16_t   freq_table   [20];
uint16_t   zero_fq_table[20];
uint16_t   effect_table [20];
uint16_t   effect_table2[20];
uint8_t    fslide_table [20];
uint8_t    fslide_table2[20];
uint16_t   glfsld_table [20];
uint16_t   glfsld_table2[20];
struct porta_table_t
           porta_table  [20],
           porta_table2 [20];
bool       portaFK_table[20];
struct arpgg_table_t
           arpgg_table  [20],
           arpgg_table2 [20];
uint8_t    retrig_table [20];
uint8_t    retrig_table2[20];
struct tremor_table_t
           tremor_table [20],
           tremor_table2[20];
uint8_t    panning_table[20];
uint16_t   last_effect  [20];
uint16_t   last_effect2 [20];
uint8_t    volslide_type[20];
bool       event_new    [20];
#if !ADT2PLAY
uint16_t   freqtable2   [20];
#endif // !ADT2PLAY
uint8_t    notedel_table[20];
uint8_t    notecut_table[20];
int8_t     ftune_table  [20];
bool       keyoff_loop  [20];
struct macro_table_t
           macro_table  [20];
uint8_t    loopbck_table[20];
uint8_t    loop_table   [20][256];

uint8_t misc_register;
#if !ADT2PLAY
uint8_t ai_table[255];
#endif // !ADT2PLAY

uint8_t  overall_volume = 63;
uint8_t  global_volume = 63;
uint8_t  fade_out_volume = 63;
int32_t  playback_speed_shift = 0;
tPLAY_STATUS play_status = isStopped;
#if !ADT2PLAY
uint8_t  chan_pos = 1;
uint8_t  chpos = 1;
uint8_t  transpos = 1;
uint8_t  track_chan_start = 1;
uint8_t  nm_track_chan = 1;
uint16_t play_pos_buf[9] = { 0, };
uint8_t  rec_correction = 0;
#endif // !ADT2PLAY

uint8_t current_order = 0;
uint8_t current_pattern = 0;
uint8_t current_line = 0;
uint8_t current_tremolo_depth = 0;
uint8_t current_vibrato_depth = 0;
#if !ADT2PLAY
uint8_t current_inst = 1;
uint8_t current_octave = 4;

String adt2_title[37][18+1];
#endif // !ADT2PLAY

String songdata_source[255+1];
#if !ADT2PLAY
String instdata_source[255+1];
#endif // !ADT2PLAY
String songdata_title [255+1];

#if !ADT2PLAY
uint32_t songdata_crc, songdata_crc_ord;
temp_instrument_t temp_instrument;
uint8_t pattord_page;
uint8_t pattord_hpos;
uint8_t pattord_vpos;
uint8_t instrum_page;
uint8_t pattern_patt;
uint8_t pattern_page;
uint8_t pattern_hpos;
#endif // !ADT2PLAY
bool    limit_exceeded;
#if !ADT2PLAY
uint8_t load_flag;
#endif // !ADT2PLAY
bool    reset_chan      [20];
#if !ADT2PLAY
bool    reset_adsrw     [20];
bool    ignore_note_once[20];
bool    track_notes_ins;
bool    seek_pattern_break;
#endif // !ADT2PLAY

bool    speed_update, lockvol, panlock, lockVP;
uint8_t tremolo_depth, vibrato_depth;
bool    volume_scaling, percussion_mode;
uint8_t last_order;

tGENERIC_IO_BUFFER buf1;
tGENERIC_IO_BUFFER buf2;

tPATTERNS_DATA *pattdata = NULL;

tOLD_VARIABLE_DATA1 old_hash_buffer;
tOLD_VARIABLE_DATA2 hash_buffer;
tOLD_FIXED_SONGDATA old_songdata;

tFIXED_SONGDATA songdata;
#if !ADT2PLAY
tFIXED_SONGDATA songdata_bak;
tFIXED_SONGDATA temp_songdata;
tCLIPBOARD      clipboard;
#endif // !ADT2PLAY
/*
void *ptr_songdata      = &songdata;
void *ptr_songdata_bak  = &songdata_bak;
void *ptr_temp_songdata = &temp_songdata;
void *ptr_clipboard     = &clipboard;
*/
#if ADT2PLAY
int32_t song_timer = 0;
int32_t song_timer_tenths = 0;
#else // !ADT2PLAY
int32_t song_timer;
int32_t song_timer_tenths;
#endif // !ADT2PLAY
int32_t timer_temp;
int32_t ticks, tick0, tickD, tickXF;
double  time_playing;
#if !ADT2PLAY
double  time_playing0;
#endif // !ADT2PLAY

#if !ADT2PLAY
#if GO32
int32_t  timer_determinator = 1;
int32_t  timer_det2 = 1;
uint16_t scr_scroll_x = 0;
uint16_t old_scr_scroll_x = 0;
uint16_t scr_scroll_y = 0;
uint16_t old_scr_scroll_y = 0;
#else // !GO32
uint16_t screen_scroll_offset = 0;
#endif // !GO32

uint8_t  common_flag_backup;
bool     volume_scaling_backup;
tCHUNK   event_table_backup  [20];
uint16_t freq_table_backup   [20];
uint16_t freqtable2_backup   [20];
bool     keyoff_loop_backup  [20];
bool     channel_flag_backup [20];
tFM_PARAMETER_TABLE
         fmpar_table_backup  [20];
uint16_t volume_table_backup [20];
bool     pan_lock_backup     [20];
bool     volume_lock_backup  [20];
bool     peak_lock_backup    [20];
uint8_t  panning_table_backup[20];
uint8_t  voice_table_backup  [20];
uint8_t  flag_4op_backup;
struct status_backup_t status_backup;

#include "adt2unit/set_default_ins_name_if_needed.c"
#include "adt2unit/apply_instrument.c"

#include "adt2unit/set_pattern_data.c"
#include "adt2unit/set_pattern_name.c"
#include "adt2unit/is_pattern_marked.c"
#endif // !ADT2PLAY
#include "adt2unit/pattern_avail.c"
#include "adt2unit/get_pattern_data.c"
#include "adt2unit/touch_pattern.c"
#include "adt2unit/get_chunk.c"
#include "adt2unit/put_chunk.c"

#if !ADT2PLAY
#include "adt2unit/board_get_pos.c"
#endif // !ADT2PLAY

#define FreqStart 0x156
#define FreqEnd   0x2AE
#define FreqRange (FreqEnd - FreqStart)

#include "adt2unit/nFreq.c"
#include "adt2unit/calc_freq_shift_up.c" // HINT: static
#include "adt2unit/calc_freq_shift_down.c" // HINT: static
#include "adt2unit/calc_vibtrem_shift.c" // HINT: static
#include "adt2unit/change_freq.c"
#include "adt2unit/ins_parameter.c"
#include "adt2unit/is_chan_adsr_data_empty.c"
#include "adt2unit/is_ins_adsr_data_empty.c"
#include "adt2unit/is_data_empty.c" // HINT: static
#include "adt2unit/min.c"
#include "adt2unit/max.c"
#include "adt2unit/concw.c"
#include "adt2unit/synchronize_song_timer.c" // HINT: static
#include "adt2unit/change_frequency.c"
#include "adt2unit/update_timer.c"
#include "adt2unit/update_playback_speed.c" // HINT: static
#include "adt2unit/key_on.c"
#include "adt2unit/key_off.c"
#include "adt2unit/release_sustaining_sound.c"
#include "adt2unit/scale_volume.c"
#include "adt2unit/_4op_data_flag.c" // HINT: static
#include "adt2unit/_4op_vol_valid_chan.c" // HINT: static
#include "adt2unit/set_ins_volume.c"
#include "adt2unit/set_volume.c" // HINT: static (used in `set_ins_volume_4op')
#include "adt2unit/set_ins_volume_4op.c" // HINT: static
#include "adt2unit/reset_ins_volume.c" // HINT: static
#include "adt2unit/set_ins_data.c"
#include "adt2unit/update_modulator_adsrw.c"
#include "adt2unit/update_carrier_adsrw.c"
#include "adt2unit/update_fmpar.c"
#if !ADT2PLAY
#include "adt2unit/reset_chan_data.c"
#endif // !ADT2PLAY
#include "adt2unit/init_macro_table.c"
#include "adt2unit/output_note.c"
#include "adt2unit/generate_custom_vibrato.c" // HINT: static
/*static*/ void update_fine_effects (uint8_t chan); // forward
void play_line (void);
#include "adt2unit/portamento_up.c" // HINT: static
#include "adt2unit/portamento_down.c" // HINT: static
#include "adt2unit/macro_vibrato__porta_up.c" // HINT: static
#include "adt2unit/macro_vibrato__porta_down.c" // HINT: static
#include "adt2unit/tone_portamento.c" // HINT: static
#include "adt2unit/tone_portamento2.c" // HINT: static
#include "adt2unit/slide_carrier_volume_up.c" // static, used in `slide_volume_up'
#include "adt2unit/slide_modulator_volume_up.c" // static, used in `slide_volume_up'
#include "adt2unit/slide_volume_up.c" // HINT: static
#include "adt2unit/slide_carrier_volume_down.c" // static, used in `slide_volume_down'
#include "adt2unit/slide_modulator_volume_down.c" // static, used in `slide_volume_down'
#include "adt2unit/slide_volume_down.c" // HINT: static
#include "adt2unit/volume_slide.c" // HINT: static
#include "adt2unit/global_volume_slide.c" // HINT: static
#include "adt2unit/arpeggio.c" // HINT: static, defines `arpgg_state[]'
#include "adt2unit/arpeggio2.c" // HINT: static, uses `arpgg_state[]'
#include "adt2unit/vibrato.c" // HINT: static
#include "adt2unit/vibrato2.c" // HINT: static
#include "adt2unit/tremolo.c" // HINT: static
#include "adt2unit/tremolo2.c" // HINT: static
#include "adt2unit/update_effects.c" // HINT: static
#include "adt2unit/update_fine_effects.c" // HINT: static
#include "adt2unit/update_extra_fine_effects.c" // HINT: static
#include "adt2unit/calc_following_order.c"
#include "adt2unit/calc_order_jump.c"
#include "adt2unit/update_song_position.c"
#include "adt2unit/poll_proc.c"
#include "adt2unit/macro_poll_proc.c"
#include "adt2unit/set_global_volume.c"
#if ADT2PLAY
#include "adt2unit/set_overall_volume.c"
#endif // ADT2PLAY
#if !ADT2PLAY
#if GO32
#include "adt2unit/go32/update_mouse_position.c" // static
#endif // GO32
#include "adt2unit/synchronize_screen.c" // HINT: static
#endif // !ADT2PLAY
#include "adt2unit/_macro_speedup.c"
#include "adt2unit/timer_poll_proc.c" // static

#if GO32

PAREA_END (CODE)

#include "adt2unit/go32/TimerSetup.c"
#include "adt2unit/go32/TimerDone.c" // HINT: static
#if !ADT2PLAY
#include "adt2unit/go32/TimerInstallHandler.c" // HINT: static
#include "adt2unit/go32/TimerRemoveHandler.c" // HINT: static
#endif // !ADT2PLAY

#else // !GO32

#include "adt2unit/sdl/TimerSetup.c"
#include "adt2unit/sdl/TimerDone.c" // HINT: static
#if !ADT2PLAY
#include "adt2unit/sdl/TimerInstallHandler.c" // HINT: static
#include "adt2unit/sdl/TimerRemoveHandler.c" // HINT: static
#endif // !ADT2PLAY

#endif // !GO32

#include "adt2unit/init_timer_proc.c"
#include "adt2unit/done_timer_proc.c"

#if !ADT2PLAY
#include "realtime.c"
#endif // !ADT2PLAY

#include "adt2unit/calc_pattern_pos.c"
#if !ADT2PLAY
#include "adt2unit/update_status.c" // static, used in `calibrate_player'
#include "adt2unit/calibrate_player.c"
#endif // !ADT2PLAY
#include "adt2unit/init_buffers.c"
#include "adt2unit/init_player.c"
#if !ADT2PLAY
#include "adt2unit/reset_player.c"
#endif // !ADT2PLAY
#include "adt2unit/start_playing.c"
#include "adt2unit/stop_playing.c"
#include "adt2unit/calc_max_speedup.c"
#if !ADT2PLAY
#include "adt2unit/calc_bpm_speed.c"
#include "adt2unit/calc_realtime_bpm_speed.c"
#include "adt2unit/get_chanpos.c"
#include "adt2unit/get_chanpos2.c"
#include "adt2unit/count_channel.c"
#include "adt2unit/count_pos.c"
#include "adt2unit/count_instruments.c"
#include "adt2unit/count_patterns.c"
#endif // !ADT2PLAY
#include "adt2unit/count_order.c"
#include "adt2unit/init_old_songdata.c"
#include "adt2unit/init_songdata.c"
#if !ADT2PLAY
#include "adt2unit/update_instr_data.c"
#include "adt2unit/load_instrument.c"
#endif // !ADT2PLAY
#include "adt2unit/is_4op_chan.c"

#if !ADT2PLAY
uint8_t block_xstart = 1;
uint8_t block_ystart = 0;

uint8_t block_x0 = 0;
uint8_t block_y0 = 1;
uint8_t block_x1 = 0;
uint8_t block_y1 = 1;

#include "adt2unit/is_in_block.c"
#include "adt2unit/fade_out_playback.c"
#endif // !ADT2PLAY

int32_t ticklooper = 0;
int32_t macro_ticklooper = 0;
#if ADT2PLAY
int32_t timer_ticklooper = 0;
int32_t timer_200hz_counter = 0;
int32_t timer_50hz_counter = 0;
int32_t timer_20hz_counter = 0;
bool    timer_200hz_flag = false;
bool    timer_50hz_flag = false;
bool    timer_20hz_flag = false;
#endif // ADT2PLAY

#if !ADT2PLAY
#include "adt2unit/realtime_gfx_poll_proc.c"

int32_t bank_position_list_size = 0;
struct bank_position_list_t bank_position_list[MAX_NUM_BANK_POSITIONS]; // HINT: (FPC) start index 1

#include "adt2unit/get_bank_position.c"
#include "adt2unit/add_bank_position.c"
#endif // !ADT2PLAY

#if GO32
PAREA_END (CONST)
PAREA_END (DATA)
PAREA_END (BSS)
#endif // GO32

#if GO32
#include "adt2unit/go32/init_adt2unit.c"
#endif // GO32

#pragma pack(pop)
