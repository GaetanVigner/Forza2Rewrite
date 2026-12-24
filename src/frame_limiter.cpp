// Forza 2's frame limiter without its busy wait. The game's per-frame function (sub_82288948) holds each frame to a
// minimum interval: with f30 the frame's start and f31 the interval (both seconds, from its timer object), it reads
// the timer (sub_824603C8) until now - start > interval, at loc_82288D0C. The read from that loop (return address
// 0x82288D14) sleeps first while more than kSpinTail is left, then reads the timer again: the loop's own test still
// ends the wait, on the title's clock, with the value it leaves. --forza2_frame_sleep=false spins as the title does.
#include <rex/cvar.h>
#include <rex/runtime.h>

#include <chrono>
#include <cstdint>

#include "any360/sys/spin_pacer.h"

REXCVAR_DEFINE_BOOL(forza2_frame_sleep, true, "Forza 2",
                    "Sleep through most of the frame limiter's wait instead of reading the clock in a loop (false: "
                    "the title's busy wait)");

namespace {

constexpr uint32_t kLimiterRead = 0x82288D14;
constexpr double kSpinTail = 0.002;

}  // namespace

extern "C" void __imp__sub_824603C8(PPCContext& __restrict ctx, uint8_t* base);

// The timer object's time in seconds (this): f1.
extern "C" void sub_824603C8(PPCContext& __restrict ctx, uint8_t* base) {
  if (ctx.lr != kLimiterRead || !REXCVAR_GET(forza2_frame_sleep)) {
    __imp__sub_824603C8(ctx, base);
    return;
  }
  const uint64_t timer = ctx.r3.u64;
  __imp__sub_824603C8(ctx, base);
  const double left = ctx.f30.f64 + ctx.f31.f64 - ctx.f1.f64;
  if (left <= kSpinTail) return;
  const auto sleep = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(left - kSpinTail));
  if (!any360::sys::PreciseSleep(sleep)) return;
  ctx.r3.u64 = timer;
  ctx.lr = kLimiterRead;
  __imp__sub_824603C8(ctx, base);
}
