# progress.md §4 as it stood on 2026-12-21

Kept for its leads. Its figures are out of date: a measurement that day found no differing code byte left in any address
of its item D, and `not-exact.md` empty. Open work is in [../progress.md](../progress.md) §4 and on the three boards.

Outstanding work only: what is done goes to the log entries. Rewritten 2026-12-13 around completion (the user: "zero in on
what we need to do to take this to completion"): every item below either moves bytes of the exact image or keeps the
rebuilt client correct; the items the image shows done were removed (the log entry of 2026-12-13, afternoon, lists them).
Every function written but not byte-exact, with its cause: `docs/data/not-exact.md`; every abandoned attempt, its blocker
and LIMIT REACHED: `python tools/re/attempts.py list|show` (a parked row waits for a new §3.1 lever). Adding a file:
[workflow.md](../workflow.md) §2.1.

**Where completion stands** (`python tools/re/imageresidue.py --tsv FILE`, raw bytes of the two-stage exact image against
EA's client at the same address, 2026-12-13 evening at cb176ba98; re-measure at every handoff): **354,395 unequal bytes**
of 8,642,625 (masked figure 8,280,969 equal, 95.82 %; without lane A, D318 (a): 7,967,873 of 8,053,720, 98.93 %).

| Lane | Unequal bytes | What fixes it |
|---|---|---|
| A. The thunk table and every reference into it (rel32 calls, vtables, EH data) | 275,068 (78 %) | the client's decorated names (item A) |
| B. Absolute operands in code that point at data placed elsewhere, nearly all `.bss` | 41,972 | the `.bss` layout (item B) |
| C. Code bytes of function bodies (4,472 functions) | 19,718 | emission orders and the last bodies (items C, D) |
| D. `.rdata` 49, `.data` 160, `.reloc` 705, `.idata` 0; plus about 16,700 code-region bytes outside named functions (fill, tail) | ~17,600 | items C, E |

Function state (`tools/progress.py --print`): 26,829 exact, 8 NOT EXACT located, 2 unplaced, 11 pad-held; own code 99.74 % byte-exact (with pad-held). **Task order:** A and B first (one cause, most bytes each), then C's largest displaced runs,
then D's bodies; the user's earlier order inside D stands (field-offset NOT EXACT entries first, then the other functional
ones, D271 applies).

A. **The thunk table: names (lane A, 71 %).** The table is LINK's hash order of the decorated public names (binary.md
   §5.11): slots hashing near the client's 995 of about 19,976 (IM9); the figure moves little until most names are right
   (the table re-sorts meanwhile), so every function-name correction counts, uncalled functions included. Field names do
   not (item G). The state: 10,536 slots on the order (confirmed 9,856) at names/2026-12-13. A family's slots that share
   the text before an unknown name give the exact hash state the name leaves (`thunknames/statesearch.py`): the first
   check for any family that misses together (no shared state: a wrong tail, whatever the name).
   * **The split pointer:** ours 45,850 publics (p 6,779), the client's 46,082 (p 6,856): 232 publics with no bytes of
     their own (old objects' names, or a global where ours has a file static; ours has 860 single-object file statics);
     every app thunk and target, library function, RTTI descriptor, .rdata size and import is equal. Evidence wanted:
     23 more C++ objects for the Rich header (1,054 against our 1,032 measured 2026-12-13; 11 of the 65 header-only
     candidates compile empty; the count matches only at exactly 1,054), global linkage for file statics.
   * **Open names on the order** (IM6, IM9): DeltaTemplate<T>::Read (24 slots: their tails share no hash state, so
     the signature or `DurationClass` is wrong, not only the name); `DurationClass` itself (61 slots, no anchor
     spells it): no name of 1-3 words of the confirmed classes' words, no 2-word name of 6,700 words, no `Name@Owner`
     (930 owners), no primitive, no `DurationTemplateClass<UNIT>` for about 3,000 UNITs (the confirmed `Get` is UNIT
     86,400,000); the class names KVTickSecondsClass, KVTenthsSecondsClass, DurationAccessorClass and SteeringClass
     (off the order under every name tried, `Name@Owner` too); 20 confirmed anchors our build names otherwise
     (2026-12-13): 11 where both forms land (the hash's tail cannot tell them: int kinds, access, struct / class),
     the rest COMDAT twins (hash_map / hashtable find, _Construct / __construct) and EffectClass's and
     CheckGadgetClass's deleting destructors, whose access contradicts their own `??1` anchors. The 6 doubled DirLock
     / Packet_0074 thunks (0x40B15E, 0x40499E, 0x401294, 0x419033, 0x4181E2, 0x418AA7): their February names, blocked
     until `Unknown_DirLockStruct` and the DirLock class names are the client's.
   * **Families off the order:** KVEncoder's Add_Accel_Elements and Add_Child; String_To_Value (59 slots) and
     Value_To_String (58): one state class fits 28 of 40 and 36 of 40 overloads (429 and 638 states), so their tails
     are right and both names are wrong; `String_To_String` is in Value_To_String's class but does not say what it
     does, and about 110 blind names of two rounds miss both; MemberCallback's Is_Equal (23): its 23 overrides share
     no state under 72 signature variants (access, const, bool / int / void, CallbackClass by reference or pointer):
     another part of the tail is wrong; GadgetClass +0x2C (the `Action (KernelEventClass *, float, float, unsigned)`
     overrides share no state: `KernelEventClass` (67 slots, no anchor) has no name of 1-3 words of the confirmed
     classes' words); the effects' virtuals +0x18 / +0x1C / +0x20 (start, every frame, end: each shares one state
     over 6 to 9 overrides; about 100 blind names each miss), the object watchers' +0x0C, the camera controllers'
     `Unknown_14` (bool) and the render states' `Unknown_30`; the list interfaces' slots without a thunk name
     (Highlight_Row 0x5A2FB0, Add_Member); the hash containers' bucket allocator (`_Bucket_allocator` is ours; about
     1,440 names tried at chance, `allocator<T>` and 40 vector names too: needs new evidence); ui_registration's
     `vector<int>` (0x603E90 onward) and `vector<long>` (0x604210 onward), at neither name: 4-byte types of their
     own, probably enums; the payment types' enum behind `vector<PaymentTypeEnum>` (12 slots at 0x603E90-0x60BF10).
   * **Classes still open:** UIAnalyzeClass (AnalyzeInterface, AnalysisInterface, AnalyzerInterface,
     DismantleInterface miss); Unknown86CRecordClass, influence.cpp's base (InfluenceClass, ClientInfluenceClass
     miss); Packet_7535Class, Packet_7536Class, Packet_007DClass, GMEditPlayerInventoryPacketClass,
     GMViewMissionLogPacketClass, GameEditorRequestSpawnDefaultsPacketClass, Starbase_Avatar_ChangePacketClass (8 to
     10 sure slots each; no three-word name of the packet vocabulary fits: `combosearch.py` with more words, or
     four); UIPTMisClass / UIPTNewClass / UIPTPplClass (10 slots each). Weak class rows (class-renames.tsv `weak`):
     LandPatchRecordClass -> DecorationStruct, NLPLexiconClass -> NLPLexicon (the client's text 'NLPLexicon not
     initialized!'), RadarSystemClass -> RadarSystem, DeltaStarbaseClass -> StarBaseAuxDataClass. Leads, none proven
     (workflow.md §3.6): ChatHistoryClass for Unknown67D430EntryStruct (3 of 3, 4e-4), WebBrowserClass for
     SettingsStoreClass (3 of 4), UIMeshSliderClass for UISliderGadget (4 of 7), LoginModelInterfaceClass for
     Unknown5DB670InterfaceClass (0.024), FindMemberStruct -> FindMemberPacketClass::PlayerStruct (3 of 3, 3e-5),
     NLPClass -> NLP (3 of 10), CompositeMatrixMapperClass -> MatrixMapperClass (3 of 3), Unknown_8B4900Class -> Sem4
     (1e-4 or weaker). Lever: a type off the order under every name may be nested in another class without a Class
     suffix: search with the owner's scope (ClientLegoImplClass:: ChildData was found so). The type search
     (`statesearch.py type-run`: every 1-2 word name of a 6,700-word vocabulary as one type over all the slots
     spelling it, scored by prefix groups) ran over all 491 open types with 4+ slots on 2026-12-13; what is still
     open had nothing under 1e-4 there, KernelEventClass and DurationClass not at 3 words either. Leads:
     TutorialInfoClass::Get_Line and TutorialManagerClass::Get_Next_Line return TutorialActionClass * (their names
     miss, Get_Action / Get_Next_Action too); RandomSound3DStruct (8 slots: not RandomSounds3DStruct).
   * **Methods and signatures:** ClientObjectClass's uncalled planet-unit type tests 0x6F5C20 (types 16..18),
     0x6F5C50 (17..18), 0x6F5D00 (21..23), 0x6F5D30 (22), 0x6F5AD0 (6), 0x6F5BD0 (14) (single slots: a list long
     enough to find them finds chance hits too; Is_Explosion, Is_Sector_Object, Is_Area_Effect miss); the client item
     properties' slot +0x08 `Unknown_08` (its 8 overrides share no state: their classes are open; search its callers
     outside 0x530000-0x570000 first); ENBAssetManager::Recolor_Texture 0x48B7B0 and World_To_Grid 0x463E00 (Vector2
     / Vector3, float * / float & all miss): name or signature suspect; StreamConnectionClass 0x823460 as a private
     `Send` (0.018); wlib 0x8B6FE0 (no callers, the code of Wstring::get(void) 0x8B6FC0): a second `get` overload?;
     the int-kind constructors of ChatWindowClass, ChatWindowHistory, ClientRedirectPacketClass and
     JobDeletePacketClass (I / J / K ambiguous); FontSysEditGadget's constructor 0x6AA810 (NAME 1). The signature
     audit's open rows (docs/data/signature-audit.tsv, `sigaudit.py --refresh` after a build): KVListClass::Get_Type;
     SlotDataClass::Get_Signal_Map protected; CordMgr::Pump_Releases and ClientRedirectPacketClass's constructor;
     `sigpass.py run` at names/2026-12-13 leaves the `__stdcall` rows of Update_Position (refuted) and
     PacketSectorInfo's constructor (the bytes say no). Refuted, not to apply: const
     `EmoteCameraControllerClass::Stop`, `__stdcall` on Value_To_String(RaceType) 0x849060, private
     RenderObjGadgetClass::Remove_Layer and SlotDataRenderClass 0x6A8A40, const ValueAccessor::Get and
     SignalMap::Remove, public ArrayList::shrinkVector, `unsigned` on ClientLegoImplClass::Process / Get_Remote_IP /
     Send_Public_Key, DeltaMoney::Read, `__stdcall` on Update_Position and the RewardManager constructor.
   * **Rounds and their tools:** `combosearch.py run` with a wider vocabulary (running on the Mac since 2026-12-13:
     the 60 open classes with 5+ sure slots, depth 3 over a 6,700-word vocabulary, log kept there; then the open
     classes with 5+ sure slots first), then a blind method round over the newly named classes only
     (`tier2_methods.py`); the two-model vote's leftovers (D292: `.work/run-2026-11-29/bb3/final/`, filtered by
     today's tree; the weekly local vote, `namevote.py jobs --since REV` on the Mac). IM8's search scripts into
     `tools/re/thunknames` with tests (ccs.py, acs, named_rows, ccheck, chk in `.work/wt/IM8/.work/IM8/`, and the
     pthread shim that builds combosearch and statesearch on Windows); thunkdiff / vtslots as tools/re checks; the
     link-order check (`.work/week-2026-11-10/map_b_ordchk.py`) in names.py's review; thunk-names.tsv's state: the
     slots of `.work/run-2026-12-03-eve/F5/guesses6.tsv` may be missing, the 12 DataBinderClass names still
     non-const-key: correct the state (loop.py / export.py), never the files. Blind method rounds are worth more
     against a family's exact state than against windows (2026-12-13: 2 of 6 and 1 of 9 families named, about 1e-5
     expected false a round): run `statesearch.py families` after each naming landing and give the families with a
     state to a round.

B. **The `.bss` layout (lane B).** Absolute operands in code point at `.bss` objects placed elsewhere; every later operand
   waits on the first difference. Left:
   * State 2026-12-16 (7cfb93ba6): `bssorder.py` accuracy 175 of 216 objects (app 97 of 136; the libraries all but linegrp and
     unknown_distortion, whose placeholder function names enter the keys).
   * Guard objects with no client evidence: co and ui_refinery both fit +2 in any of seven shared headers
     (control_keys_manager.h, soundlib.h, texture.h, permstr.h, name.h, delta.h, aux_manu.h); landdmap +2..+4;
     unknown_4f7ef0; time_string_format, bandwidthaccounting and skillnam are not counter cases.
   * Objects that need real function names: co_player_relationship, linegrp, unknown_distortion.
   * sclient, gadget's head and ui_registration (renames across 9-17 entries).
   * settings_store and main.obj (ATL `_Module` / COMDATs before their own `.bss`; main.obj and main.cpp are stand-ins on
     build/2004-02-05, plus InException -> ExceptionInProgress there); version.obj's three unnamed variables (their order is
     lost: a name chosen only to sort is refused, C29).
   * Unreferenced gaps not pinned to one object: 616 bytes at 0xBF4174 among about 60 packet objects (pkeffect..pkverbrequest),
     8 after encode, 8 after unknown_7cef30, 0x28 after cordchannel (0xBF40F0); the client's `.data` + `.bss` is 0x2E0 longer
     than ours (unreferenced globals); three unpaired client `.bss` addresses 0xBE39F4, 0xBE8194, 0xC0BADC not traced.
   * A two-sided shift probe tool is proposed (`.work/hdrmembers/shifts.py`, `solve.py`).
   * htmlview's four Alpha commons 0xC4153C-0xC41557 (no source form).
   * The Delta templates' UnknownGlobal commons (91; item A) and dx8wrapper's statics (Matrix4x4; item A).
   * The library / commons operands at about -752 wait on the app `.bss` total.

