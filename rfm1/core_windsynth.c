/* SPDX-License-Identifier: GPL-3.0-only */
/* Windsynth as an fm1core / .rfm1 core: FM1VST's "plat" glue over the firmware's own sources,
 * hardware left out (as host/windsynth_host.c does). The instrument (wind/) is its own units. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>                       /* before exit.h: its prototypes must not see the macros */
#include <string.h>
#include "fm1core.h"
#include "version.h"
#include "nor.h"
#include "fifo.h"
#include "ticks.h"
#include "panel.h"
#include "exit.h"
#include "env.h"

#define OM_HOST 1
#define OM_VERSION FM1CORE_VERSION
#include "plat_hal.h"

#define __attribute__(x)
#include "gfx.c"
static inline int32_t clamp(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }
#include "app/plat.h"
#include "storage.c"
#include "app/app.h"
#include "app/panel.c"
#include "app/plat_fm1.c"
#include "app/project.c"
#include "app/ui.c"
#undef __attribute__

#define FM1CORE_PL_NAME "Windsynth"
#define FM1CORE_PL_UI_FRAME() ui_frame()
#define FM1CORE_PL_UI_INPUT() ui_input_only()
#define FM1CORE_PL_DIM_LEVEL FM1P_LED_DIM
static void fm1core_pl_flash_boot(void) {}
static void fm1core_pl_app_boot(void)    /* main_fm1.c fm1_main */
{
    wa_init();
    project_load();
    project_apply();
}
static void fm1core_pl_ui_start(void)
{
    lcd_fill(0, 0, 240, 240, C_BLACK);
    ui_init();
}
static void fm1core_pl_render(int32_t *lr, uint32_t n) { wa_render(lr, n, master_q12, plat_midi_in); }
static void fm1core_pl_master(int32_t knob)
{
    const uint32_t k10 = (uint32_t)(knob / 16);
    master_q12 = (k10 * k10) >> 8;
}
static void fm1core_pl_loop(void) {}
static void fm1core_pl_uboot_say(uint32_t left)
{
    if (left) {
        char d[4] = {(char)('0' + left), '.', '.', 0};
        ui_say("UPDATE MODE IN", d);
    } else {
        ui_say("UPDATE MODE", "CANCELLED");
    }
}
/* The host asks every couple of seconds (it reads the flash). A save erases a sector, which
 * silences the audio for ~46 ms: while anything sounds it is deferred, as autosave() does. */
static int fm1core_pl_sync(void)
{
    if (!ui.dirty)
        return 1;
    if (wa_state.gate > 0.5f || wa_state.level > 0.0005f || project_save() != 0)
        return 0;
    ui.dirty = 0;
    return 1;
}
static void fm1core_pl_info(char *buf, uint32_t n) { snprintf(buf, n, "view %u", (unsigned)ui.view); }

#include "plat_glue.h"
#include "exit_end.h"
