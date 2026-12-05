# Claim 448: HTMLViewer::Parse remains unmatched

This run gained no exact pair and kept no C++ or header change. The baseline was
`e7c0c94792ad2617fe173abeec13f28d7e6eb82c`, compiled with VC6 SP4 using the
canonical source alias, include order and application options. The existing
history contained 505 reported forms. This archive preserves this claim's
inputs; it does not reconstruct unavailable patches from older runs.

The work was performed by GPT-6.2 Astra at xhigh, followed by an ultra synthesis
and three focused builds using matched-function examples. Codex coordinated
verification and packaging; @vessellaj is accountable. All experiments used
private snapshots. Source, headers, toolchain and the compiler's source alias
were restored. No game execution or GitHub writes were performed.

## Useful controls to replay

Counts below are differing instruction rows after the stated masking, not
numbers of differing bytes. Calls are physical call sites and ordered targets,
after resolving incremental-link thunks, not runtime invocation counts.

| Replay ID | Masked / raw rows | Correct cleanup actions | Result |
| --- | ---: | ---: | --- |
| control | 205 / 521 | baseline | 4,573 instructions; native has 4,567 |
| continue-unmatched-resource | 40 / 86 | 23 / 30 | Closest by raw rows; 4,568 instructions, 14,947 executable bytes against native 14,945 |
| continue-and-advance-mismatch | 38 / 253 | 16 / 30 | Lowest masked count; worse physical stack placement |
| checked-inline-resource | 95 / 97 | 30 / 30 | Extra boolean-result instructions; background bound still in the wrong stack slot |
| delivery-initial-resource-index | 233 / 556 | 15 / 30 | Native lookup index/stride/record registers; four of 53 search rows still differ; nonnative insertion clamp and outer rotations |

These controls preserve all 452 ordered call sites and the 44 preexisting exact
translation-unit pairs. They all have the native 0x284 frame. No partial control
qualifies as a new exact match. Complete code, relocation bindings, payloads,
control flow and unwind actions would still require proof before retention.

## The growth join is the primary discriminator

The 40/86 control already preserves both allocation byte counts in ESI. It has
the native EAX viewer reload after the first clear, the EBP viewer through the
second clear, the common displayed-image home at EBP-652 and the exceptional
cell allocation at EBP-564. The append has no redundant upper clamp.

The extra instruction appears at the first growth join. The control copies the
restored viewer from ESI into EDI and reads the next capacity through EDI.
Native reaches 0x7744C2 with ESI on both incoming paths. It keeps that value for
registration, the loader and the initial link count, then reloads the viewer
at 0x7745C7 for the checked lookup. The early load reads the saved pointer on
the stack; collection reads remain after the signed guard.

A source that only changes the loader's vtable register is insufficient. The
loader temporary is assigned after global register allocation. Its final EDI
cannot supply an earlier exclusion that caused the viewer to split.

The derived partition model included here reproduces all 722 observed groups
of the 40/86 control. Adding EDI occupancy at the loader block and EBP occupancy
at cursor initialization separates the append from the intrinsic comparison.
Neither alone does. A second paired counterfactual uses EBP at the cursor and
EDI at the checked-entry definitions. These are conditional diagnostics: no
genuine upstream source owner or retail allocation order was established.
They do not predict the final EAX probe assignment or constitute a C++ fix.

The survey ended with 226 distinct target bodies, 215 classifiable two-growth
registrations and 14 starting the image path in ESI. All 14 retained the
nonnative signed insertion clamp and forced the first byte count into EDI.
Starting in ESI is therefore not an adequate acceptance criterion.

## Physical stack identities

The seven failing cleanup actions in 40/86 are one repeated physical-home
error: states 14, 19, 23, 24, 25, 28 and 29 use EBP-0x280 where native uses
EBP-0x284. The allocation family shares its home with a spilled image index.
Native keeps the induction pair in registers and stores the saved bound
instead. This is a coupled register/slot problem, not evidence for seven
additional object lifetimes.

The all-30-action control still spills its image index alongside capacity
temporaries. Its background bound uses ESP+0x14 at 0x773C25 and 0x773C77 instead
of native ESP+0x18. Agreement of the cleanup actions or the aligned slot-map
summary does not prove all ordinary stack operands agree.

## Matched-function leads and their conclusions

Exact Add_Data (0x770860) calls the unchanged Find_Link twice, with the saved
viewer reload on different sides of the negative test. Exact Click (0x776FC0)
keeps a viewer across its bounds check. Exact Layout (0x770C70) supplies the
checked-output/NULL pattern used by the 30-action control. These examples
support ordinary checked accesses with different register outcomes. They do
not require an eager collection read to explain Parse's earlier stack reload.
Hit_Test (0x7772C0) is not in the current 44-pair set, despite its source comment.

