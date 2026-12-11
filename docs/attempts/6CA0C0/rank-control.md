# Rank control for FontSys::Update_Effect

Base `f3c501579d89b30c625aab32a4eab7f643673715`. The unmodified translation unit has SHA-256 `54929995e921e75313c0808d529b63924188d951bf3f04373ec3ad4202f666e8`. A private VC6 SP4 backend copy accepted the same source and compile flags in each trial. At the direct-symbol rank calculation (C2.DLL preferred VA 0x10708835), the private backend added 0x60 to the comparison key of the selected inlined `StringClass::Get_Length` locals. The change affects the calculation's input and leaves symbol allocation intact.

| Selected late length keys | Differing instruction rows | Object procedure SHA-256 |
|---|---:|---|
| None (stock-equivalent control) | 13 | 98f0e133b108a46fde042e324f97c57665b76f2bb7b8ceb927b3a6554f6c40d7 |
| 7A1 | 4 | 07820ddf618769d403121cc75e24d0e2da1040f9dc6ea9fab1956791d3ff0651 |
| 7A7, 7AD | 9 | 99870719bde02585aa17078c2e4676afd2a0cc2b6941c31e67b02872088d238c |
| 7A1, 7A7, 7AD | 0 | a5ee1bb0cc411338ed0f4ad93cc4e4e44b5bf61cf6b25bf53de0f5c2028e4cc0 |

Changing the first of these three keys recovers the shared tail. Changing all three gives a unique canonical match at 0x6CA0C0 for 2,673 instructions (9,211 active bytes), including the matching jump tables in the 9,340-byte COFF procedure. All 273 relocation fields resolve. Independent exact functions in fontdatabase.obj supply witnesses for the empty-string pointer at 0xBC7730, null character at 0xC1DD7C, and memmove at 0xA25F50. The seven unwind states agree. The translation unit’s canonical exact set grows from eight to nine and loses zero, and its other procedure bodies and relocation tuples agree between builds. This is a compiler diagnostic. A stock-compiler production pair still requires recovering the source dependency that gives the same three operands the lower rank.

## Whole-block control

A second diagnostic applies the same shift to every direct-symbol rank at or above key 0x7A0 in this function. It leaves the allocator and source untouched.

| Shift | First late length key | Raw differing rows |
|---|---|---:|
| +0x5E | 0x7FF | 9 |
| +0x5F | 0x800 | 0 |
| +0x60 | 0x801 | 1 |
| +0x61 | 0x802 | 1 |

At +0x5F the complete procedure and its relocations agree with the three-key diagnostic. At +0x60, the three stores have the desired operand order, but the source character load at 0x6CAAC7 uses the opposite order for its two address registers. Its pointer has stock key 0x7A0 and its index key 0x01A. Shifting the pointer to 0x7FF preserves the retail order on that read. Shifting it to 0x800 reverses it. The same four row counts were observed when the uniform shift began at 0x020. With the observed relative spacing, the first late length must therefore land exactly on 0x800 to match this read as well as the stores.

Stock VC6 exhibits the same boundary. In the 56-row source control, sharing the existing text-buffer pointer between RANDLETTER and STRETCH yields 55 rows. The normalized source character load and all three jumps now agree with retail. The first remaining difference lies in the RANDLETTER ellipsis code. The replay for this source is `position-reads-shared-buffer` in `claim504_rank.py.txt`. Restoring just the SCROLL clamp to WWMath::Min reduces the residual to 52 while retaining the correct read and all three jumps. The `position-reads-scroll` replay produces that stock control.

## Stock source with all seven float clamps

The `named-conditions` replay starts at `f3c501579` and retains all seven WWMath calls and the original headers. It assigns the results of 31 existing branch tests to local variables at their original evaluation points. The BLINK, ROTATE, FADE, CYCLE, REVERT and SCROLL_REVERT cases use integer locals. MOVE, SCALE, SWITCH and STAY use Boolean locals. This is a compiler-state experiment. The binary does not establish that the developers named these predicates.

Stock VC6 reproduces the six character stores, the source-character load and the three incoming jumps, including their displacements. The passive observer produces the same procedure and relocation entries as stock and reports late keys 0x800, 0x806 and 0x80C. The 35 differing instruction rows begin at +0xB5C. Two indexed addresses at +0xB5C and +0xBCE reverse the base and index in a `lea`. At +0xE16 the floating-point sum reads its two stack operands in the opposite order. Other differences include a materialized Boolean and a string-length calculation that stock inlines where retail has a call.

