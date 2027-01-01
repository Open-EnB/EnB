# client.exe: facts about the binary

The target is the retail client. **"Retail" is either of two images (D287), and both are accepted**: the copy in
the Net-7-era install (the tools' default) and EA's shipped client. Net-7 changed only 11 URL / host strings in
`.data`; the code, headers, `.rdata` and `.rsrc` are the same bytes, so every address in these docs holds in both.
A comparison that reaches those strings (imagediff) masks them, so its result is the same for either.

`imagediff.py` prints two masked figures. **masked** leaves out what no build can give: those URL strings and the
three link time stamps (D286). **no-thunk** (D318) is masked and also without **lane A**, from the equal bytes and
from the total: the thunk table with its int3 reserve (0x401000-0x429630) and every byte of a reference into it
(a rel32 call / jmp operand, a vtable slot, an EH / unwind pointer; `tools/re/lanes.py`, the split
`imageresidue.py` prints; 588,161 bytes, the same from either client). Lane A waits on the function names (§5.11),
so no-thunk measures the rest of the build. Quote it by its name, never as the image's figure.

| | |
|---|---|
| Path | `C:\Program Files (x86)\EA GAMES\Earth & Beyond\release\client.exe` (Net-7-era install); `C:\EnBDevelopment\ClientPOC_EA\release\client.exe` (EA's) |
| SHA-256 | `249f852496f341c00361be95b66e7c0becc2c39e7cba026f9227e38b602651c4` (Net-7-era install; the same client the earlier protocol research used); `82663b2f99f639f4e49d43083b0e2bc0d7ed8b76a95eeb22dd9cc9d6079f7562` (EA's) |
| Their differences | 11 ranges, 732 bytes (720 of them differ), all `.data`: 0xB84710 +17, 0xB84734 +60, 0xB8478C +74 (EA's web and store links), 0xB9C300 +15 (`auth.east.ea.co` -> `play.net-7.org`), 0xB9FE5B +41, 0xB9FE9C +47, 0xB9FEF0 +53, 0xB9FF3F +40, 0xB9FF7F +49, 0xB9FFC3 +116, 0xBA0063 +220 (earthandbeyond.ea.com's embedded pages -> net-7.org / enb-emulator.com); `tools/re/clientimage.py` `RETAIL_DIFFERENCES`. Our source holds Net-7's strings |
| Size | 8,642,625 bytes (the file date is the install's, not the build's) |
| PE timestamp | 0x4057AE00 = **2004-03-17 01:46:40 UTC** (the file header; the debug directory and the PDB record carry 0x4021A831 = 2004-02-05 02:19:29 UTC, age 2: §5) |
| PDB | `e:\build\beta\G\app\main\client_release\main.pdb` (not available) |
| Image base | 0x400000 |

All addresses in these docs are virtual addresses in this image.

## 1. Toolchain

From the Rich header:

| Product id | Build | Count | Meaning |
|---|---|---|---|
| 11 (C++ compiler, VC6) | 8799 | 1054 | **Visual C++ 6.0**, build 8799 = **Service Pack 4**, confirmed by compiling ([toolchain.md](toolchain.md) §1.2): E&B's and Westwood's C++ |
| 10 (C compiler, VC6) | 8797, 8799 | 202 | VC6 C objects |
| 4 | 8447 | 96 | import-library members made by LIB 6.00.8447 (SP4's): 81 mss32 + 9 binkw32 imports + 2x3 descriptors ([toolchain.md](toolchain.md) §1.2, 2026-10-24) |
| 19 | 8022, 8034 | 35 | import libraries |
| 14 | 7299 | 45 | VC6 resource/old linker objects |
| 28, 29 | 8830 | 1, 66 | objects from a newer toolchain: likely DirectX 8 SDK or Miles/Bink static libraries |
| 6 | 1735 | 1 | CVTRES |

Linker 6.0, **incremental** (/INCREMENTAL): the app's functions are reached through a table of
5-byte `jmp` thunks at the start of `.text` (0x401005–0x41964B, about 20,000 stubs).

## 2. Sections

| Section | VA | Size |
|---|---|---|
| `.text` | 0x401000 | 0x6E58DD |
| `.rdata` | 0xAE7000 | 0x84B41 |
| `.data` | 0xB6C000 | 0xD6F14 |
| `.idata` | 0xC43000 | 0x38D9 |
| `.rsrc` | 0xC47000 | 0x1FDC |
| `.reloc` | 0xC49000 | 0x5CB2E |

**Inside `.text`:**

| Range | Contents |
|---|---|
| 0x401005–0x41964B | incremental-link thunk table |
| ~0x429630–0x8C1B50 | E&B's own objects (`G\app\...`), all reached through thunks |
| ~0x8C1B50–0xAE58DD | statically linked libraries, no thunks. From the string-anchored matches: WWMath near 0x8C8000, WW3D2 ~0x909000–0x9C5000, WWLib ~0x9C7000–0x9E9300, WWDebug ~0x9EA000–0x9EC000, WWAudio ~0x9EE000–0xA04000, WWSaveLoad 0xA049C0, wwshade ~0xA09000–0xA10000, then the CRT and the rest. Rough; see [data/funcmatch.md](data/funcmatch.md) |

| 0xA420AC–0xAA1C00 | incremental-link padding (`int3`), 382 KB |
| 0xAA1C00–0xAE2830 | compiler-generated C++ exception-handling stubs for E&B's code (259 KB) |

What of this is precompiled or generated rather than written: [library-matching.md](library-matching.md) §3.7.

Function discovery: thunk targets (app code), plus `call rel32` targets and padding after
`ret` (library code). This finds about 30,000 functions (`tools/re/clientimage.py`).

## 3. Imports

`d3d8.dll` is not imported: WW3D2's `DX8Wrapper::Init` loads `D3D8.DLL` and `Direct3DCreate8`
by name, as in Renegade and Generals. Imported DLLs:

| DLL | Used for |
|---|---|
| `mss32.dll` (81 imports) | Miles Sound System, under WWAudio |
| `binkw32.dll` | Bink video |
| `WS2_32.dll` | sockets (`app\common\tcpconn.cpp`, `udpconn.cpp`, `app\wwudp`) |
| `authlogin.dll` (`AuthLoginLib_GetComponentFactory`) | the login component (replaced by Net-7's) |
| `WININET`, `urlmon`, `ole32`, `OLEAUT32` | the in-game browser (`BrowserEngine.dll`) and HTTP |
| `DDRAW.dll` (`DirectDrawCreate`) | WWLib's `ddraw.cpp` (video card detection) |
| `AVIFIL32.dll` | WW3D2's `FrameGrabClass` (movie capture) |
| `KERNEL32`, `USER32`, `GDI32`, `ADVAPI32`, `WINMM`, `SHELL32`, `COMCTL32` | Windows |

## 4. Strings and RTTI

* 31,661 printable strings of 5+ characters.
* 472 source paths under `e:\build\beta\G\` ([source-tree.md](source-tree.md)).
* 230 distinct `Class::Method` names in strings ([data/class-methods.txt](data/class-methods.txt)).
* 87 RTTI type descriptors ([data/rtti.txt](data/rtti.txt)): about 30 of them are E&B's own
  (`ClientObjectClass`, `GadgetClass`, `SlotDataClass`, `GClass`, `CameraModuleClass`, the
  `...Event` classes), the rest the C++ library. So the client was compiled with /GR, but RTTI
  descriptors were emitted only for classes used with `dynamic_cast` or `typeid`.
* Assert expressions with their source file: [data/asserts.txt](data/asserts.txt). The file
  attribution is approximate: strings follow object order, and a file's first assert expression
  can come just before its `__FILE__` string, so it gets attributed to the previous file.

## 5. The link's layout: a full incremental link, then one incremental update

Measured 2026-11-25 (image builder, week plan 2026-11-24 §2 D question 1) with `tools/re/linklayout.py
--objects` on retail (the figures below are its output or sums over its tables in `.work/linklayout/`). Answer: retail's `.text` is
**a full incremental link** (2004-02-05, the PDB's signature) **updated once by an incremental link**
(2004-03-17, the file header's stamp; NB10 age 2) after a handful of objects were recompiled. Nearly everything
sits where the full link put it; the update's marks are local.

**The stamps.** File header 0x4057AE00 = 2004-03-17 01:46:40 UTC. The one debug directory entry (type 2,
CodeView) carries 0x4021A831 = 2004-02-05 02:19:29 UTC and points at a 65-byte NB10 record with the same
signature, **age 2**, `e:\build\beta\G\app\main\client_release\main.pdb`. A clean incremental link of ours gives
age 1 and one stamp everywhere: the update rewrote the file header and the PDB (age +1) but not the debug entry's
stamp or the PDB signature.
The patch went out 80 minutes after that link: the launcher's channel file (`.work/eadata/ea2004/properties.txt`) has
`publish.time` 1079492844818 = 2004-03-17 03:07:24 UTC, the day players saw the shutdown notice. With ui_registration
among the recompiled objects, the update probably closed new registrations (inference).

**The full link's rules, as the image shows them.**

| Rule | Figure |
|---|---|
| App objects (the `.obj` files on the command line: every thunk target, 0x429630-0x8C1B64) get a slot of **up16(S + S/4)** each, S the contribution's size (the COMDAT section's, compiler nop fill included), int3 after | 19,865 of 19,934 slots (99.65 %); the 69 others are 20 hosts of guests and 48 slots short or long, all at the update's places below, and the last app slot (0x8C1B50, at the library boundary) |
| Library members (0x8C1B64-0xA420AC) are packed, alignment only, with no thunks | 8,029 of 8,030 contributions with under 16 bytes of int3 after them |
| One reserve after the library code | 392,020 int3 at 0xA420AC = 24.90 % of the 1,574,216 library bytes (our trial link of libraries only, `client-inc`: 1,258,622 = 25.08 % of 5,018,050) |
| The thunk table at the start of `.text` | 5 int3, then 19,983 contiguous `jmp rel32` 0x401005-0x419650 (18,691 targets), then 65,504 int3 to the first app slot 0x429630 |
| Thunk order: LINK's symbol hash table, not target, name or object (rule below) | steps to a higher target 8,029 of 19,982 (40 %); to a higher decorated name 7,058 of 14,276 (49 %); adjacent slots of one object 59 of 6,066 pairs with both objects known |
| Two thunks for one address in a full link: aliases only | 1,286 targets are deleting destructors (`??_G` / `??_E` names, or the flag test in the body) |
| An object's own functions in one run, in its section order | 761 of 770 objects (11,434 named functions with one owning object of ours); the 13 out-of-run pieces (37 functions) are 7 names symbols.json holds at two addresses (byte-identical small functions: `Set_Color` 0x6E5460 / 0x969300, ...) and our tree's placements (`DeltaVisitorClass::Visit_Children` 0x4B0860 in unknown_root.cpp sits in delta_visitor's run; `Unknown_684E00` in deffont.cpp; `Bitmap2DObjClass`'s ctor 0x974420 in bmp2d.cpp sits in render2d's run); none at the end of `.text` |

**The update's marks** (every slot off the rule, grouped; `contributions.tsv`):

| Where | What | Reading |
|---|---|---|
| ui_registration.obj 0x5F1A10, 0x5FB9F0, 0x5FBD30, 0x600000 | slots 16-64 bytes short of the rule | grew in place within their pad |
| after its own run, 0x60A060-0x60D750 | 0x60A060 short (the table's **last** thunk, 0x41964B, its only one), then 21 slots with 9,328 bytes of int3 beyond the rule (of the region's 12,864), around its `std::` COMDATs over `RegistrationUnknown578Struct` (`_Sort`, `_Unguarded_insert`, `_Construct`, ...) | the old copies' space left as int3 |
| **guests**: 17 contributions of 11-944 bytes inside other functions' slots from 0x4297A0 (the first app slot's pad) to 0x472C80, each pair filling the host's up16(S + S/4) exactly | the adjustor thunk 0x4297A0 (`sub ecx, 0x84; jmp RegistrationInterface`'s deleting dtor), `_Sort_0` / `_Median` / `copy_backward` over `RegistrationUnknown578Struct`, its copy ctor 0x44D040, `_Construct<StringClass>` 0x430BA0, ...; their callers are mostly in ui_registration's range (0x5FA0B0-0x60CA7A), else other guests, vtables or a later object sharing the COMDATs (0x7D3CC0-0x7DF6E3) | ui_registration's COMDATs placed **first fit** from the start of the region: 8 have no int3 run before them in the final image that could hold them, the other 9 only one (0x444390's 3,024 bytes, freed after them) |
| `.data` 0xB76FD4-0xB81774+ (inside earlier objects' areas) | 38 literals (0xB7B968, 0xB7C608, 0xB7B194, 0xB81674, ...) that only RegistrationInterface (0x5F1A10-0x600000) and ui_registration's own `.data` (0xB85F00) reach, alone in space a full link leaves zero (0xB7B968 follows ui_avsel's array 0xB7B960, whose end pointer is the one other "reference"); ours has them in ui_registration's block and zero there | ui_registration's new or changed literal COMDATs, placed in free `.data` space by the update: not reproducible by one link; the order of ui_registration's literals there is likewise the update's (2026-12-10) |
| `_WinMain@16` 0x526DE0 | a guest of 3,040 bytes filling 0x522860's slot to its end; no earlier int3 run of 3,040 bytes | WinMain moved there in the update |
| 0x444240-0x445560 (our main.obj's neighbourhood: `Unknown_445330`, the exception filter) | 12 slots off the rule, among them 0x444380's 3,008 bytes of int3 beyond the rule | recompiled; its hole (3,024 int3 bytes in all) is 16 bytes short of WinMain's 3,040 |
| pkdirlock.obj 0x8816D0-0x882550 | 8 slots 16 bytes short; two 16-byte `Get_Data_Size` guests inside their own object's slots | grew in place (the ctors' new parameters) |
| the packet ctors 0x8667A0, 0x866870 (`Packet_0074Class`) | 16 bytes short | grew in place |
| the thunk table's last 7 slots, 0x41962D-0x41964B | the five DirLock constructors (`...@@QAE@HPBD_JUUnknown_DirLockStruct@@H@Z` etc.), 0x8667A0 and 0x60A060; the first six also have an older thunk inside the table (0x40B15E, 0x40499E, 0x401294, 0x419033, 0x4181E2, 0x418AA7) | new symbols appended by the update: the constructors' decorated names changed (a signature change), their old symbols' thunks left in place pointing at the same addresses. These six are the only targets with two thunks that are not deleting destructors |

With seven thunks appended, the full link's table ended at 0x41962D, and 0x41962D + 0x10000 rounded up to 16 is
the first app slot 0x429630: a 64 KB thunk reserve, verified by the two-stage link (§5.15, 2026-12-10: its stage-1
table without the update's `copy<long *>` ends at 0x41962D, and its first app slot is 0x429630).

**What it implies.** The code bytes come from the final sources (the update recompiled the changed objects; no
older source state is needed for any function's bytes). Placement is the cost:
- our client links the app from `app.lib` (`LNK4001: no object files specified`), so no input is incrementally
  linkable: the trial link `client-inc` has no thunk table and no per-function padding. Retail's layout needs the
  app's objects on the link line, in retail's object order (the runs above give it for the paired objects);
- 81,747 `call` / `jmp rel32` in `.text` reach a thunk slot (70,892 calls, 10,855 jumps), so the thunk table's
  order decides most app code bytes in place: its rule is the next question;
- reproducing the update means a full link with stand-ins of the changed objects at their old sizes and old symbol
  names (the slots and holes above give the sizes to 16 bytes; the DirLock constructors' old signatures are
  unknown), then an incremental link of the final objects; or accepting the update's marks (48 slots, 22
  guests, 7 thunks, under 30 KB of `.text`) as a documented residue.

### 5.1 The trial link with the app's objects, and the thunk table's order rule

Measured 2026-11-25 (image builder IM2, week plan 2026-11-24 §2 D question 2).

**The `objs` trial link.** `build.py link --program client --tag objs --objs LIST --link-flag=-debug
--link-flag=-incremental:yes --link-flag=-fixed:no` puts the 651 app objects that the one client build pulls from
`app.lib` on the link line before the libraries (app.lib stays after them; it adds 2 members the one build does not
pull, spline.obj and unknown_px_callbacks.obj, 44 symbols, packed among the libraries). Object order: each object's
median retail address of its own (non-COMDAT) functions that `.work/imagediff/layout.tsv` places in the app range
(480 objects), then the 171 with none placed in the one build's map order (`.work/im2/objorder.py`). No LNK4001; the
image is 8,134,718 bytes (retail 8,642,625). imagediff: **645,557 of 8,642,625 bytes in place (7.47 %)** (`.text`
511,769 = 7.1 %), against 2.64 % for `client-inc` and 1.38 % for the one client build.

| The full link's rules, on our image | Figure |
|---|---|
| Thunk table | 0x401005-0x416A4F, 17,730 thunks, 16,610 targets (the same start as retail's; retail 19,983) |
| 64 KB reserve | first app slot 0x426A50 = up16(table end + 0x10000): retail's 0x429630 = up16(0x41962D + 0x10000) is the same rule |
| up16(S + S/4) | 16,610 of 16,610 app functions at a section start (S from the object's section) |
| Libraries packed, reserve | 9,052 of 9,053 contributions under 16 bytes of int3; then 399,774 int3 = 24.58 % of the library bytes (retail 24.90 %) |

**The order rule.** The thunk table is written in the order of LINK's external-symbol hash table. LINK.EXE 6.00
(the toolchain's, 0x432343-0x432391) hashes a decorated name byte by byte, c signed:
`h = h + (c << 18) + c + ((h >> 1) ^ h)` (32-bit), then `h %= 0x1ECA9D3B`; the table is a linear-hashing table
(Larson): bucket = `h % maxp`, or `h % (2 * maxp)` when that is below the split pointer p; a bucket splits when
16 * count / size exceeds 0x30. The thunks follow the buckets in index order, and in a bucket the symbol first seen
**last** comes first (its chain is newest first; first sight = the objects' COFF symbol tables in link order,
definitions and references alike). `tools/re/linklayout.py` has the hash (`lhash`, `bucket`, `fit_split`,
`predict_order`) and `--thunk-order`.

| Candidate (brief IM2) | Our `objs` table: adjacent pairs reproduced | Retail |
|---|---|---|
| object order, then each object's defined functions in symbol-table order | 1 of 16,029 (0.0 %) | 1 of 12,041 |
| COFF symbol-table order, first sight (defined or not) | 1 of 16,609 | 0 of 12,132 |
| first reference in link order (relocations, then definitions) | 3 of 16,609 | 4 of 12,132 |
| per section: its function, then its relocations' targets | 4 of 16,609 | 4 of 12,132 |
| our `objs` table's own order | (itself) | 148 of 11,553 (1.3 %) |
| **LINK's hash order** (maxp 8192, p fitted: 5,839 ours, 6,856 retail), chains newest first by symbol-table first sight | **13,514 of 13,546 (99.76 %)** pairs whose targets have one name each (15,532 of 17,729 with the aliases' first map name) | names on the order below |

How it was found: a second trial link with the object order reversed (`--tag objsrev`) kept the table's order
between buckets (longest common order 66.9 % of names) and reversed it inside them (adjacent pairs reversed 29.5 %);
probe links of C functions with chosen names (`.work/im2/hashprobe.py`: 52 single letters, `aa`..`bz`, `f0000`..`f3999`
forwards and backwards) gave bucket groups no textbook hash fits; the hash was then read from LINK.EXE's code
(`.work/im2/findhash.py`: a byte loop with shifts ending in a `div`). Every probe order is non-decreasing in its
buckets (53 of 53, 1001 of 1001, 4001 of 4001 slots).

**Retail follows the same rule; it checks names.** Retail's named slots (symbols.json; the deleting destructors under
both `??_G` and `??_E`) against the hash with maxp 8192: the longest run of non-decreasing buckets is greatest at
p = 6,856 (more symbols than our link: 1,017 more buckets at load 3, about 3,000 symbols); on it lie **2,791 of the
10,675 names without "Unknown"** (26.1 %), and **7 of the 3,602 "Unknown" names** (0.2 %, chance: those names are
ours, retail's hash to elsewhere). By kind, without "Unknown": destructors `??1` 33 %, other names 24 %, `std::` 21 %,
deleting destructors 20 %, constructors 16 %. A name on the order is retail's exact decorated name (calling
convention, const, every parameter type included); one off it is not (or its slot's neighbours are wrong). Per slot:
`.work/linklayout/thunknames.tsv` (slot, target, bucket, on_order, name).

**What it implies.** The thunk table's order is a function of the set of external symbol names (and their first-sight
order inside a bucket), not of the object order: reproducing retail's table, and with it the 81,747 rel32 operands
that reach it, needs retail's exact decorated name for every thunked function (about 2,800 of 14,277 named slots
have it now; 5,706 slots have no name) and the same total symbol count in LINK's table (p = 6,856 against our 5,839),
then the object order for the chains. The same hash makes the table a name oracle: a proposed name for a slot can be
checked against its neighbours' buckets without a link.

### 5.2 The name check: corrections the thunk order confirms

Measured 2026-11-25 (image builder IM3) with `tools/re/thunkname.py` on retail and symbols.json (tables in
`.work/im3/`: `namecheck.tsv` per named slot, `proposals.tsv`). The anchors are §5.1's on-order names (2,791
without "Unknown", 7 with); each other slot's real name hashes into the window between the anchors around it, and
near the bucket its slot position interpolates (thunks fill the 15,048 buckets about evenly: 94.7 % of the anchors,
each left out in turn, lie within 3 buckets of it, 88.3 % within 2).

| Slots | Figure |
|---|---|
| off-order names without "Unknown" | 7,884; 7,882 with anchors on both sides (80 with both adjacent slots anchors); window median 13 buckets (45 of width 1, 868 up to 4), near part median 6 (a random name lands in it 0.040 %) |
| "Unknown" names | 3,590 off, all with anchors on both sides (47 with both adjacent slots anchors); the same widths: a candidate name costs one hash, a hit is 1 in about 2,500 by chance |
| unnamed slots | 5,704 with anchors on both sides, the same widths |
| our bucket fits once one bounding anchor is dropped | 18 (5 "Unknown": the chance rate), state `off-conflict` |

Our off names' own buckets lie uniformly against their windows (13 within 16 buckets of it, 282 within 256;
uniform gives 17 and 268): the off names are not nearly right, most are other names (deleting destructors of
classes RTTI names lie on the order 30 of 36, those of classes we named 693 of 2,087).

**Corrections** (76,043 variants of 6,697 off names: access, virtual, static, const, calling convention, a
parameter's or the return type's integer kind, pointer cv, pointer <-> reference, class key, case, `??_G` / `??_E`;
91 names the parser does not cover; the 1,185 members of `std::` classes are left out: their signatures are the
library headers', and their hits were impossible ones such as `vector::insert`'s `size_type`). Near hits per kind against the null (the same variants against the window moved
to a random place, 20 times; it keeps each variant's distance from our bucket, which matters: an int edit of the last
parameter moves the bucket by a median 53, the tail of the name is not mixed):

| Kind | Near hits / null | Reading |
|---|---|---|
| access (public / protected / private) | 53 / 6.7 | real: 46 above chance (protected virtual destructors `MAE` with their `??_G`, private helpers `AAE`) |
| int (H / I / J / K / _N ...) | 20 / 4.2 | real, 16 above chance; can change code |
| const (`QAE` -> `QBE`) | 18 / 2.2 | real, 16 above chance (`KVTripleListClass::Find`, the `Has_*` packet getters, `Xtime` operators) |
| pointer <-> reference | 7 / 1.7 | real, 5 above (`PAVLayerClass` -> `AAVLayerClass` in three interfaces' constructors, `PAVKVListClass` -> `AAV` in `KVEncoderClass` and its base) |
| pointer cv (`PAV` <-> `PBV`) | 4 / 1.1 | real, 3 above |
| case, ret, callconv, virtual, static, `??_G` / `??_E`, class key | 13 / 14.4, 6 / 3.5, 4 / 3.6, 2 / 3.2, 1 / 1.2, 0 / 0.2, 0 / 0.5 | chance: none confirmed (callconv is what byte-exact functions predict) |

103 off names have exactly one near hit; the 82 of the five real kinds are the proposals (47 access, 18 const,
7 pointer <-> reference, 6 int, 4 pointer cv; about 12 of them expected by chance; 31 class-consistent: the same
change confirmed at another slot of the class). 78 of the 82 are `exact` in symbols.json (the name comes from our
object), and none of the corrected names exists in our objects: each is a change of the source declaration, and
symbols.json follows the objects. 76 are name-only (access, const, pointer cv, pointer <-> reference): no code byte
changes expected, so no crediting change; the 6 int ones need a compile (signedness can change code). The link: the
one client build (non-incremental, from `app.lib`) does not order by name, so nothing moves; in an incremental link
(the `objs` trial) each correction moves one thunk into retail's bucket.

### 5.3 The missing pieces, and the library members

Measured 2026-11-25 (image builder IM4, week plan 2026-11-24 §2 D questions 3 and 4) with trial links of
run/2026-11-25's objects (the app.lib build of 05:13, master 9cd27adf5) and `tools/re/rsrc.py`, `rich.py`,
`members.py`; the link wrapper is `.work/im4/pdblink.py` (build.py's link with extra batch lines: a `subst E:`
for the PDB path, a second incremental link, the libraries' order, a replaced library). The one client build at the
run's head: **118,494 of 8,642,625 bytes in place (1.37 %)**. Each trial adds to the row before it:

| Trial (`--tag`) | Added | imagediff in place | What it shows |
|---|---|---|---|
| `objs` | IM2's object list (§5.1) on the current objects | 632,912 (7.32 %) | the baseline (IM2's 7.47 % was the objects of 2026-11-24 23:11) |
| `res` | `build/res/client.res` (`rsrc.py extract`) on the object list | 637,349 (7.37 %) | `.rsrc` 8,156 of 8,156 bytes equal at retail's RVA, 8,132 by section offset (the 12 data entries' RVAs), 0 in place: it lands at 0xBD0000, inside retail's `.data`, whose zeros give the +4,437 by chance |
| `pdb` | `/pdb:e:\build\beta\G\app\main\client_release\main.pdb` (E: a subst in the VM) | 637,395 | the NB10 record is 65 bytes as retail's, 60 equal (the signature, the age); the debug entry's SizeOfData |
| `wl` | wlib's 8 pulled members, wnet's 4 and wwlib's rawfile.obj on the line (retail's order) | 664,637 (7.69 %) | +27,288 over `res` (`.text` +20,800, `.rdata` +6,149); runs 2,689 -> 2,434 |
| `lo` | retail's library order (below) | 665,587 (7.70 %) | member order: longest common order 49.7 % -> 85.6 % of retail's 533 library members |
| `lo2` | WINMM and OLE32 with the first import libraries, VC6's `DDRAW.LIB` for the DX8 SDK's, the Miles import library naming `mss32.dll` | 665,115 (7.70 %) | the 17 import descriptors in retail's order with retail's DLL names; the rich header's 17 (product, build) kinds are retail's |
| `lo3` | the Miles import library in the long format (`lib /convert`) | 665,282 (7.70 %) | `e_lfanew` 0x128 as retail (headers 3,708 -> 3,875 of 4,096) |
| `all` | **every app object** on the line, the 94 that the one client build does not pull among them (745 + wlib's 9 + wnet's 4 + rawfile.obj, each by the median of its own ledger addresses) | **1,269,778 (14.69 %)** | `.text` 902,268 in place (12.5 %), `.rdata` 217,355, `.data` 76,614, `.reloc` 67,716; `.text` 0x6E8DE1 against 0x6E58DD (+13,572 bytes); 19,996 thunks (retail 19,983, 7 of them the update's), first app slot 0x429690 (0x429630), the library region from 0x8C3868 (0x8C1B64) to 0xA4510E (0xA420AC); the import directory equal to retail's (17 DLLs, every count; `.idata` 0x38D9 as retail); `e_lfanew` 0x130 again; the best trial |
| `upd3` | `lo` then an incremental link after two changed objects (COFF stamp and @comp.id changed) | | NB10 age 2, the debug entry's stamp and the NB10 signature kept, the rich header and `e_lfanew` rewritten: retail's marks (§5) |

In place the trials up to `lo3` gain little past `wl`: every section after `.text`'s first bytes is displaced until
the code sizes match (`lo3`'s `.text` 0x67E0CC against 0x6E58DD); `all` brings them within three pages. The pieces
below are measured on their own terms.

**Question 3: the pieces a VC6 link can reproduce.**

| Piece | Retail | Reproduced by | Bytes |
|---|---|---|---|
| `.rsrc` | 0xC47000, 0x1FDC bytes: VERSIONINFO (product "main", `main.exe`, its comment the build's user and time: Tue Mar 16 2004 05:46:17 PM, 01:46:17 UTC, 23 s before the file header's stamp: the update rebuilt the resources), a TYPELIB (`MSFT`, 1,544 bytes), DIALOGs 104-112 (captions "Earth & Beyond", "Create Character", ...), one STRINGTABLE block (the build's time, date and user); CVTRES 5.00.1735 (rich pair 6/1735) | `rsrc.py extract` writes them as a .res in the order of their data; LINK's CVTRES (the VM's is 5.00.1735) gives the section byte for byte | 8,156, all once `.rsrc` starts at 0xC47000 (the sections before it end where retail's do) |
| Entry point | 0xA2B674 = `_WinMainCRTStartup` (LIBCMT wincrt0.obj, exact) | LINK's default entry, nothing to set | 4; in place when the library region lines up to wincrt0 (`lo3`: 0x9C94AE) |
| Debug directory | one CodeView entry, 28 bytes at `.rdata`'s start; NB10 record (65 bytes) after the last section | `/pdb:` with retail's path gives SizeOfData 65 and 60 of the record's 65 bytes; an incremental update after a changed object gives age 2 (`upd3`) | 28 + 65; left: three link-time stamps (file header 0x4057AE00, debug entry and NB10 signature 0x4021A831: 12 bytes) that LINK 6.00 takes from the clock (no option), and PointerToRawData (the file's layout) |
| DOS header and stub | LINK 6.00's 0x80 bytes | every link: 128 of 128 equal once `e_lfanew` is 0x128 (`lo3`) | 128 |
| Rich header | 0x80-0x120: 17 pairs, key 0xDF765B66 | `rich.py`: the key is 0x80 + the stub's bytes rotated + each pair rotated by its count; it recomputes on retail and every trial. With retail's pairs over `lo3`'s stub the key is retail's. `lo3` has retail's 17 kinds; its order differs in the first five (LINK lists a kind by first sight, newest first) | 160 bytes, equal only with retail's counts and order |
| `e_lfanew` and the PE header after it | 0x128 | the rich block's end + 8 in `lo`, `lo3` and the one client build; 24 bytes after it in `objs`, `res`, `pdb`, 16 in `lo2` and `all` (the slack follows the inputs; its rule is not known) | +167 header bytes (`lo2` -> `lo3`) |

The rich header's counts that still differ in `lo3` (`rich.py --diff`): C++ 12.00.8799 objects 1,054 against 914,
C 12.00.8797 201 against 204, cvtomf/aliasobj 7291 11 against 10, Import0 312 against 299 (13 imported functions:
retail imports GDI32 29 and USER32 60, ours 17 and 59). In `all` Import0 is retail's (the 94 objects import the 13)
and the C++ objects are **1,007 against 1,054**: retail's link took 47 more translation units of E&B's and
Westwood's code than ours (files merged in our tree, or sources not reconstructed; not resolved). The
import-member pair 4/8447 is 96 as retail's once mss32.lib is long format (81 Miles imports + 9 Bink + 6
descriptors), and 19/8034 is 21 with VC6's `DDRAW.LIB` (the DX8 SDK's ddraw.lib carries 37/8755, a kind retail
does not have).

**Question 4: the library members** (`members.py` on the `res` map; `.work/im4/members/`).

| Finding | Evidence | In the trial |
|---|---|---|
| **94 of app.lib's 745 objects are retail's and the one client build does not pull them** (nothing else of ours references them; the trials before `all` pulled two, spline and unknown_px_callbacks, from app.lib among the libraries): bandwidthaccounting, the expression parser's 10 expr_*, attrib_dir and attrib_dir_collective, boolpars, htmlview, ini_manager, lookup_table, kv_acc_time, the 4 packet objects pkgeaset / pkunknown_85d7b0 / _861760 / _861b30, ...); retail linked its app objects from the command line (§5), where LINK keeps an object whether anything references it or not | every one of the 94 holds own (not shared) ledger addresses in retail's app region; 39 of them have functions named in symbols.json (exact). 78 of retail's 1,211 static initialisers lie in 60 of them and never run in the one client build: 55 a header static's guard and its atexit, 20 their own objects' globals (unused by the rest of ours), 3 Delta type numbers taken from DeltaUnknownCounter 0xBE3B44 (ui_hdamg 0x59C6C0, ui_mount 0x5C8820): the one build numbers those types in another order (ids compared inside the process only) | `all`: +604,496 bytes over `lo3` |
| wlib (configfile, critsec, streamer, unknown_8b45b0, wdebug, wstring, wtime, xtime), wnet (tcpcon, tcpmgr, tcpqueue, udp) and wwlib's rawfile.obj are **app objects** in retail: thunked, in the app region | their 233 paired functions all lie in retail's app region (0x683BE0-0x8C0600), none in its library region | `wl`: +27,288 bytes |
| Retail's library order: WS2_32, WINMM, ADVAPI32, KERNEL32, USER32, GDI32, OLE32, wwmath, d3dx8, ww3d2, wwlib, wwdebug, VFW32, wwaudio, mss32, wwsaveload, COMCTL32, SHELL32, authlogin, wwshade, WININET, binkmovie, LIBCPMT, LIBCMT, COMSUPP, LIBCIMT (2026-12-10: the old-iostream RTTI 0xBD3328, vtables 0xB18FF0 and code 0xA40B38 follow comraise.obj's), OLEAUT32, URLMON, DDRAW, binkw32 | the member runs (wwmath 0x8C1F10, d3dx8 0x8E3B36, ww3d2 0x909540, wwlib 0x9C7850, wwdebug 0x9E9F70, wwaudio 0x9EE9B0, wwsaveload 0xA03C30, wwshade 0xA07CE0, binkmovie 0xA16250, LIBCPMT 0xA18314, LIBCMT 0xA25A2C); the import stubs between them (WS2_32's at 0x8C1B64 before wwmath, AVIFIL32's at 0x9EE980, mss32's 81 at 0xA03A10, COMCTL32 / SHELL32 / authlogin at 0xA07CB0, WININET at 0xA159A0, binkw32 at 0xA41C3A); the import descriptors' order | `lo2`: descriptors in retail's order; members in order 85.6 % (d3dx8, LIBCPMT, wwshade, binkmovie 100 %, LIBCMT 86 %, ww3d2 76 %, wwaudio 59 %: inside a library the members come in the order LINK resolves their symbols, not by the library's order) |
| Retail's ddraw import library is VC6's `DDRAW.LIB` | rich 19/8034 21, no 37/8755 | `lo2` |
| Retail's Miles import library: long format, LIB 6.00.8447, DLL name `mss32.dll` | rich 4/8447 96; the descriptor's name; ours (`mkmss32.py`) links its stub as `Mss32.dll` and LINK 6.00 writes short-format members | `lo2`, `lo3` |
| ww3d2's **w3dexclusionlist.obj is ours only** (7 functions, 2,000 bytes) | pulled by hanimmgr.cpp's `Free_All_Anims_With_Exclusion_List` (and `Create_Asset_List` beside it): neither is in retail, whose `Free_All_Anims` 0x964BE0 is followed by `Add_Anim` 0x964C40; no name, RTTI or string of the class in retail; nothing calls the two | still linked |
| wwlib's stimer.obj (2 functions, 128 bytes), imported for ddraw.cpp (EXTRA_FILES) | no retail address named | still linked |
| The CRT, LIBCPMT, COMSUPP and d3dx8: no member difference shown | `.work/libs/m_*.json`: every member exact in retail but not in our map shares its addresses with a member ours pulls (identical code, `cprintf`/`output`, `wfopen`/`fopen`, d3dx8's inline vectors ...) or lies inside another function (`_wctype.obj`'s 17-byte `isw*` inside `isalpha`); our members without an exact retail address are the matcher's `short` (23 bytes or less) or `multiple` (memcpy and memmove, both in retail at 0xA25F50 and 0xA2C150); open: `wcscmp.obj` (53 bytes, `none`). LIBCIMT (the old iostreams, 6 members) has no match data | |
| Retail's library region outside our members' runs: 239 gaps, 103,866 bytes | `held` 36 gaps, 30,023 bytes (every function an exact match: statics our map does not list); `part` 18, 10,901; `unnamed` 185, 62,942 bytes, 743 functions: in our libraries' blocks about 30 KB (ww3d2 13,600, wwlib 4,640, wwmath 4,336, ...: their unmatched functions; binkmovie's 0xA16C90 gap of 12 is subtitlemanager.obj's place, its names not in symbols.json), in the CRT's about 37 KB (LIBCMT 15,106; LIBCPMT 17,419, the app's `std::` COMDATs placed among its members; COMSUPP/LIBCMT 4,408) | |

App objects: every one of the 745 holds retail addresses (the ledger's `in_tree`); §5's object runs are their
placement measure. With every app object linked, our libraries' members not pulled are wwmath's colmathsphere,
euler, obbox, ode, vehiclecurve, ww3d2's meshbuild, polyinfo, renderobjectrecycler, soundrobj, streak, streakrender,
stripoptimizer, txt, txt2d, w3d_dep, wwaudio's listenerhandle and wwsaveload's parameter and wwsaveload.obj: none
with more than one own function named in retail (`.work/im4/unpulled.py`).

**What it implies (proposals for the user; nothing of the one client build changed).** In the order of their
bytes: (1) every app object on the link line, wlib's, wnet's and rawfile.obj with them (the incremental `objs` link,
with §5.1's thunk order; `all` is the measure); (2) retail's library order, VC6's DDRAW.LIB, a long-format `mss32.lib` naming `mss32.dll`
(`mkmss32.py`: `/out:mss32.dll`, then `lib /convert`); (3) the resources from client.exe (`rsrc.py extract`, no outside
data) on the link line; (4) `/pdb:` with retail's path (an E: subst in the VM); (5) the three stamps and the age
only by an incremental update and the link times themselves, which LINK takes from the clock: left to imagediff's
"set at the end" unless the user wants a post-link stamp. In the code (the coordinator's call, D246):
hanimmgr.cpp's two exclusion-list functions and w3dexclusionlist.cpp are not retail's.

### 5.4 The trial at the run's head, LINK's e_lfanew rule, the .text surplus and the 47 objects

Measured 2026-11-25 (image builder IM5, week plan 2026-11-24 §2 D) on run/2026-11-25 with §5.1's thunk-order name
corrections and hanimmgr.cpp's exclusion-list functions and w3dexclusionlist.cpp dropped (§5.3; wt/IM5A, every
library rebuilt there), with `.work/im4/pdblink.py` and `objorder3.py` as in §5.3's `all`. The one client build of
that tree: **117,726 of 8,642,625 bytes in place (1.36 %)**. The `all` trial: **1,274,523 (14.75 %)**, from §5.3's
1,269,778: `.text` 907,247 in place, its size 0x6E8181 against retail's 0x6E58DD (**+10,404 bytes**, from +13,572);
headers 3,901 of 4,096 (`e_lfanew` 0x128 as retail's, by the rule below); the rich header's C++ 12.00.8799 count
1,006 against 1,054 (the exclusion list was one of ours only).

**`e_lfanew` is a function of the rich key.** LINK.EXE 6.00 sizes the rich block at 0x43FDD0: it walks the modules,
counts each @comp.id (newest first), computes the key (§5.3), and allocates 8 * (pairs + (key >> 5) % 3) + 0x20
bytes; 0x445828 stores e_lfanew = 0x80 + that size (the stub's 0x80). So after 'Rich' and the key come 8, 16 or 24
zero bytes as `(key >> 5) % 3` is 0, 1 or 2: no input of its own. Retail's key 0xDF765B66 gives 0 (0x128).
`rich.py` prints the rule's e_lfanew beside the image's; it holds on retail, the one client build, `client-inc`,
`objs`, `objsrev` (24 bytes after), clienttest (24), udpreplay, clientpoc and this `all` (8). An image gets retail's
0x128 once its pairs (and so its key) are retail's; until then it is 8 bytes in three keys.

**Where `.text` grows** (`tools/re/objsizes.py --map ... --ledger ...`, `growth.tsv`): the functions named once in
both images (symbols.json, our map), kept where the two orders agree, are fixed points; the displacement change
from each to the next, summed per object, telescopes to the region's growth.

| Region | Growth | Where |
|---|---|---|
| app (0x429630-0x8C1B64) | +7,328 | up to 0x4E9CB0 about -1,300; 0x4E9CB0-0x5296D0 +5,700, of which WinMain's guest place (the update, §5: our WinMain in main_client.obj's run, retail's at 0x526DE0 in 0x522860's slot; -21,200 then +25,088 around it) +3,888; 0x5296D0-0x66B770 +3,000 (single functions in ui_attrb_skills, ui_avatr, ui_class, ui_manu, ui_mfd, ui_starbase ... larger or smaller, mostly cancelling); flat to the end |
| library (0x8C1B64-0xA420AC) | +2,080 | ww3d2 +1,648 (light.obj +1,088, below), LIBCPMT +3,478 (xstrcoll: the app's `std::` COMDATs placed among its members), wwshade -1,968 and COMSUPP -1,446 (block edges); wwmath, d3dx8, wwaudio, wwsaveload exact (0); member-order swaps inside ww3d2 and wwaudio cancel (assetmgr -40,384 / line3d +37,408, render2dsentence / decalmsh 28,864, pot / colmathline 12,320, ...) |

Functions of ours retail does not have, found by the growth inside one member's run (each `none` in the gaps
reports, nothing calls them, Renegade's 2002 GTH additions as D9 excludes the Generals team's changes):
`LightClass::Is_Within_Attenuation_Radius` and `Compute_Lighting` (2/13/2002 gth; retail's
`Get_Obj_Space_Bounding_Box` 0x953AC0 is followed by `Load_W3D` 0x953AE0; 1,088 bytes) and
`ChunkLoadClass::Peek_Next_Chunk` (3/4/2002 gth; `Open_Chunk` 0x9D4310 is followed by `Close_Chunk` 0x9D4370; 144
bytes). Dropped on wt/IM5B (definitions only: blanking their declarations in light.h / chunkio.h moved
bmp2d.cpp's registers and cost Bitmap2DObjClass's constructor 0x974420 its pair).

**The CRT initialisers.** Retail's table has 1,211 entries, ours (the `all` trial) 1,251. Per library block they are
equal (wwmath 38, d3dx8 2, ww3d2 127, wwlib 21, wwdebug 1, wwaudio 16, wwsaveload 7, wwshade 31-32, binkmovie /
LIBCPMT / LIBCMT / COMSUPP 27-28); the app region holds **940 in retail, 980 in ours** (each .obj's `.CRT$XCU`
relocations give ours exactly). 21 of the 40 are `std::ctype<unsigned short>::id`'s guarded initialiser (`mov cl,
[guard]` ...: 575 in retail's app region, 596 in ours): objects of ours that instantiate the wide `ctype` facet
where retail's do not (a header difference, 32 bytes of code and a 48-byte slot each). By retail's object runs, 39
objects of ours carry one initialiser more than retail's run of the same object (two in money.obj and
unknown_46c730.obj): unknown_445740, land, unknown_46c730, unknown_474530, unknown_root, encode, unknown_changes,
lookup, policy, delta_visitor, kv_acc, kv_acc_string, kv_acc_time, expr_lexer_matchers, money, unknown_51c800,
main_client, client_item_property_special_maker, ui_bio, ui_login, ui_mfd_extended_context_strings, ui_popupmsg,
unknown_644e50, unknown_646170, gd_gauge, unknown_675120, drag_mouse, loadingview, viewbttn, unknown_6ca0c0,
fonttexture, mousetbl, enbscene, nlp, unknown_7e1e40, faction_and_reputation, unknown_galaxy, pal_mgr, udp
(`.work/im5/xcu.py`).

**The 47 C++ objects** (rich 11/8799: 1,054 in retail, 1,006 in `all`; the kind is the build's own compiler, so
only E&B's and Westwood's objects count: the MS libraries carry other builds). They hold no code of their own:
retail's app region outside our objects' runs is 143 gaps of 87,520 bytes and 295 functions, every one between
two of our objects and the largest WinMain's guest place (20,944 bytes, 2 functions) and unmatched functions at
an object's edge (11,680 in unknown_6ca0c0's, 6,544 and 6,096 in unknown_46c730's); the library region's gaps in
our libraries' blocks are under 1,700 bytes each (statics; the large ones are LIBCPMT's, LIBCMT's and d3dx8's);
and of retail's 940 app initialisers one (0x46C710) lies outside our objects' runs. So the 47 are translation
units with no function and no initialiser of their own: data-only files (tables, strings, constants) or files
whose code is all COMDATs another object supplies first, whose data our tree defines in other objects. Their
data placement in `.data` / `.rdata` (object order) is the next measure (§5.5: they have no data run either; its
last part, of 2026-11-27, narrows the kinds to two and names 13 candidates).

What it implies (proposals, nothing of the one client build changed): (1) wt/IM5B's three functions out of
ww3d2 / wwlib (1,232 bytes of `.text`); (2) the `ctype<unsigned short>` instantiations: find the header that makes
21 objects instantiate the wide facet (their includes against a retail-like object's); (3) the 47 code-less
objects from `.data` / `.rdata` (each data-only object of retail is a run of globals in object order).

### 5.5 The extra initialisers' causes, and the 47 code-less objects in the data sections

Measured 2026-11-25 (image builder IM6, week plan 2026-11-24 §2 D) on run/2026-11-25 (wt/IM6A, every library
rebuilt there) with the scripts in `.work/im6/` (`seg.py`, `incall2.py` / `pp.py`, `datamap2.py`, `datalayout.py`,
`dataspan.py`, `spanref.py`).

**The initialisers (§5.4's 40).** Retail's table is read per object with two rules the code shows: an object's
`.CRT$XCU` entries are contiguous, `<string>`'s guarded `ctype<unsigned short>::id` initialiser is its last
(workflow 3.3), and an initialiser's code lies in its object's code, a header static's (permstr.h's
PermStringInit) at the object's start, the ctype guard at its end; so a PermStringInit right after an object's
guard or code opens the next object. Ours per object come from the `.obj` files: a walk of each file's includes that
follows `#ifdef` / `#if defined` (`pp.py`) predicts all 745 objects' ctype, PermStringInit and ios initialisers
exactly (595 + 150, 134 + 611, 2 + 743). The 40 extra are no single header: 31 objects reach `<string>` (a header
that includes it for `std::string`, which `<vector>`'s `<stdexcept>` / `<xstring>` already declares; only
`<string>` itself instantiates the facet), 17 reach permstr.h, money.cpp includes `<iostream>`. wt/IM6A cuts
33 of them (980 -> 947 app initialisers) where the client's table says so, with no pair lost but two (the commits name each object's evidence; D240 rows: the font split costs FontDatabaseClass::Load_Init 0x6BF330 two instructions' order; message_filter's guard credit 0x4BDFB0, which the table gives to message_server's object, whose own `<string>` costs 0x4BCB50):
land.h's `<string>` (4 objects), money.cpp's `<iostream>` (2), permstr.h in six .cpp files whose credited
PermStringInit opens the next object (0x52CF40, 0x669F60, 0x7231C0, 0x560880, 0x5AF980, 0x5DBF70),
KVEncoderClass out of delta.h into kv_encoder.h (6), header splits by class (expr_lexer_match.h,
packets/relationship.h, kv_accessor.h, string_value.h, kv_string_encoder.h, fontsys.h, fontstring.h, smouse.h,
packets/packet_data.h) each included where its declarations stood, and unknown_7cef30.h's `<string>` moved into its
two .cpp files, unknown_675120.cpp takes UIMeshClass from ui_mesh.h, not sclient.h, and unknown_4be9d0.h std::string from <xstring>. Left (7 initialisers net; the objects named per retail run, some of them attribution noise at run edges): the objects that include a large part of the client
(unknown_6af220's guard 0x6B2410 sits after ui_guild_list's misplaced run, a pair of run-edge noise; viewbttn, mainview, mv3dview, ui_analyze, loadingview, main_client, starmap_data:
their .cpp's own include lists, not one header), interface_scene (hash_map.h's `<string>` for `hash<string>`: 11
other objects reach `<string>` only through it and keep the guard in retail), message_server (the guard 0x4BDFB0 is its own; `<string>` in it moves 0x4BCB50), and the PermStringInits of objects that reach permstr.h through kv_pair.h /
name.h (avatar_desc, unknown_445740, ui_mfd_extended_context_strings, unknown_644e50, unknown_646170, loadingview).
At wt/IM6A's head (22861ff89) the one client build has 119,292 of 8,642,625 bytes in place (1.38 %) and §5.3's
`all` trial 1,270,813 (14.70 %; `.text` 0x6E85F1, +11,540 over retail's on this run head; `e_lfanew` 0x130 by the key's
rule); at its second commit the two were 119,023 and 1,268,026.

**The last seven, read again.** The run-edge attribution above misreads two things: a retail initialiser's kind
when a `mov ecx, imm32` holds an 0xE8 byte (seq.py's byte scan; `.work/im7/rkinds.py` decodes with capstone:
retail's 940 are 577 guards, 119 PermStringInits, 2 ios, 242 others, permstr.cpp's own inlined one among the others),
and an initialiser's owner at a run edge. Aligned per kind against our objects' `.CRT$XCU` entries in the all
trial's object order (`.work/im7/objseq.py`, read from the `.obj` files: no link needed), the 7 were 5 PermStringInits
(fp_ita, loadingview, unknown_644e50, unknown_646170, ui_mfd_extended_context_strings), wnet's udp.obj's
PermStringInit and 2 `<string>` guards (viewbttn, and main_client, whose code is WinMain's guest of the update: the 15
guards from 0x517210 to 0x521B00 are the 15 objects' around it in our order, none is left for it), less message_server's guard 0x4BDFB0 (the D240 row).
The other files named above hold their guard in retail, inside their own code: mv3dview 0x7F0F30 (given to ww3d2's
collect.obj above), interface_scene 0x6DA900, mainview 0x514C40, ui_analyze 0x546860, loadingview 0x692740,
starmap_data 0x7BF7D0; avatar_desc's object opens with its PermStringInit 0x4BE920 (through the thunk 0x40FF65).
Cut, each by its object's table: loadingview.cpp without unknown_root.h (its clock Unknown_Get_Ticks declared
locally), unknown_644e50 / unknown_646170 without the auxdata.h of ui_starbase.cpp's preamble, fp_ita.cpp
without permstr.h (the PermStringInit 0x448BE0 after unknown_445740's guard is unknown_445740's: the table's one
entry out of code order, its run [0x448BE0, 0x448BB0] between two zero slots, and its static 0xBDC064 right before
unknown_445740's FollowUsesPursue 0xBDC065; the code order alone, the run-edge rule, gave it to fp_ita), udp.cpp without permstr.h (0x8C0690 after its
guard opens unknown_login_data's object). App-region initialisers 947 -> 942 (app 936, wlib / wnet 6). Left: ui_mfd_extended_context_strings (its
base's header, ui_mfd_extended_context.h, the client's `__FILE__`, reads DeltaCompoundClass +0x70 inline, so delta.h
and name.h's permstr.h; a static-free name.h costs 73 objects that open with one, a static-free kv_encoder.h costs
avatar_desc's 0x4BE920 and 0x4BE950), viewbttn and main_client (every `<string>` path through pk.h, client.h, co.h,
option.h, soundlib.h, hash_map.h and the rest: those headers without it leave 200 objects that hold the guard in retail
with none, so the original's `<string>` includes sat in other files than ours: a census of who uses std::string's
operators, not a split), message_server (`<string>` anywhere in its file, last line included, drops an EH state from
the destructor 0x4BCB50: the CritSec member's unwind). imagediff.py, before -> after: the one client build 118,895 -> 118,418 of 8,642,625 bytes in place (1.37 %), §5.3's
`all` trial 1,289,036 -> 1,286,618 (14.89 %; after the first three cuts alone 1,286,976). Fewer bytes in place for code
that is the client's: each cut initialiser and its atexit stub take their slots out, and the code after them moves
against runs that lined up only by our other displacements (`.text` is still larger than retail's), so neither
figure measures these cuts; 0x448BE0 sits after unknown_445740's guard in the client, where no source order of ours
puts a header static, so giving it back to its object costs its code position too.
The objects' own runs (§5's first question) over the app objects with `linklayout.py --objects`: 513 of 514 named
objects in one run; the one function outside, DeltaVisitorClass::Visit_Children 0x4B0860, is our placement in
unknown_root.cpp (delta_visitor.cpp's notes give it that object), not a mark of the update.

**The 47 objects: data.** Retail's addresses of our globals come from the DIR32 relocations of every exact
function (relaudit's reading; statics and literals keyed by object). Placed by our owning object and ordered by
link index, the data sections follow our object order: `.rdata` 1,832 symbols of 587 objects, 1,809 on the
longest rising chain; `.bss` 617 of 259, 609; `.data` 456 of 167, 402 (the 40 others are `.bss`'s first objects,
past `.data`'s raw end). Literals and float constants are pooled (`""` at 0xB6E944 is read by 227 objects), so
they are left out. Off the chain, with retail's neighbours:

| Retail | Ours | Between (retail order) | Reading |
|---|---|---|---|
| 0xBA8C20-0xBA8C50, 13 `char *` (the chat channel names, "General" ... "Enforcers") | ui_chat_panel.cpp's `Unknown_BA8C20` ... | chartemplate.obj and color_common.obj (ours between: chat_defs, circbuff, item_template) | chat_defs.cpp's globals, not ui_chat_panel's |
| 0xB90C60 `_Unknown_B90C60` (5) | ui_starbase.cpp | pdaint.obj and sbaseview.obj (ours between: two objects) | another object's static |
| 0xB08C90-0xB08CC4, 13 `const int` | gadget.obj | recustomization_cost and bandwidthaccounting | per-object copies of a header's consts (relaudit's case): the majority copy, no placement |
| 0xB0804C `const int` | gd_attrb_skills.obj | ship_pip and time_mgr | the same |
| `___stl_prime_list` at 0xAE70AC, 0xAE7270, 0xAECC50, 0xAF8ED0, 0xAFF270 | 5 objects | each the first includer's | SGI's per-object static const |
| 0xBDBE48, 0xBDC064 `_PermStringInit` | unknown_445740, fp_ita | main / unknown_445560 | the PermStringInit statics of the neighbour, as the CRT table says |
| 0xC404F8-0xC41554 (5 symbols) | htmlview (4), mainview | after the last app object | past every app object's `.bss` |
| 0xB10ED0 vtable `DynamicVectorClass<PlayingSoundStruct *>`, 0xB26858 `bad_cast`'s throw info | unknown_fontsound, money | after the app objects | COMDATs LINK placed with the libraries' |

Spans (`dataspan.py`: retail's distance between two anchors against ours, our objects' plain sections and the
pooled COMDATs each owns first): `.data` +148,064 bytes over 140 anchor objects, `.rdata` +41,068 over 58, `.bss`
+23,891 over 259. The large ones are tables and literal pools of objects of ours (guild_strings' GM texts
0xBA9B00-0xBAE0B8, ui_registration's 0xB85EF8-0xB8892C, sclient's chat commands 0xB98088-0xB9B9D4,
co's 0xB0069C-0xB01FE4 `.rdata`, ...): `spanref.py` finds every one read from the objects between its anchors and,
for pooled literals and floats, from objects anywhere: none is data that no object of ours reads. Retail's
`__FILE__` strings name 437 `.cpp` files: every one is a file of ours (wnet's tcpqueue.cpp in libs/), so no file
with an assert was merged into another.

**What the 47 are.** No code of their own (§5.4), no initialiser, no data run of their own that the relocations of
our exact functions reach, and no assert: translation units whose release build compiles to nothing linkable
(files under `#ifdef` of a debug or tool build, declaration-only files; E&B's objects are on the command line, so
LINK keeps an empty object and counts it in the rich header), or data read only by functions not yet exact
(those spans are listed above). They cost the image only the rich header's C++ count (and through the key,
`e_lfanew`, §5.4); 47 empty C++ objects on the trial's link line raise its count to retail's 1,054 and move nothing
else (§5.7's `emp47`; `e_lfanew` stays off, the C and cvtomf counts differ too).

**The 47 against Westwood's source, and the first 13 candidates.** Worked out 2026-11-27 on PR #329's branch
(`tools/2026-11-27-exact`, wt/EX; scripts in `.work/exact/`: `ea_empty.py`, `skel_candidates.py`, `add_files.py`,
`objempty.py`, `richcount.py`, `dialogs.py`), merged; progress.md's log entry of that day has the calls.

*What Westwood's projects leave empty* (EA's Renegade, Generals and Zero Hour through a textual release
preprocessor pass; nothing compiled, nothing checked against client.exe): 1.5-2.5 % of a project's .cpp files,
of two kinds only. (a) A whole file under `#ifdef WWDEBUG` / `_DEBUG` / `#ifndef NDEBUG` / `#if 0`. (b) A skeleton
.cpp that only includes its own header, beside a template or inline class.

| Project | Release .cpp | Empty in release |
|---|---|---|
| Renegade `Commando\commando.dsp` (the exe) | 234 | 3: WOLDiags, netgraphs (`WWDEBUG`), dlgmpwolgoodies (`#if 0`) |
| `Combat.dsp` | 128 | 1: statemachine (skeleton) |
| `Scripts.dsp` | 45 | 2: DPrint (`_DEBUG`), Test_JDG_EVA (includes only) |
| `launcher.dsp` | 18 | 1: DebugPrint |
| wwphys | 93 | 7: bin_aabox, bin_axes, bin_obbox, bin_point, bin_vector (`WWDEBUG`), bpt, rbody_obsolete (`#if 0`) |
| ww3d2 | 103 | 2: meshdam (`#if 0`), prim_anim (includes only) |
| wwlib | 85 | 1: refcount (`#ifndef NDEBUG`) |
| Generals `GameEngine.dsp` | 543 | 6: PreRTS (`/Yc`), INIModel, DrawableManager, NetMessageStream, Directory, MiniLog |
| Generals `GameEngineDevice.dsp` | 91 | 2: W3DGameLogic, W3DDebugIcons |

Zero Hour adds crc.cpp (`_DEBUG`). Not the origin: precompiled-header sources (no `/Yc` or stdafx in Renegade's
game projects, none in our app), `Exclude_From_Build` files (never compiled, so never counted), `/OPT:REF`
(retail is `/OPT:NOREF`), and VC6's class wizard (its GUID `_INCLUDED_` guards and "Construction/Destruction"
banners: 0 / 0 in Commando, Combat, wwlib, wwphys, WWOnline and Zero Hour's GameEngine, 240 / 2 in the tools,
in ww3d2 only three MFC test apps' headers and framgrab.cpp / intersec.cpp; and a wizard .cpp keeps an out-of-line
constructor and destructor, so it is not empty). Westwood's rate gives 12-20 empties for the app's ~794 files;
47 is 5.9 %, so skeletons carry most of it, if the rate holds for E&B.

*Only objects on the link line count.* An empty library member defines no external, so LINK never pulls it and
the rich header never sees it: the 47 are app (or wlib / wnet) objects, not members of the Westwood libraries.
The EA library files empty in release in Renegade and in Generals / Zero Hour, whose headers the tree holds
(wwlib refcount.cpp and surface.cpp, ww3d2 meshdam.cpp and prim_anim.cpp, Renegade's copies; Zero Hour's
tgatodxt.cpp left out, in one tree only), build empty and are in the tree for the source's sake; they cannot
move the count.

*The test for a candidate* (`objempty.py OBJ...`): empty means no section with raw data but `.drectve` and
`.debug$S|T|F`, and no symbol but `@comp.id` and the section and file records. A skeleton passes only when its
header's whole include closure is free of statics: one that reaches `<string>` gets the wide-ctype guard (a
`.CRT$XCU` entry and the external `?id@?$ctype@G@std@@$E`), one that reaches permstr.h gets PermStringInit, and
the 47 have no initialiser (§5.4). So the form of a skeleton's header is constrained by the same include facts as
this section's first part, and a template header that needs `std::string` is not one of the 47 in that form.

*The candidates.* 74 app headers have no .cpp of the same name (`skel_candidates.py`); 34 are generated
(`aux_*`, `aux_roots*`), and of the rest 28 with real names (not `unknown_*`, not provisional) got an include-only
skeleton (`add_files.py`):

| Result | Files |
|---|---|
| 13 empty, kept | common: average, network_ini; shared: duration, graphics_settings, kv_accessor, land_lighting, string_value; shared/expr: expr_lexer_match, expr_math_parser; client: gadget_collection_interface, ui_mfd_extended_context_base; packets: packet_data, relationship |
| 12 dropped: `.CRT$XCU` and the ctype guard | auxdata, client_object_events, data_binder, definition_auto_ptr, definition_manager, delta_array, delta_template, expr_math_builder, expr_math_eval_impl, expr_math_lexer, kv_acc_array, kv_string_encoder |
| 2 dropped: `.CRT$XCU`, another static | delta_item_array, rtti |
| 1 dropped: code | fontstring (48 bytes of `.text`, a vector constructor iterator) |

The 13 are candidates by form only: nothing in client.exe names any of them (an empty object leaves no string,
no symbol, no byte), so each name is provisional (D137, said in its ledger description) and the only measure is
the count. With them `verify.py --lib app,wwlib,ww3d2` has 0 errors and `pairs_cmp.py` against the commit before
gains and loses nothing.

*The count* (`rich.py --diff` on the exact build; `richcount.py` lists the objects on the line with their
@comp.id): C++ 11/8799 **1,008 -> 1,021** of retail's 1,054 with wlib / wnet on the line, so **33 are unnamed**;
C 204 against 201 and cvtomf 10 against 11 are separate differences. A first reading of 1,020 (12 for 13) was
no property of the skeletons: wt/EX held only copies of wlib's and wnet's `.lib` files, `exact_objects` silently
skipped their 13 objects (wlib configfile, critsec, monod, unknown_8b45b0, streamer, wdebug, wstring, wtime,
xtime; wnet tcpcon, tcpmgr, tcpqueue, udp), LINK pulled 12 of them as members and one unreferenced wlib member
stayed out. `exact_objects` now stops on a missing object. The lesson for any count taken from a worktree: an
object reached as a library member is counted only if something references it, so check with `richcount.py`
that every expected object is on the line before reading a difference of one.

*The dialogs.* Of `.rsrc`'s 9 DIALOGs retail opens three (106 the options dialog, `DialogBoxParamA` at 0x846CA7;
its one page 111 "Account", `CreateDialogParamA` at 0x847427 through the page table 0xBAF730; 112 the license,
`DialogBoxParamA` at 0x847EAA), all reconstructed (optdlg.cpp, unknown_847d20.cpp). 104, 105 and 107-110 (a
developer launcher's character list and create, the server / client / debug tabs, an empty host) have no code
in retail: compiled out, or a shared `.rc`. Their dialog procedures' files may be some of kind (a)'s share of
the 47; the image cannot name them.

Open: the 33; kind (a)'s files (whole-file debug or tool code) leave nothing in the image to test, so beyond the
headers without a .cpp the count is the only evidence, and a file added to reach it stays provisional.

### 5.6 The last initialisers: WinMain's object; the object order rule; the trials at the run's head

Measured 2026-11-26 (image builder IM8, week plan 2026-11-24 §2 D) on run/2026-11-26 (wt/IM8, every library
rebuilt there) with the scripts in `.work/im8/` (`objwin.py`, `ownrange.py`, `strcut.py`, `objalpha.py`,
`objoracle.py`, `objlcs.py`, `secorder.py`, `zeros_walk.py`, `zseq.py`, `inplace.py`, `trial2.sh`,
`trials_after.sh`, `trials_before.sh`).

**The initialisers: 942 -> 940, retail's count.** Per object (§5.5's alignment, each initialiser's owner by the
object's own ledger range, `ownrange.py`):

| Object | Ours before | Retail | Cut |
|---|---|---|---|
| ui_mfd_extended_context_strings | PermStringInit + guard | guard only (run 0x5C1090-0x5C1F60; its neighbours ui_mfd_extended_context 0x5BF460, harvestable 0x5BF6E0 and ui_mfdm 0x5C1F90 open with one) | ours reached permstr.h only through ui_mfd_extended_context.h -> kv_encoder.h -> delta.h -> name.h, which that header needs for the Watch class's inline `Update_Context` (`Field->Unknown70`; its FAIL_IF l.65 / G_ASSERT l.119 carry the client's `__FILE__` 0xB82458). The base class `UIMFDExtendedContextClass` moves to `ui_mfd_extended_context_base.h` (interim, D137), which strings.h includes: no pair moved |
| main_client, main | main_client's guard; main.obj's run 0x4441E0-0x445560 as one object | no main_client object (no run, no CRT entry: WinMain 0x526DE0 is the update's guest); the generators' four initialisers, a zero slot, then ios_base::Init 0x4442C0, _Winit 0x445260, the guard 0x445540, a zero slot | **WinMain is main.obj's**: that run holds 3,024 bytes of int3 at 0x444390, after ios_base::Init's atexit 0x444380, 16 bytes short of the 3,040-byte WinMain the update moved out (§5), and main_client.cpp (`__FILE__` `e:\build\beta\G\app\main\main_client.cpp`) calls main.cpp's hooks and reads its tick count. main.cpp now `#include`s main_client.cpp (after `<iostream>`, before the hooks; alone main_client.cpp compiles to nothing, `#ifdef MAIN_CPP` on a blank line). The zero slot after the generators ends an object (below): they are `unknown_4441e0.cpp`'s (name provisional, interim D137). Cost: five pairs lost outright, D240 (0x4442C0, 0x444380, 0x445260, 0x445300, 0x445540: byte-identical, objmatch's CRT table round no longer widens main.obj's range, which reaches 0x526DE0, down to them) |
| viewbttn | PermStringInit + guard (and unknown_6b6050.cpp's guard) | PermStringInit 0x6B5650, the guard 0x6B6180 | **one object** (PI1, run 2026-12-09): the starbase gadget 0x6B6050-0x6B619F (unknown_6b6050.h) is viewbttn.cpp's tail, so the guard 0x6B6180 is viewbttn's; unknown_6b6050.cpp, which included `<string>` for that guard alone, went into viewbttn.cpp (pairs: 6 moves, 0 lost). Earlier reading: viewbttn ended at 0x6B602D without `<string>`, which 16 headers of its closure (pk.h, client.h, option.h, soundlib.h, ...) contradict |
| message_server | none | guard 0x4BDFB0 | added (run 2026-12-02, N24): `<string>` in message_server.cpp; it cost the destructor 0x4BCB50 its EH state only while tcpmgr.h declared `~TCPMgr() throw()` (an E&B edit, back to EA's `~TCPMgr()`, 0x8BCA90 unchanged) |

So the app region has 940 initialisers as retail's, with two per-object differences left (viewbttn one more,
message_server one fewer; message_server's was added 2026-12-02, viewbttn's settled 2026-12-09 as one object with
unknown_6b6050's code).

**The CRT table's zero slots: the incremental link's padding, and object boundaries.** Our `all` trial's table,
walked against the link order with each object's `.CRT$XCU` entry count (`zeros_walk.py`): its 169 zero slots in the
app stretch all lie between two objects, none inside one, and every object of two or more entries is followed by
zeros (1 entry: none, 448 of 448; 2-6 entries: one, 155 of 155; 7, 8 and 11: two; 18: four); retail's 155 app
zeros lie between two objects 137 of the 138 times our ledger knows both sides, and the 138th lay inside our
main.obj, between the generators' Random4 initialiser 0x444240 and ios_base::Init 0x4442C0. So retail's object there
ends after the four generators: they move to their own object, `unknown_4441e0.cpp` (name provisional, interim
D137; main.cpp keeps `<iostream>`, the include of main_client.cpp, the hooks and the guard: retail's next segment,
IOS / WIOS / guard and a zero). Retail's table against ours predicted from the `.obj` files with that padding
(`zseq.py`): 1,107 tokens (167 zeros) against 1,108 (168), 940 initialisers each; the differences left are message_server's and viewbttn's
guards (above), and cordcon.obj's (two entries, the AutoPoolClass allocator's initialiser 0x84DF30 and the guard 0x856870, and no zero after them in retail: the one place retail has an object of two entries without one; not resolved). A third, event.obj's zero, is cut: retail lists event's ActiveIterators 0x4E8670, then 0x4E93B0, 0x4E93E0 and g_assert's map 0x4E9490 with one zero after 0x4E9490 only, so event's object has one entry and g_assert's three: the two 12-byte statics `{"", "", -1}` 0xBE5638 / 0xBE5628 (nothing refers to them; their `""` is 0xBDA908, the literal g_assert's reporters push) move to g_assert.cpp, before the reporters, and its map after them (the client's code order: 0x4E93B0, 0x4E93E0, the reporters 0x4E9410 / 0x4E9450, the map's 0x4E9490); the
two initialisers' pairs move with them (no pair lost).

**Question 2: the object order.** Retail's objects (§5.3's `all` order, each object by the median of its own
retail addresses) follow the project's source folders, alphabetical inside each (`objalpha.py`): of 612 adjacent
pairs of named objects of one source directory, 544 rise (88.9 %); the 68 falls are folder-group starts (`ui_*` ->
`camctl`, `gd_uisld` -> `acticon`, `wnd_file` -> `bar2d`, `udpconn` -> `chartemplate`, ...) and 33 of them our
`packets/pk*` file names, which are ours (the client names packets by class). So an `unknown_*` object's real name
sorts between its named neighbours: 86 of the 108 are bounded on both sides, 17 on one (`.work/im8/objoracle.tsv`;
unknown_5b7ab0 between ui_manu_util and ui_mesh, unknown_6af220 between tutorial_manager and user_click_indicator).
The one client build's object order (app.lib members, as LINK resolves them) keeps 48 of 662 common objects in
retail's order (7.3 %); the `objs` / `all` trials take retail's.

**Question 2: the thunk table's order rule, closed on a whole link.** On the `all` trial (`linklayout.py
--thunk-order --map`): 19,999 thunks, 18,712 targets (retail 19,983 / 18,691), and every one of the 19,999 named
slots on LINK's hash order (maxp 8192, split pointer fitted at p = 6,769; §5.1's `objs` trial 5,839). Retail's
fitted p is 6,856: LINK's table held about 87 x 3 = 260 more external symbols in retail's link (one bucket splits
per three symbols at the 0x30 / 16 load) than in the `all` trial's. Every thunk's bucket depends on p, so the
table is 0 bytes in place in the trial (imagediff's first range, 0x401006-0x4196A0, 99,994 bytes), and with it the
81,747 rel32 operands that reach it (§5): retail's table needs retail's symbol count before its names.
**The padding between functions** stays §5.1's measure (app functions in slots of up16(S + S/4), 16,610 of 16,610
on the `objs` trial; library members packed); not re-measured here (linklayout.py's slot audit reads retail only).
The data sections' padding is the CRT table's above.

**Question 3: the missing pieces, as trial-link figures at this head** (each a trial without one piece, against the
`all` trial with every piece):

| Trial (`--tag`) | imagediff in place | Against `all` | What it shows |
|---|---|---|---|
| `all` (every piece: §5.3's object list, retail's library order, VC6 DDRAW.LIB, long-format mss32, `build/res/client.res`, `/pdb:` retail's path) | **1,287,968 (14.90 %)** | | `.text` 909,124 in place, size 0x6E7565 against 0x6E58DD (**+7,304 bytes**, from §5.5's +11,540); headers 3,709 of 4,096 (`e_lfanew` 0x130 by §5.4's key rule: the rich C++ count is 1,007 against 1,054); the file 8,650,817 bytes against 8,642,625 |
| `nores`: without `client.res` | 1,300,735 (15.05 %) | +12,767 | `.rsrc` absent (its 906 bytes in place by chance go), but `.reloc` then starts at retail's RVA 0xC49000 (83,989 bytes in place against 71,387) and the file is 8,642,625 bytes, retail's length: every section after `.text` is 0x2000 bytes late in `all` (`.text` and `.data` larger), and `.rsrc`'s 0x2000 is what then lands `.reloc` beyond retail's; headers 3,874 (16 rich pairs without CVTRES's: the key gives 0x128). `.rsrc` itself is 8,144 of 8,156 bytes equal by section offset in `all`: the piece is right and costs only until `.text` is retail's size |
| `nopdb`: without `/pdb:` and the E: subst | 1,287,922 (14.90 %) | -46 | the NB10 record after the last section: 14 of its 65 bytes equal (60 with retail's path) |
| entry point | | | `AddressOfEntryPoint` 0x62D2E4 against 0x62B674 in every trial: `_WinMainCRTStartup` (LIBCMT's wincrt0, exact) sits 0x1C70 bytes late, `.text`'s surplus before the library region; in place once `.text` is retail's size, nothing to set |
| DOS stub | | | LINK 6.00's 128 bytes in every trial: equal once `e_lfanew` is 0x128 (`nores`), the key rule's (§5.4) |

The one client build has three sections (no `.idata`, `.rsrc` or `.reloc`): those pieces count only on a trial link.

**Question 4: the library members** at this head (`members.py --map` on the `all` trial): of our 585 library
members with code, 550 pair with retail's; the 35 without a pair (9,546 bytes) are §5.3's: LIBCMT 24 (short or
duplicated functions, `wcscmp.obj`), LIBCIMT 6 (the old iostreams, no match data), LIBCPMT 2, binkmovie's
subtitlemanager.obj (its names are not in symbols.json), mss32-long's import member and wwlib's **stimer.obj (ours
only: 2 functions, 128 bytes, no retail address named; ddraw.cpp's EXTRA_FILES import)**. Retail's library region
has 239 gaps (103,866 bytes) outside our members' runs, as in §5.3. Nothing changed since §5.3 but the
exclusion-list drop (§5.4).

**Figures before -> after (imagediff's summary line).** The one client build: run/2026-11-26's head (cacc2b687)
118,649 of 8,642,625 bytes in place (1.37 %) -> wt/IM8 118,693 (1.37 %); the `all` trial 1,312,998 (15.19 %) -> 1,287,968 (14.90 %). Neither measures the cuts (§5.5:
each cut initialiser takes its slot and stub out, and the code after it moves against runs that lined up only by our
other displacements). The `all` trial's -25,030 is WinMain's: the trial reproduces the full link, which put WinMain
in main.obj's slot at 0x444390, and retail is the update's image with WinMain at 0x526DE0, so our app code from
0x444390 to 0x526DE0 now sits 3,808 bytes (its slot) later than retail's instead of in front of it.

**What it implies (proposals for the user; nothing of the one client build's link changed).** §5.3's list stands, in
the order of its bytes: every app object on the link line in retail's order (now known as the project's folder
order, alphabetical inside), retail's library order and import libraries, the resources, the PDB path. Two findings
for the code (the coordinator's call, D246): the zero slots of retail's CRT table are a per-object initialiser check
that needs no attribution of code (`zseq.py`: three objects differ, viewbttn, message_server and cordcon); and the
thunk table needs retail's external-symbol count (about 260 more than ours) before any name in it can land in place.

### 5.7 Retail's extra external symbols, cordcon's zero slot, and the one client build's object order

Measured 2026-11-26 (image builder IM9, week plan 2026-11-24 §2 D) on tools/2026-11-26-night (c35ef215a, every
library rebuilt in wt/IM9) with the scripts in `.work/im9/` (`mkpad.py`, `pscan.py`, `ptail.py`, `mapkinds.py`,
`datakinds.py`, `relocsec.py`, `dataonly.py`, `strsets.py`, `ptrtables.py`, `slotcmp.py`, `pullsim.py`,
`maporder.py`, `arorder.py`, `inclist.py`, `inclink.py`, `drectve.py`, `cal.sh`, `q3.sh`). The trials are §5.3's
`all` (IM8's `trial2.sh` wrapper) and the one client build with one input changed (`--tag`; nothing of the one
client build's options changed).

| Trial (`--tag`) | Changed | imagediff in place | What it shows |
|---|---|---|---|
| the one client build | | **118,647 of 8,642,625 (1.37 %)** | the baseline at this head |
| `all` | §5.3's every-piece trial | **1,294,263 (14.98 %)** | split pointer p = 6,765 (fitted, every one of 19,993 slots on the order) |
| `pad` | `all` + one object of 279 unreferenced external `int`s in `.bss` (`mkpad.py`) | 1,294,421 | p = 6,858: +93 |
| `pad558` | `all` + 558 of them | 1,289,490 | p = 6,949: +184 |
| `pad273` | `all` + 273 of them | 1,294,435 | p = 6,856: retail's |
| `emp47` | `all` + 47 empty C++ objects (copies of main_client.obj: a `.drectve` and `@comp.id` only) | 1,294,291 | p = 6,765: an object without externals adds none; the rich header's C++ count 1,054 = retail's (§5.5's reading of the 47 holds), `e_lfanew` still 0x130 (the C and cvtomf counts differ) |
| `reord` | the one client build with app.lib's members in retail's order (`arorder.py`) | 118,647 | the exe byte-identical but for the 2 bytes of the stamp |
| `inc` | the one client build + `/include:` of each pulled object's first own symbol, in retail's order | 117,813 | object order 651 of 652 in retail's; +53 KB (`/include` keeps COMDATs `/OPT:REF` drops; unknown_px_callbacks pulled) |
| `inc2` | the same with symbols the one build's map keeps (645 objects; 6 have none of their own) | **119,780 (1.39 %)** | 645 of 651 in retail's order (99.1 %), the same 651 objects, +4,096 bytes of file |
| `drec` | the 645 `-include:` as directives in main.obj's `.drectve` (no link option) | 118,631 | 644 of 651 (98.9 %): main.obj first, then retail's order |

**Question 1: retail's extra external symbols.** *How many.* Retail's split pointer is pinned to **p = 6,856**
by the names at the boundary, not only by §5.1's fit (whose score is flat: 2,795-2,811 on-order names over
p = 6,700-6,975): `??1TradePacketClass@@UAE@XZ` (base bucket 6,856) and `?setBufferedWrites@TCPMgr@@QAEDPAVTCPCon@@D@Z`
(6,858) sit at their base buckets between on-order neighbours (unsplit, p ≤ 6,856), `?Get_Data_Size@NoteListPacketClass@@UAEHXZ`
(6,855) and `??0AuxDataPacketClass@@QAE@HPBXH@Z` (6,846) at their split buckets 15,047 and 15,038, the table's last
(p > 6,855) (`ptail.py`). LINK.EXE's table (0x432320: the split test `(count << 4) / size > 0x30` runs on every
lookup, before the insert) grows by one bucket per three symbols on the trials (279 -> +93, 558 -> +184), so
retail's link held **273 ± 3 more external symbols** than the `all` trial (6,856 - 6,765 = 91 buckets). An object
with no externals adds nothing (`emp47`: 47 objects, +0), so the 47 code-less C++ objects of §5.4 are not the
cause unless they define externals.

*What they are not* (retail against the `all` trial, each figure from both images the same way):

| Kind | Retail | `all` | Difference |
|---|---|---|---|
| thunked app functions (the full link's table: 19,983 less the update's 7) | 19,976 | 19,993 | -17 |
| imports (`__imp_`, their thunks, the descriptors) | 17 DLLs, 423 functions | the same | 0 |
| RTTI type descriptor names (`.?A...@@`) | 87 | 87, the same names | 0 |
| data targets of code relocations (`datakinds.py`): strings / vtables / FPU operands / other | 9,599 / 2,313 / 814 / 9,332 | 9,603 / 2,316 / 780 / 9,313 | -4 / -3 / +34 / +19 |
| data reached only from data relocations (`dataonly.py`): strings / other | 2,199 / 4,759 | 2,161 / 4,755 | +38 / +4 |
| library region (`.text` after the last thunk target to the reserve) | 1,574,216 bytes | 1,575,460 | -1,244 bytes |

So at most about 70 of the 273 are pooled constants a relocation reaches (`??_C@` literals reached from string
tables, +38; `__real@` constants, at most +34), and the functions and imports balance. The other ~200 are
externals no relocation reaches: data nobody reads (a defined, unreferenced global, as the `pad` objects' are),
or library-internal symbols. Retail's `.data` is 6,208 bytes larger in memory (0xD6F14 against 0xD56D4) and
1-2 pages larger on disk; 888 of those bytes are below (the `"2184"` statics, file-static, so not in LINK's
table); the rest, ~5.3 KB, is the size ~200 unreferenced globals of 4-40 bytes would take. Not resolved further:
no relocation names them.

*What retail's count buys.* `pad273` gives the thunk table retail's bucket function: it moves the names whose
base bucket lies in [6,765, 6,856) (91 of 8,192 base buckets, about 1.1 % of the thunks) into retail's split
bucket. §5.6's "every thunk's bucket depends on p" overstated it: the other 98.9 % of the buckets are the same
for any p in that range, and the table's bytes in place follow the slot positions, which depend on every earlier
thunk (names and count). Thunk range 0x401006-0x4196A0, bytes equal at the same address (`rangesum.py`): `all`
41,608 of 99,994 (the `E9` bytes and equal high bytes of rel32), `pad` 41,693, `pad273` 41,682; slots naming
retail's function at retail's address (`slotcmp.py`): `all` 27, `pad` 34, `pad273` 32. The table waits
for the names (§5.2), not for the count.

*A finding on the way* (data, not externals): **222 retail objects hold a file-static `char *` to `"2184"`**
(0xB6FA8C, the auth product id: tsk_login.cpp's `AUTH_PRODUCT`, ui_registration.cpp's `RegistrationGameId`), the
first 4 bytes of each object's `.data` (0xB6FA88, 0xB7965C, ...: 222 data relocations, none from code). Ours have
it in those two files only, so 220 objects' `.data` is 4 bytes short; the button-name tables of the `ui_*` objects
start right after it (`ptrtables.py`: retail's tables are ours plus that entry). A header of E&B's that 222 files
include defines it (`static char *... = "2184";`); not found here which (the coordinator's call, D246: a census of
the 222 objects against our include lists, as §5.5 did for `<string>`).

**Question 2: cordcon.obj's zero slot.** *The padding rule.* The incremental link pads every data contribution by
S / 5 bytes (integer), the next contribution then aligned: `.CRT$XCU` 4 bytes -> no zero, 8-24 -> one, 28-44 ->
two, 72 -> four (§5.6's table); `.bss` bandwidthaccounting.obj 124 bytes in retail (0xBF4040-0xBF40BC, by its
code's references) + 24 -> 0xBF40D4, aligned 8 -> 0xBF40D8, cordcon's pool (ours: 120 + 24 -> 0xBF5B78 the same
way). So no zero after two initialisers means two contributions of 4 bytes. *Causes tested.* (a) The pool's
initialiser in a COMDAT `.CRT$XCU` (a template-static form): ruled out, its code 0x84DF30 is the unguarded
`xor eax, eax`, 5 stores, `atexit` of nav_list_builder's 0x7B7B60, whose object keeps its zero (0xB6CD10) with the
same two entries; VC6 guards a template static's initialiser instead (the ctype guard's form). (b) The update
(cordcon recompiled): no slot of cordcon's run is off the up16(S + S/4) rule, and a contribution cannot lose its
pad in place. (c) **Two objects**: the client's run 0x84DF30-0x8568A0 holds the pool's initialiser and atexit stub,
CordChannelClass's constructors, operator=, Copy, destructor and Reset (0x84DFC0-0x84E770), then **a block of
template instantiations** (vector<CordMessageClass> 0x84E8A0-0x84EDB0, CordListClass's destructor 0x84EDF0,
ArrayList<unsigned>, std::copy / fill / copy_backward, CordMessageClass's operator= 0x84F150, CordListClass::Add
0x84F220, ArrayList::get / add) **before CordCon's constructor 0x84F640**; VC6 emits a translation unit's
instantiations after its own functions (our one cordcon.obj puts the same block at 0x855D20, after CordCon's code).
So the client's object ends at 0x84F640: the pool and CordChannelClass are a file of their own, sorting between
bandwidthaccounting and cordcon, with one CRT entry (0x84DF30), and cordcon.obj has one (its `<string>` guard
0x856870): no zero after either. wt/IM9A splits it so (`app/wwudp/cordchannel.cpp`,
interim D137; cordcon.cpp keeps its lines, the asserts on 521, 632, 977): no pair lost outright (pairs_cmp: CordChannelClass's pairs and the instantiations' move to the new file), and the CRT table predicted from the objects (IM8's `zseq.py`) is retail's at cordcon (1,107 tokens and 167 zeros each; the two differences left are message_server's guard 0x4BDFB0 and one guard more in local_interface_sort.obj).

**Question 3: the one client build's object order.** LINK pulls app.lib's members **breadth-first by first
reference**: one list of undefined symbols, from `_WinMain@16` (wincrt0's, pulled first for the entry point), each
pulled member's undefined externals appended in its COFF symbol-table order, the list walked front to back; a
symbol an unpulled member defines pulls that member. That model (`pullsim.py`, the objects' symbol tables only)
gives the one client build's order exactly: 651 of 651 in order, 648 of 650 adjacent pairs (a depth-first walk:
15.7 %). The librarian's member order plays no part (`reord`: the exe is byte-identical but the stamp; app.lib's
members are in reverse `dir /b` order, LIB.EXE's), nor does the dictionary's. So retail's order (the folders'
order, alphabetical inside, §5.6) cannot come from app.lib's build: it needs the objects named to LINK in that
order, by the command line (§5.3's `objs` / `all`), by `/include:` (`inc2`: 99.1 %), or by `-include:` directives
in main.obj (`drec`: 98.9 %, main.obj first; a `#pragma comment(linker, "/include:...")` list in main.cpp would
do the same with no link option, at the cost of 645 lines of non-client source). In the non-incremental one
client build the order is worth +1,133 bytes in place (`inc2`): retail's layout is the incremental link's, so
order alone moves little.

**Figures before -> after (imagediff's summary line).** The one client build: at tools/2026-11-26-night
(c35ef215a, the trials above) 118,647 of 8,642,625 bytes in place (1.37 %); on run/2026-11-26-night (f6c75de35)
118,455 (1.37 %) -> wt/IM9A (the cordcon split) 117,969 (1.36 %): the split moves CordChannelClass's code and
instantiations in the non-incremental link's breadth-first order, a figure that does not measure a
client-evidenced cut (§5.5). The `all` trial: 1,294,263 (14.98 %) at c35ef215a; 1,291,269 -> 1,291,293 (14.94 %)
on run/2026-11-26-night with the split (cordchannel.obj before cordcon.obj on the line).

**Proposals (the user's: the one client build's options; nothing changed).** (1) To take retail's object order in
the one client build: the app objects on its link line in retail's order (or an `/include:` list), +1,133 bytes in
place as a non-incremental link, the full gain only with §5.3's incremental link. (2) None needs retail's symbol
count: it lands by itself when the names and the missing unreferenced globals do. For the code (the coordinator's
call, D246): the header that gives 222 objects their `"2184"` static.

### 5.8 The `"2184"` static: the census, its header, its readers

Measured 2026-11-27 (image builder IM10, week plan 2026-11-24 §2 D; no VM, no link) on tools/2026-11-26-night
(ac0d4aacf) from client.exe, a ledger export of that tree, our built objects (`build/app/obj`) and retail's object
order (§5.3's `all` list, `.work/im9/objs-all.txt`), with the scripts in `.work/im10/` (`census.py`, `around.py`,
`gaps.py`, `closure.py`, `misses.py`, `chains.py`, `direct.py`, `cover.py`, `sim.py`, `thunkto.py`, `calls.py`).

**The census.** `census.py`: the 222 data relocations to 0xB6FA8C; *anchors* are the `.data` addresses (initialised
part only: `.bss` sorts by its own order) that the code of exactly one file reaches (ledger owners); a pointer's
object is the file of the first anchor after it, kept when that file has no non-string anchor before the pointer
and the anchor before the pointer is another file's (205 pointers); 10 more were checked by hand (`around.py`), and
7 lie between two pointers with no anchor (objects whose `.data` is the pointer alone), placed by retail's object
order (`gaps.py`). An object's data opens with its main `.data` section, then the literal COMDATs it is the first to
define (our objects: `.data` section 3-4, `??_C@` COMDATs after), so the pointer is each object's first item.

| | Pointers |
|---|---|
| open an object of ours | **219** (205 by the anchors, 7 by hand: client_item_property_special_race_requirement, ui_registration 0xB85EC8, inv_render, unknown_6b2460, eff_o, tsk_login, emote_data, scriptedmovie; 7 by the order: unknown_56e170 0xB7D6B8, slot_data 0xB9161C, unknown_794510 0xB9E3A8, unknown_7979a0 0xB9E53C, unknown_798ae0 0xB9E540, unknown_79c4a0 *or* unknown_79c8e0 0xB9E6A4 (one has no `.data`), targeting 0xB9F8B0) |
| open an object we do not have | 2: 0xB810D8, between ui_log and ui_login (its code 0x5ACB80-0x5AD34F, between ui_log.cpp's last function 0x5ACB30 and ui_login.cpp's first 0x5AD350, no function of ours); 0xBB767C, the last app object, after unknown_login_data's literals and before wwmath's cullsys (its code is the last app slot 0x8C1B50, `mov al, 1; ret 0xC`, reached only by its thunk 0x40CF9A) |
| inside an object | 1: 0xB85EF0, ui_registration's own `RegistrationGameId` (+0x28 in its data; ours has it) |

So of retail's 760 app objects, **221 open their `.data` with the pointer**, 539 do not (every pointer is placed, so
an object without one has none). By folder (our objects): client 192 of 401, packets 23 of 133, kernel 1 of 1
(kernel.obj is the first in the link order: the literal 0xB6FA8C is its COMDAT, right after its pointer 0xB6FA88),
main 1 of 4 (main.obj 0xB6FBBC), shared 1 of 134 (orbitalmanager), common 1 of 47 (game_action_validity), audio,
input, wwudp, dbgmgr, display, wlib and wnet none. Ours have the pointer in tsk_login.obj (retail's copy there) and
ui_registration.obj (the second one): **218 of our objects are 4 bytes short**, the two objects we lack the other 2.
The `all` trial's model (`sim.py`: our objects' `.data` in retail's order with §5.7's S/5 padding) confirms the
set: the steps between consecutive objects with the static equal retail's in 9 of 218 pairs, in 117 with the 4
bytes added to the 218.

**Which header.** Not one of ours exactly: no header's closure in our tree (IM6's `pp.py` walk) matches the set.
Best single headers (hits of 219 / misses / extras among the 527 objects without it):

| Header | Hits | Misses | Extras |
|---|---|---|---|
| unknown_login_data.h | 188 | 31 | 37 |
| tsk_game.h | 181 | 38 | 35 |
| sclient.h | 180 | 39 | 34 |
| tsk_game.h + the five login packets' headers (pklogin, pkmasterjoin, pkserverhandoff, pkglobalticket, pkglobalavatarlist) | 188 | 31 | 35 |
| kernel.h | 183 | 36 | 57 |
| `<string>` | 219 | 0 | 353 |

The objects reach unknown_login_data.h through sclient.h -> tsk_game.h (175 of 188; `chains.py`) and the login
packets' headers. What the client's own evidence says of the header: (1) it is included before any data definition
in each of the 221 objects; (2) **tsk_login.obj holds one pointer, the one its code reads**, so tsk_login includes
it and its `AUTH_PRODUCT` *is* the header's static (a second definition would be a second pointer, as
ui_registration's is); (3) **TicketClass's own object (unknown_login_data.cpp, code 0x8C0690-0x8C1B30) has none**,
nor ui_login, view, verbmanager, ui_mesh (`misses.py`: the 37 extras), so the client's header is not
unknown_login_data.h (a provisional file of ours, D90 9b) nor, given those, sclient.h's chain as ours has it; (4)
kernel.cpp, game_action_validity.cpp and 16 packets (pkdirlock, pkglobalerror, the four pkgm*, pknotelist,
pkfindplayerrequest, pkguildplayeronline, pkcreatecharacter, pkglobalcreatecharacter, five pkunknown_*) include it,
which no header of ours explains (their closures share only `<string>`, `g_assert.h` and the packet base). Its
name and file are not in the binary (no code, assert or `__FILE__` of it). Misses of the best set: client_lego_root
co_data dynamic_window_background eff_line eff_o eff_seek game_action_validity inv_manu_render inv_trade_render
kernel skillnam slot_data_render textgadg ui_ptnew unknown_725050 and the 16 packets; extras (with tsk_game.h +
packets): client_item_property_builder extrap gd_attrb_skills gd_inv_slider gd_scut_proxy gd_selct intrlist
local_interface_sort meshsnd mv3dsnd postate starmap_pip_support ui_chat_window_split ui_dynamicwindow
ui_item_examination ui_login ui_manu_util ui_mesh ui_mfd_extended_context_strings ui_option_font ui_petition_stuck
ui_skill_info ui_slot_scut ui_test unknown_514cc0 unknown_5bb250 unknown_686010 unknown_723210 unknown_764fd0
unknown_79c8e0 unknown_7c96f0 unknown_msgbox user_click_indicator verbmanager view.

**What `"2184"` is, its readers, its form.** The auth product id: the string 0xB6FA8C has 222 references, all from
`.data`, none from code; code reads two of the 222 pointers: 0xB9B9CC (Fetch_EA_Ticket 0x76A7B0, `mov eax,
[0xB9B9CC]` at 0x76A950, `iauth->Login(name, password, "2184", base, url, 5)`, kernel-map-step9.md) and 0xB85EF0
(ui_registration 0x600000 at 0x6007CE and 0x601022: Unknown_7D7E10's third argument and `atoi` against the game
features' ids). Not a version or build number. Ours read both with the same value, so the other 220 copies are
data nobody reads (no behaviour). The form is a file-static non-const pointer in a header: VC6 emits one copy per
including object, unreferenced, in `.data` (a `const` pointer would not be writable data), and `/GF` pools the
literal into one COMDAT (kernel.obj's); `extern` would give one copy.

**Proposal (the next session's edit, a VM verify; placement the coordinator's call, D137).** In every form
tsk_login.cpp line 30 keeps only `static char *AUTH_INI = "auth.ini";` on its line (the header's `AUTH_PRODUCT`
replaces its own; same bytes and reader) and ui_registration keeps `RegistrationGameId`. (A) Exact: a new interim
header (e.g. `app/shared/auth_product.h`, `static char *AUTH_PRODUCT = "2184";`) included first by the 218 objects,
each on an existing blank or comment line before its first data definition (line counts kept): 218 right, 0 wrong,
the 2 objects we lack still missing. (B) Client-shaped, one chain: the same header included from tsk_game.h and the
five login packets' headers: 188 right, 31 missing, 35 wrong (above). The census's one-object choice, unknown_79c4a0
or unknown_79c8e0, stays open in both (A gives it to unknown_79c4a0, by the order its 0xB9E6A4 fits either).
**Expected imagediff effect** (`sim.py`, no trial link): the one client build has `.data` at another RVA (0 of
454,656 bytes in place), so ~0 there (the app's `.data` +872 bytes for A, +~900 for B, code operands already
differ). On the `all` trial (retail's order and padding) the steps between consecutive objects with the static that
equal retail's go 9 -> 117 of 218 (A) or 9 -> 83 (B), and the predicted app `.data` grows +900 / +940 bytes of the
6,208 retail has more (§5.7: 888 of them are these statics); bytes in place grow only where the rest of the drift is
nil (the commonest displacement covers 4 objects before, 9 after A, 8 after B), so a few hundred bytes at most.

### 5.9 Retail's unreferenced data per object, and what it leaves of the ~200 externals

Measured 2026-11-27 (builder IM11, no VM, no link) on retail against §5.7's `allA` trial (wt/IM9A's
`client-allA`: exe, map and objects copied to `.work/im11/`), with the scripts in `.work/im11/`: `om.py`
(objmatch on the app region over build/app/obj: 32,032 exact), `disp.py` (every exact function the trial's map
names, 30,807 with the same relocation sites in both images: each site's target pair; then data-to-data pairs over
equal stretches; the longest rising chain: **9,021 `.data` pairs**, 2,140 in `.rdata`), `ins.py` (each stretch of
another length aligned byte for byte, a relocated dword one token: retail-only blocks and the retail relocation
targets inside each), `oursown.py` (the trial's contributions per object, each section's base from a public the map
lists), `dataruns.py` + `gaps2.py` (each object's sections placed in retail by its own symbols' votes; between two
placed contributions the bytes beyond §5.7's pad rule S + S//5, less ours' unplaced sections between them in
retail's order), `classify.py`, `perobj2.py`, `dprof.py`, `seqcount.py`, `strcount.py`, `orphans.py`,
`patcount.py`, `rown.py`, `libblocks.py`, `bink.py`, `mapkinds2.py`, `symkinds.py`. The list of ranges:
`.work/im11/unref-ranges.tsv` (362).

**Sizes.** `.data` 0xD6F14 against `allA`'s 0xD56F4: +6,176; over the mapped span (retail 0xB6E5A0-0xC416F0)
+6,184, of it the initialised part +3,864 (retail's ends at 0xBDA908) and `.bss` +2,320. The displacement grows
by steps of 4 through the `ui_*` run (the `"2184"` slot per object, `dprof.py`); the large stretches of either sign
(dx8wrapper ±16,4xx, kernel +1,020 / unknown_4441e0 -1,010, sclient +556 / mousetbl -548, ...) are items placed in
another object or order and cancel. `.rdata`'s app part: ours 1,920 bytes longer, retail-only blocks there are moves
(SGI's prime list: 336 copies in retail, 346 in ours, `patcount.py`).

**Question 1: retail's unreferenced data, by kind** (no retail relocation target inside a range; initialised
`.data` from the byte alignment, `.bss` from the pad rule; `unref-ranges.tsv` has each range with its object):

| Kind | Ranges | Bytes | What it is |
|---|---|---|---|
| `"2184"` pointers (§5.7) | 160 (222 copies in all; ours 2) | 674 (880 in all) | a header's file static, the first dword of each object's `.data` |
| emote tables | 7 (9 copies in all; ours one each) | 450 (8 x 56 extra) | (a) below: file statics |
| zero | 85 | 1,127 | pads and alignment (each object's S//5 pad and next alignment move with its size, and runs of zeros align either way), and 494 bytes in 30 blocks in ui_registration's run (zeros after its texts, e.g. 22 after "This registration is not intended for your age group." 0xB86720: the old texts' space, of §5's update or of the installed client's Net-7 edits) and 388 in 3 in settings_store's (the Net-7 URL edits, shorter texts over EA's): no variable claimed |
| text | 68 | 466 | 6 whole literals, (b) below; the rest pieces of strings whose texts differ |
| pointers, other | 33 | 249 | entries of tables that differ (ui_chat_panel 8 pointers, ui_attrb_skills, cpacket, ui_slot_scut) |
| `.bss` gaps | 9 | 2,063 | (c) below |

(a) **The emote tables.** Retail holds 9 copies of `EmoteNames[7]` ("Wave" ... "Spin Left") followed by
`EmoteSounds[7]` ("wave.wav" ... "spin.wav"), 56 bytes each: 0xB93A94, 0xB952D0, 0xB9804C, 0xB9E548, 0xB9E6F0,
0xBA13BC (its sounds referenced: emote_data's), 0xBB2DA0, 0xBB2E1C, 0xBB4450 (its names referenced:
pktriggeremote's Print). Ours define each once (pktriggeremote.cpp, emote_data.cpp). By the trial's
contributions and retail's order the copies open or sit in the runs of co, cpacket, sclient (0xB98048: `"2184"`,
the two tables, an `int` 1, then sclient's chat commands 0xB98088), the camera object between camctrl_takeoff and
camera_manager (0xB9E53C: three `"2184"`, then the tables), co_data or unknown_79d250, emote_data, clientstub, pk
and pktriggeremote: one header defines both as statics, names first, and 9 translation units of the client and
packets folders include it. Candidates: pktriggeremote.h (pk_classes.h, cpacket.cpp, sclient.cpp and
pktriggeremote.cpp include it here, but tsk_login and tsk_game include pk_classes.h and hold no copy) or
emote_data.h; the includers decide (a census like the `"2184"` one).

(b) **Orphan literals** (`orphans.py`: NUL-preceded 4-aligned strings no relocation reaches; 1,116 in retail,
1,118 in ours, the same but for these): retail only `e:\build\beta\G\app\Client\../packets/pk.h` 0xB79A08
(ui_analyze's run), `..\packets/pk.h` 0xB7AA54 (ui_avatar_cust), `e:\build\beta\G\app\client\../packets/pk.h`
0xB91D8C (viewbttn), `.\../packets/pk.h` 0xB9BC40 (tsk_login), `e:\build\beta\G\app\Packets\pk.h` 0xBB1DC8 (the
first packets object after cordmgr), `e:\build\beta\G\app\Client\../shared/auxdata/rtti.h` 0xB9463C (between
co_player_relationship and co_subtype_base); ours only `...\client\..\packets\pk.h`,
`...\client\tasks\..\..\packets\pk.h`, `...\packets\gameedit\..\pk.h`. Each is the `__FILE__` of an asserting
inline (pk.h's PacketClass defaults, lines 478-502) in an object whose copy of the function LINK dropped as a
duplicate: the literal's name holds its spelling, so it stays, unreferenced. They give those objects' include
spellings (data, not behaviour).

(c) **Unreferenced `.bss`** (`gaps2.py`; S: the one contribution whose S + S//5, aligned, fills the gap):

| Retail | After | Before (ours between) | Bytes | S |
|---|---|---|---|---|
| 0xBE4B64-0xBE4E94 | kv_pair.obj (1 byte, its PermStringInit) | kv_pair_string.obj | 816 | 678-680 |
| 0xBE5308-0xBE55D0 | kv_util.obj (516: `KeyBuffer[0x200]` and its PermStringInit) | message.obj's `Unknown_BE55D0` 0xBE55D0 (message_record between; avatar_desc's votes put its base there too, one of the two is misplaced) | 712 | about 593 |
| 0xBF3DB8-0xBF3F48 | unknown_847d20.obj (4) | pal_mgr.obj | 400 | 333-334 |
| 0xBE5C4C-0xBE5C8C | ui_manu_util.obj (1) | ui_mfd.obj (unknown_5b7ab0, ui_mesh, unknown_5bb250) | 64 | about 53 |
| 0xBF40F4-0xBF411C | cordchannel.obj (21: the CordChannel pool and its guard) | unknown_85bf30.obj (cordcon, cordmgr, unknown_cordmsg) | 40 | 30-33 (IM9's lead) |
| 0xBE5C90-0xBE5C9C | ui_mfd.obj (1) | ui_mfd_extended_context.obj | 12 | about 10 |
| three of 4-8 | name.obj, g_assert.obj (inside), ui_popup_browser.obj (ui_popupmsg) | | 19 | |

Each is a variable (or several) the source defines and nothing reads, which VC6 keeps: a file static or a global,
the image cannot say; the gap's place says which file holds it (or which of §5.5's 47 code-less objects sits there).

**Question 2: the table's count, sharpened.** LINK's split test `(count << 4) / size > 0x30` holds the table at
count = 49/16 x size, so a symbol adds 16/49 bucket (279 -> +91, 558 -> +182; the trials gave +93 and +184), and
the trial's map lists **45,809 publics** against 49/16 x (8,192 + 6,765) = **45,806**: the table holds the defined
externals, every public of the image (import names and the `??_E` aliases included), and nothing else (our objects'
14,768 static symbols would add a third; every thunk target is a public). §5.7's trials agree within 3 each
(`pubcount.py` on wt/IM9's maps: `all` 45,809 at p 6,765, `pad` 46,088 at 6,858, `pad558` 46,367 at 6,949,
`pad273` 46,082 at 6,856, `emp47` 45,809 at 6,765). So retail's full link had **46,082 ± 3 publics, 273 ± 3 more
than `allA`**. By kind (the trial's map against retail's image):

| Kind | `allA` | Retail | Difference |
|---|---|---|---|
| app functions (one thunk each: 19,993 publics, 19,993 thunks) | 19,993 | 19,976 (the full link's) | -17 |
| library functions (function starts, the same discovery in both, `libblocks.py`, `bink.py`) | 7,961 | 8,031 | **+70 starts**, all in the CRT / STL tail: retail 0xA17E50-0xA420AC 997 (+ v3_rnd.obj's 33, which retail places after WININET and ours last) against 960; the ww libraries within ±3 each, binkmovie 51 against 53 (its run ends at 0xA17E50, where LIBCPMT's unpadded code starts, not 0xA18314). Of the tail's starts (`crtmove.py`) 534 carry names ours links there, 5 names ours has in the app region (`std::` COMDATs: ctype's dtor, three of basic_string's, istreambuf_iterator::equal), 77 statics, 371 no name; 626 are exact matches of CRT members (`tailcover.py`: every member with one is in our map, but for §5.3's identical-code twins), 1 an app object's (`bad_cast`'s ctor), 370 (39,878 bytes) neither, §5.3's unnamed CRT gaps: so not shown to be publics |
| constants a relocation reaches (§5.7) | | | at most +72 (+38 literals reached from data, +34 `__real@`) |
| other data a relocation reaches (§5.7) | | | about +16 (other +19 / +4, vtables -3, strings from code -4) |
| unreferenced data (this section) | | | +3 literals (6 against 3); at most 9 `.bss` contributions and about 30 small `.data` items: **at most about 40** |

*A finding on the way* (names): 10 of symbols.json's CRT names in that tail are the wide twins of the narrow
functions ours links, identical but for their relocations: 0xA26BEB `_wprintf` and 0xA284C7 `_fwprintf` call
`_output` 0xA2EA38 (they are `_printf` and `_fprintf`), 0xA27AE1 `__wfsopen` calls `_openfile` (`__fsopen`),
0xA27B12 `__wfopen` (`_fopen`); `__wctime` 0xA2A97C, `_vfwprintf` 0xA2ADBA, `__wmkdir` 0xA2B1D8, `__waccess`
0xA2BA47, `__wgetcwd` 0xA3E54B and `__wremove` 0xA41DA4 likely the same (`libpub.py`: each a public of a LIBCMT
member ours does not pull; symbols.json has no address for `_printf`, `_fopen` and the others).

Sum at most about 180 of the 273 (the 70 library starts counted as publics): **about 95 left** at least, names with
no bytes of their own in the final image. The
likeliest holder (not measured): the table is the full link's (2004-02-05, whose bucket order the thunks keep, §5),
so it holds the old versions of the objects the update recompiled (ui_registration, main, pkdirlock, the two packet
constructors), and every data name (a literal, a constant) only an old version had is in the count and nowhere in
the image (an old function name keeps its thunk, so the -17 counts those; ui_registration's `.data` zeros above may
be its old literals' place). The old objects are gone, so the image cannot count them.

**What it implies (proposals; data, not behaviour: an unused global or static changes no instruction).** In the
code (the coordinator's call, D246), each with its evidence above: (1) the emote tables as file statics of one
header that 9 translation units include, and emote_data.cpp / pktriggeremote.cpp without their own (+448 bytes of
`.data` in place, no name); (2) the `"2184"` header (§5.7); (3) unused statics or globals of the sizes in (c), in
kv_pair.cpp (678-680 bytes), kv_util.cpp or message_record.cpp (about 593), unknown_847d20.cpp or pal_mgr.cpp (333-334),
one of unknown_5b7ab0 / ui_mesh / unknown_5bb250 (about 53), cordcon.cpp / cordmgr.cpp / unknown_cordmsg.cpp (30-33),
ui_mfd.cpp (about 10); (4) the include spellings of (b) in ui_analyze, ui_avatar_cust, viewbttn, tsk_login, the
first packets object and co_subtype_base. For the libraries: the CRT / STL tail's 70 unnamed starts more (which
members, from `.work/libs/`'s objects: code, so possibly behaviour; a library-matching item's); symbols.json's 10
wide-char names above (the names' check). None of these moves the count far: the ~95 left
(the update's old objects' names, if the reading above holds) stay out of reach, so the thunk order keeps waiting
for the names (§5.2), not for the count.

### 5.10 The emote tables' includers and their header

Measured 2026-11-27 (builder IM13, no VM, no link) on run/2026-11-26-night (9acaf6e5d: auth_product.h landed) from
client.exe, IM10's ledger export (`.work/im10/led.json`) and retail's object order (`.work/im9/objs-all.txt`), with
`.work/im13/copies.py` (the copies and the anchors and `"2184"` pointers around each), `emclos.py` (every object's
include closure, IM6's `pp.py`, against the set) and `order.py` (where each object first reaches the headers).

**The nine objects.** A data relocation to `"Wave"` followed by the 13 other names: 9 copies (plus ui_chat_panel's
own emote command table 0xB7C4A0, another table). Each placed by its neighbours and §5.8's pad rule (a `.data`
contribution of S bytes takes S + S//5, aligned 4):

| Copy | Object | Evidence |
|---|---|---|
| 0xB93A94 | co | after co's `"2184"` 0xB93A90; ends at co's `DamagePoolSizes` 0xB93ACC |
| 0xB952D0 | cpacket | after its `"2184"` 0xB952CC; then two floats 0.01f (0xB95308, 0xB9530C, no code reference), .data 68 + 16 -> 0xB95320, its first literal |
| 0xB9804C | sclient | after its `"2184"` 0xB98048; then 1 at 0xB98084 (sclient.cpp's `static bool first` l.1089, read 0x74374D), the chat tables 0xB98088 |
| 0xB9E548 | camera_manager | after its `"2184"` 0xB9E544; .data 60 + 12 -> 0xB9E58C, its first anchor |
| 0xB9E6F0 | unknown_79d250 | after co_data's literals (co_data's .data is its `"2184"` 0xB9E6A8 alone, then 'co', its `__FILE__`, '!ClientObject'); .data 56 + 12 -> 0xB9E734, unknown_79d250's first anchor; no `"2184"` (§5.8: NO) |
| 0xBA13BC | emote_data | **its sounds read** (0x7E6921, 0x7E6944 -> 0xBA13D8); then its `"2184"` 0xBA13F4, .data 60 + 12 -> 0xBA1404, its first anchor |
| 0xBB2DA0 | clientstub | after its `"2184"` 0xBB2D9C; 60 + 12 -> 0xBB2DE4, its first anchor |
| 0xBB2E1C | pk | after its `"2184"` 0xBB2E18; 60 + 12 -> 0xBB2E60, its first anchor |
| 0xBB4450 | pktriggeremote | **its names read** (Print 0x88623D, 0x88651D); 56 + 12 -> 0xBB4494, its first literal; no `"2184"` |

So the readers read their own object's copy (names +0 in pktriggeremote, sounds +0x1C in emote_data), as ours do
with one definition each: the other 7 copies are data nobody reads, no behaviour. The bytes are the same in all 9
(the literals pooled by `/GF`), names first, each table 7 non-const pointers in `.data`: `static` arrays of
`char *` (or `const char *`) in a header, one copy per includer (as the `"2184"` static, §5.8).

**The header** (hits of 9 / misses / extras among the other 737 objects of ours in the order):

| Header | Hits | Misses | Extras |
|---|---|---|---|
| pktriggeremote.h | 5 (clientstub, cpacket, pk, pktriggeremote, sclient) | 4 | 0 |
| emote_data.h | 5 (camera_manager, co, cpacket, emote_data, unknown_79d250) | 4 | 1 (co_data) |
| both | 9 | 0 | 1 (co_data) |
| next best (pk_sub_parts.h, pkuitrigger.h, ...) | 4 | 5 | 1 |
| pk.h | 9 | 0 | 378 |

pk_classes.h reaches only clientstub, cpacket and pk (tsk_login and tsk_game name it in comments only). The two
halves are the packets' side (pk_classes.h's three and sclient's direct include) and exactly the four client
objects that need EmoteDataClass's definition (co and camera_manager call its members, unknown_79d250's Get
constructs it, emote_data defines it); co_data's code (constructor, destructor, Get_Client, Unknown_18, to its
`<string>` guard 0x79D220) needs no data class, and retail's co_data holds no copy. So: **the tables are
pktriggeremote.h's** (the packet's emote ids: Print names them, the client plays their sounds), **emote_data.h
includes pktriggeremote.h, and co_data.cpp does not include emote_data.h** (its include list is ours, copied with
unknown_79d250's split). 9 right, 0 missing, 0 wrong. (Four direct includes in the four client files fit the census
as well, but take a coincidence the emote_data.h route does not; a new interim header that both pktriggeremote.h
and emote_data.h include is the same bytes: the coordinator's call, D137.) No name of the header is in the binary.

**Order in each object** (the `.data` follows definition order; also evidence for the `"2184"` header's place):
retail has `"2184"` then the tables in co, cpacket, sclient, camera_manager, clientstub and pk, the tables then
`"2184"` in emote_data, the tables alone in unknown_79d250 and pktriggeremote, and in co and sclient the tables
before every data definition of the file. Ours now (`order.py`): co reaches emote_data.h at l.417, after its data
(l.35); sclient reaches pktriggeremote.h at l.2840, after `first` (l.1089); camera_manager has emote_data.h (l.6)
before auth_product.h (l.18), cpacket pk_classes.h (l.28) before it (l.79), pk pk_classes.h (l.3) before it (l.8);
clientstub, emote_data and unknown_79d250 already fit.

**Proposal (the next session's edit; one VM verify; line counts kept everywhere).**
1. pktriggeremote.h: after `#include "pk.h"`, `static char *EmoteNames[] = { "Wave", ... "Spin Left" };` then
   `static char *EmoteSounds[] = { "wave.wav", ... "spin.wav" };` (a reconstructed header with no asserting inline:
   its own line count is free). pktriggeremote.cpp l.5-13 and emote_data.cpp l.20-28 blank (their definitions go).
2. emote_data.h l.20 (blank): `#include "..\packets\pktriggeremote.h"`.
3. co_data.cpp l.8: `class EmoteDataClass;` in place of `#include "emote_data.h"` (its hashtable specialisation
   names the pointer type only; compile check).
4. co.cpp: `#include "emote_data.h"` from l.417 to l.20 (blank), l.417 blank.
5. sclient.cpp: l.2840's include (with its comment) to l.119 (blank, after camera_manager.h), l.2840 blank.
6. camera_manager.cpp: swap l.6 (emote_data.h) and l.18 (auth_product.h).
7. cpacket.cpp: swap l.27 (`..\packets\pklogoff.h`, which pk_classes.h l.76 includes anyway) and l.79
   (auth_product.h).
8. pk.cpp: swap l.3 (pk_classes.h) and l.8 (auth_product.h).

**Expected effect.** `.data` +448 bytes of contents (+56 each in co, cpacket, sclient, camera_manager,
unknown_79d250, clientstub and pk, +28 each in emote_data and pktriggeremote: IM11's 8 x 56), plus the pad rule's
share on the `all` trial (not simulated: `.work/im10/sim.py` runs on objects built before auth_product.h); every
one of the 9 objects' `.data` then opens as retail's (emote_data's as names, sounds, `"2184"`). No instruction
changes but for the displacement of `.data` operands; the two readers keep reading their own copies (no behaviour
change). The one client build has `.data` at another RVA, so the imagediff figure moves ~0 there, as for §5.8.
Aside: cpacket's two unreferenced 0.01f floats after the tables (0xB95308) are another file static of a header or
of cpacket.cpp, not looked for.

### 5.11 Name recovery from the thunk order (2026-11-26)

Measured 2026-11-26 on a Mac (interactive session with the user, branch names/2026-11-26) with
`tools/re/thunknames/` ([README](../tools/re/thunknames/README.md)), starting from IM3's table (§5.2: 2,797 slots on the
order). The table is used as an oracle: a proposed decorated name for a slot is right only if it hashes into the
window between the slot's anchors, and almost always into its **near part** (+/- 3 buckets of the bucket
interpolated by slot position, 188 of round 1's 193 renames; a wrong name lands there with about 7 / 15,048).
Every step tests whole decorated names, accepts by a chance figure checked against a null, and cascades: each
accepted name becomes an anchor and narrows its neighbours' windows.

| Step | Anchors after | Evidence |
|---|---|---|
| IM3 (§5.2) | 2,797 | |
| round 1: token search over a 291k-word dictionary (class qualifiers, method names), `_Construct` -> `ProxyArrayClassManagerClass` reverted | 2,990 | 39 tokens at modelled chance < 1e-4; a random-name null gave 2 false under 1e-4: the model is ~10x optimistic |
| tier 1: vtable relatives, `Class::Method` strings (right on 104 of 110 anchors), convention variants (class +/- Class / Struct 191 near hits against a null of 4.7; access 46 / 5.3, int 20 / 2.2, const 17 / 1.4) | 3,288 | no model |
| tier 2: Sonnet / Haiku class-name proposals (pilot 20 classes, then 298) | 3,413 | 24 + 1 classes; a cross-class null (300 other classes' candidates per class) at 0 under 1e-4 |
| a confirmed rename + one edit, propagation | 3,503 | |
| **bug 1 fixed**: renames never reached `??0` / `??1` / `??_G` / `??_E` names (the class follows an identifier character); the saved proposals rescored | 3,953 | 92 classes, 450 slots: the UI screens' `UI<X>Class` are retail's `<X>Interface` (about 25), the GameEditor packets 0x7530-0x754A |
| `??_G` / `??_E` spelling (72 near hits against 0.2), int / pointer cv / const, two more classes | 4,100 | |
| **bug 2 fixed**: renames never reached parameter / return types (`PAVFoo@@`: the class follows its type code) | 4,495 | 290 slots of known classes, 105 global / std functions |
| Sonnet round 3 (414 classes, destructor slots marked, names already tried, confirmed relatives) | 4,720 | 42 classes, 168 slots |

The result against symbols.json's names: 1,925 slots on the order carry a different name than ours, 1,883 of
them `exact` (our source declarations): 257 class renames (1,503 slots; `docs/data/class-renames.tsv`) and 422
other corrections (signatures, method names, parameter types). Retail's spelling patterns: `<X>Interface` for the
UI screens, `Class` dropped in many app classes (`DynamicWindowElement`, `TextEditorGadget`, `LinearBuffer`,
`BitSet`), abbreviations spelled out (`ProxyRenderObjClass`, `CircularBufferClass`, `InventoryRenderClass`) or
upper-cased (`GPS`, `PIP`, `MFD`). Not yet confirmed: 451 of 1,074 class qualifiers; open: 3,494 `Unknown_XX`
method names, 5,700 unnamed slots. Costs: the dictionary searches stay at chance; Haiku about 0; Sonnet about
4.7k-6.5k tokens per anchor; the two tool fixes gave more than every model round together.

What it does not settle: names of functions without a thunk slot, and the order inside a bucket
(first sight, §5.1). The acceptance threshold (1e-4 against the cross-class null) was not reviewed when this was
written: `tools/re/thunknames/HANDOFF.md` brief A.

**The review (2026-11-26 evening) and the rules it left in the tools.**

| Finding | Figure | Rule now |
|---|---|---|
| The buckets are not even: linear hashing leaves [6856, 8192) unsplit | 2.45 slots per bucket there, 1.20 below, 1.23 above; a random name lands in one of them with 2 / 16384, elsewhere 1 / 16384 | widths and interpolation on the mass axis (`gapguess.prob`, `near_part`): +/- 3 mass units, the old +/- 3 buckets where split, about 3 buckets where not; leave-one-out coverage 99.7 % / 98.8 % at the same chance |
| Names became anchors by lying in their window | 2,791 base names, 479 propagated ones; 5 `Unknown` names on the run; 82 base anchors beyond 3 buckets of their interpolated place (7 of 1,450 tested hits); the 8 anchors lost during the session were all base names | `Unknown` names take no part in the run; an untested name outside its near part is probable |
| The hits' `chance` is after selection | sum 0.6 over 1,450 hits; tier1c's single-slot kinds have nulls of 8-27 % of their hits (access 46 / 5.3, int 20 / 2.2, const 17 / 1.4, pointer cv 4 / 1.1) | a single-slot hit of those kinds is probable unless the same kind hit another slot of the class |
| The cross-class null is a search | its hits are siblings' true names (StringValueClass / KVStringAccessorClass) | the salted null (`permnull.py`): each candidate + two salt characters, 1,000 salts; the modelled class chance is 0.06-0.21x the nominal rate (conservative: the forms factor), expected false classes per run 0.008 at 1e-4 |
| Renames were judged once, with their siblings' anchors in place | re-scored with the class's own slots left out and the candidates tried counted (`rescore.py`) | 248 of 257 keep (expected false 6e-4), 9 weak (class-renames.tsv `verdict`) |

Anchors after the review: 4,716 on the order, **4,519 confirmed** (they bound the windows) and 197 probable (102
untested names outside their near part, 73 single-slot hits, 21 anchors of weak renames, 1 one-anchor rename).
A probable name is still the best name its slot has; it is not evidence for a source rename by itself.

### 5.12 The four questions answered, and what the one client build would need

Written 2026-11-27 (image builder IM14, week plan 2026-11-24 §2 D) from §5.1-§5.10 and the exact build (D286,
`build.py link --program client-exact`). Figures: imagediff on wt/IM14 (run/2026-11-27 de6acd990 plus c18, the
emote tables of §5.10: 9 copies with retail's neighbours in the exact build, `.work/im14/copies.py`).

| Build | de6acd990 | + c18 (wt/IM14 2586e218c) |
|---|---|---|
| the one client build | 118,731 of 8,642,625 (1.37 %) | 118,764 (1.37 %) |
| the exact build | 1,363,979 (15.78 %), masked 1,363,840 | 1,360,257 (15.74 %), masked 1,360,110 |

c18 in the exact build: `.data` 512 bytes nearer retail's size (vsize 0xD59AC -> 0xD5BAC, retail 0xD6F14),
89,167 -> 89,705 bytes equal by section offset, but 97,419 -> 93,553 at the same RVA: our `.data` starts 0x1000
late (`.rdata` 0x668 bytes longer), so its in-place bytes are coincidences of the displacement; `.text` -44 (the
`.data` operands). The 08:55 figure (1,296,330 at 6464ec6d2) rose with the run's code.

1. **Full incremental link or update?** Both: a full incremental link (2004-02-05) updated once (2004-03-17; §5).
   The exact build reproduces the full link (15.74 %). Open: the update's marks (48 slots, 22 guests, 7 thunks,
   under 30 KB of `.text`); reproducing them needs stand-ins of the old objects at their old sizes and names
   (the DirLock constructors' old signatures unknown): a documented residue unless the user wants it.
2. **Object order, thunk order, padding?** Objects: the project's source folders, alphabetical inside (§5.6),
   taken by the exact build; the one client build's order is LINK's breadth-first pull from `_WinMain@16`
   (651 / 651, §5.7). Thunks: LINK's linear hash table (every slot of a whole trial on the order), retail's split
   pointer p = 6,856 against ours ~6,765: about 273 more external symbols, so the table (99,994 bytes) and the
   81,747 rel32 that reach it are 0 in place. Padding: up16(S + S/4) per app function (99.65 %), library members
   packed, `.data` contributions S + S/5 (§5.7-§5.8). Open: ~95 externals (§5.9: the update's old names, out of
   reach) and the names themselves (§5.2).
3. **The missing pieces?** All reproducible but the three link stamps (12 bytes, masked): `.rsrc` 8,156 of 8,156
   at retail's RVA, the debug record 60 of 65 with `/pdb:`, the DOS stub 128 once `e_lfanew` is 0x128, the entry
   point with `.text`'s size. Open: `e_lfanew` 0x130 (the rich header's C++ count, §5.4's 47 code-less objects),
   `.text` 0x558 longer, `.rdata` 0x668 longer, `.data` 0x1368 shorter than retail's.
4. **The library members?** Retail links every app object (94 the one client build never pulls, with 78 static
   initialisers that never run there) and wlib's, wnet's and rawfile.obj as app objects; library order, VC6
   DDRAW.LIB and a long-format mss32.lib are retail's (all in the exact build); ours only: wwlib's stimer.obj;
   35 of 585 library members unpaired (9,546 bytes), 239 gaps (103,866 bytes) in retail's library region. Open:
   the CRT / STL tail's unnamed starts (§5.9).

**Proposal for the user (the one client build's options; nothing changed).** The one client build comes close to
retail's layout only as the exact build: (a) make `--program client` the exact build's recipe (every app object
on the line in retail's order, `/debug /incremental:yes /fixed:no`, retail's library order and import libraries,
`client.res`, the PDB path): 1.37 % -> 15.74 % now, rising with every exact function and name. Cost: the 94
objects' code and their 78 initialisers then run in every client test, as in retail (a behaviour change of the
test image: the e2e baselines and clienttest's expectations to re-take once), the E: subst and LIB /CONVERT step in
each link VM (both already in `build.py`), a 8.6 MB image and an `.ilk`. (b) §5.7's order alone (`/include:` or
the line order with `/incremental:no`): +1,133 bytes (~0.01 %), cheap but of little worth, since retail's layout
is the incremental link's. (c) Keep both builds (D286 as now): the one client build for tests, the exact build for
the figure. Recommended: (c) until the user takes the test image's behaviour change, then (a).

### 5.13 Other builds of the client (2026-11-28)

Every known EA install source, checked for builds of client.exe (session enb-14, tools in `tools/re/thunknames/`:
`bodymatch.py`, `oracle2002.py`, `null2002.py`; extracted files in `.work/eadata/versions/` and `.work/eadata/cd/`,
never in git).

| Source | client.exe | Notes |
|---|---|---|
| `eandb_demo.exe` (Wise) | 2002 build, SHA-256 `ab7ffd8f…`, 7,962,689 B | full link 2002-08-24 (NB10 signature 0x3D66F459), **age 12**, file stamp 2002-08-29; the same PDB path as retail; incremental, 18,540 thunks |
| archive.org `Earth_and_Beyond_EA_Games`, disc 1 (`Execs.cab`) | the same 2002 build | the retail CD of 2002-08-31; disc 2 is sound and DirectX only |
| `enb-up.exe` (RTPatch) | retail, by one delta | the `release\client.exe` entry names one source (7,962,689 B, the 2002 build) and one target (8,642,625 B): no intermediate version |
| `CharacterStarshipCreator.exe` (InstallShield) | none; `Character_and_Starship_Creator.exe`, 2002-09-13 | non-incremental, no debug record, no `.reloc`, cl 12.00.8168 (920 objects); built from `c:\projects\g\app\client` (258 source paths), `app\shared`, `common`, `packets`, `audio` and `tools\avatar creator` (7 files of its own) |

**No 2004-02-05 build.** Retail's base link (§5) is in none of these sources: §5.12 Q1's update marks stay out of reach.

**Source files only the 2002 build names** (`__FILE__`): `app\client\chatint.cpp`, `textwin.cpp`, `usermsg.cpp`,
`ui_item_info.cpp`, `item_range_gauge.cpp`, `libs\wwonline\wnet\tcpmgr.cpp`. Gone from retail; no effect on it.

**The 2002 thunk table is LINK's same hash order.** Retail's app functions matched by masked body (relocations and
rel32 masked): 5,197 of 18,691 unique in the 2002 build (3,729 of them 64 bytes or more), 7,507 ambiguous, 5,987
changed or new. 1,230 confirmed retail anchors carried over; 1,219 lie on one non-decreasing run at maxp 8192 and a
split pointer **P2 in [5974, 5985]** (retail 6,856). The 11 off it are one-line packet methods (`Encode`,
`Get_Type`, `Get_Data_Size`) whose bodies have twins: wrong pairs of the body match (~1 %), not wrong names.
Leave-one-out, 88.2 % of the 2002 anchors lie in their near part (retail 99.7 %: the 2002 anchors are about 4x
sparser).

**What it is worth to the names: little.** The hash is the same and the neighbours are mostly the same functions,
so a slot's 2002 window covers about the same buckets as its retail one:
- narrowing: over 3,675 slots with both windows, the median chance of a random name in both near parts is 0.00024
  against 0.00031 in retail's alone (quartiles of the ratio 0.667 / 1.000 / 1.000); 102 slots without a retail
  window get one; 2,056 unnamed retail slots have a 2002 window.
- grading: of retail's 316 probable anchors, 102 have a unique 2002 counterpart and 72 lie in their 2002 near
  part. A salted null (random names) gives 0 of 40,800, but that is the wrong null: a name already in retail's near
  part passes the 2002 test with 78.3 expected of 102 (the conditional null, `null2002.py`). **The 2002 table
  gives no grading evidence**; the probable anchors keep their grade.
- the names of ours off retail's order: 5 of 1,619 fit their 2002 near part (0.57 expected at random), the
  `Xtime` / `Wtime` operators and `ArrayList<TCPMgr::PendingConn>::growVector`: possibly 2002-era names, weak.

**The other builds' strings name no class either** (2026-11-28, `tier1s.py`; open-bfme's sibling-binary lever, where
the gain comes from strings the sibling has and retail lacks). The 2002 client has 288 strings retail lacks, 233
referenced by code in 137 functions, of which one has a retail pair (a function that lost a string by 2004 lost its
masked-body match with it); the Creator has 1,069, 699 referenced. Tied to retail's classes through the pairing (the
paired function's class, the classes a function calls, its vtable's class) and scored by the hash against the salted
null: no class from the 2002 client; from the Creator only `RadarSystemClass` -> `RadarSystem` (2 of 2 slots, 4e-5),
by its `radar_system.cpp` path, which retail's own path gives too. The text is UI help, file names and assert
conditions on locals. Neither build has an RTTI class name retail lacks.

Left open: the 2002 image's eleven incremental updates as data for LINK's update placement (§5.12 Q1), and the
2002 / 2004 body differences as dating evidence for EA-derived code (the functions that changed between the two).

### 5.14 The hash containers are SGI STL 3.0; classes named inside arguments (2026-11-30)

Measured on a Mac with the VC6 VM (`tools/re/thunknames/stl30.py`; branch names/2026-11-30).

**Retail's hash_map / hash_set / hashtable are spelled as SGI STL 3.0, not the 3.3 that D87 imported.** Of the
1,442 `std::` names of ours off the order, 699 were hash-container names; none hit in 3.3's spelling. 3.0's
identifiers (`select1st`, `__hashtable_node` / `__hashtable_iterator`, `new_node`, `delete_node`, `bkt_num_key`,
`initialize_buckets`, ...) hash 52 of their slots into the near part (at most 0.1 expected false): exactly the
hashtable members of the nine instantiations whose value types are retail's (`FontSys *`, `MixFileFactoryClass *`,
`KVTripleClass *`, `SoundDefinition *`, `float`, `std::string`, `AvatarClass *`, most of `AttributeInfo *` and
`LookupTableClass`), and every member of an instantiation hits or misses together. The names were compiled, not
edited (a type changed inside a decorated name renumbers its back-references): every instantiation the state's
names mention, explicitly instantiated over dummy types against SGI 3.0's headers on the VM, paired with the slots
by demangled form; the same file against libs/sgistl gives our own names back (the control).
- SGI 3.0's buckets as written (`vector<node*, Alloc>`, Alloc = `allocator<T>`) do not compile in VC6 (its vector
  takes its types from the allocator): retail adapted the bucket line. Our `vector::insert` 0x4B7420 is byte
  exact with `_Bucket_allocator` (`_Charalloc` of the byte count), so the buckets are VC6's vector with an
  allocator that allocates bytes; its **name is open**. Not `allocator<node*>`, `_Bucket_allocator<node*>`,
  Renegade's `FastSTLAllocator<node*>` (wwlib/FastAllocator.h, the VC6 branch: the same `_Charalloc` idea), nor
  any of 168,549 identifiers (EA's Renegade / Generals / Zero Hour code, our tree, 1,280 SGI-style synthetic
  names) as a template in std or the global namespace, class or struct, or a class / struct nested in the
  hashtable: the best of each form hits as many bucket-vector names as salted random strings (12-17 of 164-168).
- The kind matters too: `StringInfo` (8 slots) and `BuffInfoClass` (5) hash only as `class` (ours were structs).
- The 2002 build was compiled by the same VC6 SP4 (rich header: C++ 12.00.8799 x 1,011): the compiler dates nothing
  here; SGI's hash containers were Westwood's own addition to VC6's Dinkumware library, kept from about 1997.

`libs/sgistl` now uses true SGI STL 3.0 source (`roots.SGI_STL30` via `tools/vc6/sgistl_adapt.py`, replacing SGI 3.3), with standalone `_Bucket_allocator` + `::operator new`/`::operator delete` in `libs/sgistl/hash_map.h` and `_M_get_node()`/`_M_put_node()`/`_M_destroy_val()` wrappers in `stl_hashtable.h` matching retail inline depth (removing all 15 explicit `hash_map` specialization hacks at `19468` exact, `0` non-pad losses vs prior `HEAD`, `0` confirmed STL regressions in `sigaudit.py` across `8504` thunk slots, and `stl30.py selftest` passing; 3 unrecovered STL losses vs `origin/master` remain: `buff_database:0x677410`, `control_keys_manager:0x71D2F0`, `option:0x7F1470`). A check of EA's `CnC_Remastered_Collection` (`REDALERT/` and `TIBERIANDAWN/`) found no SGI `hash_map`/`hashtable`/`stl_alloc` code (those titles predate SGI STL).

**Classes named inside template arguments and parameters (`tier2_eval.py --contained`).** A class owns, besides its
methods' slots, every slot whose name spells it as a type (only names our source declares as a class / struct:
a type letter cannot be told from an access code by context). The saved proposals rescored that way accepted 10
classes (65 slots: `MoneyClass` -> `MoneyType` 15 of 48, `DeltaClass` -> `DeltaItem` 19 of 48, `ChatFontSys` ->
`ChatWindowFont` 8 of 9, `UIGroupMemberClass` -> `GroupMemberInfoClass` by `vector<T*>`'s members ...); the
local round n3c1 on the 143 classes it gives slots, 4 more (19 slots). The salted null uses the same slot sets
(threshold 1e-4, 0.008 expected false classes per run). export.py and rescore.py see such renames through the
slot's `how` (`mangle.renamed`). With the second round (n3c2: UIPdaCargoClass -> PDACargoInterface), 15 classes
and 86 slots; 13 of their 15 class-renames rows keep (UIManuClass, AvatarPipClass weak).

### 5.15 A two-stage exact build (shelved 2026-12-09, reopened 2026-12-10: D313, D314)

The user's idea (2026-12-09): reproduce retail's two links (§5) instead of one. A branch `build/2004-02-05` holds
the code of the full link; the exact build links it with `/incremental:yes`, then recompiles master's objects (the
2004-03-17 code) and links again incrementally over the first link's `.ilk`. Shelved by the user; the outline:

1. **LINK 6.00's update rule, measured on a pool VM** (a small synthetic program): where an incremental link puts a
   recompiled object's functions (old slot kept by name when it fits, or first fit from the start of the region; the
   guests of §5's table say first fit for new COMDATs), what happens to a removed or renamed symbol's thunk (§5's six
   doubled DirLock / Packet_0074 thunks say it stays), and whether the 64 KB thunk reserve takes the appended ones.
2. **The branch** `build/2004-02-05` from master with stand-ins of the changed objects only, sized from the update's
   marks (§5's table: slots and holes give each old contribution to 16 bytes): ui_registration (registration still
   open, probably), main.cpp's WinMain and its neighbourhood (0x444240-0x445560), pkdirlock (the five DirLock
   constructors without the parameter the update added), Packet_0074Class's constructors (0x8667A0, 0x866870). The
   thunk table bounds the change: 7 new external symbols in the update (0x41962D-0x41964B).
3. **`build.py link --program client-exact` in two stages**, measured with `imagediff.py` (D286).

**What it can reach.** The update's marks (48 slots, 22 guests, 7 thunks, under 30 KB of `.text`) and part of the
~95 externals §5.12 Q2 puts on the update's old names, which set the thunk table's split pointer and so the targets
of the 81,747 rel32 that reach the table.

**What it does not reach: the function order.** Measured 2026-12-09 at 3e4e4e4f1 (`fnorder.py --lib app`): none of
the 96 out-of-order functions lies on any of the 72 off-rule contributions of `.work/linklayout/contributions.tsv`
(guests, short or long slots); every one sits in a slot of up16(S + S/4) of its final size, as a single full link
places it. Their causes are our emission order (STL and template instances, special members, adjustor thunks).

**The blocker: the old names.** The six old thunks (0x40B15E, 0x40499E, 0x401294, 0x419033, 0x4181E2, 0x418AA7) sit
where LINK's hash put the February decorated names, so candidate old signatures can be tested
(`tryname.py ADDR --name`). About 1,000 candidates for the five DirLock constructors (one parameter dropped,
inserted or replaced; `.work/olddirlock.py`) gave no near hit: the names hold placeholders (`Unknown_DirLockStruct`,
class names at NAME 2 / 3), so no candidate can hit until those are the client's. The appended slots have no window.

**Reopened for `.data` (D313).** The three steps below are measured with `tools/vc6/inclink.py` (step 1, a synthetic program
on the workstation's VC6 with the app's flags and the exact build's link options), `tools/re/stage1data.py` (step 2)
and `build.py link --program client-exact` (step 3).

**Step 1: LINK 6.00's incremental update of `.data`.** Measured on a synthetic program (six objects; one, `a.cpp`,
recompiled in a changed form and linked again over the `.ilk`):
- *The full incremental link* gives every `.data` contribution a slot of **up4(S + S/5)**, S its size: an object's
  plain `.data` section (S = 24, 32, 92, 428, 1,024, 4,012 give 28, 40, 112, 516, 1,228, 4,816) and each string-literal
  COMDAT (S = 4, 9, 12, 13, 19, 20, 31, 33, 39 give 4, 12, 16, 16, 24, 24, 40, 40, 48). An object's literals follow
  its plain `.data` in its own section order (VC6: the reverse of their first use in the source). Not `.text`'s up16(S + S/4).
- *A recompiled object's plain `.data`* stays at its old slot when it fits (100 to 104 ints in a 516-byte slot); the
  slot's rest becomes free space. When it does not fit (100 to 200 ints) it moves to free space and its old slot is
  freed (the update's next literal took it).
- *Its literals go by position, not by name*: the new object's i-th literal (object order, counting only the literals
  it owns: one an earlier object also uses stays that object's and takes no place) takes the old object's i-th literal
  slot when up4(len) fits it, whatever either text is. One new literal first in the object order moved every old
  literal one slot on (each kept its text but changed its address); one literal dropped moved the later ones one slot
  back. An unchanged literal keeps its address only when its position does.
- *A literal that misses its slot* (too long, or no old slot left) frees the slot and goes to the **smallest free
  block** that holds up4(len) (best fit): a 19-byte literal took a 20-byte pad over a 68-byte rest at a lower address;
  in the client, `"Please enter a valid birth date."` (33 bytes) took the 36-byte block 0xB87F0C while 44 bytes at
  0xB860A4 were free, and `"The Passwords you entered do not match."` (40) then took those 44. Free blocks: every
  contribution's pad (slot minus size) over the whole of `.data` (a new 156-byte literal went to an earlier
  object's pad), the freed slots, and the rest of a slot a shorter literal took; adjacent free blocks merge (the
  client's 85-byte `"We are ready to activate..."` sits at 0xB86788 across three freed slots, none of 85 bytes, and
  the two-stage link below puts it there). A placed literal takes up4(len), no pad.
- *Old bytes do not survive*: a freed slot no literal reuses is zeroed, and so is the rest of a slot a shorter
  literal took. Only an old literal's slot size, never its text, shows in the final image.
- *A common symbol that only the recompiled object defines* is taken out and put in again, and lands in another hole
  of `.bss`; its old place stays empty (2027-01-01: ui_registration.obj's two go from 0xC415xx to 0xBDA9xx between
  our stage1.map and the final map). An object recompiled without a change in its code does the same: the client has
  sclient.obj's one such symbol, DeltaTemplate<HullPreviewStatusEnum>::TypeID, at 0xBDA90C behind the update's guard
  0xBDA909, and its first place 0xC41558 empty, so EA compiled sclient.cpp again (`build.py` EXACT_RECOMPILED links the
  same object in stage 1 with a header time stamp one second older; only touching the file changes nothing).
- The update rewrites the map. LINK compares the objects' time stamps at a second's resolution: an object rewritten
  in the second of the previous link is not seen as changed (the update then changes nothing).

**Step 1 for `.text` (2026-12-10, `inclink.py --text`).** The same synthetic program with functions of chosen
sizes (inline-asm nops, no automatic inlining; template instances through a pointer), one or two objects recompiled:
- *Positional, as `.data`*: the new object's i-th function (its section order; template instances after the
  object's own functions) takes the old object's i-th slot when its size S fits the slot (S <= slot, no up16(S + S/4):
  a 48-byte function grown to 56 and to 64 stayed in its 64-byte slot, short of the rule). A function dropped moves
  every later one a slot back (the old a3 landed in a2's slot); one added before the end moves the later ones on (the
  new a4 took a_entry's slot); a renamed function (new decorated name) is just the i-th function.
- *A miss* (S > slot, or no old slot left) frees the slot and goes **first fit**: the lowest free block of S bytes from
  the start of the app region, 16-aligned, not the smallest (an 80-byte function took a 96-byte pad before an 80-byte
  one; a 48-byte one a 64-byte pad before a 48-byte one). Free blocks: every contribution's pad (up16 of its code end
  to its slot end), the rest of a slot a shorter function took, and the slots freed so far, adjacent ones merged (a
  function that missed its slot took its own freed slot together with the pad before it; a later function of the
  object took an earlier one's freed slot). Nothing large enough: behind the library code (the reserve), outside the
  app region.
- *Order*: the recompiled objects in reverse command-line order (q.obj's miss took the first pad before a.obj's,
  whichever was compiled first), each object's functions in section order. A template instance an unchanged earlier
  object contributes stays that object's (the recompiled object's copy takes no place).
- *Old bytes do not survive*: freed slots and slot rests are int3 (stage-1 bodies marked with `F1` bytes: 32 runs in
  stage 1, none after the update).
- *Thunks*: a moved function's thunk is retargeted; a new decorated name gets a thunk appended to the table, the
  update's new names in reverse order (a5 before a4); an old name no function has any more keeps its thunk and target
  (the renamed function's old thunk still points at its address: §5's six doubled DirLock / Packet_0074 thunks).

Read on the client: ui_registration's run is the positional rule (its long slots from 0x60A090 on are today's
functions one index on from the old ones, behind the one new name `copy<long *>` at 0x60A060, the update's last
thunk); its guests from 0x4297A0 are its misses, placed first fit; main.obj (0x444240, before it on the command line)
was processed after it, so main.obj's hole at 0x444390 was not yet free for them (§5's table).

**Step 2: stage 1's ui_registration `.data` from the client's bytes** (`stage1data.py find` / `plan` on a one-link
exact build). ui_registration's plain `.data` starts at 0xB85EC8 (after ui_refinery's last literal 0xB85E9C, at +0)
and its old slot ends at the block's first literal 0xB860D0: 520 bytes, so the old section was 431-434 bytes (432 with
its 8 alignment); today's 440 fits and stayed, and its rest (0xB86080-0xB860D0) took the two literals of best fit at
0xB86080 and 0xB860A4. The literal block runs to ui_scan's plain `.data` at 0xB88924 (20 bytes before `NEXT_TARGET`
0xB88938). Of the 353 literals today's object owns, 293 lie in the block and 60 elsewhere (the 38 of §5's table, 0xB8177C just after them, the two at 0xB86080, 18 in earlier objects' pads
0xB6E9E8-0xB76520, and `"Sorry, no Member Names were found..."` in a later pad at 0xB8AC5C; three sit right after
other objects' data, not after a NUL: 0xB752F4, 0xB75D98, 0xB78D6C). 278 of the block's literals
are at their old slot's start (the longest rising run in object order, less #327 and #329 at 0xB87F30 / 0xB87FEC,
which lie in slot #323's and #325's rests); 15 were placed by best fit into freed space in the block. The old slot
sizes are the distances between those starts: 163 equal today's literal's full-link slot, 190 differ (old texts of
other lengths; between two starts, a run of missed slots has only its total evidenced, each slot under up4 of the
literal that missed it). Slot #325 (`"REG18"` today) is 368 bytes, the full-link slot of a 306-byte literal: the old
object's literal there was today's #329 `"EA.COM Accounts may no longer..."` (306 bytes), so four literals before it
are new (inference; positions do not need identities). Two of today's literals also used by a later object, `"%02d"`
(#293, chat_window.obj) and `"Connection"` (#291, client.obj), were the old object's too (the client holds one copy
each, at 0xB6EA28 and 0xB70A60, placed by best fit): the stand-in keeps them in two missed slots of their sizes
(#83, #82); left out, stage 1 gives them to the later objects and `.data` moves on by 8 at chat_window and 16 more at
client.obj.

**Step 3: the two-stage exact build.** `build.py link --program client-exact` (and `imageloop.py`) links stage 1
with the stand-in objects, then stage 2 with ours over the `.ilk`. Since 2026-12-15 (the user's design) the stage-1
tree is automatic: build/2004-02-05's own changes against its merge base with HEAD (derived from git at each link,
read with `git show`, never checked out) are written over a copy of our working tree in `.work/s1dir` (whole-file
stand-ins; tools/ changes such as libdefs.py's main.cpp /YX as a patch on ours), and only the stand-ins compile there
(a /YX one after the earlier sources of its chunk, as the full build). The path is as long as the old hand-kept
`.work\wt\S1` (a tree at another path length compiled 93 of app's objects differently, D311): the five stand-in
objects equal that layout's but for the COFF stamp, and the image equals the hand-kept way's but for the three link
stamps (8,284,161 masked, 2026-12-15). A stand-in file our tree changed since the merge base stops the link
(`--allow-stale` for diagnosis); `--stage1 TREE` stays as an override, `--one-link` is the one-stage link check
(D326). The stand-in for ui_registration is `stage1data.py standin`'s output: today's source with 190 literals
given placeholders of their old lengths (three assert macros written out so their `#expr` text can change, `__FILE__`
through `#line`), and the plain `.data` 8 bytes shorter (`Unknown_B85ED8` read as `Unknown_B85EDC`: its 4 bytes and
`RegistrationPages`' alignment pad; its `"-"` is inpkeys.obj's; which 8 bytes the old object lacked is not evidenced).
Its code is today's to the byte count: the map's `.text` and `.rdata` symbols sit where the one-link build puts them,
and the first `.text` byte the two builds differ in is 0x42A269, past the thunk table and its reserve (to 0x429630). Result against EA's client (the one-link build first):

| Figure | One link | Two stages |
|---|---|---|
| masked equal bytes | 1,501,228 (17.37 %) | 1,752,663 (20.28 %) |
| `.data` equal | 197,950 of 454,656 | 450,363 of 454,656 (99.1 %) |
| strings at the client's address (strwalk +0) | 3,141 of 9,097 (+80 for 5,645 from ui_scut) | 9,093 of 9,097 |
| ui_registration's literals at the client's address | 0 of 353 | 353 of 353 |

`.text` equal bytes move by -177 (947,780 to 947,603): 62,393 `.text` bytes change between the two builds with no
symbol moved (references into `.data` from ui_registration on), in code still displaced (the `.text` front). What `.data` still differs: 3,370 bytes inside
the client's pointer dwords (1,327 into `.text`, 330 into `.rdata`, 71 into `.data`) and 923 others, 811 of them in 0xBD0000-0xBD4000 at -8 (LIBCMT's
data from 0xBD0160; already -8 under the one-link build's +80 level: the next `.data` correction). The update's other changes (main.cpp's WinMain area, pkdirlock's DirLock constructors,
Packet_0074Class's constructors) are left in their final form in stage 1: they are `.text` questions (§5's table): with the final
`.text` symbols where the one-link build has them, their cost is §5's marks (48 slots, 22 guests, 7 thunks, under 30 KB),
not measurable apart while the `.text` front is displaced.

**Steps 2 and 3 for `.text`: ui_registration's old code sizes (2026-12-10).** Under the positional rule (step 1 for
`.text`) the old object is today's less one function: `copy<long *>` (0x60A060, the table's last thunk 0x41964B,
appended by the update; its one caller is On_Error 0x5FBC4C, `pop_back` through 0x5F8560 inlined), with five
functions smaller: Process_Input 0x5F1A10, Unknown_5F3770, On_Error 0x5FB9F0, Unknown_5FBD30 and On_Complete
0x600000, whose client slots (2160, 18848 to 0x5F8110, 832, 17040, 13920) are up16(S + S/4) of S 1728, 15072, 656,
13632, 11136 (the COMDAT's size, nop fill included: one S each). `stage1data.py code` pads those five bodies with
inline-asm nops at their start (the asm's EBP frame first makes a body smaller, 1,680 for Process_Input's 1,732; then
each nop adds one byte) and drops On_Error's 0x5F8560 call, which takes `copy<long *>` out of the object;
`stage1data.py textcheck` shows 321 of today's 322 `.text` COMDATs in today's order, the five at the client's slots.
With that stage 1 the update reproduces the client's tail of the run from 0x60A060 (its long slots: today's functions
one index on, each in the old slot of the one before it, the misses placed first fit), 12 of the 16 guests at their
client address or at their host's displacement (0x4297A0, 0x42C330, 0x430BA0, 0x43AAB0 at +0; the other four sit in
stretches our layout has otherwise: main.obj's region, 0x449540-0x44A980), and puts the first app slot at the
client's 0x429630 (stage 1's thunk table one shorter: up16(0x41962D + 0x10000); was 0x429640). Masked 1,752,668 to
1,846,547 (21.37 %), `.text` 947,608 to 1,037,519, `.data` 450,363 to 450,441, strwalk +0 9,093; the run is at +0x100
from 0x5F1940 and +0x140 from 0x5FFFC0 (our extra `copy@char_traits` 0x6001B0, 64 bytes, today's code). No stand-in
byte reaches the final image (no run of 24 nops; the synthetic program's marked bodies: none). The pads are measured
against today's bodies (Unknown_5FBD30 and On_Complete are not exact yet): after a change to ui_registration.cpp, the
stand-in is regenerated (`standin`, then `code --pad 'RegistrationInterface::Process_Input=45' --pad
'RegistrationInterface::Unknown_5F3770=737' --pad 'RegistrationInterface::On_Error=278' --pad
'RegistrationInterface::Unknown_5FBD30=33' --pad 'RegistrationInterface::On_Complete=209' --cut
'RegistrationInterface::On_Error|Unknown_5F8560();'), built, and checked with `textcheck OURS.obj TREE.obj --slot
'?Process_Input@RegistrationInterface@@UAE_NH@Z=2160' --slot '?Unknown_5F3770@RegistrationInterface@@QAEXH@Z=18848'
--slot '?On_Error@RegistrationInterface@@UAEXXZ=832' --slot '?Unknown_5FBD30@RegistrationInterface@@QAEXXZ=17040'
--slot '?On_Complete@RegistrationInterface@@UAEXXZ=13920'`, which prints for a missed slot the bytes to add or take
off a pad (only `copy<long *>` may be only today's).
main.obj (0x444240-0x445560, WinMain 0x526DE0, TS3 2026-12-10). The client's run from 0x444260 (unknown_4441e0's
last initialiser 0x444240 takes 32) read under the positional rule gives the update's object, in section order:
`??_Estringdispid` (missed 0x444260's 48-byte slot: first fit 0x4299B0), `~stringdispid` 0x444290, `ios_base::Init`'s
pair 0x4442C0 / 0x444380, `_Winit`'s 0x445260 / 0x445300, Unknown_445330, Application_Exception_Callback 0x445350,
`Exceptions_Enabled` and WinMain (both missing old slots in 0x445370-0x445420: 0x429D00, 0x526DE0), Unknown_445420,
Unknown_4454A0, On_Close (0x445420-0x4454D0, each in an old slot's start), `??_EWeightInfoStruct` (missed, 0x42A100),
`~WeightInfoStruct` 0x445510, `<string>`'s guard 0x445540. The literals agree (DisableExceptions 0xB6FBC0, WinMain's
from 0xB6FC0C, then 'Main.cpp: deactivating' 0xB7043C: Exceptions_Enabled and WinMain before Unknown_445420).
main.cpp now emits that order: settings_store.h (atlcom.h emits the stringdispid pair where it is parsed) ahead of
`<iostream>`, main_client.cpp after Application_Exception_Callback. The 96 / 16-byte pair is
NamedPivotMapClass::WeightInfoStruct's (symbols.json, both exact): main.obj owns it, so main.cpp includes hanim.h
(DynamicVectorClass<WeightInfoStruct>; client rs_hanim's run has no such pair: Unknown_3C 0x45A010, then rs_link
0x45A090; WWAudioClass::_LOGICAL_TYPE_STRUCT's pair, emitted here too, is unknown_431e30's 0x4338D0 / 0x433950).
Ownership is the full link's: with only stage 2 including hanim.h, the pair stayed rs_hanim's (two-stage +0); stage 1
must include it too. Measured with stage 1 = master's main.cpp + hanim.h (no stand-in fill): Get_Build_Time 0x445560,
`~stringdispid` 0x444290, `~WeightInfoStruct` 0x445510 and `??_Estringdispid` 0x4299B0 at the client's address;
masked 1,846,547 to 1,885,895, `.text` 1,037,519 to 1,060,567, `.data` 450,441 to 450,453 (one-link: 1,501,269 to
1,550,510 from hanim.h alone). Missed: the initialisers and hooks inside the run (stage 1's slots are master's), WinMain
0x527100 (+0x320: first fit did not take 3,776 free bytes of AEC's slot rest at 0x444480, so an object's own slot
rests are not offered to its own misses; the +0x320 is the hole's displacement), `Exceptions_Enabled` 0x429D90 (+0x90:
inpdsp's `~hash_map` is its third function in ours, its last in the client 0x42B340).
**main.obj's stage-1 stand-in (TS4, 2026-12-10).** The old slots from 0x444260 (48, 48, 192, 3,808, 160, 48, 32, 208,
128, 32, 80, 48, 32; total 4,864) hold today's 16 placed functions by index only if February's object was
Unknown_445330, Application_Exception_Callback, Exceptions_Enabled, WinMain, 0x445420, 0x4454A0, On_Close,
`??_EWeightInfoStruct` (128), the guard (48), `~WeightInfoStruct` (32), the stringdispid pair (128, 32), the four
`<iostream>` initialisers (48, 32, 48, 32): 208 = 128 + 48 + 32, 80 = 48 + 32. No non-/YX include order gives that
(the guard and the WeightInfoStruct pair are end-of-unit instances; the ATL pair and `<iostream>`'s initialisers are
emitted where their header is parsed, so never after them). Compiled `/YX` (the unit creating its PCH), the PCH's
header inlines lag behind the unit's functions (pchorder.py's lag); the lag stops where a later `#include` parses new
headers (main_client.cpp's: with today's block they come out after Application_Exception_Callback). With
main_client.cpp's headers leading main.cpp's block and hanim.h ahead of settings_store.h, they lag past the
end-of-unit instances and the object is exactly that list. The stand-in is wt/TS4-stage1 617bd50b8 on build/2004-02-05
21d2baf2e (main.cpp's include block, `APP_YX_EXTRA` += main.cpp in that branch's libdefs only; no filler), to be moved
there by the coordinator. Two-stage: every function start in 0x444240-0x445570 at the client's (0x4442C0, 0x444380,
0x445260, 0x445300, 0x445330, 0x445350, 0x445420, 0x4454A0, 0x4454C0, 0x445510, 0x445540), the free runs int3 as the
client's, the rest reference operands; masked 1,916,214 to 1,927,003 (run 95ef4c17f over 21d2baf2e), `.text` +3,815,
`.data` +5, strwalk +0 9,093 unchanged. Open: stage 2 is plain (today's order is the unlagged one), so February's
main.cpp created a PCH that March's did not (a changed block, or March's reusing another unit's `.pch`): not
evidenced. Measured: today's main.cpp using a `.pch` made of its own first lines up to auth_product.h gives today's
(unlagged) order, with settings_store.h in that `.pch` the ATL pair lags; no app unit compiled before it starts with
exactly that block (kernel.cpp's continues with wwstring.h). WinMain 0x527100 is the client's 0x526DE0 + 0x320, the
displacement of client_item_property_builder's run it lands in (Build_Attribute_Properties 0x522B80 for 0x522860), not
main.obj's; Exceptions_Enabled 0x429D90 and `??_EWeightInfoStruct` 0x42A190 (TS3's stand-in kept it in its old slot
0x445490) are first fits +0x90 behind inpdsp's `~hash_map` (its third function in ours, its last in the client
0x42B340; its one caller is `~InputDispatcherClass`'s unwind funclet 0xAA1C20, handler 0xAA1C28 from 0x429803; the
constructor's funclet calls `~vector<node *>`). Not the cause of that: `/YX` in any role (none, creator, user of a
predecessor's `.pch`), `/Ob1`, include order, a user `~hash_map` in or out of the class template (out of class: a wave
later, still before `_Lower_bound`), and for sound_manager's `~deque` 0x75AB70 (the client's right after `??_F`, ours
in the template wave) `/YX` and definition order.
ui_registration's member destructors (TS3): VC6 emits an out-of-class inline destructor defined after the struct
that contains the class as a member behind the implicit ones (synthetic, `.work/TS3/synth/run.py` of TS3's tree: A's
destructor defined after C { A a; B b; } gives `~B`, `~A`; defined before C, in-class or implicit gives `~A`, `~B`).
`~SubsBundleStruct` now sits in unknown_7cef30.h before RegistrationUnknown568Struct, and ui_registration emits
`_Construct<568>`, `~SubsBundleStruct` 0x60A3E0, `~SubsPricingOptionStruct` (guest 0x42C330), `~vector<SubsGameFeature>`
0x60A5B0 as the client (both stages; the run's +0x140 unchanged).

**The thunk table fixes the first app slot (stage 1).** The first app slot is align16(thunk table end + 0xFFFD): the
client's stage 1 has 19,976 thunks and puts it at 0x429630; ours may hold 19,975-19,977 thunks, and removing one thunk
drops all `.text` by 0x10, so a thunk removal is paired with a genuine client thunk we lack. A `static` function gets no
incremental thunk (the client thunked four such functions: make them external or inline). The stage-1 tree carries
every source edit by itself (our tree with only the stand-ins replaced, step 3); an edit to a stand-in file itself
needs its stand-in updated on build/2004-02-05 (the link stops until then).
**The `.data` tail and the `.bss` start (the -48 root; image builder IM3, 2026-12-13).** The client's `.bss` started 48
bytes after ours (0xBDA908, 1,286 references, against 0xBDA8D8) with every initialised `.data` byte in place and the zero
tail after LIBCIMT's `_ios.obj` (0xBD3398) unreferenced. LINK 6.00's full incremental link (synthetic links with the
workstation's LINK, `.work/IM3/syn` of the builder's tree): the line objects' `.data` contributions (plain and COMDAT)
in place at up4(S + S/5), the library members' packed after them (L bytes), then a tail of
**256 + floor((L + sum x(S)) / 5)** bytes, x(S) by S mod 10 over the line objects' contributions (0 -> 0, 1-4 -> 4,
5-7 -> 2, 8-9 -> 6; additive; library members and duplicate COMDATs add none); the `.bss` group starts at the next 8,
and an update keeps stage 1's group size. Library-only (`client-inc`) the rule gives its tail to the byte; ours
(L 113,944, 10,439 contributions) to within 42 bytes (`stage1data.py datatail`). A slot of 12, 24, 36, ... holds
literals of 8-10, 18-20, 28-30 bytes, x 6 or 0: the stand-in's placeholders took the longest (x 0), its sum x 930
against 1,190 for today's ui_registration. `stage1data.py plan --short 40` gives 40 of them the shortest length (sum x
+240): stage 1's `.data` group 0x6C334 -> 0x6C364, `.bss` at 0xBDA908, masked +4,708, lane B 48,624 -> 44,510. Only
the count is evidenced (38 to 43 give the same start); which placeholders are the tool's, and no placement changes.

**Stage-1 code padding of a not-exact function** (`stage1data.py code --pad 'Class::Method=N'`, as for ui_registration's
five bodies above): FpTTClass::Unknown_08 is padded to the client's 2784-byte slot with nops at the body's start, so
the function after it sits at the client's address and no fill reaches the exe (0x44A960-0x44A980 stays int3). The pad is
measured against today's fp_tt.cpp body (2752 bytes): any change to fp_tt.cpp needs it re-derived, and it goes when
0x449EA0 is exact.

**The exact link's LINK.EXE (C30, IM4D, 2026-12-13).** LINK.EXE 6.00 sorts the import address table's contributions
(each import in pull order, each DLL's null thunk after the DLL's first run of pulls) by DLL name with MSVCRT.dll's
`qsort` (0x40F580, comparator 0x40F630), which is not stable (`tools/vc6/idataorder.py`). Retail was linked on a machine
whose msvcrt.dll had VC6's qsort (6.0.8168 / 6.0.8797: the middle element as the pivot); this workstation's and the
VMs' Windows 10 / 11 msvcrt.dll 7.0 take a median of three, so the IAT order and every `call [__imp_X]` operand
differed. The exact link (both stages) therefore runs a private LINK.EXE that
`tools/vc6/mkenbcrt.py` makes in WORK\linkq: the installed LINK.EXE (SHA-256 9672e578..., refused otherwise) with its
import name `MSVCRT.dll` spelled `ENBCRT.dll` (three bytes at 0x68CAC, nothing else; result e4c74fdc...), beside
ENBCRT.dll: `tools/vc6/enbcrt.c`'s qsort (VC6's algorithm) and the 114 other names LINK imports forwarded to
msvcrt.dll. Every other link, the verify and the harness keep the installed LINK.EXE (D286); the installed VC6 files
are only read. A VM link of client-exact copies the workstation's pair into its own work folder and runs it there
(2027-01-01; without a checked pair it keeps the installed one and says so). Measured on the two-stage image:
masked 8,281,427 -> 8,284,758 (+3,331: .idata 13,343 -> 14,553 of 14,553, .text +2,121), every one of the 17 DLLs'
IAT the client's (slots and names), nothing else moved (LINK's other qsort calls change no image byte here).
