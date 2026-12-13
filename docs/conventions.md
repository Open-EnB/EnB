# Coding conventions

The rebuild is written the way Westwood wrote Earth & Beyond. We don't have E&B's own source, so
these rules come from two places:

* **What client.exe says about itself.** Class and method names in assert, profile and log
  strings (`docs/data/class-methods.txt`), assert expressions with member names
  (`docs/data/asserts.txt`), RTTI names (`docs/data/rtti.txt`), and the source tree
  (`docs/data/source-paths.txt`; see [source-tree.md](source-tree.md)).
* **The Westwood code EA published.** Renegade (`Code/`) and the WWVegas libraries Generals and Zero Hour
  shipped with. E&B's naming matches these libraries and Renegade's game code (`Combat`,
  `Commando`): the patterns in §1.

Generals' own game code (`GameEngine`), written by a different team, is the counterexample: its
`m_` members, camelCase methods and `AsciiString` are **not** E&B's style; don't copy them.

When a rule here and a string from the client disagree, the client wins. Record the case in §5.

## 1. Evidence from the client

| Pattern | Examples from client.exe |
|---|---|
| `XxxClass` class names | `LoginTaskClass`, `InvDataClass`, `SlotDataClass`, `GadgetClass`, `ClientObjectClass`, `UIViewClass`, `StarbaseRoomClass` |
| Packets: `XxxPacketClass` with `Process_Packet` | `CreatePacketClass::Process_Packet`, `DamagePacketClass::Process_Packet`, `ClientShipPacketClass::Process_Packet`, `StarbaseSetPacketClass` (~100 more) |
| Methods: `Capitalised_Words_With_Underscores` | `KernelClass::Run_One_Cycle`, `MainView::Render_Planet_Mode`, `AttribDir::Attach_Update`, `CordMgr::Pump_Connections`, `Land::Update_Lightmap_ManualThreaded` |
| Members: `CamelCase`, no prefix | `Position`, `Orientation`, `CurrentSpeed`, `ImpartedVelocity`, `RemainingTime`, `SkyIntensity.Sun`, `RPGInfo.Profession`, `Parent.Members`, `Data->Listeners` |
| Some members `Capitalised_Underscore` | `Pending_Delete->Shutdown()`, `Background_Task->Run()`, `Current_Task->Render()` (the task kernel) |
| Locals and parameters: `lower_case_with_underscores` | `!level_aux_data`, `!rpg_aux_data`, `!main_gadget`, `!space_client`, `member_find`, `attribute_find`, `find_result`, `set_speed` |
| Enum constants: `UPPER_CASE` | `State != UI_CLOSED`, `InvDataClass::NO_SLOT` |
| Virtual "V" prefix for abstract interfaces (inferred) | `VGadgetClass`, `VSlotDataClass`, `VClientObjectClass`, `VRadarDataClass`, `VCameraModuleClass`, `VToolTipClass` |
| `PAV` prefix (meaning unknown) | `PAVRadarDataClass`, `PAVNavigationDataClass`, `PAVStarmapDataClass`, `PAVGutterDataClass`, `PAVEmoteDataClass` |
| STL is used freely | `Data->FlagList.size() > 0`, `find_result == Data->Listeners.end()`, `!INI.Load(filename.c_str())`, `i->second` |
| Not every class has the suffix | `MainView`, `AttribDir`, `DynObj`, `CordMgr`, `CordCon`, `ENBAssetManager`, `CallbackManager`, `ControlKeysManager`, `GuildRecruitConfirmSectorPacket`, `PermString` (D37) |
| Some modules use camelCase methods | `CordCon::handlePacket`, `CordCon::buildMsgHeader`, `CordCon::pump` (`app/wwudp`, the UDP layer: a different author) |
| Asserts on | Release build keeps assert expressions and `__FILE__` paths; `WWMath::Is_Valid_Float(...)` checks are common |

**Rule:** where the client names a class, method or member, use exactly that name, including
its inconsistencies (`MainView`, not `MainViewClass`; `CordCon::handlePacket`, not
`Handle_Packet`). Where it doesn't, follow §2.

**Unknowns** (decision D10): a member, flag or virtual whose purpose isn't known gets a neutral
name in the §1 patterns (`Unknown7C`, after its offset, like any member: `CamelCase`, no prefix;
`UnknownFlag`; `Unknown_7C` for a method) with its evidence in a comment. Inside an imported
library, follow that library's own style: WWAudio's members are `m_`-prefixed, so its unknowns
are too (`m_Unknown7C`). It is NAME 1 on
D56's scale (D65): replaced as soon as the code that uses it, or a structure-matched Net-7 name
(D59), gives better evidence, the tag recording that evidence.