Exact Add_Text (0x7759E0) separates a token start from its advancing cursor;
exact Get_Font (0x76EB70) ends a scratch lifetime before cache insertion. The
test `matched-tag-cursor-handoff` split Parse's shared position into an immutable
name endpoint and branch-local advancing cursors. It moved the seven allocation
cleanups into the native home but displaced nine others. All 13 aligned
references to the original position map to the same native EBP-640, providing
no evidence for selecting arbitrary subsets of attribute arms. Its result was
217/458, all 452 calls and 44 old pairs, with 21 of 30 cleanup actions correct.

Add_Text and exact MessageServerProtocolClass (0x4BCD30) prime a read result and
advance it on the backedge. `matched-primed-link-entry` applied that lifetime
to the checked image link. VC6 specialized the zero-index first probe and kept
a separate signed retry probe, whereas native uses one shared loop head.
`matched-primed-entry-list-indentation` restored all 452 ordered calls using
previously measured real list-indent operations and confirmed the same
two-probe mismatch: 46/301, 15 of 30 actions and all 44 old pairs. Both ESI size
values survived, but the ESI-to-EDI join copy and persistent EDI viewer remained.

Other closed controls include complete image, horizontal-rule and child
ownership operations; all five real item-allocation offset forms; actual
Point2D positions; tag-boundary readers; filename/collection borrowing; and
paired index/latch forms. Inlining was calibrated with real operations and
direct field/API equivalents. Once the correct expansion pattern was restored,
several controls reproduced the old image code exactly. Member versus free
receiver observations resolved to the same original caller-this symbol; no
new member-header trial was justified. Six distinct shared-header experiments
were negative and restored. No artificial reads, padding types or compiler
changes were retained.

The original 2002 CD client independently contains the same Parse at 0x713DF0.
After accounting for real addresses, all 14,945 bytes, 4,567 instructions, 611
internal edges, 452 calls, 99 distinct strings and 30 full cleanup actions agree.
Both builds are documented as VC6 SP4. This corroborates the target; it does
not establish cached-object reuse or supply a different source version.

## Replaying the source archive

`claim448-source-archive.json` indexes the source and input chunks. It contains
489 input records: 488 completed compilations, one assertion-line guard rejection
that was never compiled, and 375 distinct compiled three-file input bundles.
Four forms were already counted by `claim448-initial-cell-lifetimes.json`.
The new attempt row therefore counts **370 additional distinct compiled inputs**,
including distinct declaration/header controls, without counting repeated
observer compilations as new forms.

Source-parent links compress the archive; they do not describe experiment
ancestry. Each input gives the complete hashes for htmlview.cpp and both
potentially changed headers. Start independently at the recorded base for
each experiment. The replay tool verifies all old text, chunk hashes and final
source hashes. Output directories must not already exist.

```sh
python docs/attempts/7710D0/claim448-replay.py.txt --verify-all
python docs/attempts/7710D0/claim448-replay.py.txt --form continue-unmatched-resource --output-dir /tmp/claim448-input
python docs/attempts/7710D0/claim448-partition-model.py.txt
```

Copy the three materialized files into a separate checkout of the recorded
base before using the canonical builder and source alias. Neither text tool
compiles or executes game code. The partition data contains derived ordinal
CFG/register facts; it contains no dumped memory, node pointers or instructions.

Names since the recorded base: PR #450 (2026-12-04) renamed `HtmlAttributeClass`
to `TagSet` (the thunk order, 4 of 9 slots) in htmlview.cpp, unknown_htmlattrib.h /
.cpp and unknown_htmlblock.h / .cpp. The archive keeps the base's spelling so its
hashes verify. To build a materialized input on a later tree instead of the
recorded base, replace `HtmlAttributeClass` with `TagSet` in the three files first:
between the base and 68ae7cb9b no other change touches these files but name tags
and one comment line in htmlview.cpp's end block.

The archive includes hypotheses, source changes and numeric results, not
binaries, retail listings, compiler disassembly or debugger captures. A
successful compilation does not certify every historical observer. The partial
`inline-registered` observation logged a KeyError and is explicitly excluded;
its normal build and the later `inline-registered-full` observation are distinct.
Incomplete producer captures were not used by the final synthesis. A system
Python import failure before runner entry created no attempt or receipt.

No missing structure, supporting-function prerequisite or new exact pair was
established. Reopen on a source-supported upstream lifetime that separates
the bypass while preserving both ESI byte counts, the clamp-free join and
the shared checked loop; isolated register or cleanup-count improvements
have already produced misleading partial controls.
