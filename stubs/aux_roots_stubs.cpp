// Earth & Beyond client (reconstruction). Hand-maintained; tools/re/auxroots.py wrote it until 2026-12-03 (its history holds the tables named below).
// Link-time stand-ins (D44) for the aux-data value types' conversions the client calls out of line
// (other files' functions, not rebuilt: ENUM_EXTERN). Each logs its first call (stub_log.h); Type_Name
// returns the client's string, the others treat the value as a number.
#include <stdio.h>
#include "stub_log.h"
#include "..\app\shared\auxdata\aux_roots_types.h"