**Name certainty** (decision D292, 2026-11-29, which replaced D56's scale): every declaration in `app/` has a score, recorded in a tag comment at the
end of its declaring line. Code outside `app/` (the libraries, `stubs/`, `programs/`, `tests/`) is not scored
and takes no tags.

| Score | Meaning |
|---|---|
| 5 | the client names it: a string, RTTI, an assert, `__FILE__`, or the thunk order (retail's decorated name hashes into its slot of LINK's thunk table, binary.md §5.11; every thunk-order name is 5 whatever its confidence or grade, D288) |
| 4 | unused |
| 3 | two different models, each blind to the other and to the current name, agree on the name, and it follows this section's patterns. A readable description two models converged on, not evidence of the client's name |
| 2 | one namer's description: the name says what the thing is or does, whoever chose it (a builder, the user, a generator, a Net-7 or D24 name without hash proof); no second vote |
| 1 | anything that does not describe: an `Unknown...` placeholder, a filler name (`a`, `b`, `arg1`), or a declaration without a tag |

The tag (parsed by `tools/re/nametag.py`):

    // NAME <score> <kind> [<qualifier>] [[<name> <score> [<kind>], ...]] [; was <old>] [: free text]

| Score | Kinds |
|---|---|
| 5 | `thunk A` / `B` / `C` (a class: the confidence of `docs/data/class-renames.tsv`), `thunk confirmed` / `probable` (a slot's grade), `rtti`, `assert`, `file` (`__FILE__`), `string` |
| 3 | `agree` and the voters, `agree qwen+sonnet` |
| 2 | `builder`, `user`, `gen` (a generator), `net7`, `d24` |
| 1 | `neutral`, with the reason in the free text when a namer looked and declined |

    void Queue_Speech(std::string text);     // NAME 5 thunk probable [text 2]; was Unknown_67C920
    void Set_Line(int line, float scale);    // NAME 3 agree qwen+sonnet [line 3 agree, scale 2]; was Unknown_498350
    float ScaleMult;                         // NAME 5 assert: starmap_pip.cpp l.1006
    int Unknown2C;                           // NAME 1 neutral: cleared before the tooltip, use not shown
    int x, y;                                // NAME 2 builder [x, y]

* A function's tag scores the function's name; the bracket list scores each parameter on its own. An entry
  without a kind takes its score's default (1 `neutral`, 2 `builder`, 3 `agree`); a score 5 entry states its
  kind; an unnamed parameter has no entry. Bracket entries without a score are the tag's subjects in place of
  the line's declaration (several declarators on a line, or a name the code does not show, as a file's name on
  its include guard).
* The tag sits on the declaration (the header, for a member); a definition is tagged only when `app/` holds no
  other declaration of it. A header's and its .cpp's parameter names always match.
* A multi-line declaration is tagged on the line with its closing parenthesis. A line carries one tag. Locals
  are tagged where they are declared. A declaration inside a multi-line macro is tagged on the line above the
  macro, its name in brackets.
* `was <old>` is kept whenever a placeholder is replaced: it carries the address or offset.
* The form before 2026-11-29, `// NAME n: evidence` (`// NAME n [subject]: evidence`), still parses, its kind
  unstated; convert a line's tag when the line is touched. Its scores 3 (D24's convention) and 4 (EA source,
  a structure-matched Net-7 name) meant something else: such a name is a 2 on this scale until the hash or a
  second vote raises it.

Names scoring 3 or below (and untagged `Unknown*` names, counted as 1) are listed in the generated
`docs/data/names-review.md` (`python tools/re/names.py`); `python tools/re/declcensus.py` counts every
declaration by score, the untagged ones apart. Names below 5 stay hidden from the voters
(`tools/re/namevote.py`), so one guess never becomes another's evidence.

**App classes the client doesn't name** (D24, user 2026-10-24): Westwood `XxxClass` style, as
the client's own named classes are (`BitSetClass` for `app\shared\auxdata\bitset.cpp`, members
from its asserts: `Buffer`, `NumBits`). A name the client later shows replaces it.

## 2. Westwood (WWVegas / Renegade) style

### Files

* File names are lower case, short, often abbreviated (`ui_cpit.cpp`, `pdaint.cpp`, `camctl.cpp`,
  `dx8wrapper.cpp`). E&B's own files are snake_case (`chat_window_history.cpp`) or 8.3-style
  abbreviations (`ctrngadg.cpp`, `debrsint.cpp`). For a file we know only from its class, take the
  name from `docs/data/source-paths.txt` if it's there.
* One class (or a closely related group) per `.h`/`.cpp` pair.
* Header guard: `#pragma once` under `_MSC_VER` plus a classic guard:

```cpp
#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __SOUND2DHANDLE_H
#define __SOUND2DHANDLE_H
...
#endif //__SOUND2DHANDLE_H
```

  (WWLib uses `INI_H`, without underscores; WW3D/WWAudio use `__NAME_H`. Copy the style of the
  library the file belongs to; use `__NAME_H` in E&B's own code.)

* File header: our own files start with `// Earth & Beyond client (reconstruction)`; Westwood's
  boxed banner and EA's licence header appear only in files imported from EA's releases (§4).
* Forward-declare classes in headers instead of including headers when you can.

### Classes

```cpp
//////////////////////////////////////////////////////////////////////
//
//	Sound2DHandleClass
//
//////////////////////////////////////////////////////////////////////
class Sound2DHandleClass : public SoundHandleClass
{
public:

	///////////////////////////////////////////////////////////////////
	//	Public constructors/destructors
	///////////////////////////////////////////////////////////////////
	Sound2DHandleClass (void);
	~Sound2DHandleClass (void);

	///////////////////////////////////////////////////////////////////
	//	Public methods
	///////////////////////////////////////////////////////////////////
	HSAMPLE		Get_HSAMPLE (void)		{ return SampleHandle; }
	void			Initialize (SoundBufferClass *buffer);

protected:

	///////////////////////////////////////////////////////////////////
	//	Protected member data
	///////////////////////////////////////////////////////////////////
	HSAMPLE		SampleHandle;
};
```

* `public:`, then `protected:`, then `private:`; methods before data. Sections are marked with the
  `////` banners shown above.
* Accessors: `Get_Xxx` / `Set_Xxx` / `Is_Xxx` / `Peek_Xxx` (a pointer the caller doesn't own) /
  `Add_Ref` / `Release_Ref` (`RefCountClass`). Getters are usually inline in the header.
* `(void)` for empty parameter lists. A space before the `(` in WW3D/WWAudio code; none in WWLib.
  E&B's own code: no space (unknown; choose one per file and keep it).
* Downcasting by virtual `As_XxxClass()` methods that return `this` or `NULL`, not
  `dynamic_cast` (Westwood's own RTTI). E&B also has its own RTTI in `app/shared/auxdata/rtti.h`.
* Singletons: `static XxxClass *Get_Instance (void)` (e.g. `WWAudioClass::Get_Instance()`).
* Reference counting: `RefCountClass`, `REF_PTR_SET`, `REF_PTR_RELEASE`, `RefCountPtr<T>`
  (`wwlib/ref_ptr.h`, used by E&B).

### Types and values

* WWLib's types (`bittype.h`): `uint8`, `uint16`, `uint32`, `sint8`, `sint16`, `sint32`, `uint`,
  `sint`, `float32`. Plain `int`, `float` and `bool` are common too.
* `NULL`, not `nullptr` or `0`, for pointers.
* Strings: WWLib's `StringClass` / `WideStringClass` in library code; E&B's own code also uses
  `std::string` (see §1).
* Math: `Vector3`, `Matrix3D`, `Quaternion`, `AABoxClass` from WWMath; `WWMATH_EPSILON`,
  `WWMath::Is_Valid_Float`.

### Statements and comments

* Braces: K&R in function bodies (`if (x) {`); the function's own opening brace on its own line.
  Tabs for indentation; members aligned in columns with tabs.
* Function header comment blocks, Westwood style:

```cpp
/***********************************************************************************************
 * INIClass::Clear -- Clears out a section (or all sections) of the INI data.                  *
 *                                                                                             *
 * INPUT:   section  -- Pointer to the section to clear out [pass NULL to clear all].          *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/02/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
```

  WW3D/WWAudio code more often uses the lighter form:

```cpp
////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Initialize
//
////////////////////////////////////////////////////////////////////////////////////////////////
```

  A reconstructed function has a comment above it giving the client address its body came from
  and what it does, e.g. `// 0x801860: the Unknown120 scene through the scripted camera ...`.
* **E&B changes to an EA-derived file** (the `ww*` libraries, `binkmovie`, `libs/wwonline`) are
  described in the file's end-of-file block, never inline: an inline comment above code would move
  the lines below it and the `__LINE__` the asserts compile (D211). The block is the file's last
  lines, after the include guard's `#endif` in a header, and opens with our header line:

```cpp
// Earth & Beyond client (reconstruction): changes to Zero Hour's texture.cpp (frozen 2026-11-07 from importer.py)
// EnB: TextureBaseClass::TextureBaseClass (line 89 at the freeze): the base constructor has no
//       'reducible' argument (0x94B020 ends ret 0x14)
```

  Each entry starts with `// EnB:` (so `grep -rn '// EnB:'` lists every E&B change), names the
  function or declaration it describes, says what changed and gives the evidence (a client address).
  A later change adds its entry to the block, naming the function; line numbers only as "at the
  freeze" or with a date, since edits above move them. A file without a block gets one, and the
  banner note (§4).
* Within a body, comment blocks use the Westwood double-slash box:

```cpp
	//
	// Make sure this handle is fresh
	//
```

* Asserts: `WWASSERT(expr)` in library code. E&B's app code uses `G_ASSERT(expr)` and
  `FAIL_IF(expr)` (`app/shared/g_assert.h`, over the client's report functions 0x4E9410 and
  0x4E9450; the macro names are ours, the client's are not known; the client's category strings are
  "G_ASSERT" and "FAIL_IF", and the report functions' names G_Assert_Report / Fail_If_Report are chosen, D198). Reproduce each assert where the
  binary has it, with the expression exactly as stringified in the client (`docs/data/asserts.txt`)
  and on the client's line: the macros compile `__FILE__` and `__LINE__` ([workflow.md](workflow.md) §3).
* Profiling: `WWPROFILE("Class::Method")` at the top of hot functions. The label strings in the
  client tell you where they were.

### Inline assembly

Westwood used inline assembly (`__asm`) where VC6 couldn't express something or couldn't do it
fast enough: CPU instructions with no C equivalent (`CPUID`, `RDTSC`, `int 3`), fast float to int
conversion (`fistp` instead of the slow `_ftol`), atomic locks, and hand-tuned hot loops (RC4,
LCW compression, blitters). Where the client has assembly, the reconstruction has the same
assembly: it is the only way to reproduce those bytes (decided 2026-10-22; an earlier "no
assembly" rule was withdrawn).

**Every assembly block carries a comment giving its C equivalent**, so the code can be read
without decoding the assembly. The comment goes immediately before the block (or the
function) in this form:

```cpp
	//
	//	C equivalent:
	//
	//		do {
	//			x++;
	//			y += state[x];
	//			swap(state[x], state[y]);
	//			*buffer++ ^= state[(state[x] + state[y]) & 0xFF];
	//		} while (--buffer_len > 0);		// note: runs once even when buffer_len == 0
	//
	//	Why assembly: ...
	//
	__asm {
```

* Say what the block computes, in C, and anything surprising about it (side effects,
  original bugs, registers it relies on).
* Add a line on why it is assembly when that is not obvious.
* Comments never change the compiled bytes, but in imported EA files they move the lines below
  them (`__LINE__`). The C-equivalent comments already in those files stay where they are (written
  by annotations.py before the freeze, D211). A new one goes inline above the assembly only when nothing below it in
  the file compiles `__LINE__` (WWASSERT, WWDEBUG_SAY, FAIL_IF); otherwise it is an entry in the
  end-of-file `// EnB:` block naming the function. Re-verify the library either way.

## 3. Toolchain the conventions assume

The client was built with **Visual C++ 6.0** **Service Pack 4** (compiler build 8799, confirmed; [toolchain.md](toolchain.md)) and linked by LINK 6.0
(see [binary.md](binary.md)). The code should be valid VC6 C++: no `nullptr`, `auto`,
`override`, range-for, `<cstdint>`; `for`-loop variables leak into the enclosing scope under VC6
(write code that works either way); STL is VC6's Dinkumware (rtti.txt's `std@@` types include its
`_Mpunct`; no STLport `_STL@@`), with an SGI-lineage hash_map / hash_set on top (D87, `libs/sgistl/`).

The code is meant to build with a modern MSVC too (the playable build, not set up yet), so it must
also be valid standard C++ (the `for`-scope rule above is why). Where VC6 and the standard disagree, use a macro in a
compatibility header, not `#ifdef`s in every file.

## 4. File headers

The header says where the file came from (the user, 2026-10-30).

**Our own files** (app/, programs/, stubs/, tests/, the tools' C/C++, and files written from the
client inside a library, such as `ww3d2/unknown_distortion.cpp` or `libs/wwonline/wnet/tcpqueue.cpp`)
start with this line, the original path after the colon when the client gives it
(`docs/data/source-paths.txt`):

```cpp
// Earth & Beyond client (reconstruction): app\client\ui_login.cpp
```

A longer description follows as a block comment:

```cpp
// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\Client\ui_login.cpp
*/
```

No Westwood banner box and no EA copyright line: the file is written from the client's bytes,
under the repository's GPL v3 (D1, [LICENSE](../LICENSE)). The generators (`auxroots.py`,
`pkclasses.py`, `pkemit.py`) write the same line.

**Files imported from EA's C&C releases** (Renegade, Generals, Zero Hour: the `ww*` libraries,
`binkmovie`, `libs/wwonline`) keep EA's licence header and Westwood's banner unchanged. Which copy
and commit each came from is recorded in the ledger `docs/data/imports/` ([imports.md](imports.md)), not in
the file. A file changed to match the client (edits, C-equivalent comments, functions spliced from
another copy, or an EA file reworked in place such as `wwlib/rc4.cpp`) says so on the line under EA's
copyright:

```cpp
/*
**	Command & Conquer Renegade(tm)
**	Copyright 2025 Electronic Arts Inc.
**	Modified for the Earth & Beyond client reconstruction: each change is recorded at the end of this file.
```

Since the freeze (D211) these files are edited directly: keep the note, and add the change's
entry to the end-of-file `// EnB:` block (§2, Statements and comments). The note takes the place of
the banner's bare `**` line, one line for one, so a file changed for the first time gets it the
same way.

**Third-party code that is not EA's** keeps its own notice (`libs/sgistl`, SGI STL 3.3, D87).

**A header change never moves a code line.** The asserts compile `__LINE__`, so a line added or
removed above code changes the bytes. Replace lines one for one, or make up the difference with
blank lines after the comment block.

## 5. Client-wins cases

Where the client's names disagree with these conventions, the client's are used; each case:

* **The gadget layer's names come from Red Alert (2026-12-05, G1; coordinator D246):** E&B's GadgetClass is Westwood's C&C GadgetClass + ControlClass (C&C Remastered Collection, REDALERT\GADGET.H / CONTROL.H) merged and moved to 3D, slot bodies equal to RA's, so the gadget input layer takes RA's names: the `FlagEnum` bits (LEFTPRESS ... KEYBOARD, plus E&B's SHIFTHELD / CTRLHELD / ALTHELD / WHEEL), `Clicked_On`, `Peer_To_Peer`, `Flags`, `Peer` (and `Action`, `StuckOn` once the files holding them are free). The client wins where its own evidence disagrees: the thunk order gives `Set_Peer` / `Peek_Peer` (RA: Make_Peer), `Get_ID`, and protected `Sticky_Acquire` / `Sticky_Release` (RA: one Sticky_Process).

* **Class names from the thunk order (2026-11-27, TN1; binary.md §5.11):** LINK's incremental thunk table gives retail's decorated names, so 249 app classes take retail's spelling (`docs/data/class-renames.tsv`, the `keep` rows; `tools/re/thunknames/classrename.py` carried them into the source, each definition tagged `// NAME 5: thunk order A, binary.md 5.11` with its row's confidence). 111 of them have no `Class` suffix, against D24's Westwood `XxxClass` style: the window classes are `XxxInterface` (`StarbaseInterface`, `StarmapInterface`, `LineDisplayInterface`, `ShardInterface`; 25), the guild and confirmed-action packets `XxxPacket` (23; the other packets keep `XxxPacketClass`), the aux-data nodes `DeltaXxx` (`DeltaContainer`, `DeltaString`, `DeltaSkill`, `DeltaFaction`; 9; `tools/re/auxroots.py` still builds `Delta<X>Class` and renames its output in a last pass), and 54 others (`AttributeDirectory`, `BitSet`, `LinearBuffer`, `AuxDataName`, `INIManager`, `HTMLViewer`, the `ExprLexer*` / `ExprMathTree*` family, the `Px*` lists, `CordChannel` / `CordMessage` / `CordMgrTask`, the lookup tables, `SlotDataGadget`). Abbreviations stay upper case where the convention's capitalised form was used: `GPSRequestPacketClass`, `UITriggerPacketClass`, `MapPIPClass`, `ShipPIPClass`, `StarmapPIPClass`, `GalaxyMapPIPClass`, `PIPSceneClass`. A class the client does not name still gets D24's `XxxClass`; an `XxxClass` name built by convention is therefore no evidence that retail's has the suffix.

