// Unit tests for standalone/src/audio_pressure.h (no game data, no GPU/SDL).
// SPDX-License-Identifier: GPL-3.0-or-later
#include "audio_pressure.h"

#include <cstdio>

namespace
{
int g_failures = 0;

void Check(bool cond, const char* expr, int line)
{
  if (!cond)
  {
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
    ++g_failures;
  }
}

#define CHECK(expr) Check((expr), #expr, __LINE__)
}  // namespace

int main()
{
  using host::AudioPressure;

  // A single non-critical low reading does not limit interpolation.
  {
    AudioPressure ap;
    ap.Push(20, 15000, 1000000);
    CHECK(!ap.Frame(1016000, 0));
    CHECK(!ap.limited);
  }

  // Two consecutive low readings trigger limiting with the short lone_hold.
  {
    AudioPressure ap;
    ap.Push(20, 15000, 1000000);
    ap.Push(20, 15000, 1016000);
    CHECK(ap.Frame(1016000, 0));
    CHECK(ap.limited);
    CHECK(ap.lone);
    CHECK(ap.hold == ap.lone_hold);
    CHECK(ap.low_queue_ms == 20);
    CHECK(ap.low_late_us == 15000);
  }

  // A single critical miss triggers immediately.
  {
    AudioPressure ap;
    ap.Push(10, 22000, 1000000);
    CHECK(ap.Frame(1016000, 0));
    CHECK(ap.limited);
    CHECK(ap.lone);
  }

  // Healthy queue with spare time releases after lone_hold + 5 healthy frames.
  {
    AudioPressure ap;
    std::int64_t t = 1000000;
    std::int64_t idle = 0;
    ap.Push(10, 22000, t);
    CHECK(ap.Frame(t, idle));
    CHECK(ap.limited);

    bool released = false;
    for (int i = 0; i < 20; ++i)
    {
      t += 33000;
      idle += 15000;
      ap.Push(40, 0, t);
      if (!ap.Frame(t, idle))
      {
        released = true;
        break;
      }
    }
    CHECK(released);
    CHECK(!ap.limited);
  }

  // A second stop within 10 s is no longer lone and uses FULL_HOLD.
  {
    AudioPressure ap;
    std::int64_t t = 1000000;
    std::int64_t idle = 0;
    ap.Push(10, 22000, t);
    CHECK(ap.Frame(t, idle));
    for (int i = 0; i < 20 && ap.limited; ++i)
    {
      t += 33000;
      idle += 15000;
      ap.Push(40, 0, t);
      ap.Frame(t, idle);
    }
    CHECK(!ap.limited);

    t += 2000000;  // 2 s later (< AGAIN_US = 10 s)
    ap.Push(10, 22000, t);
    CHECK(ap.Frame(t, idle));
    CHECK(!ap.lone);
    CHECK(ap.hold == AudioPressure::FULL_HOLD);
  }

  // Negative queue_ms resets active state cleanly.
  {
    AudioPressure ap;
    ap.Push(10, 22000, 1000000);
    CHECK(ap.Frame(1000000, 0));
    CHECK(ap.limited);
    ap.Push(-1, 0, 1016000);
    CHECK(!ap.limited);
    CHECK(ap.hold == 0);
  }

  // Large timestamp gap (> 100 ms) or backwards clock resets state.
  {
    AudioPressure ap;
    ap.Push(10, 22000, 1000000);
    CHECK(ap.Frame(1000000, 0));
    CHECK(ap.limited);
    CHECK(!ap.Frame(1200000, 0));
    CHECK(!ap.limited);

    ap.Push(10, 22000, 2000000);
    CHECK(ap.Frame(2000000, 0));
    CHECK(ap.limited);
    CHECK(!ap.Frame(1999000, 0));
    CHECK(!ap.limited);
  }

  if (g_failures != 0)
  {
    std::fprintf(stderr, "%d test check(s) failed\n", g_failures);
    return 1;
  }
  return 0;
}
