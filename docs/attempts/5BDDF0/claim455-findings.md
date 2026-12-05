# Set_Same_Dir: exact standalone reconstruction

Claim #455, accountable @vessellaj. GPT-6.2 Astra at xhigh investigated
`MFDInterface::Set_Same_Dir` (`0x5BDDF0`); Codex independently verifies the result.
Source spelling is inferred.

The original named matrix plus the inlined `Set_Dir(value)` used two separate
48-byte matrix slots. Constructing a local `UIMFDValueStruct` for Self, initializing
its Target and Flags, and calling the existing `Set_Dir` for both directions lets
VC6 share one matrix slot. The first heading survives the second calculation in
EDI. Only Target, Flags and Int of the local descriptor are used.

The result matches 162 executable bytes (53 instructions), 14 alignment NOPs and
all six relocations. Both degree multiplications bind the identical double at
`0xAF3630`; both additions bind 360.0 at `0xAF3610`; both direct calls bind
`__ftol` at `0xA264EC`. Both virtual calls use slot `0x28`. Neither the client nor
the reconstruction has exception metadata for this function.

The isolated translation unit gains this pair and retains all 112 previous exact
pairs. Of 325 COFF sections, 322 retain identical payloads and relocation graphs;
only this procedure, its FPO local count (24 to 12 dwords), and the already
non-exact `Get_Value` procedure change. Existing assertion line numbers are kept.

## Remaining caller difference

`Get_Value` (`0x5BD540`) was already non-exact. Its case 6 inlines `Set_Same_Dir`,
but the new body makes both `Set_Dir` sites calls; retail inlines the first heading
and calls the second. Its raw instruction-row difference therefore increases
from 2 to 36. No existing exact pair is lost. The source's NOT EXACT annotation
records the changed residue.

Separate first-heading writers and forced-inline variants were tested to retain
the caller's old layout. The variant that recovered the old inlining lost the
existing `0x5BF210` pair, so it was rejected. The two-call standalone source is
kept; a caller-preserving form remains a follow-up rather than a prerequisite to
this match.

## Replay

`claim455-same-dir.json` contains 22 independent source-only replays from
`36fff691f78fd7ad0493fcb0e09c0fddca391b8e`: one unchanged control, 20 comparison
forms and a fresh final-text build. Apply each record's line edits to that base
file and check its source SHA-256 before compiling. The eligible final record is
`final-source`. The later upstream texture merge does not change this input file.