C. **Displaced bodies: emission orders (lane C's largest runs).** `imageresidue.py --tsv` lists them worst first (residue
   close to the size = the body is displaced, not wrong). The runs and their known blockers:
   * spln_db (Load_Entry 0x488870, SplineEntryClass::Unpack / Pack / constructors 0x489830 / 0x489660 / 0x489050 /
     0x489480, Load_Chunks 0x488500, ~HashListClass 0x489C70, Load_Hermite 0x488DC0: about 4,000 bytes) and rs_list's
     RefCountClass pair 0x45CC10 / 0x45CC30: the late GenericNode / GenericList / RefCountClass inlines, a /YX creator lag
     (`pchorder.py`, `lagmodel.py`, whose `reorder` prints a per-move report; workflow.md §3.1.2). spln_db needs inline mass
     ahead of listnode.h / refcount.h and no header they use gives it; rs_list's pair is 0x110 early, with about 20 pads
     between ini.h and assetmgr.h (lead: the client's `__FILE__` / include-route evidence for a heavy first include).
   * avatar_desc (KVArrayAccessorClass Get / Set / Clone 0x4C32D0 / 0x4C34D0 / 0x4C37E0, substr 0x4C39B0, about 1,500
     bytes, and its three literals 0xB7441C-0xB74488 reversed): the emission rule is measured (a plain class keeps npos but
     emits in definition order, a template folds npos and loses 0x4C32D0 / 0x4C34D0); the client's Get before Set needs a
     mechanism.
   * sclient (vector<AvatarDescriptionClass *>::insert 0x756D60 and hashtable<pair<unsigned, AvatarClass *>>::
     initialize_buckets 0x7569D0, about 1,070 bytes: each order-correct form of the insert grows 0x7511A0 by 2 bytes
     through the inline budget); enbassetmgr (Recolor_Vertices 0x48C590, Remove_Plt_Meshes 0x48E620, StringClass::operator=
     0x48C500 / 0x48CA70 behind their first users: the lag kind, wwstring.h's text; about 1,450 bytes); the cord files'
     completion order (LinkedList<CordMessage>::remove 0x856500, ArrayList<unsigned long>::remove 0x8561D0 and
     ObjectPoolClass<CordChannel> 0x8563E0, about 1,000); PxList::Insert 0x44BFC0 (px, 525: a /YX creator lag, px is /YX in
     the client); _Tree<TCPListenerClass *>::insert 0x82B1E0 (511) and Key_Exchange's `_Inc` 0x82B590 (`++it` fixes the
     order, costs 0x829180); vector<string>::resize 0x8188F0 (skillnam, 431); basic_string::replace 0x4FDBE0 and
     hash_map::operator[] 0x4FD980 (symbol_substitution, about 700); ChatWindowClass::Free_Fonts 0x67F680 and
     InventoryRenderClass's constructor 0x68BF10 (behind the NOT EXACT Resize_Fonts / Update_Render); the five
     DataBinderClass<ClientObjectClass const *>::Get_Value_Map copies 0x7A1050 - 0x7A1B50 and their hashtable erase copies
     (about 1,400; behind Bind's D302 device); SteeringClass::Pursue / Arrive 0x4479F0 / 0x447B30 and WWMath::Inv_Sqrt
     0x447C40 (unknown_445740: the client has it behind Arrive; crc.h or wwfile.h ahead of it give the order but neither is
     in the unit's include set); KeyQueueClass::Add 0x42EEC0 and input.obj's KernelEventClass constructor 0x42ED50 (D185
     two-layer device).
   * Smaller known cases: auxdata 0x4A4780 and skillnam 0x818B70 (class completion order, no header evidence);
     unknown_431e30 0x4334D0 (its __stl_next_prime one function early; reuses no .pch); timer_manager 0x4A0F90 (its own
     object fixes the order; the matcher credits it only inside timer_manager's exact range); encode 0x4AA140 (`??_G` one
     wave late); 0x4C8870 ~ExprMathEvalClass<float> (the unwind funclet 0xAA70C0 references it early); scriptedmovie's
     Objects.size() 0x80AA50 (out of order at the cost of its D302 device, lines 1455-1457); w32mouse's ~MouseHandlerClass
     (KernelTaskClass's in-class virtuals' .pch weight); winmsg, inpkeys (0x42BD38, 1,519), unknown_79d250 (a member
     template case), fp_ita, input and enbassetmgr's mid-file /YX pattern; bridge_int's 50.0f 0xAEEA40 (each form loses
     Do_Frame 0x53BD40); the thunks ours has and the client lacks (each needs a not-exact body: Create_NEW<MeshClass> in
     LandClass::Build_Decorations, ??1CharacterViewSoundClass, delete_node of hashtable<pair<unsigned int, AvatarClass*>>
     in SpaceClientClass::Unknown_745750); gd_screen.cpp (ScreenGadget, 0xAFAB64 before its prime list) could be
     gd_scut_proxy.cpp's head.
   * The library region: the adjustor-thunk orders (boxrobj 96 bytes, bmp2d, two HAnim): all three groups are ours rotated
     by exactly one place.
   * Order fixes move few bytes while a stage-1 stand-in changes: any ui_registration.cpp / fp_tt.cpp change needs stage
     1's stand-in regenerated and its pad re-derived (workflow.md §3.0, `stage1data.py code --pad`); the FpTTClass::
     Unknown_08 pad is provisional (binary.md §5.15): remove it when stage 1 no longer needs it.

D. **Bodies that differ (lane C's rest).**
   * The 27 NOT EXACT entries (not-exact.md) and the 12 pad-held pairs (docs/data/pad-held.json, not exact without a pad,
     D279: co 0x6FB1E0 0x7014B0 0x7045F0, nav_list_builder 0x7B7EF0, sclient 0x74D990, shiputils 0x812390, ...; co's three:
     the four DeltaItemArrayClass constructors want 35..37 extra keys, 0x6FB1E0 wants 8..34 of them after aux_manu.h:122,
     so two key counts; next: the client's evidence of the two counts, `keyshift.py` positional inserts test a candidate in
     a minute; refused: removing Unknown_Hex_String, a shared FastAllocator sum, cpacket's Set_Colorization setter in co.h).
     A count that fits mod 64 is no evidence.
   * Parked, with their leads (attempts.py show ADDR): 0x50B360 MainViewClass's constructor (62 forms; a Get_Client
     accessor only if r1 solves); 0x59FE30 InventoryInterface::Unknown_98 (masked 17, 312 code bytes; 0x5BCE50's lever,
     one store per arm after the leaves, untried); 0x6A5730 (masked 1); 0x42F3A0 (0.86) and 0x43C780 (0.96); 0x6F0D40
     SpiralSeekEffectClass::Unknown_1C (raw 150 code bytes: operator[] member stores, Transform_Vector, a named `float l`
     copy); 0x9E3BD0 JPEGWriterClass::Encode_Component (masked 2, raw 13 at the client's 752-byte slot); 0x918B20 (0.96)
     and 0x9182C0; 0x7E70A0 EmoteDataClass::Get_Emote_Transform (frame 0x68 against 0x64); ENBSceneClass::Cast_Box
     0x75FB00 (28: site 2 x first, site 1 z first); 0x84BE60 String_To_Value (163 code bytes; 13 rows, an extra
     loop-invariant web clears three).
   * Masked exact, raw different (stack slots, frame, register choice the masked figure hides): LandClass::Render
     0x474B30 (about 900 bytes: 7 dead `Projectors.size()` reads still needed, D302; leads: the cell -816 the client shares
     between the sea pass counter and the rings' column counter, r14, r18), and in the libraries CollisionMath::Collide
     0x8C9BD0 (1,220) / Intersection_Test 0x8CBD30, ShaderClass::Apply 0x93B510 (694), PointGroupClass::Render /
     Update_Arrays, UnknownDistortionClass::Unknown_Render_Distortion 0x9961E0, DazzleRenderObjClass::Render_Dazzle,
     DX8Wrapper::Apply_Render_State_Changes, CPUDetectClass::Init_Processor_Log, Dump_Exception_Info,
     MatrixMapperClass::Apply: first split each one's residue into address operands and code (`--tsv`'s
     address_operand_bytes column: most of the ww3d2 mappers' 123 bytes are `.bss` operands, lane B), then work the code.
   * Inline-budget rows parked (attempts.csv): 0x6330E0 in 0x6425D0, 0x5136A0 in 0x512400, 0x82A990 in Key_Exchange
     0x829180, 0x577EE0 in Setup_List_Slider 0x576360, 0x576A80 in 0x576AC0; the study of VC6's /Ob2 budget (workflow.md
     §3.1.1's model) is the shared lead; which bool-return form gives a bare `setcc al` without the `xor`.

E. **Data, imports, relocations (lane D).**
   * `.rdata` (3,180 outside thunk references): `_LetterboxBarHeight` 0xBE8B90 (`.rdata` in ours, `.data` in the client:
     unknown_screenfade); the unplaced symbols (`datacmp.py --objs build/app/obj --list-unplaced`); the unwind maps that
     differ (`unwind.py audit --named --by-lib`: 0x5F0F10 in ui_registration.obj and 0x540E90 in intrface.obj: an
     eliminated temp slot).
   * `.data` (241): a CRT difference of 8 bytes in the library `.data` (IM3).
   * `.reloc` (1,588) follows `.text`; the CRT / STL tail is now 345 bytes of non-thunk residue: which library members
     they are.

F. **Behaviour and the harness** (no bytes; keeps the rebuilt client correct).
   * The e2e harness: (b) the gadget
     lookup (C7): `rdrag gadget` still takes the table point; drop ui_charcreate's three no-op class clicks (privateer /
     scout / seeker have no button in the client) at the next capture; (e) ui_avatar_dialog needs
     packet 0x90 (Net-7 answers 0x8D with a talk tree; no recording holds it); ui_pterm is never built (0x5DDCA0 has no
     caller); (g) UI-02 (ui_account): code_back's draw log differs from retail's (test-plan.md §7).
     play1, play1_windows and world_entry vary run to run: run the default set three times at one head before calling a
     difference a landing's effect. Check live whether ours stalls over 5 s at a starbase where retail does not (the
     question `_play7`, retired by D324, carried).
   * The deterministic test bed (EnB-TestBench `det/lockstep`, test-plan section 11 and its status): review and land
     it; then the 1-frame jitter (a UI sound one frame late in one of two retail runs; ts_account's slot-click split),
     play1's flight under the virtual clock (its warp target is never reached), masks by message field for the client's
     own garbage bytes, the store captured again under `--det`, the live scenarios moved to the test server. Until then
     the older battery notes stand: X's play1 `expect-ink`, O's sb_jobs_accept and sb_manufacture_make, sp_dock /
     sp_land's draw counts.
   * #703: LOGIN byte 128 is a stale stack copy of udpconn's message buffer pointer (client 0xBE96B8, the exact image
     0xBE9688 at 7cfb93ba6), and `Vector3Randomizer::Randomizer` sits at 0xC40840 against 0xC40B10: the `.bss` layout
     (item B), not an uninitialised field. The one client-exact difference left on the test bed's default set.
   * B-43 (wwlib JPEGWriterClass::Write 0x9E3870 used `_TheWritingFileFactory`; the client's is `_TheFileFactory` 0xBC77DC):
     fixed 2026-12-16, not exercised; it lives in EnB-TestBench test-plan section 5.
   * B-01 (test-plan.md), the camctrl_pland fix, never exercised: Net-7 changed locally to send CAMERA_CONTROL 1 at a
     landing's arrival (`landing_camera=1` in Net7Config.cfg, off by default; build Net7\bin_local_b01, sources backed up
     as `*.orig-20261214`; swap with `.work/b01/swap_server.py in|out|status`); run `sp_land_cam7` on R, X and O.
     First run (2026-12-15): R, X and O all FAIL alike at line 44: the arrival's 0x0092 carries 0, not 1, so
     `m_LandingArrival` (set in PlayerConnection.cpp's land hand-off, about line 3686) is not set on the path the
     scenario takes: find the path Net-7 takes at that landing and set the flag there.
     B-02 is not reachable in normal play (test-plan.md).
   * Character creation: errors 9 (NameWithNumbers, Net-7 never checks characters) and 13 (NameRestricted: a
     `forbidden_names` row through `ui_charname`'s `db-sql` header would bring it) are not driven; the new scenarios
     (`ui_charname`, `ui_charcreator`, `ui_chardecal_swatch` / `_secret`) have no stored retail runs yet.
   * UI-02's code_back: the narrator's head look (0x7854B0, GlobalRandom up to +-10 degrees) turns -10 degrees in all 5
     retail / exact-image runs and 0 / 0 / -6 on the one client build, every function on the path byte-exact: the one
     client build draws GlobalRandom in another order (unproven); have the proxy read the seed 0xBDBB84 and the
     narrator's +0x250..+0x270 at each shot, ours against the exact image.
   * antprox (AntaresProxy-Rust): its build table labels 249f8524 "the last EA client" (it is EA's 82663b2f plus Net-7's
     URL edits: correct the label, add 82663b2f if EA's exe should be recognised). Replay-side work is dropped (D324).
   * Server-side aux data (D308): a send side for the factory's roots (wt/IN-server; it moves co's keys by 48 at
     auxdata.h, so it is decided on the final tree).

G. **Source faithfulness without image bytes** (at each file's next edit; none blocks completion).
   * Dead-code budget devices (D302): scan and measure the register at every handoff (`budgetdev.py measure`; a removal
     needs a full verify, not trybatch alone). The per-file leads for the devices left are in the register and
     attempts.csv; every function they hold is exact: starmap_pip 0x7C2850 / 0x7C2760 / 0x7C30E0, ui_group 0x597E40,
     delta_item_array 0x596770 / 0x598920, ui_manu 0x5B3850 / 0x5B1ED0 / 0x5B2BD0, ui_buff 0x561030, cpacket 0x734130, the
     sclient / co `auto_inline(off)` pragmas, ui_starbase 0x6390A0, projscen 0x495990, ui_registration's Group_Status layer
     and its `auto_inline(off)` on 0x5F8EA0 / 0x5F2950.
   * File names: the packet files pkregistrationresult, pkreferralpointsavailable, pknotelist, pksetclienttype and
     pkloungenpc (their window only; no stem of the class fits, and a name with no evidence beyond the window is not
     taken); do not rename by class (D289): ui_groupfind, ui_attrb_skill_panel, ui_petition_avatar_pip, gd_dynamicelement,
     backint, gd_gauge, ui_inv.
   * Field and local names: fontsys.cpp's provisional file-scope structs for +0x2B4 and +0x430 (the real sub-objects wait
     for the object's layout).
   * Small fixes: fp_tt.cpp:530 (a stage-1 stand-in's text: needs a stage-1 branch); stl_hashtable.h's `_M_destroy_val`
     stays a marked layer.

H. **Tools that serve A-E or the landings** (candidates for GitHub issues).
   * dsp.py's exact workspace lacks the wwmath repeat on the link line (build.py has it); the IDE projects list
     app\client and app\packets first since the include-order change: not regenerated or tested.
   * Landing: wt.py's record commit takes the target's newest Co-Authored-By (D71: require `--trailer`, or take the
     branch's); bring-over accepting named D119 ambiguous addresses and D66 moves; the budget gate reads the target's
     EVIDENCE table (a branch carrying its own row needs `--skip-budget`); `rebase` of a worktree whose parent dropped a
     commit before landing is refused for good; the link check is skipped on library-only branches although ww3d2 /
     wwshade changes reach the client link; notexact.py: cross-check the NOT EXACT markers against the ledger.
   * Health: `vc6.py`'s `current_host()` raises IndexError on an empty host list (say "lease a VM"); a bring-over verify
     reporting 0 client functions fails loudly; `ledger.py describe` strips a leading `headers/`; udpreplay.py /
     flagsweep.py `build` take `--pool` as build.py and clienttest.py do; clienttest.py refuses `#define` renames that match
     nothing; pool.py `release VM --agent X` frees every lease of X; `lease` takes about 37 s per VM to start one;
     agy_report.py (`.work/coord/`) writes UTF-8; a per-job TMP for parallel cl on the host (the C1001 guess), only with an
     object-equality check.
   * Crediting and audits: the tied identical COMDATs no client evidence places yet; behaudit / relocaudit should compare strings against EA's image (IMAGE_CLIENT) or filter RETAIL_DIFFERENCES; relocaudit's check inside verify; a
     short function alone in its own object between two exact ranges (timer_manager 0x4A0F90); D240's match audit
     (docs/data/match-audit.md is of 2026-11-19: `matchaudit.py workaround`, `budget`, `history`, `table`, its pad class
     reading pad-held.json); builder accuracy (clientimage's `crt_registered_starts` misses atexit registrations through
     incremental thunks; appfile's size of 0x76E9D0 includes a static initialiser; `// @0xADDR` markers on template
     functions; claims.py counting attempts' `exact` rows as done); declcensus.py (`[all 1 neutral]` read as a parameter;
     a rule for a function template whose parameter is in neither its parameters nor its result); castcheck.py into
     tools/re with typedef resolution; behaudit_known.tsv's open rows (0x53EB00's `rel` rows, the 16 `data` rows);
     bytematch-ww3d2.json's stale Z / R duplicates (filter in matchreport.py).
   * The inline budget: `.work/run-2026-12-04/OH2/calls.py` into tools/re; a scan for members whose only out-of-line
     callers sit after a function's inliner stop point; a scan for hand-spelled bodies of small client functions in
     device-held functions; accessorsites.py ranking `[Peek]` sites last; lab.py's saved-register column; budgetdev.py's
     eaxscan ranking (callee-saved registers read again after the call, self-overwriting loads), an 'accessor, real code'
     row kind, its measure cache leaking unrelated rows, and trybatch's "free" in ui_registration; tools/re RegisterTest's
     two failing tests (their fixture lacks symbols.json); a disassembler for our linked exe; `.work/a12/emu.py` into
     tools/re as `emucmp.py` (behaviour check by execution for NOT EXACT functions).
   * Name lead: `bssorder.py` (VC6's `.bss` name order as an oracle) reproduces the order of 58 of 76 Westwood library
     objects (135 of 135 on its audit set); the 18 it misses are the lead for a closed form of the order (a match on an
     object of 9+ variables is name evidence, on 3-4 only a tiebreak).
   * `run_branch.py claim` refuses a range whose functions are all exact and library functions (a contributor cannot
     claim one): device removals and library work need a claim form.
   * Harness: e2e.py warns when the client has no movie library; the CLIENT_CHAT_REQUEST-after-SERVER_HANDOFF race left
     out of the compare; baseline leave-one-out for shots; the local Net-7 server seeds one Explore job for
     sb_jobs_accept; IN-01: a keyboard-faithful hold as a new opt-in step.

I. **Reminders:** D7 (D224: byte-exact stays the goal; check in again if it becomes too costly).
