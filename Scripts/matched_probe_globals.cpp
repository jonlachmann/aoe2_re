// Native execution probe over matched bodies that read guest globals. The
// globals are initialized from the reference binary's data image, so values
// like g_flt_1_61c598=1.0, g_flt_0_61c584=0.0 and g_flt_flt_max_61dd2c=FLT_MAX come from the original
// process, not from appended defaults.
#include <cstdio>
#include <cstdlib>
#include <cmath>

#include "game/C_vt61E328.hpp"
#include "app/C_vt61DA40.hpp"

int main()
{
    int failures = 0;

    RGE_Combat_Object* e = (RGE_Combat_Object*)calloc(1, sizeof(RGE_Combat_Object));
    float f = e->TravelFactor_434BE0(0);
    if (f != 1.0f) { printf("TravelFactor_434BE0 %f != 1.0\n", f); failures++; }

    e->reload_timer_168 = 1;
    if (e->IsReloaded_435810() != 0) { printf("IsReloaded_435810 expect 0 above 0.0\n"); failures++; }
    e->reload_timer_168 = -1;
    if (e->IsReloaded_435810() != 1) { printf("IsReloaded_435810 expect 1 below 0.0\n"); failures++; }

    RGE_Animated_Object* d = (RGE_Animated_Object*)calloc(1, sizeof(RGE_Animated_Object));
    float m = d->Get_41A090(0, 0, 0);
    if (m != 3.4028234663852886e+38f) { printf("Get_41A090 %f != FLT_MAX\n", m); failures++; }

    printf("globals exec probe: %d failures\n", failures);
    return failures != 0;
}
