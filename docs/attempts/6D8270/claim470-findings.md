# FontSys::Render: claim 470 findings

Ten new functional forms were compiled with Visual C++ 6.0 SP4, plus one
unchanged control. None is exact. No production C++ is retained. These forms
bring the recorded total from 33 to 43.

## New evidence

Carrying one `Vector3` from `tm.Get_Translation()` through the X/Y pixel
conversion and back through `tm.Set_Translation()` reduces the raw instruction
row differences from 73 to 29 and recovers the retail stack frame (`0x84`,
previously `0x88`). Normalizing, rounding and rescaling those same components
in place reduces that to two differing rows.

The best form has the retail body's 774 bytes and 185 instructions, with the
same frame, instruction shapes and branch offsets. An independent audit
checks all 36 relocation bindings, including calls, constants and assertion
data. Neither body has an EH frame. Retail's ten trailing alignment NOPs are
separate from its body.

Only two non-relocation bytes differ, at `0x6D8418` and `0x6D841C`. In the
multiplication starting at `0x6D8415`, retail loads rounded X from
`[esp+0x0C]` and multiplies by the X scale at `[esp+0x20]`. The candidate
loads the scale first and multiplies by rounded X. A masked score of zero
therefore does not establish an exact match.

Every form preserves all 141 existing file/address pairs. For the best form,
only Render changes among 146 common procedure footprints; there are no
added or removed procedures. There are no new exact pairs.

## Forms tested

| Form | Raw differing instruction rows | Result |
| --- | ---: | --- |
| Unchanged control | 73 | Frame 0x88; 746 bytes, 177 instructions |
| translation-vector | 29 | Correct 0x84 frame |
| translation-inplace | 2 | Correct body length and instruction shapes |
| scale-first | 2 | Same best body |
| coordinate-first | 2 | Same best body |
| translation-output | 16 | Longer body |
| world-vector-scale | 2 | Same best body using Vector3::Scale |
| pixel-vector | 57 | Correct product order; wrong stack homes |
| set-world-position | 2 | Same best body |
| new-world-position | 2 | Same best body |
| rounded-x | 40 | Correct product order; wrong homes and 0x88 frame |

Source operand order alone does not change the best body's multiplication.
The separate pixel vector and carried scalar demonstrate that the desired
product order is possible, but lose the required stack allocation. No form
uses padding, volatile barriers or compiler flag changes.

## Replay and next lead

[claim470-translation.json](claim470-translation.json) contains the baseline
revision, baseline source hash, parent-relative source edits and hashes for
all eleven inputs, measurements, and object hashes. Start with its baseline
`app/client/fontsys.cpp`; for each record, replay its parent first, then apply
its zero-based line edits from highest `at` to lowest, replacing `remove`
lines with `insert`. Preserve line endings and verify `source_sha256`.
All eleven source replays were independently checked.

There is no demonstrated missing type or API prerequisite. A useful future
lead would be evidence for a real pixel-conversion operation or lifetime
that puts rounded X in the existing translation.X stack slot while retaining
the recovered vector flow. Repeating multiplication spelling variants alone
is not supported by these results.
