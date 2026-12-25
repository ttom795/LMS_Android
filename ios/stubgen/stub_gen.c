/* Stub gen/ for link checks.
 *
 * Fills the symbols the runtime expects from recompiled game code so the iOS
 * build can be compiled and linked without the game files. The addresses are
 * the ones tools/lift.py and tools/patch_gen.py rename to f_<addr>_guest
 * (HOST_OVERRIDES_MARVEL plus the menu and shader hooks the runtime wraps).
 * Nothing here ever runs: it proves the port's own code links, it is not a
 * playable build. */
#include "x86.h"
#include "rt_table.h"

const FnEntry  g_fn_table_exe[]   = {{0, 0}};
const unsigned g_fn_count_exe     = 0;
const FnEntry  g_fn_table_d3dx9[] = {{0, 0}};
const unsigned g_fn_count_d3dx9   = 0;
const FnEntry  g_fn_table_d3dc[]  = {{0, 0}};
const unsigned g_fn_count_d3dc    = 0;

#define GUEST_STUB(addr) void f_##addr##_guest(CPU *c) { (void)c; }
GUEST_STUB(524860)
GUEST_STUB(584500)
GUEST_STUB(6C42C0)
GUEST_STUB(6C80D0)
GUEST_STUB(6D3600)
GUEST_STUB(6D3670)
GUEST_STUB(6D8F00)
GUEST_STUB(6DAF30)
GUEST_STUB(6E7AA0)
GUEST_STUB(7401A0)
GUEST_STUB(8E31B0)
GUEST_STUB(8E9F60)
GUEST_STUB(6D3BD0)
GUEST_STUB(6D3DC0)
GUEST_STUB(6D8ED0)
GUEST_STUB(6D8F70)
GUEST_STUB(6D8FB0)
GUEST_STUB(6D9000)
GUEST_STUB(6D9040)
GUEST_STUB(6D9070)
GUEST_STUB(6D90A0)
GUEST_STUB(6D90D0)
GUEST_STUB(6D9100)
GUEST_STUB(6D9130)
GUEST_STUB(6D9160)
GUEST_STUB(6D9190)
GUEST_STUB(6D91C0)
GUEST_STUB(6D91F0)
GUEST_STUB(6D9220)
GUEST_STUB(6D9250)
GUEST_STUB(6D9280)
GUEST_STUB(9066C20)
GUEST_STUB(9067AD0)
