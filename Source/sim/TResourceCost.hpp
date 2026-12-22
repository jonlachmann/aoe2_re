// TResourceCost: one DAT resource cost entry (genieutils ResourceCost: type, amount, flag),
// 6 bytes; three of them at TRIBE_Master_Combat_Object +0x16C.
#pragma once

struct TResourceCost { short type; short amount; char flag; char pad; };
