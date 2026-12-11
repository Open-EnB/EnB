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

## Allocation control

A third diagnostic leaves the ordinary rank calculation intact. When the target requests the block beginning at 0x7A0 through C2's call at 0x10701983, it first asks the existing allocator at 0x1070BEF1 for three blocks of 32. The requested block then begins at 0x800. With the original source this gives the single source-load difference at 0x6CAAC7. Sharing one existing `char *buffer` between RANDLETTER and STRETCH moves the in-block offset by one. With that source and the three-block reservation the entire diagnostic procedure, including its relocations, again matches retail. The shared-buffer source alone scores 13 rows with unmodified VC6.

Reproduce the two inputs with the `reserve-three-blocks` backend selection and the `base` and `shared-text-buffer` source forms from `claim504_rank.py.txt`. This demonstrates one sufficient allocation history. The original source declarations and its actual allocation history remain unknown.

## Reproduce

Copy the replay script into the same relative path in a private checkout of the base. Use its ordinary `verify-app` response files (/MT /W3 /O2 /Ob2 /GX), GNU binutils for i386 on the host, and the repo's normal Python environment. The replay checks the input C2.DLL SHA-256 (`5649bd68ed833fcf4396c4a0a834e94ab1ec162316b3cbc3d8a9beabdc54e517`).

1. From the repo root, run `python docs/attempts/6CA0C0/claim504_rank_control.py.txt dll PATH/TO/STOCK/C2.DLL private/control-bcd.DLL bcd`. Supply a fresh file in an existing directory. The other individual-key selections are `base`, `b`, and `cd`. Use `block-5e`, `block-5f`, `block-60`, or `block-61` for the whole-block controls.
2. Compile the ordinary app sources in the VC6 environment: `cl @unknown_6ca0c0.rsp /Fostock.obj` and `cl @fontdatabase.rsp /Fofontdatabase.obj`. Compile the same first response file once per control with `cl @unknown_6ca0c0.rsp /B2"PATH-TO-PRIVATE/control-bcd.DLL" /Focontrol-bcd.obj`.
3. From the repo root run `python docs/attempts/6CA0C0/claim504_rank_control.py.txt audit stock.obj control-bcd.obj fontdatabase.obj PATH/TO/client.exe`. The audit compares the whole procedure, COFF relocation fields and target identities, unwind maps, and canonical exact sets. For the intermediate controls, use `tools/re/explain.py` on their Update_Effect symbols.
