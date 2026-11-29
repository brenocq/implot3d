/* Replaces time() in digest_implot3d, so that a demo that reads the clock draws the same frame on every run. No ImPlot3D demo
 * does it today (they use ImGui::GetTime(), which only advances with the fixed delta time); this keeps it that way if one starts.
 * Defined in the executable, so the linker picks it over the C library's for the whole program. */
#include <time.h>

time_t time(time_t* out)
{
    const time_t fixed = 1700000000; /* 2023-11-14 22:13:20 UTC */
    if (out != 0)
        *out = fixed;
    return fixed;
}
