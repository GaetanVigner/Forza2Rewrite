// Functions of the XDK's libraries done by Any360's host code instead of their recompiled code. The addresses are
// Forza Motorsport 2's builds of the functions.
#include "any360/host/guest_fibers.h"
#include "any360/host/xdk_natives.h"

// XAPI's SwitchToFiber (r3: the fiber to run), on Any360's guest fibers.
ANY360_XDK_BIND(82756590, XapiSwitchToFiber)
