// ZonePt.hpp: map tile the zone maps (engine-late/C_zonemap.hpp) take by value.
#pragma once

struct ZonePt { int x, y; };   // passed by value (its parameter homes are never reused)