| Instruction or edge | Stock and retail procedure offsets | Matching instruction bytes, in order |
|---|---|---|
| Character stores | +0x54B, +0x68A, +0x8E1, +0x9D5, +0xA42, +0xAE1 | 881C16, 881C17, 881C16, 881C32, 881C31, 881C30 |
| Source-character read | +0xA07 | 8A1C3E |
| Jumps to +0x8F1 | +0x9E5, +0xA53, +0xAF2 | E907FFFFFF, E999FEFFFF, E9FAFDFFFF |

Use `claim504_rank.py.txt form named-conditions` with an unused output path and compile with the normal verify-app flags. Compare the object directly against retail with `tools/re/explain.py`. For the optional trace, use the observer and stock-object comparison described in `rank-findings.md`. The 13-row baseline remains a separate control.

### From 35 differing rows to an exact stock build

| Change from the preceding form | Differing instruction rows | Effect in the retail comparison |
|---|---:|---|
| Use the existing `Set_Complete(false)` helper for the final STAY completion store | 7 | Restores the call for the string length and its surrounding instructions |
| Read `Get_Effect_Phase()` into an integer and compare that value with 2 | 4 | Replaces the STAY Boolean materialization at +0x20E0 with the retail conditional branch |
| Accumulate the SCROLL width as `float sum = width;` then `sum += (float)box;` | 2 | Restores both x87 stack-operand offsets at +0xE16 and +0xE1A |
| Move eight named comparisons from BLINK, ROTATE and FADE to the eight WIPE completion tests | 0 | Restores the address-register order in both remaining indexed loads of an effective address |

In the two-row form, exactly two bytes differ across the 9,340-byte procedure with relocation fields masked. They are the index/base specifiers at retail addresses 0x6CAC1E and 0x6CAC90. Naming seven WIPE tests and removing seven earlier predicates also yields an exact control. The eight-test form treats all WIPE arms alike.

With stock VC6 the exact control has the same procedure hash as the earlier compiler diagnostic, `a5ee1bb0cc411338ed0f4ad93cc4e4e44b5bf61cf6b25bf53de0f5c2028e4cc0`. The object audit resolves all 273 relocation fields, finds a unique match at 0x6CA0C0, checks the seven unwind states and retains the eight previous object matches. This result establishes an equivalent source form. The names and original scopes of the locals cannot be read from those bytes.

## Allocation control

A third diagnostic leaves the ordinary rank calculation intact. When the target requests the block beginning at 0x7A0 through C2's call at 0x10701983, it first asks the existing allocator at 0x1070BEF1 for three blocks of 32. The requested block then begins at 0x800. With the original source this gives the single source-load difference at 0x6CAAC7. Sharing one existing `char *buffer` between RANDLETTER and STRETCH moves the in-block offset by one. With that source and the three-block reservation the entire diagnostic procedure, including its relocations, again matches retail. The shared-buffer source alone scores 13 rows with unmodified VC6.

Reproduce the two inputs with the `reserve-three-blocks` backend selection and the `base` and `shared-text-buffer` source forms from `claim504_rank.py.txt`. This demonstrates one sufficient allocation history. The original source declarations and its actual allocation history remain unknown.

## Reproduce

Copy the replay script into the same relative path in a private checkout of the base. Use its ordinary `verify-app` response files (/MT /W3 /O2 /Ob2 /GX), GNU binutils for i386 on the host, and the repo's normal Python environment. The replay checks the input C2.DLL SHA-256 (`5649bd68ed833fcf4396c4a0a834e94ab1ec162316b3cbc3d8a9beabdc54e517`).

1. From the repo root, run `python docs/attempts/6CA0C0/claim504_rank_control.py.txt dll PATH/TO/STOCK/C2.DLL private/control-bcd.DLL bcd`. Supply a fresh file in an existing directory. The other individual-key selections are `base`, `b`, and `cd`. Use `block-5e`, `block-5f`, `block-60`, or `block-61` for the whole-block controls.
2. Compile the ordinary app sources in the VC6 environment: `cl @unknown_6ca0c0.rsp /Fostock.obj` and `cl @fontdatabase.rsp /Fofontdatabase.obj`. Compile the same first response file once per control with `cl @unknown_6ca0c0.rsp /B2"PATH-TO-PRIVATE/control-bcd.DLL" /Focontrol-bcd.obj`.
3. From the repo root run `python docs/attempts/6CA0C0/claim504_rank_control.py.txt audit stock.obj control-bcd.obj fontdatabase.obj PATH/TO/client.exe`. The audit compares the whole procedure, COFF relocation fields and target identities, unwind maps, and canonical exact sets. For the intermediate controls, use `tools/re/explain.py` on their Update_Effect symbols.