* **SoundLibraryBridge (2026-10-27, H9):** the client's bridge vtable 0xAE74EC has two slots; the tree's `ww3d2/soundlibrarybridge.h` declares three pure virtuals (`Stop_Playing_Audio` is Zero Hour's). app/audio/soundlib.cpp implements the third as an empty slot; ww3d2 stays as it is (no pair depends on it).

* **ControlKeysManager (2026-10-27, H11):** the RTTI names it `ControlKeysManager` (no `Class` suffix); intrface.h's and ui_line_display.cpp's stand-in `ControlKeysManagerClass` and its Unknown_71A960 / 71AB40 are gone (2026-11-03: the interface slots +0x70 / +0x74 take `ControlKeysManager *`, the windows' casts dropped, the line display calls Add_Keys / Remove_Keys); sclient.cpp's Unknown_719D50 / 719E10 (Create / Destroy) switch to control_keys_manager.h's names at their next edit, once SClient replaces the file's ControlKeysSClientClass stand-in (P-H11-1).

* **ClientObjectClass (2026-10-27, H13):** declared in app/client/co.h (vtable 0xB0070C, constructor 0x6F2820, destructor 0x6F2FE0). aux_roots.h's `UnknownCOClass` (the factory 0x6F6000) is the same class: merge it into co.h at aux_roots.h's next edit (P-H13-2). co_data's Remove_All 0x79D390 keeps a dead `Get_Game_ID()` call (the D40 budget lever, P-H13-1).

* **FontDatabaseClass (2026-10-27, H12):** app/client/fontdatabase.h; the globals 0xBE67B8 / 0xBE67BC have its types everywhere, `FontDatabaseClass *` and `FontStringFilesClass *` (2026-11-03, P-H12-3: tsk_game.h and sclient.h forward-declare them; the stand-in classes, main_client.cpp's casts and the six files' `#define Unknown_BE67B8` workaround are gone).

* **ClientObjectClass's render object (2026-10-27, T11):** co.h's member +0xAC is `RenderObject`, co.cpp's assert text (2026-11-03, P-T11-1; was `Model`; gadget.h's, sbaseview.h's, splash.h's and textgadg.h's own `Model` members are other classes'). The aux_roots.h UnknownCOClass merge waits for the CREATE factory to move into co.cpp (aux_roots.cpp is generated; P-T11-2).

* **The input dispatcher (2026-10-27, H18):** the client's path is `app\input\inpdsp.cpp` (client wins: app/input/, not app/client/). `LoginUnknown0CClass` is defined in app/input/inpdsp.h; tsk_login.h includes it (2026-11-03, P-H18-1: its opaque `char[0x18]` twin is gone; app verify unchanged).

* **DynObj and PxWrapper (2026-10-28, DO1):** the client's profile strings name them (`DynObj::Update_Proximity`, `PxWrapper::Update(LooseBox)`), without a `Class` suffix: app/shared/dynamic_obj.h and px_wrapper.h keep them. CS1's `Unknown44AC70Class` (co_subtypes.h) and its forward-declared `ProximityObjectClass` (the FAIL_IF's member name, not a type) are gone.

* **PxBox, PxList, PxCollision and _Collision_Callback (2026-10-28, PX1):** the client's strings name them (`PxBox::On_Enter`, `PxList::Insert`, `PxCollision::Process`, the profile name `_Collision_Callback`), without a `Class` suffix; px.h / px_wrapper.h keep them, and the provisional PxEnd, PxObject, PxCallback, PxBoxList and PxCollisionBox follow that style. client.h's `PxClass` (a D24 name for px.cpp's object) is PxList. The profile string `PxWrapper::Update(LooseBox` lacks its closing parenthesis in the client; px_wrapper.cpp keeps it.

* **ENBAssetManager (2026-11-02, MC3):** the client's strings name the asset manager at *0xBDADC0 `ENBAssetManager` (`ENBAssetManager::Create_Render_Obj`; its file is enbassetmgr.cpp by the `__FILE__` 0xB721AC), without a `Class` suffix: app/shared/enbassetmgr.h, kernel.cpp's own view and the tests' stand-ins use it (was `UnknownBDADC0Class`). The global is `AssetManager` (2026-11-03, the user's call over MC3's neutral `Unknown_BDADC0`): scriptedmovie.cpp's `G_ASSERT(AssetManager)` 0x802D30 tests `[0xBDADC0]` itself, NAME 3; scriptedmovie.cpp's macro is gone.

* **FontSys (2026-11-03):** fontmanager.h's text object is the client's `FontSys`, without a `Class` suffix
  (Get_Name 0x67EF20 returns "FontSys"; the profile labels 'FontSys::Change_Text' 0x6CDBC0 and 'FontSys::Update_Text'
  0x6D64C0), NAME 5 (was `FontStyleClass`, NAME 1). The files' local views of it carry the same name, so their calls
  link to the real members; its vtable-named entries are renamed in tools/re/symbols_named.json.

* **SClient::EnvironmentMapManager (2026-11-03):** option.cpp's assert `sclient->EnvironmentMapManager` (0xBA245C) and scriptedmovie.cpp's (the constructor's l.231) name SClient's +0x1338 (was `Unknown1338`; scriptedmovie.cpp's macro is gone). No string names its class: it is `EnvironmentMapManagerClass` (the user, 2026-11-03), NAME 3 by convention (D24) from the client's file env_map_manager.cpp (was `SClientUnknown1338Class`).

* **Unknown5BB320Class::InterfaceMesh (2026-11-05, IM1):** the FAIL_IFs `!InterfaceMesh` in ui_faction.cpp's 0x58D400
  (l.118) and ui_attrb_skills.cpp's 0x549AA0 (l.121) test the interface base's +0x84 and the code re-reads it after calls
  (a member, not a local): sclient.h's `UIMeshClass *InterfaceMesh` (was `Mesh`, NAME 2), NAME 3. Its eleven derived
  windows' uses follow; ui_faction.cpp's and ui_missn.cpp's `#define InterfaceMesh Mesh` are gone (a comment line keeps
  their `__LINE__`s). ui_scut.h's UIScutBarClass::Mesh (+0x08) and ScriptedMovieObjectStruct::Mesh are other members.
* **StarmapPipClass::ScaleMult (2026-11-08, PD4):** 0x7C1770's FAIL_IF `ScaleMult < WWMATH_EPSILON` (starmap_pip.cpp
  l.1006) tests the PIP's +0x58: starmap_pip.h's `float ScaleMult` (was `Mult`, NAME 1), NAME 3; its inline setter is
  `Unknown_Set_ScaleMult`. +0x5C keeps `CurMult` (0x7C1C50's `CurMult < WWMATH_EPSILON`).
* **ChatPanelInterface and ChatWindowInterface (2026-11-08, RN1, P-CW1-3):** the client's RTTI names ui_chat_panel.cpp's
  panel `ChatPanelInterface` (the receiver in `MemberCallback<OptionFontInterface, ChatPanelInterface, ...>` 0xB7D308 and
  `MemberCallback<ChatWindowInterface, ChatPanelInterface, ...>` 0xB7D408; no `.?AV` descriptor of its own), without a
  `Class` suffix: was `UIChatPanelClass` (NAME 3, D24), NAME 5, in every file's local view of it, clienttest's stub and
  expected trace and the POC. The chat window is `ChatWindowInterface` (`.?AVChatWindowInterface@@` 0xB7D3E0; was
  `UIChatIntClass`). Their base `UIChatPanelBaseClass` is `ChatPanelUIBase` in the same RTTI
  (`MemberCallback<MovableUIBackGadget, ChatPanelUIBase, ...>`), renamed by SY1 (next entry).
* **ChatPanelUIBase (2026-11-08, SY1, P-RN1-2):** the client's RTTI names the base of the chat panel, the chat window,
  the friends, player options, popup browser and starbase lights windows `ChatPanelUIBase` (the receiver in
  `MemberCallback<MovableUIBackGadget, ChatPanelUIBase, ...>`, type descriptor 0xB7D5E8, file offset 0x77D5F0: it is
  returned by 0x56DF50, a slot of the callback table 0xAF0174 that the class's own destructor 0x56D330 (exact) stores
  with `this` as receiver and 0x56DEE0 as method; no `.?AV` descriptor of its own), without a `Class`
  suffix: was `UIChatPanelBaseClass` (NAME 3, D24), NAME 5. The files keep their names: ui_chat_panel_base.cpp is the
  client's own file name (its asserts' `__FILE__` 0xB7D504), not derived from the class.

* **BridgeInterface (2026-11-11, L17):** bridge_int.cpp's class (SClient +0x128C; constructor 0x53B040, table 0xAEEA7C)
  is `BridgeInterface` by the client's RTTI: the receiver in `SignalBaseClass::MemberCallback<GadgetClass,
  BridgeInterface, void (BridgeInterface::*)(FlashingGadgetEvent *, GadgetClass *), FlashingGadgetEvent>` (type
  descriptor 0xB78F28, returned by the callback's slot 0x53D110), without a `Class` suffix: was
  `BridgeInterfaceClass` (NAME 3, D24), NAME 5, declared in app/client/bridge_int.h. SClient's member of that
  name is `Bridge` (NAME 1; was `BridgeInterface`, NAME 3 after the file), as `ChatPanel` holds the ChatPanelInterface.
* **ClientClass::As_Space_Client (2026-11-12, RN, P-G2-1, D243):** the client's FAIL_IF
  `!client->As_Space_Client()` (0xBA78A0) names ClientClass's slot +0x18 (0x7268E0 returns 0; SClient's 0x740AC0
  returns `this`): was `Unknown_18` (NAME 1), NAME 5, in client.h, sclient.h and every caller (tools/re/slotrename.py
  over ClientClass's hierarchy, 233 uses in 53 files); the two short slots' symbols_named.json rows carry `replaces`.
  The files' local views that already called it `As_Space_Client` (returning SClient *) are unchanged.
* **fontDatabase (2026-11-12, RN, P-CP2-1, D243):** ui_option_font.cpp's FAIL_IF `!::fontDatabase` (0x5CD780) names
  the global FontDatabaseClass * at 0xBE67B8: was `Unknown_BE67B8` (NAME 1), NAME 5, in fontdatabase.h, tsk_game.h,
  main_client.cpp, the font files and clienttest's stub; ui_option_font.cpp's `#define fontDatabase` is gone (a
  comment line keeps its `__LINE__`s).
* **RSLRegistryClass (2026-11-12, RN, P-M1b-1, D243):** mclient.cpp's G_ASSERT `RSLRegistry` (l.83) names
  ClientClass +0x18, the object rs.ini's render state lists are kept in (constructor 0x763E00); no string names its
  class: `RSLRegistryClass` by D24 from the member (NAME 3; was `Unknown763E00Class`, NAME 1) in client.h and
  unknown_763e00.h / .cpp (the provisional file name stays, D137).
* **ScannerInterface, ItemOptionObject, GadgetInvSlider, ToolTipClass (2026-11-25, M1):** the client's type
  descriptors of four member callbacks name their receivers (`SignalBaseClass::MemberCallback<SENDER, OBJECT, ...>`'s
  OBJECT, the class of the handler; no `.?AV` descriptor of their own): ui_scan.cpp's window is `ScannerInterface`
  (callback table 0xAF7300, Type() 0x6101A0, the handler 0x60ED10; was `UIScanClass`, NAME 3, D24), ui_item_examination_options.cpp's
  option `ItemOptionObject` (0xAEE684, the handler 0x536450; was `UIItemExaminationOptionClass`, NAME 2), gd_inv_slider.cpp's
  slider `GadgetInvSlider` (0xAFA3D8, the handler 0x66A4E0; was `Unknown669FB0Class`, NAME 1) and tooltip.cpp's window
  `ToolTipClass` (0xAFDB28, the handler 0x6AB8F0; was `UIViewUnknown30Class`, NAME 1), NAME 5, in every file's view of
  them; symbols_named.json's `replaces` rows carry the renamed symbols. Screen: `.work/m1/cbscan.py` (every callback's
  Sender_Type / Event_Type / Type against the client's descriptors). Left for the queued renames: SClient's
  (`SpaceClientClass`, 0xB032D8) and InterfaceClass's (`InterfaceMemberClass`, 0xAEEF54 / 0xAEF03C).
* **The aux-data classes (2026-12-03, AX, R2):** the thunk order's windows name the aux-data root `AuxDataClass` (ctor `??0AuxDataClass@@QAE@HPBD@Z` in its window, `??_G` and `??_E` in theirs; it was `UnknownRootClass`; in app/shared/auxdata/auxdata.h, its object auxdata.cpp), and 22 of the 24 retail names of the generated classes, against D24's `DeltaXxxClass` style: `DeltaTemplate<T>`, `DeltaArray<T>`, `ShipAuxDataClass`, `PlayerAuxDataClass`, `PlanetAuxDataClass`, `HulkAuxDataClass`, `LightAuxDataClass`, `HarvestableAuxDataClass`, `ComponentAuxDataClass`, `GateAuxDataClass`, `DecoAuxDataClass`, `HullPreviewAuxDataClass`, `ManufacturingLabAuxData`, `ItemCategoryData`, `ItemSubcategoryData`, `DeltaItemContainer`, `DeltaItemEffectContainer`, `DeltaBuffElementContainer`, `DeltaShakeContainer`, `DeltaRPGContainer`, `DeltaGroupContainer`, `DeltaReputationContainer` (each 3-4 slots in windows of 1-55 buckets; `.work/run-2026-12-03-day/AX/class-name-candidates.tsv`; classrename.py carried them). Not applied (weak, probable only): `DeltaBuffClass` -> `DeltaBuffContainer`, `DeltaStarbaseClass` -> `StarBaseAuxDataClass`.
* **RenderObjectDynamicWindow (2026-12-11, RD1, run 2026-12-11b; binary.md §5.11):** the dynamic windows' model-backed element (constructor 0x51C930, table 0xAED8D0), our D24 `DynamicWindowRenderObjectClass`, is `RenderObjectDynamicWindow` in retail: renaming it lands 11 of its 34 off-order thunk slots (one candidate, chance 1.2e-25; `tryname.py --class`), the derived classes' style (`BackgroundDynamicWindow`, `HorizontalDynamicWindow`) without the `Class` suffix. class-renames.tsv had no row for it; classrename.py's engine carried it (source, symbols.json, symbols_named.json). The file keeps its name: source-paths.txt has `dynamic_window_render_object.cpp`.
* **Thunk-proven names without the D24 suffix, and nested owners (2026-12-13, IM8, IM9; binary.md §5.11):** each name hashes into its slots' windows (`tools/re/thunknames`, the contained-type search `ccs.py` over template arguments and parameters, both class keys): `ConnectionAdapter` (was ForwardingConnectionClass), `GameDispatch` (GameDispatchClass), `EffectsInfo`, `ColorInfo`, `LoadedDatabase` (class keys `class`, not `struct`), `OptionVec3Class` (Vector3OptionStruct), `KVDeltaAccessorClass` (DeltaValueAccessorClass, 92 slots), the manufacturing enums, `VertexFormatXYZNUV1` (ww3d2's own), and nested ones: `TreeMenuInterface::ItemStruct` / `LineStruct`, `InterfaceStaticSortListClass::InterfaceRenderClass`, `BandwidthAccountingClass::BandwidthStatsStruct` (a nested forward declaration and the definition at the owner's end is the form VC6 takes that keeps the object order). Pending: FontManagerClass -> FontManager (anchor 0x4039F9), which needs a stage-1 branch (progress.md §4 item 12).
