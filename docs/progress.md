# Progress, decisions and open questions

Newest first within each section. Dates are when the entry was written.

## 1. Log

### 2026-11-29 (15:00 PST, day; interactive session on a Mac, branch names/2026-11-28): two models vote blind on every name below 5, the thunk order tests each function proposal; the name tag gets kinds and per-parameter scores

- **The census** (`tools/re/namevote.py`; scratch in `.work/namevote/`, nothing in docs/data): one request per app/ source file with its header and callers' excerpts, names below 5 hidden (score-1 names asked, score 2-3 names behind placeholders, 218 known names masked as a recall probe). Voters: the local qwen3.8-27b (two seeds, 3,128 requests, 14.5 h on 8 slots) and Sonnet 5.5 through the Batch API (two samples of the testable files, one of the rest; $64.80 of the $70 the user approved, plus $2.68 of pilots). 9 files exceed the local context and have Sonnet's votes only.
- **Hash:** every proposal for a function with one unknown in its decorated name was tested against the thunk order: 265 slots hit (217 placeholders named, 48 builder names corrected; 118 proposed by both models), the salted null expecting 17 false among the 291 hit rows. Abbreviation and case variants of the votes (`thunknames/abbrev.py`) stay at chance (84 hits against 74.7 expected): dropped.
- **Agreement:** on the 218 masked names cross-model agreement is exact about 80% of the time (86% with near matches), same-model about 68%; each voter alone gives 128-134 back. But of the agreed names for functions the hash could test, 1,757 miss against 118-204 that hit: read agreement as a description two models converged on, not as the client's name (a miss may also be our signature). Builders' names: all four samples give the builder's name back for 1,536 of 3,447, all agree on another for 433.
- **The scale and the tag** (the user, 2026-11-29; conventions.md §1; the one decision row is still to be written, with the big-bang PR): 5 the client names it, 4 unused, 3 two models agree, 2 one namer's description, 1 does not describe (placeholders, filler names, untagged declarations); only app/ is scored. Tag: `// NAME <score> <kind> [<qualifier>] [[<name> <score> [<kind>], ...]] [; was <old>] [: text]`, a function's parameters scored in the bracket list, the old form still read. Tools: `tools/re/nametag.py` (one parser, tests), `names.py` (app/ only, one row per name, every tag of a line: 368 names had been hidden behind a line's first tag; score 5 by kind), `declcensus.py` (per-parameter scores, definitions inherit, `--untagged`), `progress.py` wording, `classrename.py` writes the new form.
- **The builders' naming pass** (`.claude/skills/naming/SKILL.md`, builders.md's Names paragraph and report item 8): before reporting, a builder names the score 1-2 declarations of what its item rebuilt from the code, tests each function name with `thunknames/tryname.py` (on order / HIT / miss / not testable), may leave a placeholder at `1 neutral` with its reason, never writes 3, proposes shared-header renames to the coordinator, and tags every declaration on its changed lines. The lander refuses a branch for which `declcensus.py --changed BASE` lists an untagged declaration (lander.md step 2a; a branch the coordinator says predates the pass is exempt). Not yet run by a builder.
- **Not applied:** no source name changed. The apply lists (`namevote.py export`: hits.tsv 265, agree.tsv 10,127 rows, agree-same-model.tsv 6,273) and the coordinator brief are in `.work/namevote/` on the Mac and on the workstation (`EnB\.work\namevote\apply\`, `coordinator-brief.md`; one use, not tracked).
- **Verified vs not:** test_nametag.py, test_progress.py and classrename's self-test pass; names-review.md and the census regenerate (78,881 declarations in app/: 1,540 at 5, 2,463 old-form 3, 7,242 at 2, 24,730 at 1, 42,869 untagged). Not run: progress.py's card (no bytematch data on the Mac), any VC6 build (no source changed). The old-form 3s (2,270 names) and 4s (33) are 2s on the new scale and are not yet re-tagged: names-review.md's "old form" column counts them, the big bang takes them to 0. tryname.py checked on one known hit and miss; the same 1 failure / 28 errors (tools/re) and 1 / 9 (tools) of test discovery fail on master. PR #379: `checks` and `vc6-verify` passed.
- **Traps:** the Batch API's structured outputs take at most 16 nullable fields per schema, refuse a keyed schema above about 16 names, and compile each distinct schema at 50 a minute per organisation (one shared schema per batch); Sonnet counts 1.5-1.75 tokens per token of the local model's count; the local server's slots are 40,960 tokens each (9 files do not fit); a builder's `// NAME 1 [robj]` on a readable parameter is a tag, not a names.py artefact (the subagent's first diagnosis was wrong).
- **Open for the user:** (1) the one decision row for the scale (the brief has the coordinator draft it in the big-bang PR; recommended); (2) when the lander's naming check starts for worktrees already open (recommended: exempt them, enforce for builders briefed after #379 merges); (3) the weekly second vote's day and who promotes its agreements to 3.
- **Next:** merge PR #379, then an Opus coordinator on the workstation: `Read CLAUDE.md, the newest progress.md entry and .work/namevote/coordinator-brief.md, then run the big bang it describes.`

### 2026-11-29 (07:30 PST, night; unattended coordinator run on run/2026-11-28-night, PR #368): stuck, partial and LIMIT functions retried with the day's and the night's levers, about 60 Opus builder items in twelve hours: 53 functions made exact by builders (+9 shared companions), one behaviour fix, explain.py's masked-0 classes corrected; +62 pairs over the run's baseline a92058cc2, 0 lost outright

- **Session** Opus coordinator, unattended (the user, 22:00: "continue work on non-exact items through the night, prepared to handoff at 10:00am tomorrow morning. No usage limit tonight, but also no fable or opus max"). Plan log `.work/run-2026-11-28-night/plan.md`; common brief `.work/run-2026-11-28-night/brief.md` (the night's levers 1-11 grew in it as reports came in). Waves: N1-N7 (Opus high: the D271 second round on functions cut on 2026-11-28), W2-W9 (Opus medium: partials not tried that day, then LIMIT functions retried with a cited lever from two Sonnet triages, T1 / T2, and from fresh residue measurements, R1 / R2), sweeps X1 / X2 / C1, a last Opus-high round R10a-e on the night's cuts and W11a-d on large LIMIT functions not yet tried. Landers L1-L11 (Sonnet), checker, two doc-filer passes. Weekly meter 30 % -> 43 %.
- **Made exact (53, with 9 shared companions):** 0x479D00 Create_Decorations (push_back via the implicit conversion, insert(end(), 1, x) where the client calls insert(P, n, x)); 0x6B88F0 Bar3D::Render (a by-value Lerp); 0x6AAD10 / 0x60D8D0 (a block-scoped self / sort local swaps a register pair); 0x75DEE0 (a float initialised at its declaration: VC6 loads the later-defined x87 operand first); 0x624E50 / 0x61B170 (Matrix3D Set_X / Set_Y_Translation); 0x5EB2F0 / 0x734130 (identity layers); 0x80C640 (an identity matrix post-translated inline: the client's fld 0.0); 0x717430 (an unreachable dead find taking a pointer local's address); 0x75AB50 + 0x75B4B0, 0x6FEAC0, 0x708CF0 (pragma state of a ??_F closure, a chained constant store, !bool(a && b)); 0x8020B0, 0x52F010, 0x819FB0 (a pair ctor from named halves, dead reads with a clear() layer); 0x671CB0 (the client's insert(P, 1, &x) is push_back); 0x574710 (a slot reference in an earlier loop); 0x60E6A0 (a value-returning layer around a by-value argument); 0x49A430 / 0x6B6900 (one-line layers breaking an earliest-site tie); 0x4EDBE0 (a float local for atof); 0x4B8A20 / 0x4FD3B0 (layers around nested calls, dead reads after the final return); 0x7B75E0 (returns inside an inlined helper keep their blocks); 0x709A40, 0x6FD310, 0x5A0740 (co.cpp's find helpers, a tail-merged return); 0x732880, 0x5BDC20, 0x510D40, 0x65E250 (C1: frame and jump forms of four functions explain.py had called identical); 0x8C0F90 / 0x4A17B0 / 0x7EC7C0 (a const & specialisation; test Next() and break, then read it); 0x797770 / 0x44C900 (an int argument local; a dead reads x dead sums grid); 0x718830 / 0x7A72C0 (dead self-assignments; a double copy kept twice on the FPU); 0x573E80 + 0x5741A0 (the class's own Peek_Mesh_Object()); 0x42FAC0 (the list head in its own local); 0x596770; 0x7102B0 + 0x710530 (an inlined one-line setter keeps the fst ahead of a byte store); 0x7140E0 (a slot reference + a negate layer); 0x8012C0, 0x744560, 0x74BFB0 (a pointer local for folded offsets; dead-read cliffs past ten reads); 0x50ABC0 (the Shift arm's own tail copy).
- **Behaviour fix:** 0x710530 (extrap.cpp): the DesiredZ 3 pi clamp is `if (fabs(U54) > 3pi) U54 = (U50 < 0) ? -fabs(U54) : fabs(U54);`; ours had `&& U50 < 0` and left U54 unclamped when U50 >= 0 (the client's branch target). Every literal / field-offset residue audited (W7a, W7b, W6f, W11d: 15 functions) was codegen, not behaviour.
- **Cut, not exact (source forms landed):** 0x7E70A0 210 -> 3 (masked 0 in a stash, frame 0x64 vs 0x68), 0x80D5E0 31 -> 26, 0x449EA0 185 -> 173, 0x7C0440 12 -> 2, 0x463F00 17 -> 12, 0x464290 31 -> 17, 0x4647C0 73 -> 66, 0x710A20 9 -> 5, 0x7B99C0 3 -> 1, 0x6DFA50 15 -> 0 masked (frame only), 0x793CE0 23 -> 19. Parked after their round: about 90 functions with attempts rows and stashes (progress.md §4 "Parked leftovers").
- **Calls** (D246, in the plan log): budget devices land only where they make a function (or a companion) exact (N3, W4c, W5d, W6g, W9c, R10b cuts stashed, not landed); dead self-assignments, a 104 x 31 dead-read / dead-sum grid and a component initialiser accepted as devices or source forms where exact; the ShipID local in 0x5A0740 on the same file's evidence (0x59FE30); explain.py's residue_raw (C1) accepted as a measurement fix; N1 parked handlePacket 0x851AE0 at 13 (a TU-level tie-break; no Opus max / Fable tonight); W8c's Fable proposal for 0x46B3C0 left for a later run (the user's limit). D66: 0x740AE0 moved to sclient; shared holders dropped by ui_radio_join (0x42D050), bar2d (0x67FC20), ui_scan (0x474080 -> 0x47D2E0 swap): for /accept-d66.
- **Pacing:** the importer lock, not usage, set the landing rate (landers waited up to 90 minutes behind builders' verifies); seven to eight builders at a time on the 7-VM pool; launches stopped at 05:30 (W11), all landed by 06:30.
- **Pads (D279):** the handoff sweep in a worktree (Sonnet, --lockfree): aux pad 6 -> 2 (4 / 5 watched constructors at 1..4; 0x7014B0 exact at none), send pad 33 -> 36 (window 0, 3..4, 31..41, 56..63), 82cfe0a81: co 0x701D70 / 0x702240 / 0x7045F0 exact again (pad-held since W2e / W4c), 0 lost; no pad-held pair left. sendpad.py again restored co.cpp's old pad block (auxpad.py set 2 rerun before the verify).
- **Verified vs not:** every landing's batch verify, pairs_cmp and link check (L1-L11, 0 lost outright, no flake retry); harness check at 92510308e (clienttest 102 / 102, trace equal; udpreplay alex3 7 of 8, the baseline; handshake 54 / 54) and at the handoff head 4659127a9 (all libraries build; clienttest 102 / 102, trace equal; udpreplay alex3 7 of 8, handshake 54 / 54; linkgate whole); D286's figure at the handoff head: one client build 118,441 of 8,641,881 masked (1.37 %, -937 B on the evening's 2a3424ad0), exact build 1,291,869 (14.95 %, -12,377 B). IM1 (Opus medium, three exact builds): -12,171 of that is master's #357 in the night's base (the ship-preview ctor 0x620E40 grew the incremental thunk table one 16-byte step and broke unknown_445740.obj's chance displacement-0 run), the night's own commits -263: layout drift, not lost fidelity (a shift-independent figure queued in §4 Tools). #357 also placed 0x620E40 above 0x620D20: FX1 put them in retail's address order (exact build +102 B, 0 pairs lost)..
- **Next:** the stashed near misses (0x7E70A0's frame, 0x50B360 4, 0x485440 9, 0x7BCA70 21, 0x6D60C0 32); the Fable / agy rung for the register-only parks when the user allows it; the explain.py field-offset / literal re-classing (§4 Tools).

### 2026-11-28 (20:45 PST, evening; coordinator session on run/2026-11-28, PR #355, third part): stuck and partial functions not tried today, 15 Opus builders in three hours: 25 functions made exact by builders (+3 shared companions), about 12 cut; +28 pairs over the day part's head, 0 lost outright

- **Session** Opus coordinator (the user, 17:40: "continue work on non-exact functions for another 3 hours"). PR #355 back to draft. Triage again over parked_bytes.py's top 400 (non-LIMIT, not tried today: 102 candidates, `.work/log/cand_files.log`); brief `.work/run-2026-11-28/brief_eve.md` (the day's levers in it). Builders E1-E15 (Opus 5.5 medium, E14 high; E8 on E3, E9 on E6, E15 on E1 stacked); landers L5-L7 (Sonnet). Weekly meter 26 % -> 30 %.
- **Made exact:** sclient 0x750800 / 0x7429B0 / 0x750C20 (the avatar id through the class's own Get_Avatar_ID(); 0x750800 also a ChatPanel local and one dead timedlist.size()); cordcon 0x84E260 CordChannel::Copy (a Message_Count size() layer + one dead size()) and 0x850FD0 CordCon::read (wlib's getPointer, two dead BytesRead_ sums, i before removed); the four InvDataPeekClass string getters 0x68A090 / 0x68A270 / 0x68A450 / 0x68A8C0 (a dead std::allocator<char>().max_size() in the FAIL_IF block flips the inlined _Eos store's SIB order); 0x4EFCD0 _Sort<LookupSampleStruct> (an empty default ctor: the struct is non-POD, _Median returns through memory); 0x4EA2B0 ~INIManager with 0x4EAB60 / 0x4EAC00 / 0x4EB4C0 (Get_INI's static as RefCountPtr<INIManager>, from the two operator= instances; Get_INI 53 -> 14); 0x616220 ShardInterface (a named robj local in 0x617660) and 0x659BF0 size() (a one-line Verb_Count layer: 0x658C90 25 -> 41, provisional); 0x6F5F60 co (the valid test as one ternary inside the compare); 0x5B3640 / 0x5B4B10 ui_manu (two dead root-NULL finds; Unknown_5B3580(true) twice; block-scoped names, five dead Children.size()); 0x436A60 BridgeSoundManagerClass ctor (declaration order), 0x431AA0 Win32MouseHandlerClass::Update (one if (moved) call), 0x430CA0 Win32KeyboardHandlerClass::Unknown_0C (a ternary per modifier, control in the parameter's own slot); 0x7A52F0 GalaxyMapClient (a NULL data local assigned in new's argument); 0x4AB7D0 ChangeSentVisitorClass::Visit (the inline helper written out); 0x4990C0 String_To_Value (Set reads back the members it stored); 0x4A7630 KVPairTemplateClass<MoneyClass>::Get_Value_String (a specialisation with a const reference); 0x5C66D0 MissionInterface (a DeltaMission *const & slot reference); 0x6C2A10 Split_Four (a file-static Split_Text layer).
- **Cut, not exact:** 0x74BFB0 47 -> 7, 0x7B54E0 36 -> 5, 0x6732F0 12 -> 2, 0x54A200 14 -> 5, 0x7B99C0 16 -> 3, 0x6B88F0 6 -> 4, 0x6BC120 75 -> 34, 0x4E9E00 53 -> 14, 0x5B1230 frame the client's. Parked with attempts rows (no cut): 0x79E300 co_data Get (9: 95 forms, every local form canonicalises to the same esi / edi swap; the 57 instances keep waiting), 0x6A5730, 0x68C6B0, Handle_Command 0x74ABC0 (any Get_Avatar_ID() costs 26 rows), and about 35 more in the plan log.
- **Calls** (D246): budget devices land only where they make a function (or a companion) exact: 0x733440's assign form, 0x6D60C0's layer + dead reads (E10 reverted it) and 0x5FA0B0-style register levers stay out; the Verb_Count layer kept provisionally (the client's own out-of-line size() exact, 0x658C90 still partial); the inline Cast<DeltaTemplateClass<int>> specialisation that makes 0x74BFB0 exact not taken (sclient.obj's copy of 0x531590 would carry the wrong __FILE__ / line); 0x430CA0's parameter reuse on the client's slot evidence; E4's 8 dead reads in Get_INI kept (they hold two exact operator= copies).
- **Pacing:** the pool and the importer lock again: L5 waited about 50 minutes in the queue behind builders' verifies; launches stopped at 19:05 to leave the lock to the landings. Usage 26 -> 30 % in three hours with 7-9 Opus builders.
- **Verified vs not:** every landing's batch verify, pairs_cmp and link check: L5 +4, L6 +23, L7 +1, 0 lost outright; the harness check at 2a3424ad0 (clienttest 102 / 102, trace equal; udpreplay alex3 7 of 8, the baseline; handshake 54 / 54); D286's figure at 2a3424ad0: one client build 119,378 of 8,641,881 masked (1.38 %, +376 bytes on the afternoon's), exact build 1,304,246 (15.09 %, +4,722). The run in all: +45 pairs over the baseline 15e534e2e, 0 lost outright.
- **Next:** handlePacket's last 12; the 0x5B1230 / 0x5B16C0 trade with 0x5B3640's dead finds (needs a 0x5B3640 form other than dead finds); 0x79E300 (a function-wide register lever); a header-wide budget probe for 0x699150's sgistl hash_map constructor.

### 2026-11-28 (18:15 PST, day; coordinator session on run/2026-11-28, PR #355, second part): stuck and partial functions by the D271 ladder (Opus medium, then Opus high where a round cut), 18 builders in four hours: 15 functions made exact by builders (+2 shared companions), about 15 cut; +17 pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, interactive start then unattended (the user, 14:15: "re-open PR355 and continue work on non-exact code for the next 4 hours; no limit on usage, but no Fable or Opus max; work in parallel as much as possible; spend 100 % by Tuesday's reset"). PR #355 back to draft. Plan log `.work/run-2026-11-28/plan.md` (Day run 2); common brief `.work/run-2026-11-28/brief_day.md`; triage `.work/coord/triage_parked.py` over parked_bytes.py's top 250 (61 of the top 90 at LIMIT). Builders D1-D18 (Opus 5.5: 12 at medium, 6 at high, of which 4 stacked on a branch whose round cut: D12 on D8, D13 on D1, D15 on D2, D16 on D5); landers L1-L4 (Sonnet). Weekly meter 22 % -> 26 %.
- **Made exact (15 + 2 shared):** 0x6309F0 SlotDataShortcutInterface::Update (three dead Slots.size() before the inner scope's destructors, D272); 0x47C6A0 Land_Antml_Decoration_Mesh (each triangle index in its own unsigned short before its max); 0x7E9560 NebulaClass::Unknown_08 (one return after an if / else fog tail); 0x4A9C30 RecordTableClass::Add (DeltaContainer::Get_Size() on the first count, parent before bit, Get_Bits' result zeroed first) with 0x4A58C0; 0x5615C0 ui_buff (continue on an empty source with three dead Children.size(), named element / removal_time locals: frame 0x74); 0x512400 MainViewClass (four block-scoped AuxDataName slots, an inline layer over Unknown_Find_Field); 0x4FE890 TimeStringFormatClass::Format (named string first, then the copy); 0x7698E0 LoginTaskClass (Minor before Major into locals); 0x81AEB0 UIGuildClass (a dead max_size() before the clear); 0x7DC0B0 SubsRequestClass(const std::string&) (non-inline at the client's position after 0x7DBDA0; 5 dead Query.size() in the destructor, one dead max_size() keeps 0x7D9790); 0x792750 camctrl_dock (an id local, a plain Flags & 1, two file-static setters at +0x14 / +0x18: a provisional device, budgetdev lists it); 0x50DB20 / 0x50E090 / 0x50E6E0 Render_Gas_Giant / Space / Planet_Mode (Get_Client() reads, 0x50CCF0's far copy through a float local, then a named reciprocal times OrbitalManager::Get_Unknown50(): orbitalmanager.h:36 swaps the unused Get_Unknown54 on its line); 0x688B90 InvDataClass::Unknown_20 (slot / index typed as the vectors' unsigned long, (int) compare, Unknown160 through a reference) with 0x4A0880.
- **Cut, not exact:** 0x851AE0 CordCon::handlePacket 151 -> 12 (D1 + D13); 0x8514D0 examinePacket 20 -> 13 (parked); 0x6CA0C0 FontSys effect 43 -> 29; 0x449EA0 FpTT 195 -> 185; 0x5BCE50 ui_mfd 77 -> 76 (regs 48 -> 24); 0x80CE10 ShipPIP 6 -> 2; 0x6AAD10 textgadg 67 -> 2; 0x710530 extrap 10 -> 3; 0x592C50 ui_group 10 -> 0 masked (frame); 0x61B170 6; 0x572040 3; 0x624E50 21 -> 5; 0x8012C0 ScriptedMovieView::Render 15 -> 4. Parked with attempts rows, no cut: 0x6E0350, 0x641FA0, 0x4F2CB0, 0x58DC20, 0x732880, 0x7B63C0, 0x46AA40, 0x6D5170, 0x744690, 0x67F7F0, 0x8B4A90, 0x6D8270, 0x68FE10, 0x79BFC0, 0x5D4890, 0x5B16C0; 0x5FA0B0 and 0x500760 partial with a stashed lever form not landed.
- **Calls** (D246): budget devices land only where they make the function exact (D17's 0x500760 six-max_size form, 42 -> 23, stays stashed: C9's 2026-11-24 precedent); register levers that are not the client's form stay out (0x7B63C0's int[2], 0x5FA0B0's eb local, 0x7DC0B0's first form at -1 net); D16's setters kept provisionally, not moved into CameraModule79C8E0Class (untested, touches exact siblings); D13's handlePacket return order provisional (a layout lever, marked in attempts.csv); 0x61D1C0 as 0x61B170's colour source (no caller in client.exe); D1's stale Encrypt_Data decoration goes with the planned full symbols.json regeneration (§4); claims.py's library index and SlotDataClass's vector<int> queued in §4.
- **Pacing:** the 7-VM pool, then the importer lock, set the limit, not usage or memory: one trybatch took five VMs; L1's landing waited 45 minutes behind builders' verifies. Usage moved 22 -> 26 % in four hours with 5-7 Opus builders: spending the week's remainder by Tuesday needs a larger pool or longer runs (the user's call: VMs are an outside input, §3).
- **Verified vs not:** every landing's batch verify, pairs_cmp and link check (client, clienttest, udpreplay): L1 +1, L2 +6, L3 +8, L4 +2, 0 lost outright; the harness check at 0b14445e6 (clienttest 102 / 102, trace equal; udpreplay alex3 7 of 8 as the baseline; handshake 54 / 54); D286's figure at 0b14445e6: one client build 119,002 of 8,641,881 masked (1.38 %, +271 bytes on the 2026-11-27 08:55 figure), exact build 1,299,524 (15.04 %, +3,194). Not run: the pad sweep (nothing pad-held changed), a live e2e run.
- **Next:** handlePacket's last 12 (r12 the acks byte, r6 / r7 the argument registers tied to the return tail); 0x6CA0C0's 29 (Info.Text appends, the DOWN wipe's amount register); the parked leftovers above with today's levers (§3.1.2).

### 2026-11-28 (14:00 PST, day; interactive coordinator session on run/2026-11-28, PR #355): the thunk order's n2m1 names in the source (R5: 53 confirmed slots by override family; R6: 73 of 87 probable singles past D290 (b)'s checks, 14 refuted), our build's thunk order rechecked (855 -> 729 slots differ), 5 confirmed base slots added to the state, §4's rename items audited and pruned; +0 pairs, 0 lost outright

- **Session** Opus coordinator, interactive (the user's request: clean up the last run, start the next, finish the outstanding high-confidence renames, recheck our thunk order, audit §4's rename items). `run_branch.py cleanup` deleted the 33 merged `wt/*` branches and worktrees of run 2026-11-27 (none kept); `run_branch.py start`: run/2026-11-28 from origin/master 15e534e2e, draft PR #355, baseline `.work/imports.15e534e2e.json`. Plan log `.work/run-2026-11-28/plan.md`. Builders: R5 (Sonnet, ~550k tokens with its rebase), R6 (Opus medium, ~334k); a read-only audit agent, landers (Sonnet). Weekly meter 20 % at the start.
- **The names to apply:** signature-audit.tsv (a17a41398) had 855 differing slots; 596 are the `??_E` / `??_G` alias (R1's thunk rule: no rename). Of the rest, n2m1's 140 slots (`.work/run-2026-11-28/n2m1_confirmed.tsv`, `n2m1_singles.tsv`) were the high-confidence names; n2m2-n2m4's 41 singles stay out (at chance: the 04:40 entry's c1); the older rows are TN2's leftovers (§4).
- **R5** (9feb85fd9 after a rebase over R6's commits; 7 commits): the 53 confirmed slots through slotrename.py: CameraController Start / Stop (14 classes), the views' Init / Init_Interface / Process (12), GadgetClass Is_Over / Enable (54), SlotDataRenderClass Init / Update_Render / Set_Slot and Set_Texture, DynamicObjectClass Get_Name; three access flips to protected. One field refuted: 0x793280 EmoteCameraControllerClass::Stop's const (the base's Stop is non-const: a const override would be a new vtable slot; D290 (a), the vtable wins). Every verify neutral, app 19,206.
- **R6** (17a360f06..ae1e33d65, 4 commits): D290 (b)'s checks on every single (`.work/R6/d290_checks.tsv`): 73 pass and are in, 21 virtual families from 25 singles (InterfaceClass +0x58 Activate, Process_Input, Set_Control_Keys, GClass Get_Name / Initialize, GadgetClass Delete / Get_Bounding_Box). **Refuted (14), out of the source:** 0x7283F0 Has_Debug_Mode (name: the body is Get_Ship, FAIL_IF '!ship' and a guild test), 0x78F9F0, 0x6A7AB0, 0x610E10, 0x79B600, 0x56BA80, 0x45AA40, 0x66C630, 0x6A8A40, 0x784B80 (access: another class calls it), 0x457E90, 0x79B2B0, 0x67A9B0, 0x7854B0 (const: stores through this). No calling-convention or override check refuted one. The null expected about 14 false among 88: the checks found as many.
- **Our build's thunk order** (8a2a5c65b): app / wlib rebuilt at HEAD, `sigaudit.py --refresh`: 855 -> 729 differing slots (595 the alias only; 134 real: the 15 refuted n2m1, 40 n2m2-n2m4 at chance, 79 TN2 leftovers); 2 confirmed slots still read `Unknown_2C` (0x68C6B0, 0x68FE10: not exact, so symbols.json's name: `replaces` rows added). The state: R6's five family-base hits (0x4043C7 Process_Packet, 0x414A1F Handle_Chat_Command, 0x412DA5 Get_Radius, 0x406294 Handle_Command, 0x40185C Wstring::assign; gapguess test 5 near, 0 expected false; loop.py `r28b`): on the order 5,262 -> 5,267, confirmed 4,946 -> 4,951.
- **§4's rename items** (the audit agent's sweep, checked against the tree): done and removed: kernel/unknown_4441e0.cpp -> main.cpp (logged 2026-11-26 18:45); symbols.json's stale exact names 0x925C50 / 0x925CC0 / 0x8BB620 (now `_Create_DX8_Texture`, Xtime::operator-; not logged before: this line), the ControlKeysManagerClass long functions (no such rows left; not logged before), 0x660D30 (RectangleGadgetClass's constructor; not logged before), 0x85BEA0 (CordMessage::~CordMessage; not logged before); the run 2026-11-24-night Names bullet: the 82 im3 corrections superseded by the thunk-order recovery (67 applied by N1, the 2026-11-25 06:45 entry; 77 of 103 rows equal the state's name, the rest contested by it), 0x7058C0 DeltaContainer, radar_system_data_cache's ClientObject tag, SClient -> SpaceClientClass (TN1, the 2026-11-27 22:10 entry) out; its five N1 slots still open stay. Still pending: TN2's leftovers, the 28 class differs, UnknownPacketBaseClass / UnknownTextGadgetClass, unknown_798ae0 and the packet file order, 0x94F000 / 0x950DF0, 0x5C40C0, 0x4105DC's symbols.json name, Unknown_497300 -> Create_Peek, Unknown86CRecordClass -> InfluenceClass, Unknown3B9 -> Sequential, UIStringEntryClass, unknown_445740's fp_* name, the tool promotions.
- **Calls** (D246): n2m2-n2m4's singles stay out of the source; InterfaceClass -> InterfaceMemberClass retired (retail's thunk order spells InterfaceClass at 201 slots and InterfaceMemberClass at none: client wins); R5's Emote Stop const refuted on the vtable; R6's Wstring 0x8B7800 `assign` (its own near-part hit) and the four bases tagged NAME 5 probable on near hits; a friend we added ourselves is no exception to the access check; R5's friend line for the free function Unknown_6A90A0 (keeps bytes); R5's symbols_named.json conflict resolved by a three-way merge on (address, symbol).
- **Traps** filed (workflow.md §3.3, after the renamed-vtable-slot bullet): slotrename's misses (template members, file-local stubs, typed locals) and the compile_errors 50 cap, empty inline virtuals' stub pairs and not-exact names needing `replaces` rows, protected flips and free-function callers, tagging by the old name's lines.
- **Verified vs not:** each landing's verify, pairs_cmp and link check (R6 then R5: +0, 0 lost outright, compile_errors empty, link 0 unresolved); the app / wlib build at 9feb85fd9 and sigaudit; names.py. Not run: the harness check (name-only), imagediff (D286's figure: name-only changes move no code byte), a full `symbols.py --objs` regeneration (R5's three access-flipped exact slots keep their old `U` decoration in symbols.json until then), the pad sweep (nothing pad-held changed).
- **Next:** TN2's 28 class differs (`.work/run-2026-11-27-night/tn2_classdiff.tsv`: 5 confirmed, 23 probable; Opus medium, each a look, some splits: classrename.py, D289 for files), then a full `symbols.py --objs` regeneration at a quiet tree.
### 2026-11-28 (13:00 PST, day; interactive session on a Mac, branch names/2026-11-28): open-bfme's naming techniques surveyed for new levers; class names from the strings the binary ties to a class (`tier1d.py`): 7 classes, 32 slots, 5,262 -> 5,294 on the order (confirmed 4,946 -> 4,973, probable 316 -> 321); client.exe has no registration tables; the other builds' strings name no class (`tier1s.py`); no reconstruction change

- **The survey** (github.com/open-bfme: Open-BFME-1, Open-BFME-2, BFME2-Rebuild; read, nothing built or run). Their name sources: the exe's export table (~1,900 mangled names), a sibling exe built from the same tree without optimisation whose asserts carry `Class::method` and `__FILE__` (WorldBuilder; paired by unique strings, exports and Ghidra BSim, then in-object order and call-graph votes), string-to-function tables in `.data` (INI tokens, module factories, `initSubsystem("TheX", &global)`), assert conditions paired with member offsets, two models naming blind with agreement required, and the incremental-link thunk hash we use. Most of their names are marked inferred (9,133 of 9,263 rows in Open-BFME-2's `name_basis.csv`). Checked against client.exe:
  - **Registration tables: none.** `.data` / `.rdata` hold 14 places where a string pointer is within two dwords of a pointer to a known function: 11 CRT / D3DX, 3 app (`tractor`, `Account`, `startup.arg`). No string is pushed beside a function address for any open class. E&B is not INI-driven.
  - **Exports:** client.exe has no export directory. **RTTI:** neither other build (§5.13) has a class name retail lacks.
  - **Strings tied to a class: the gain.** The dictionary search (classsearch2.py) tries 1.86M names on every class, so a class with few open slots never beats chance. `tools/re/thunknames/tier1d.py` proposes a literal only for the classes the binary ties it to (a string of the class's own functions; of a function that calls it; pushed at most 24 bytes before a call of it), as camel joins of the string's words x suffixes, tens to a few thousand candidates per class, scored by `tier2_eval.py --props` with the salted null:

    | our class | retail | slots | chance | string |
    |---|---|---|---|---|
    | Packet_006CClass | NotePacketClass | 7 of 9 | 9e-18 | `Note:` |
    | Packet_00ADClass | GroupServerLoginPacketClass | 6 of 8 | 2e-15 | the name |
    | Packet_0068Class | RequestGadgetPacketClass | 6 of 9 | 1e-14 | `Request Gadget Control` |
    | Packet_7532Class | GameEditorPositionalUpdatePacketClass | 5 of 8 | 1e-11 | `GameEditorPositionalUpdate` |
    | DeltaKnownFormulaClass | KnownFormulaData | 4 of 4 | 4e-09 | `KnownFormula` (a caller's) |
    | Unknown458C10Class | RenderStateEffectPassClass | 3 of 5 | 4e-06 | a caller's string; `weak` (3 of 12 slots) |
    | RadarSystemClass | RadarSystem | 2 of 2 | 4e-05 | `radar_system.cpp`; `weak` |

    Steps `t1d` (30 hits) and `t1s` (2) in `docs/data/thunk-name-hits.tsv`; class-renames.tsv: 5 new `keep`, 2 `weak`. None came from an assert condition: ours name locals and members (`rec->Action`), not types. Word subsets of the packet titles and the full suffix list found nothing more; six open packet classes keep description strings that miss (`Request Rescue`, `GameEditorRequestKeyValues`, `Logoff Confirmation`, `ShipName_Validate`, `Manufacture Set SlotID`, `GameEditorCancelKeyValues`).
  - **The other builds' strings: nothing** (`tier1s.py`, binary.md §5.13's new paragraph): the 2002 client's 288 and the Creator's 1,069 strings retail lacks, tied through the pairing, name no class. Their pairing recipe (order alignment, call-graph votes) was not built: with no names on the sibling side more pairs buy nothing. A second thunk order was already measured in §5.13.
- **Not applied:** `PlayerNLPClass` -> `NLP` (2 of 2, 8e-5 in the first pass, 1e-3 with the full suffixes; seven scoring passes were run, so a pass at 1e-4 is borderline).
- **Calls (D246):** c1: a tied-literal class is accepted at the salted null's threshold of its own pass (as the model rounds); the passes' count is stated beside any hit within 10x of the threshold. c2: the sibling inputs were read from the workstation's share and copied to this Mac's `.work/eadata/` and `.work/csc/` (untracked).
- **Next:** builders rename source from the five new `keep` rows with TN1's list. Two-model blind agreement is the one open-bfme lever left untried; it only matters for what the hash cannot test (classes with no thunked slot, members, globals).

### 2026-11-28 (06:00 PST, night; run 2026-11-27 night, PR #346): the thunk order's second pass (TN2: the ??_E deleting-dtor thunk rule, retail's packet virtual is Encode not Build, 52 + 57 declarations to retail's decorated names), the signature audit (sigaudit.py), stuck functions by the D271 ladder at Opus medium / high with the night's budget levers, the stashed forms of earlier rounds re-measured, the test plan's UI-08 / SP-06 / SP-11 live (B-31 traced to the test proxy, not the client): 6 functions made exact, about 27 cut; +20 pairs over the run's baseline, 0 lost outright beyond the D66 moves for /accept-d66

- **Session** Opus coordinator, unattended, 22:17 -> 06:00; the plan and its log: `.work/run-2026-11-27-night/plan.md` (approved by the user 2026-11-27 22:05: floor 20 % of the week by 08:00, no Fable, no agy). Builders: Sonnet R1-R3, EN1, L1, SA2a, SY1; Opus medium SA1, B1-B12, T1-T3, S1, S2, F1; Opus high B1h, B2h, B1x, B2x, B6x; landers / checker / doc-filer Sonnet. Weekly meter 12 % -> 20 %. The importer lock was the night's limit (15-35 minutes per verify with six builders), not memory or usage.
- **TN2, the thunk order's other on-order slots:** R1 (`symbols.py thunk_symbol`): a thunk a vtable references to a `??_G` target is `j_??_E` (VC6's weak `??_E` -> `??_G` alias, 580 confirmed in our objects, 592 / 592 data-referenced; 6 reverse rows as named rows): 586 / 598 dtor slots agree, on-order 4,013 -> 4,594. R3: 57 declarations (access, const, pointer / reference, integer kind; CordCon, DisplacementMapLandClass, CordMgrTask, PxCallbackAccurate dtors; Has_DesiredY -> Has_Desired_Y). R2: 52 confirmed app/client slots (the ViewClass family's Unknown_0C / 10 -> Render / Shutdown, protected / private dtors, the DynamicWindowElement family's const) and the probable rows that held (F1 reverted SignalMap::Remove's const: it flipped register / order ties in frameint 0x53EB00, sbaseview 0x6A1180 and shiputils 0x812390, three files that never call it). R4 (the 28 class-differs slots) not started: §4.
- **The signature audit and Encode:** SA1's `tools/re/sigaudit.py` (`docs/data/signature-audit*.tsv` / `.md`: retail's decorated names against our objects' per field, the vtable families, the type census) found retail has no packet `Build` on the order: `?Encode@<C>@@UAEPAVPacketClass@@XZ` lands in the near part of 248 of 269 off-order Build slots (0 conflicts; EN1 wrote them: on-order 4,834 -> 5,082, confirmed 4,889). SA2a renamed the virtual across 283 classes (554 occurrences in 262 files; 250 NAME 5 tags, 22 NAME 3 overrides); the RawPacketClass "split" was one chance-hit anchor. SY1 added the 32 `replaces` rows the renames had left without one (Has_DesiredY, Find_Prev, the ViewClass Unknown_0C / 10) and refreshed the audit: on the order 4,834 -> 5,082 slots, differing fields 775 -> 674 (access 68 -> 18, const 30 -> 6).
- **Made exact:** 0x741BB0 SpaceClientClass::Shutdown (B5: the client's `je` past three NULL stores, dead member sums), 0x466F60 the Matrox displacement draw (B4: per-argument by-value Vector3 copies), 0x53EB00 FrameInterfaceClass::Unknown_60 (B8: file-static one-line layers, a codeless dead read, frameint.cpp's include order), 0x788F90 AvatarClass::Unknown_788F90 (B12: a gpt round's stashed form re-measured), 0x5B8850 UIMeshClass (S1: a stashed form re-measured); with their companions 0x6B71E0, 0x67FC20, 0x53F1C0, 0x510BE0, 0x474480, 0x604F10, 0x61FB60, 0x7B1060, 0x514B60, 0x514BD0, 0x7EE340, 0x726850, 0x4585F0. 0x622180 ShipCustomizeInterface's ctor (B6 then B6x: D272 dead reads, Unknown220[3] as three members on the client's init-order stores, a ShipCustDescClass * local as ui_ship_cust.cpp) made exact last; it costs sbaseview 0x6A1180, accepted as a D203 near miss (its register tie flips with any added symbol in a header charview.cpp includes, compiled before it in the one cl process): the corrections PR (D268).
- **Cut (masked residue before -> after):** 0x6CA0C0 FontSys effect 134 -> 43 (three rounds), 0x851AE0 CordCon::handlePacket 661 -> 151 (behaviour checked against the client's dispatch: only kinds 0 / 2 reach the ack match), 0x622180 ShipCustomizeInterface ctor 306 -> 36 (the Unknown220 loop is a provisional register lever), 0x7A8B70 317 -> 77, 0x512400 252 -> 29 (the client's exact call string), 0x46B3C0 141 -> 7, 0x7EDCB0 123 -> 16, 0x76D990 318 -> 17, 0x5B4B10 69 -> 38, 0x4647C0 90 -> 73, 0x6B6900 53 -> 28, 0x449540 122 -> 104, 0x50E090 73 -> 64, 0x7767A0 17 -> 16; the claim runners' never-kept partial forms (S1, S2): 0x60E6A0 86 -> 5, 0x60D8D0 36 -> 10, 0x717430 245 -> 45, 0x487660 103 -> 22, 0x5EB2F0 103 -> 46, 0x486200 58 -> 24, 0x50ABC0 54 -> 26, 0x8586D0 33 -> 23, 0x8551F0 53 -> 49, 0x59FE30 33 -> 25, 0x5A0D00 44 -> 41. Parked (register / order residues past the two-attempt rule): 0x75DEE0, 0x497700, 0x7E3A20, 0x68E360, 0x80D5E0, 0x6FCB70, 0x6A34E0, 0x6E6030, 0x70E850, 0x453F10, 0x6F4610.
- **The test plan, live:** B-32 / B-21 exercised (`ui_chat_rejoin`: retail and ours byte-identical in all 10 ClientChatRequests). SP-06 P2's warp-start jump (ours 15 / 33, retail 3 / 32) is the local antprox's RS21 input placement, not the client: it reads a known build's frame tick (SClient +0x10BC) and MovementID and falls back to the wire's estimate for an unknown build (ours); placed alike (a diagnostic antprox-rs clone) ours jumps 0 / 11, retail with placement off 6 / 12. B-31 stays not ours. SP-11 shows no difference at this build, placed alike or not (50 runs).
- **Calls** (D246, the coordinator's; each with its evidence in the plan log): the ??_E thunk rule; Encode for the 248 slots and 0x4095ED (probable, sa-single tier); the whole hierarchy renamed (NAME 3 for overrides off the order); R3's const_cast / friend workarounds that keep bytes; F1's SignalMap::Remove revert; D272 read as no per-function cap (two builders had assumed six: B6, B11 resumed); B6's Unknown220 loop kept provisionally; 0x488870 Load_Entry's form with an invented 58-line helper rejected; L1's packet file renames not tonight; unknown_798ae0 stays unknown; B-31 reclassified ours at 01:25 on T1's rate, then back to not ours on T2's placement proof; B10's Get_Scale by value kept once landdmap read it per argument.
- **D66 for /accept-d66:** the evening's 655 file-rename moves; 0x61F640 ShipCustSettingsClass::operator= (D66 (i): ui_shipcust.obj no longer emits it, ui_ship_cust holds it).
- **Traps** filed by the doc-filer (workflow.md §3.1.2, §3.6, §3.7, §3.8; the pacing skill): the dead-read budget rules (no cap, a cliff, after the last site for nested cuts, client accessors first), VC6 never inlining a helper with a destructor-bearing temporary, while (true) vs for (;;), alias stores forcing rereads, the include-order call tie, const-ref -> by-value accessor breaking reference bindings, header const flips in non-callers, stale lists from symbols.json, the claim runners' stash layouts, live runs needing a Net-7 restart per run and like placement.
- **Verified vs not:** every landing's verify and link check (one sync.tar flake retried); harness check at aebd35987 (clienttest 102 / 102 trace equal, udpreplay alex3, handshake 54 / 54, linkgate whole) and at the handoff head 3b92538f8 (all libraries build; clienttest 102 / 102 trace equal; udpreplay alex3 equal, handshake 54 / 54; linkgate whole); the pad sweep (D279) once at the handoff: send pad 3 -> 33 (window 24..43), aux pad 6 unchanged (no value makes 0x7014B0 exact; nothing lost), +2 (0x701D70, 0x74D990), no pad-held pair left; imagediff at 3b92538f8 (D286, masked): the one client build 119,500 of 8,641,881 client bytes in place (1.38 %, +769 over 6464ec6d2), the exact build 1,313,325 (15.20 %, +17,129 over 15.00 %). Not run: e2e on the default replay set.
- **For the user:** progress.md §3 P-AP1 / P-AP2 (AntaresProxy-Rust: RS21 placement for our builds; a payload-dump switch).

### 2026-11-28 (04:40 PST, night; unattended local run on a Mac, branch names/2026-11-28): brief B's method rounds `n2m1`-`n2m4` (local Qwen3.8-27B, no cloud model): 183 hits, 4,834 -> 5,015 on the order (confirmed 4,639 -> 4,697, probable 195 -> 318); only n2m1 is above chance; no reconstruction change

- **Rounds** (`run_local.py --prefix n2`, resumed 2026-11-27 16:45 and 21:51 under caffeinate; 2.0-2.5 h a round, no failed requests; the run ended by itself after n2m4). Confidence per round, from `tier2_methods.py score` (salted null):

  | round | override groups (confirmed) | single slots (probable) | salted null: false singles expected |
  |---|---|---|---|
  | n2m1 | 12 groups, 53 slots | 88 | 16.4 (about 16 %) |
  | n2m2 | 0 | 21 | 25.7 |
  | n2m3 | 0 | 11 | 19.6 |
  | n2m4 | 0 | 10 | 13.1 |

  n2m1's groups (Init / Init_Interface across the view classes, Get_Name across the object classes and so on) are as safe as earlier confirmed names; its singles are about 84 % real. **n2m2-n2m4's 42 single-slot hits are at chance** (the null expects at least as many false as were found): they are in `docs/data/thunk-name-hits.tsv` as steps n2m2-n2m4, grade probable, and are not evidence by themselves. Example: n2m4's `?Hide@SlotDataRenderClass@@MBEPAXXZ` at 0x401447 (0x68B470, our exact `Unknown_24`, `xor eax,eax; ret`) hashes into its 2-bucket window (173-174 of 15,048) only as protected const; the public spelling our declaration has lands in bucket 2,208, and its neighbours +0x14-+0x20 are typed self-casts, so it is a chance hit. 3 of n2m1's hits are also strings in client.exe (`Remove@PxWrapper`, `Process@UIViewClass`, `Init@UIViewClass`).
- **Class renames:** no verdict changed (270 `keep`, 9 `weak`; only the chances got smaller): TN1's rename list stands.
- **Calls (D246):** c1: all four rounds' hits recorded with their grade and step (a later chance counts every name tried, so the proposals stay in `proposals/n2m1`-`n2m4`); a rename taken from a single-slot hit needs the code or a string to agree, and n2m2-n2m4's singles are not used at all. c2: the method rounds stop here: the leftover ~1,700 slots get the same answers each round; more rounds of this kind only add chance hits.
- **Next:** the runner should refuse a round's single-slot hits when the null's expected false count is at least their number (`tier2_methods.py score`), and then drop n2m2-n2m4's singles from the state.

### 2026-11-27 (22:10 PST, evening; interactive session on run/2026-11-27, PR #346): the thunk order's class names in the source (TN1: all 270 `keep` rows), D56 widened to the thunk order, 22 unknown-named files renamed by class and object order, the night's plan for an Opus coordinator; +0 pairs, 0 lost outright (655 pairs move with the renamed files, D66 iv)

- **Session** Fable, interactive (the user present), to 22:10; not a coordinator run: every edit scripted in the main tree, each step one verify (`verify.py --pool 1`, 11 libraries) and `pairs_cmp.py HEAD docs/data/imports`. run/2026-11-27 restarted from origin/master 64e8e4f55 (the day's run of the same date was merged as #331), baseline `.work/imports.64e8e4f55.json`, draft PR #346. Not pushed at the time of writing beyond the start commit unless the last line below says so. Weekly meter 12 % at 22:01.
- **binary.md §5.4 / §5.5** (ed6dcece5): the earlier session's record of the 47 code-less objects committed unchanged. **§3** (919483fc3): P-IM14-1 and P-EA1-1 closed, answered by the user in PR #329 (D286, D287).
- **TN1, the class renames** (547c739d9, d63c402a3, 283ce9101, 743debe1e): `tools/re/thunknames/classrename.py` carries class-renames.tsv's rows into the source by whole identifier (code and comments; string literals, #include lines and quoted spans in comments stay; no line added), tags each definition, and renames the decorated names of symbols.json and symbols_named.json through mangle.py. 249 rows in the first pass, 14 whose retail name only comments mentioned (SClient -> SpaceClientClass among them), SoundLibrary and the symbol files' stale UIScanClass rows, then the five that needed something moved (below). Each pass: 0 errors, no pair gained or lost. symbols.json's thunk names equal to the thunk-order state: 9,575 -> 12,416 of 14,282 after the first pass (not recounted later). `auxroots.py` keeps `Delta<X>Class` inside and renames its output in a last pass (`generate` reproduces the renamed headers).
- **D56 and the thunk order (D288):** every thunk-order name is NAME 5 and the tag carries the row's confidence, `// NAME 5: thunk order A, binary.md 5.11` (278 A, 2 B, 8 C definitions; 75989fd71). conventions.md's name-certainty paragraph and §5 (the spelling cases: 111 retail names without `Class`, upper-case GPS / UI / PIP), `names.py` (names-review.md counts them by confidence and lists B and C).
- **The file renames (D289; 65137bbd7):** `tools/re/filerename.py` (a .cpp / .h pair with its ledger shards, relative includes, the guard in every file, paths and base names in source, tools and shards, the stale object). 17 packet files (pkdeletecharacter, pkregistrationresult, gameedit/pkgeadd, pkgelog, pkgerem, pkglobalcontainer, pkglobalhello, pkglobalplayerstatus, pkglobalsetreferrer, pkbroadcast, pkchatbasicrequest, pkchatproxy, pkchatstream, pkgroupserver, pkrequestversion, pkspendreferralpoint, pkserverstop) and 5 others (client/ui_starbase_light, gd_uimesh, avatar_file, personality, shared/rs_sound), each NAME 3 on its guard, each sorting between its neighbours in retail's object order. 655 pairs lost under the old names equal the 655 gained under the new (0 lost outright): D66 kind iv, for `/accept-d66`.
- **Findings:**
  - Multi-class files are the client's norm: 69 files the client's asserts name hold two or more classes in our tree (21 interleave their classes by address); pkjoblist.cpp, pktask.cpp, pkupdate.cpp and gameedit\pkgespwn.cpp are the packets' examples. The ChatProxy and GroupServer files' classes are not in alphabetical order, so each is one object: split packet files do not explain binary.md §5.5's object-count gap (untested: counting retail's CRT initialisers inside each multi-class file's range).
  - The packets' object order shows four folder groups: a first one (create / delete character, registration result), `gameedit`, the `pkglobal*` files, the rest. Our known packet names rise alphabetically at only 86 of 111 steps, so some convention-built names are off (.work/names/pkorder.py).
  - RawPacketClass's split suspicion was one `Build` slot still spelling it: 255 constructors are confirmed taking `PacketClass *`, and no `Build` is on the order with either spelling (their return type or name is still wrong: a signature-audit lead).
- **Calls** (this session's, as D246 would have a coordinator make them): our packet base `PacketClass` -> `UnknownPacketBaseClass` and our derived `TextGadgetClass` -> `UnknownTextGadgetClass` (NAME 1; their retail names are off the order); SpaceClientClass's member `PDAInterface` -> `PDAWindow`, permstr.h's static `PermStringInit` -> `_PermStringInit` (NAME 2); ProjectorManagerClass's split flag was one unpropagated probable slot; a collision is counted only where code uses the retail name (a comment's mention is none); `unknown_798ae0` (NullCameraControllerClass) not renamed (it sorts after camctrl_tractor, so not camctrl_null).
- **Traps** (for workflow.md §3.6, not yet filed): another header may test a renamed file's include guard (`#ifdef UNKNOWN_675120_H` in ui_combobox.h: 102 compile errors until fixed; filerename.py now renames guards everywhere); mangle.py's pattern needs the name's start, so a thunk row's `j_` prefix must be stripped before renaming; symbols.json's `name` field can be a plain `Class::Method`; a generator that builds names by a pattern (auxroots.py's `Delta<X>Class`, pkemit.py's name tables) must follow a rename or the next `generate` undoes it; a heredoc script mangles backslashes even quoted (three times this session): the Write tool, as CLAUDE.md says.
- **Verified vs not:** every pass's verify and pairs_cmp; the harness check at 65137bbd7 in a fresh worktree (checker: 11 libraries 0 errors, link 0 unresolved, clienttest 102 / 102 trace equal, udpreplay alex3 equal, handshake 54 / 54). Unit tests of the touched tools: 13 of 121 failed after the first pass; 9 fail the same at HEAD (stale test_objmatch cases), 3 were the main tree's pre-rename `build/app/obj`, 1 is caused (test_behaudit's fixture object still spells UITalkTreeClass). Not run: e2e, imagediff (D286's figure: the coordinator's handoff), `gapguess.py state`, a symbols.json regeneration, the unit tests after the later passes. The main tree's `build/` predates tonight's commits; `.work/vc6_hosts.json` held four stale VM addresses (`vc6.py discover`).
- **For the user / the night:** the plan is `.work/run-2026-11-27-night/plan.md` (approved 22:05: probable slots carried too, no Fable tonight, floor 20 % of the week by 08:00); §4's thunk-order item holds the open work. vessellaj's PRs #344 and #345 will conflict with the renames where they touch a renamed class or file.

### 2026-11-27 (18:45 PST, day; run 2026-11-27, week plan session 5, PR #331): the second allowance's first session and the week's review: stuck functions by the escalation (B kind: Opus high standing in for agy Neon, then Fable high) with six new budget levers, two behaviour fixes (a chat-channel rejoin request's name field, a slope test's float sums), B-31 shown not ours, the test plan's P0 status table and RD-02 / AU-02 / LY-01 tools, the emote tables' and cpacket's .data placement: 36 functions made exact (55,968 bytes with 6 shared companions); +43 pairs over the run's baseline, 0 lost outright, five D66 (i) shared holders for /accept-d66

- **Session** Opus coordinator, unattended (week plan session 5, D284), 09:00 -> 18:45. Started clean (session 4's handoff present; #319 and #326 merged; #329 the interactive session's tools PR, #324 / #328 vessellaj's). The meter read 97 % of the first allowance at 09:00 (the reset check of §3: launch nothing); at 09:02 the user said to proceed as if reset, at 09:50 that the allowance was reset (0 %). run/2026-11-27 from origin/master fb6e641d1, baseline .work/imports.fb6e641d1.json, plan log `.work/run-2026-11-27/plan.md` (calls c1-c16 there, briefs in the run folder, traps condensed in `reports/traps.md`); kinds C and D on `tools/2026-11-27` (PR #336). Weekly meter (second allowance) 0 % at 09:50 -> 10 % at the handoff (floor 13, cap 15): about 1.6 points an hour with four to six builders, the launch window closed at 16:00 (plan) with the meter at 10. Gemini week 31.4 % left: at its 30 % floor, no agy launch (c1 continued: an Opus high round stands in for agy Neon, Fable high is the last round).
- **Builders by kind and model** (tokens from the reports): A: A15 (Opus high, ~0.45M, 30 live runs), A16 (Opus high, the handoff check's play1 DIFF); B: B23-B41 (Opus high, 19 builders, 0.1-0.4M each), FB21-FB27 (Fable high, 7 builders, 0.12-0.33M each); C: CS10 (Opus high, ~0.5M); D: IM14 (Opus high, ~110k), IM15 (Opus medium, ~80k); Sonnet: landers L1-L12, checkers hc20, hc21, doc-filer (two passes), the review data, the pad sweep.
- **Behaviour bugs fixed** (address: what a user saw; test-plan case):
  - 0x56B700 ChatPanelInterface (B37): the channel rejoin requests (ClientChatRequestPacket type 6, one per enabled number-5 channel) carried the channel name in +0x14 (the tell recipient) and " " in +0x24 where the client writes +0x24 / +0x34: saved channels did not rejoin at login or a refresh (B-21's class). B-32, UI-08 (a new step: a saved channel rejoined live, the request's bytes against retail's).
  - 0x4991F0 (FB22): the plane divisor and Range sums associated (t2 + t0) + t1 / d + t2 + t1 + t0 where the client sums (t1 + t0) + t2 / d + t1 + t2 + t0: a possible last-bit difference in the terrain slope test at the game's 24-bit x87 (A13's 528 executions showed none). Float order, as session 3's 0x7981B0; no case reaches a visible difference.
- **Faithful client behaviour kept** (for the fork): 0x5908B0 sorts friends by wcscoll on narrow strings (B-33, B27); 0x493620 allocates a SpecialRenderInfoClass it never uses or frees (B-34, B32).
- **Not ours:** B-31 (A15, 30 live runs): at sp_flight's warp start the warp camera (0x7981B0) sits 176.89 from the ship, then the warp packet's ADVANCED_POSITIONAL_UPDATE (0x734130 -> 0x717290, accepted on Net-7's tick-count MovementID) moves the ship by Net-7's own position error (0-47 units); retail jumps by the same mechanism (1 / 11, 2 / 4, 1 / 1 against ours 5 / 12, 1 / 3, 0 / 3; the rate gap not significant: c8). SP-06 its case.
- **The test plan (kind C, CS10, PR #336):** §7's P0 status table (sessions 0-4 gathered: UI-01, UI-03, UI-04, SP-01, SP-03, UI-05, SP-05 SAME; SP-02 SAME for state 5; UI-02 and AU-01's sb_manufacture_make DIFF open; RD-01 23 / 25 SAME; LY-01 PASS); item 11 rerun at de6acd990 (UI-05, SP-05, the manufacturing exit SAME; B-05's 49 s sound retail's own random pick); item 12: ssim.py (RD-02), audio3d.py (AU-02: sp_combat SAME), pklayout.py + tests/pklayout (LY-01: 263 sizes, 761 offsets), MV-01 / WB-01..03 / LY-02 named with what they need. The store's working tree: 12 more retail runs (~262 MB), uncommitted.
- **The image (kind D):** IM14 c18: the emote tables static in pktriggeremote.h (9 copies in retail's 9 objects), IM15: cpacket.cpp's two unreferenced 0.01f statics (cpacket.obj's .data 60 -> 68 bytes as retail's). binary.md §5.11: the four questions answered (below). imagediff of the one client build: 118,731 at de6acd990 -> **119,126 (1.38 %)** at the handoff head; the exact build (D286) 1,363,979 (15.78 %) -> 1,360,138 (15.74 %; .data starts 0x1000 late: .rdata is 0x668 long, by section offset .data +964).
- **behaviour.tsv:** 340 rows at the start (314 codegen only, 19 bug fixed, 4 open, 1 faithful, 1 no difference, 1 false) -> 393 (363 codegen only, 21 bug fixed, 3 faithful, 1 no difference, 1 false; the four open rows closed by later rows, c1).
- **Bytes:** made exact (36 + 6 companions, 55,968 bytes): 0x522860 (17,792), 0x54F390, 0x6129C0, 0x45AD90, 0x7A83D0, 0x4829E0, 0x5908B0, 0x805420, 0x73CC90, 0x657430, 0x5CFE40, 0x7C2850, 0x5E5360, 0x7B9DC0, 0x48CB40, 0x6120E0, 0x6A1180, 0x5CA9F0, 0x55BAC0, 0x796440, 0x557290 (Random Appearance: the D64 entry now byte-exact), 0x76A7B0, 0x4DC310, 0x64D770, 0x64C8D0, 0x5ECEF0, 0x81C380, 0x488500, 0x4DC720, 0x7C2760, 0x437C30, 0x487B20, 0x473780, 0x473BC0, 0x64A9B0, 0x5D6EE0; companions 0x56CBE0, 0x4D2270, 0x48AAC0, 0x598D80, 0x71BCC0, 0x5469C0. By model: Opus high 26 of 57 functions tried (the c1 rounds), Fable high 10 of 16 (FB21 0 of 3, FB22 1 of 2, FB23 1 of 3, FB24 2 of 2, FB25 2 of 2, FB26 2 of 2, FB27 2 of 2). Cut: 0x6FF7A0 raw 14 -> 0 (2 jumps), 0x6FF4B0 64 -> 26, 0x6C38F0 76 -> 4, 0x4991F0 17 -> 2, 0x6A4020 70 -> 6, 0x64CC90 142 -> 109, 0x484D00 93 -> 6, 0x56B700 7 -> 2 order rows.
- **New levers** (filed in workflow.md §3.1.2): the inline budget is a per-function pool (dead reads spend it from the last site back, dead arithmetic grows it, swapping reads for sums one for one sweeps the spend; B31, B34), dead max_size() reads swept by one (FB25, B40), an in-TU explicit specialization of a header template to spend budget one layer down (B39, FB27), missing inline member layers (B38, B41), duplicated tails as one source statement (FB24), raw rows behind a masked 0 (B37, FB26, FB27).
- **Pads (D279):** the handoff sweep at 24222a910 (Sonnet, --hold --pool 1): aux pad 52 -> 6 (4 / 5 at 4..7; 0x7014B0 exact at none), send pad 14 -> 3 (window 0..7), 27c94497b: +6 (co 0x6FB1E0 0x701D70 0x702240 0x7045F0, sclient 0x74D990 0x758210), 0 lost; pad-held left: sclient 0x701D70. sendpad.py restored co.cpp's old 52-enumerator pad block when it finished (auxpad.py set 6 rerun before the commit).
- **Calls (D246):** c1-c16 in the plan log; among them: c1 kind A's lists spent (the four open rows closed by later rows); c2 the exact build's .data shift is no code loss; c5 the run PR's tools data stay on the run branch (it needs /verify-approved anyway); c8 B-31 not ours (provisional on the rate); c9 / c10 / c13 / c15 the dead-read / dead-sum budget devices and B39's in-TU specialization kept provisional (D272), listed in §4; c11 0x6A1180's D246 entry deleted (regained); c12 FB24 / B36's layer over 0x497300 stays file-static; c14 no declaration-count pad for 0x56B700; c16 IM14's proposal (a) to §3.
- **Traps filed** (04c851ec4, 6da47fbb5): workflow.md §3.1.2 (four new bullets, three extended), §3.6 (two), the pacing skill (one); §4 about 55 items deleted or cut, nine added.
- **Verified vs not:** every landing's verify, stand-in and link check (L1-L12); hc20 at e8f12ec43 (every library built, link 0 unresolved, clienttest 102 / 102 trace equal, udpreplay alex3 usual, handshake 54 / 54, e2e 25 / 25 PASS, 25 / 25 SAME against the stored retail run); hc21 at 27c94497b, the handoff head after the pad sweep (every library fresh; link 0 unresolved, clienttest 102 / 102 trace equal, udpreplay alex3 equal, handshake 54 / 54, e2e 25 / 25 PASS, 23 / 25 SAME: play1 / play1_windows missed the starbase connection's CLIENT_CHAT_REQUEST; A16: a timing race (the request goes out only when the starbase load and a first frame beat the playback's SERVER_HANDOFF at +4.1 s, a ~40 ms margin), the same build SAME and DIFF run to run, B37's fix the client's by the disassembly, c17); A15's and CS10's live runs on retail and ours. Not run: ours of B-32's case (the UI-08 step is to be written).
- **For the user:** see the PR's summary and the review below.

#### The week's review (sessions 0-5, D284)

- **The two allowances.** First (sessions 0-4, Tue 22:30 -> Fri 04:09): meter 12 -> 96 (97 at Fri 09:00) in 53.7 h, 1.56 points an hour against a plan of 1.55; per session S0 12 -> 24 (1.45 / h, floor 24 met), S1 24 -> 42 (2.1 / h, 42 met; four Opus max builders burned 2.3x the fit, the window closed 10:17), S2 42 -> 60 (1.57 / h, met), S3 60 -> 78 (1.57 / h, met), S4 78 -> 96 (2.0 / h; floor 99: 3 short at the handoff, 2 at 09:00: the Gemini floor took the agy round away and the fast Fable start made c4 cut the Fable stops). Second (session 5, Fri 09:50 -> 18:45): 0 -> 10 (1.6 / h to 16:00, 1.1 / h over the 8.9 h; floor 13: 3 short: the window closed at 16:00 by the plan, the last builders finished by 16:05 and the drain spends no builder time).
- **Behaviour bugs fixed this week:** about 34: S0 22 (the petition terminal's three pages, a chat-panel drag handler, a starmap texture leak, Random Appearance's extra draws, nine "" / " " strings, packed-byte constants, ...), S1 2 (B-20 a scaled font's line height, B-21 channel chat requests' channel field), S2 1 (B-22 the equipment pip's orbit camera), S3 6 (B-24 to B-28: camera matrix row order, a combo box's Init argument, a registration table's end, a request packet's lifetime, Delta ID order), S4 1 (B-29 the land's horizon normals), S5 2 (B-32 the channel rejoin request; 0x4991F0's float sums). Each has its test-plan case in §5's ledger; faithful client bugs kept for the fork: B-23, B-30, B-33, B-34, UI-12, UI-13.
- **behaviour.tsv:** 80 rows at session 0's end -> 393 now (363 codegen only, 21 bug fixed, 3 faithful, 1 no difference, 1 false, 0 open).
- **The test plan:** §7 items 1-11 done, item 12 done but MV-01, WB-01..03, LY-02 (each needs a new capture tool: a binkw32 proxy, a BrowserEngine COM proxy, the port's toolchain), item 13 (supporting accounts) open, item 14 at every handoff. P0: 9 cases SAME, UI-02 and AU-01's sb_manufacture_make DIFF open, SP-02's states 7 / 9 unreachable on Net-7.
- **imagediff per session** (the one client build, of 8,642,625): S0 119,237 (1.38 %), S1 118,946 (1.38 %), S2 119,005 (1.38 %), S3 118,648 (1.37 %), S4 118,372 (1.37 %), S5 119,126 (1.38 %); the exact build (D286, the interactive session) 1,296,330 (15.00 %) -> 1,360,138 (15.74 %).
- **The image builder's four answers** (binary.md §5.11): (1) retail is a full incremental link of 2004-02-05 updated once; the exact build reproduces the full link; the update's marks (48 slots, 22 guests, 7 thunks, under 30 KB) need the old objects. (2) Retail's objects follow the source folders, alphabetical inside; the one client build's order is LINK's breadth-first pull from WinMain (651 / 651); the thunk table is LINK's hash table (retail's ~273 more externals move its split pointer: 99,994 bytes of thunks 0 in place); padding up16(S + S/4) per app function, S + S/5 per .data contribution. (3) Everything is reproducible but the three link time stamps (12 bytes, masked): .rsrc 8,156 / 8,156, the debug record 60 / 65; open: e_lfanew 0x130 against 0x128 (47 code-less objects), .text +0x558, .rdata +0x668, .data -0x1368. (4) Retail links every app object (94 unpulled in the one client build, holding 78 static initialisers that never run there), wlib / wnet / rawfile as app objects, DDRAW.LIB and a long-format mss32.lib. **Proposal** (the user's: the test image): (a) make `--program client` the exact recipe (1.37 -> 15.74 %; the 94 objects' 78 initialisers then run in every client test, as in retail: the e2e / clienttest baselines are retaken once; each link VM needs the E: subst and LIB /CONVERT); (b) the order alone (+1,133 bytes); (c) keep both builds (D286). Recommended: (c) until you accept the test image's behaviour change, then (a).
- **Bytes made exact:** S0 6 functions, S1 12, S2 24 (45,280 bytes), S3 32 (55,472), S4 16 (28,608), S5 36 (55,968): 126 functions, 185,328 bytes in S2-S5; +173 pairs over the runs' baselines, 0 lost outright beyond D240 / D246 entries.
- **PRs:** merged this week #289, #294, #298, #306, #308, #309, #311, #315, #319, #326 (and #292, #295, #297, #307, #310, #316); waiting: #329 (the exact build, the interactive session's), #336 (this session's tools: `/verify-approved`, frozen), #331 (this run: `/accept-d66` and `/verify-approved`, after its corrections PR), the corrections PR `accept-corrections-run-2026-11-27` (0x6A1180's entry deleted; the user merges it first). None parked past the valve.
- **Worktrees kept:** wt/EX (the interactive session's exact-build work, 7 commits, #329's branch: not this run's); every worktree of this run landed (run_branch.py cleanup at the handoff)
- **How each session started:** S0 clean (with a peer session's uncommitted test-plan work committed unchanged), S1-S4 clean, S5 clean but the first allowance not yet reset (recovery done, nothing launched until the user's word at 09:02).
- **Proposed layout of the second allowance to Tuesday 2026-12-01 11:59** (about 90 points over ~65 h; no unattended session is planned): six sessions of ~14 points each, Sat 09:00-18:45, Sat 19:15-06:45, Sun 09:00-18:45, Sun 19:15-06:45, Mon 09:00-18:45, Mon 19:15-Tue 06:45 (the launcher's tasks EnB week S6.. re-pointed), each: B first (the parked list by bytes with this session's six levers: about 150 functions above 600 bytes, Opus high then Fable high; agy Neon after the Gemini reset on 2026-12-03 only), C one builder (SP-06's rate check over 10+ runs a side, 5 retail runs per 3-run scenario, B-32's UI-08 step live, then MV-01's binkw32 proxy and WB-01's COM proxy), D one bounded item (the 47 code-less objects of e_lfanew, or none if you choose (a)). A lighter layout (three day sessions, ~25 points each) leaves the nights free for your own sessions.

### 2026-11-27 (14:40 PST, day; unattended local run on a Mac, branch names/2026-11-26): brief B's class rounds `n2c1`-`n2c6` (local Qwen3.8-27B, no cloud model): 11 classes accepted, 4,764 -> 4,822 on the order (confirmed 4,569 -> 4,628, probable 195 -> 194); the method rounds not started (stopped by the user's schedule); no reconstruction change

- **Run:** `run_local.py --prefix n2`, 2026-11-26 21:15 to 2026-11-27 14:37 (17 h 22 min, six class rounds of about 437-444 open classes x 6 samples; rounds slowed from 1 h 50 min to 3 h 40 min). Stopped by `.work/stop_n2_after_c6.sh` at the start of `n2m1`'s propose (its `M00.tsv` is written only at the end, so nothing was lost); resume with the same command, `n2m1` starts over from `jobs`.
- **Classes accepted (each < 1e-4 against the salted null; expected false 0.0 per round):** n2c1 PLandCameraControllerClass (CameraController07Class); n2c2 StarmapRenderObject, ComponentNode (Unknown713C80Class), AuxDataName (NameClass), InvPacketClass (InventoryMovePacketClass); n2c3 none; n2c4 FormationNode (Unknown714340Class), ShadowTexProjectClass (CasterTexProjectClass); n2c5 / n2c6 DisplacementMapLandClass (LandUnknown466BE0Class), NullCameraControllerClass (CameraController00Class), HorizontalDynamicWindow, VerticalDynamicWindow. Anchors per round +4, +20, 0, +13, +8, +13.
- **Bug found (runner, not fixed):** `run_local.py` counts every output line containing `ACCEPT`, so tier2_eval's `next: look at the ACCEPT lines` line makes each report's "N classes accepted" one too many (the report's 2 / 5 / 1 / 3 are 1 / 4 / 0 / 2) and an empty round is applied, never marked `empty`: the two-empty-rounds stop cannot fire. No effect on this run (n2c3's empty round was followed by an accepting one; the 6-round cap ended the phase). Fix: count lines ending in `ACCEPT`.
- **Weak renames (unchanged, 9 of 278):** FontManagerClass, GadgetListManagerClass, LandPatchRecordClass, LoginGalaxyClass, LookupTableManagerClass, MessageFilterClass, NLPLexiconClass, OrbitalObject, SoundDefClass (targets as in the 2026-11-26 evening entry).
- **Yield against the cloud rounds:** Sonnet on 2026-11-26 (about 2.3M tokens): +85 and +225 anchors, about 4.7-6.5k tokens per anchor; Haiku about 0. Local `local1` (58 min, 3 samples): 10 classes, +45; `n2` (17 h, 6 samples x 6 rounds): 11 classes, +58, no tokens. The local rounds resample the same open classes, and every tried candidate counts in later chances, so each round's bar rises.
- **Later the same day (the user's question: a class's known methods are tests too, not only its destructors):** the class test already renames every open slot of a class, so each slot whose method and signature are right is an independent check; but `Unknown_XX` slots, which cannot hit, still counted in C(n, k). `tier2_eval.py` now leaves them out by default (`--all-slots` keeps them), in the salted null too (418 classes x 1,000 salts; threshold still 1e-4). Every saved proposal rescored: 1 class more, Unknown715EF0Class -> ShipPositionalStateClass (3 of 6 slots, 9e-6; 3 of 21, 6e-4 before), applied as step `n2ko`: **4,826 on the order (confirmed 4,631, probable 195)**. `run_local.py`'s count fixed (lines ending in `ACCEPT`).
- **Calls:** `coordinator (D246)` with the user: a class's slots in the class test exclude `Unknown_XX` methods (chosen before any hash is read, the null on the same slots).
- **Measured, nothing to build (the base-override check):** an `Unknown_XX` method at a vtable index where an anchored relative has a name takes that name and signature (tier1a's template rule, `.work/vtcount.py`): 635 open slots get one template (425 more get conflicting ones, because tier1a's union-find over shared entries also joins unrelated hierarchies, e.g. the Policy / Expr `Evaluate` slots), but only 4 of them are `Unknown_XX` slots of classes with no anchor (3 classes: DirLockPacketClass, Unknown65B810ViewClass, Unknown68DC20Class), and none of those classes' 1,096 proposals hits a slot with or without them. Why: our source already names overrides after their base (so they are tested already), and tier1a used the rest on 2026-11-26; the `Unknown_XX` left are mostly new virtuals or non-virtual methods.
- **Vtable families fixed (tier1a, tier2_methods; workflow.md §3.6 (e)):** the one family over all indexes joined unrelated subclasses through a common base's first entries (every RefCountClass descendant at `Delete_This` [0]). Now `vt.families()`, per index: joined by an entry shared at j >= k, or below the length of the shortest vtable holding a shared entry (the owner rule, which keeps a base and a derived class that overrides every slot from k on). Measured (`.work/fam/measure.py`): groups whose anchored names disagree on the method 5 -> 0 (the 2 left differ only in retail's own signatures, `Print(const char *, int)` / `Print(char *, int)`); templates 1,060 -> 841; override groups for the method rounds 93 -> 98 (270 -> 279 slots; 91 unchanged, 2 borderline dropped: ShipPIPClass at [30], Starbase / ScriptedMovie view at [23]). The 21 tier1a hits applied before: 20 have their template under the new rule; the 21st (ComponentPositionalUpdatePacketClass::Get_Type) stands on its own hash test. tier1a rerun on today's state: 8 hits (the same under both rules: Render / Shutdown of the view classes, ChatBasicRequestPacketClass::Get_Data_Size, CordMgrTask's deleting destructor), applied as step `n2t1a`: **4,834 on the order (confirmed 4,639, probable 195)**.
- **For the user:** committed and pushed on `names/2026-11-26` (no PR); the method rounds (about 3 h each, up to 4) when the Mac is free.

### 2026-11-27 (08:55 PST, day; interactive session on run/2026-11-26-night): the exact build (D286): `build.py link --program client-exact` and the exact VC6 workspace, imagediff's masked figure; **1,296,330 of 8,642,625 client bytes in place (15.00 %)** for the exact build against 118,731 (1.37 %) for the one client build at 6464ec6d2; no reconstruction change

- **Asked:** the hurdles and open decisions of the exact image diff; then (the user) several builds, one as close to the original author's order and options as possible; whether the aux-data and dsp generators limit the thunk names or the link options; mask Net-7's edits and `.rsrc`; then (the user) mask only what can never be recreated (time stamps, author, checksum): `.rsrc` is retail's resources 100 % equal at retail's RVA, the CheckSum 0 in retail and ours, no author field (VERSIONINFO, the PDB path and the rich header are reproducible): the mask is the URL edits and the three link time stamps (744 bytes); #319 merged at the user's word.
- **Net-7 against EA:** the install's client.exe (249f8524) and ClientPOC_EA's (82663b2f) are both 8,642,625 bytes and differ in 11 `.data` ranges, 732 bytes, all URLs and hosts (`auth.east.ea.co` -> `play.net-7.org`, earthandbeyond.ea.com / store links -> net-7.org / enb-emulator.com); nothing in code, headers or `.rsrc` (`.work/exediff_ea_net7.py`). imagediff's `NET7_EDITS`; our source holds Net-7's strings.
- **The generators (D286's reasons):** auxroots.py's 13 classes (32 named client functions of ~19,900 thunks) take their names from `tools/re/auxroots_names.json` (Net-7 / C# names by structure; client.exe has no RTTI for them): a rename is an input edit, and the thunk hash check tests generated names as any other; what it fixes is the form (one class per compound vtable), revisit only if the hash check rejects one of its names. `CoSymbolPadType` is an enum: no linker symbol. dsp.py copied build.py's one client build (one library per app folder, `/incremental:no`): the limit was its table, not generating; the exact project's 761 sources in retail's order are best written by a tool.
- **Built:** build.py `client-exact` (PROGRAMS, `exact_order` / `exact_objects` from the ledger, `exact_inputs`: `build/res/client.res` and the lower-cased Miles library, converted by LIB /CONVERT in the VM and kept as `build/mss32/exact/mss32.lib`; the E: subst for the PDB path; a plain `link` leaves it out); dsp.py's `app\main\exact\main.dsw` (the EA library projects and a `main` with the sources in that order, one group, `client-exact`'s link line); imagediff `--exact`, `--client` EA's exe, the masked figure (744 bytes masked: the edits and the three link time stamps); tools/test_exact_build.py. The recipe is the image builders' `all` trial (binary.md §5.3, `.work/im9/trial.sh all`) made a program.
- **Figures** (libraries built at 6464ec6d2 plus this tool change): the one client build 118,731 (1.37 %), masked 118,731 of 8,641,881 (1.37 %); the exact build 1,296,330 (15.00 %), masked 1,296,211 of 8,641,881 (15.00 %); the best earlier trial 1,287,968 (14.90 %, binary.md §5.4). Against EA's client the masked figure is the same (checked on both builds). The exact build's headers: NB10 path retail's, `e_lfanew` 0x138 against 0x128 (the rich header's C++ count 1,008 against 1,054: §5.4's 47 code-less objects), `.text` 0x2000 longer.
- **Verified vs not:** `build.py build --pool 1` and both links (0 unresolved each); imagediff on both; `python -m unittest tools.re.test_imagediff tools.test_build_objs tools.test_dsp tools.test_linkgate tools.test_exact_build` OK. Not run: the exact workspace in the IDE (`msdev.py`), the exact build in the client (it is not a test target).
- **The 47 code-less C++ objects (binary.md §5.4, §5.5):** EA's Westwood source (Renegade, Generals, Zero Hour; an Explore pass, a textual release-preprocessor) leaves 1.5-2.5 % of a game project's .cpp files empty in release, of two kinds: whole-file `#ifdef WWDEBUG` / `_DEBUG` / `#if 0` (Renegade Commando's WOLDiags, netgraphs, dlgmpwolgoodies) and skeleton .cpp files that only include a template / inline header (Combat's statemachine.cpp, ww3d2's prim_anim.cpp); no precompiled-header sources in the game projects; VC6's class wizard is not the origin (its GUID guards and banners are only in the MFC tools and ww3d2's framgrab / intersec, and its .cpp keeps an out-of-line ctor / dtor). Added (the user): the EA library files empty in release in Renegade and Generals / Zero Hour whose headers we hold, Renegade's copies (wwlib refcount.cpp, surface.cpp; ww3d2 meshdam.cpp, prim_anim.cpp; Zero Hour's tgatodxt.cpp left out, in one tree only); they cannot move the count (an empty library member is never pulled). 28 app headers without a .cpp (real names, not generated, unknown_* or provisional) got skeletons; 15 compiled to a `<string>` / wide-ctype initialiser or code and were dropped (the 47 have none); 13 kept, each checked empty (no section but `.drectve`): average, duration, expr_lexer_match, expr_math_parser, gadget_collection_interface, graphics_settings, kv_accessor, land_lighting, network_ini, packet_data, relationship, string_value, ui_mfd_extended_context_base (ledger descriptions, D137 provisional). verify app / wwlib / ww3d2 0 errors, pairs_cmp against the commit before them: nothing gained or lost.
- **Retail's dialogs:** of .rsrc's 9 DIALOGs retail opens three (106 the options dialog at 0x846CA7, its one page 111 "Account" through the page table 0xBAF730, 112 the license at 0x847EAA), all reconstructed (optdlg.cpp, unknown_847d20.cpp); 104, 105, 107-110 (a developer launcher's character list / create, the server / client / debug tabs, an empty host) have no code in retail: compiled out or a shared .rc; possibly some of the 47, not named.
- **Figures after the files** (wt/EX, master fb6e641d1 + this branch): the exact build 1,320,562 (15.28 %), masked 1,320,429 of 8,641,881 (15.28 %, the same against EA's client); headers 3,901 of 4,096; rich C++ count 1,008 -> 1,020 of retail's 1,054 (the 12-for-13 explained below), C 204 against 201, cvtomf 10 against 11.
- **Calls (D246), the exact build's object set:** the app's, wlib's and wnet's objects and wwlib's rawfile.obj on the line (binary.md §5.3's set: retail's layout); every other Westwood library from its .lib. Leaving rawfile.obj (or wlib / wnet) off raises the figure (1,368,183, 15.83 %) only by cancelling the .text surplus: without rawfile the code after deffont sits -64 bytes from retail, with it +4,752 throughout, the surplus built up before deffont (+4,576 at 0x683940); the order is better with it (2,230 runs against 2,260). ww3d2 w3d_dep / txt and wwsaveload parameter are not retail objects (their credited addresses are generic small bodies inside app objects' runs; on the line they add 41 KB of .text). Superseded the same day: app only (af5274b12), app + wlib + wnet (5th commit). Retail's layout: all 199 wlib and 74 wnet exact functions sit in the padded, thunked app region; the other libraries sit packed in the library region but for a few inline / template functions and four whole objects (wwlib rawfile 26 / 26, ww3d2 w3d_dep 11 / 11 and txt 6 / 6, wwsaveload parameter 2 / 2), which on the line grew .text by 48 KB (0x6F15C5 against retail's 0x6E58DD: open). With wlib / wnet on the line .text keeps retail's order best (2,230 runs; app alone 2,466). An app-only link briefly made the default (af5274b12) and was corrected: its larger figure was a coincidence (wlib / wnet's padding cancelled the .text surplus, so the later sections landed at retail's RVAs; .text itself +4 KB). Trial links at this head: app + wlib + wnet + rawfile (the default) 1,296,406 (15.00 %); app + wlib + wnet 1,368,183 (15.83 %); app only 1,364,230 bytes in place (15.78 %, masked 1,364,091) and the file 8,642,625 bytes, retail's length; app + rawfile 1,320,664 (15.28 %); app + wlib + wnet + rawfile (binary.md §5.3's `all` set, measured there before every app object was on the line) 1,296,406 (15.00 %). Found through the 12-for-13 count: this worktree's wlib / wnet had only the main tree's copied .lib files, so exact_objects silently left their 13 objects out; it now stops on a missing object. With every object built the skeletons add 13 (1,008 -> 1,021 with wlib / wnet on the line; 1,020 with them as libraries, one wlib member unreferenced).
- **D287 (the user):** "retail" is either client.exe, EA's 82663b2f or the Net-7-era install's 249f8524 (720 bytes of URL strings differ, in 11 `.data` ranges): clientimage, auxextract, pseudocode and imagediff accept both; CLAUDE.md, binary.md, docs/README.md say so.
- **Shared tree:** week plan session 5 (EnB-S5) started at 08:30 in the main tree while this session worked there: this session's staged files sat in its index for some minutes (its verify of 09:14 may have compiled the 13 empty objects; none of its commits took them) before they moved to `.work/wt/EX`; the host ran out of memory once (the verify killed by Claude Code's reaper, not a failure); the user closed the desktop app, two old sessions, Chrome, 1Password, OneDrive; 70 orphaned tail / grep monitors stopped.
- **Calls (D246):** the exact build's object order is the ledger's per-object median (as the `all` trial's); objects with no own address go last; `client-exact` is never in a default link; the masked figure is printed beside the unmasked one, which stays the handoff's number until the user says otherwise.

### 2026-11-27 (04:05 PST, night; run 2026-11-26-night, week plan session 4, PR #319): stuck functions by the escalation with agy at its floor (Fable high standing in for agy Neon), the test plan's item 11 and B-29's case, the image's link questions and the auth product id's 218 copies: 16 functions made exact (28,608 bytes, companions included), one behaviour fix (a land vertex's normal: the length sum's association), one faithful client bug found and kept for the fork (an unmasked horizon read past the height map), test-plan item 11 live (UI-05 SAME, SP-05 PASS, B-03 / B-06 / B-12 / B-17 exercised); +46 pairs over the run's baseline, 0 lost outright, the D66 moves of the cordcon split for /accept-d66

- **Session** Opus coordinator, unattended (week plan session 4, D284), 19:15 -> 04:05; started clean (session 3's handoff present; #311, #315, #316 merged; #313 / #318 vessellaj's, not ours). run/2026-11-26-night from origin/master c35ef215a, baseline .work/imports.c35ef215a.json, plan log `.work/run-2026-11-26-night/plan.md` (calls c1-c13 there, briefs and per-builder notes in `reports/`); kinds C and D on `tools/2026-11-26-night` from master. Weekly meter 78 % -> 96 % at the handoff (floor 99 by 06:30, handoff at 96): 78 -> 85 in the first 72 minutes (5.8 points an hour with three Fable rounds starting, c4: Fable stops cut, two builders at a time after), then 1.4-2.3 an hour. Gemini week 31.4 % left: at its 30 % floor, no agy launch (c1).
- **Builders by kind and model** (tokens from the reports): A: A10 (Opus medium, ~90k), A11 (Opus high, ~150k); B: FB12-FB20 (Fable high, 0.17-0.45M each; FB16 ~3M input mostly cache), B19, B20, B21, B22 (Opus high, 0.12-0.29M); C: CS8, CS9 (Opus high, 0.33M, 0.2M); D: IM9, IM10, IM11, IM13 (Opus high, 0.14-0.36M), IM12 (Opus medium, ~0.13M); A12 (Opus high, ~0.17M, no VM); Sonnet: landers L1-L13, checkers hc15, hc16 (cut short), hc17, hc18, hc19 (the handoff), doc-filer, the pad sweep.
- **Behaviour bugs fixed** (address: what a user saw; test-plan case):
  - 0x46F120 LandClass (the land's horizon normals): the three-term length sum associated (Z²+Y²)+X² at the corner and (X²+Z²)+Y² at the two column sites where the client does the reverse: the last bit of len2, on a near tie another normal index in +0x1E4 (a vertex lit with a neighbouring normal) (B22). B-29, exercised by the new SP-12 (`pldcheck.py`, the client's own .pld): retail run to run equal on all 8 planet maps, ours equal to retail before and after the fix (no near tie flips on the shipped maps) (CS9).
- **Faithful client bug kept** (for the fork): 0x4733C0's +x horizon scan takes its first sample at x = i + 1 unmasked: at the last column of rows 254 / 255 it reads heights[Count], heap slack inside Load_PGM 0x4637C0's aligned block that is never written: six edge cells of +0x1EC..+0x1F8 differ run to run on retail itself (a vertex at a map's wrap seam lit differently from one load to the next). Ours reproduces it byte for byte; kept (as B-23). Fork: zero the buffer's tail (the floor value); a 64-bit port aligns with uintptr_t. B-30 (A11).
- **Retail against ours (kind C):** test-plan item 11 (CS8): UI-05 ui_cargo_equip SAME (6 packets, 14 / 14 shots, draw logs, audio; B-06 and B-17 exercised); _sb_manufacture_exit (B-05) RETAIL-UNSTABLE in the hangar's random audio only, shots identical; SP-05 sp_starmap PASS (space_entered 1-2 cells = how the run starts, retail too; galaxy_zoom_in retail-unstable; B-03 exercised, B-12's texture counts identical: d3d8shot's new texture_life block); B-07's nine gaps named by scenario. SP-12 / B-29 (CS9) above. Tools: d3d8shot texture_life, texlife.py, pldcheck.py, five scenarios; tool tests OK.
- **The image (D, IM9):** binary.md §5.7: retail's link held 273 +- 3 more external symbols than the `all` trial (the thunk table's split pointer pinned by the boundary names; about 200 are unreferenced externals, retail's .data 6,208 bytes larger; only ~1.1 % of thunks depend on it); cordcon's missing CRT zero slot is two objects (data contributions padded by S/5; the instantiation block ends the object at 0x84F640): CordChannelClass and its pool split into app/wwudp/unknown_84df30.cpp (c5, D66 moves); the one client build's object order is LINK's breadth-first first-reference walk from _WinMain@16 (651 / 651 predicted; app.lib's member order plays no part). binary.md §5.8 (IM10): "2184" is the auth product id (read only by Fetch_EA_Ticket 0x76A7B0 and ui_registration's RegistrationGameId); 221 of retail's 760 app objects open their .data with an unread file-static pointer to it; IM12 put it in app/shared/auth_product.h (D137 interim, c14 / c16), included by 219 objects on blank lines (0 / 0 pairs; imagediff 118,709 -> 118,426: the .data RVA shift of a build whose .data is not in place). §5.9 (IM11): retail's full link had 46,082 +- 3 publics; its unreferenced data (9 emote-table copies, 6 orphan `__FILE__` literals, 9 .bss gaps) and at least ~95 externals left. §5.10 (IM13): the 9 emote-table copies are static arrays of pktriggeremote.h, which emote_data.h includes (9 / 0 / 0 once co_data.cpp's stray include goes): queued for session 5 (c18). imagediff of the one client build: **118,372 of 8,642,625 client bytes in place (1.37 %)** at 9acaf6e5d (hc19; 118,709 at b70d2be6e before the auth product header** (118,647 / 1.37 % at c35ef215a).
- **behaviour.tsv:** 340 rows (35 added this session: 31 codegen only, 1 bug fixed (0x46F120), 1 faithful client bug kept (0x4733C0, B-30), 1 no behaviour difference (0x470F80's indices), 1 open (0x46F120's operand order, codegen)); the two parked field-offset functions 0x470F80 and 0x796440 codegen only, proved by execution (A12: our object and the client bytes in an x86 / x87 interpreter, every call and non-stack write equal; the field-offset rows of explain.py were window slips)
- **Bytes:** made exact (16, 28,608 bytes): 0x812390 (5,360), 0x6E2CC0, 0x6CDBC0, 0x760770 (+0x47D010), 0x6A0590, 0x550A10, 0x55D060 (+0x44D580), 0x63AC60, 0x84AAD0, 0x7AD850, 0x6C1500, 0x565390, 0x5CE830 (A10's duration.h move), 0x6BF330 (FB12's friend line). By model: Fable high 14 + 2 companions of 18 functions tried (FB12 2, FB14 1, FB15 1 + 1, FB16 2, FB17 1 + 1, FB18 1, FB19 2, FB20 2; FB13 0x46F120 321 -> 89, FB15 0x693E70 and FB18 0x6366A0 parked), Opus 1 (A10). Cut: 0x46F120 321 -> 60 (FB13, B22), 0x596770 69 -> 11 (FB8, session 2's, landed: c2), 0x6D5170 53 -> 2 (B21), 0x44C900 88 -> 3 (FB17), 0x7B9DC0 21 -> 19 (B20). B19 / B20: siblings.py's `[early]` flag pointed at nothing in 12 parked functions (the exits already the client's).
- **Pads (D279):** the handoff sweep at 468f4ef10 (Sonnet, --hold --pool 1): aux pad 62 -> 55 (no value keeps all five watched constructors exact; 0x7014B0 exact at none; 55 = 4 / 5), send pad 58 -> 18 (two isolated values, 18 and 54, with 0x758210 / 0x702240 / 0x74D990 all exact), b70d2be6e; the sweep +6, 0 lost; verify 0 errors; pad-held left: co 0x7014B0; after the auth product header a second sweep at 8f36ea7eb: aux pad 55 -> 52 (52 = 4 / 5, no full window), send pad 18 -> 14 (window 13..15), 9acaf6e5d, +6 regained, 0 lost
- **Calls (D246):** c1-c18 in the plan log; among them: c1 agy at its floor, Fable high stands in for the agy round (provisional); c2 wt/FB8 landed (session 3's c31); c3 FB14's early-exit form as a lever (spent: no hit); c4 the burn paced; c5 the cordcon split; c6 / c7 / c8 / c10 / c11 / c12 / c13 provisional views, accessors and budget devices (FontSys +0x254 / +0x2B4 / +0x430 views, HeightFieldClass::Get_Scale, 0x550A10's two dead finds, 0x44C900's 72 dead size() reads, 0x63AC60's empty loop, 0x7AD850's eight dead reads); c9 shiputils' redundant prototype dropped (0x812390 a declaration-count tie-break: a §4 watch, not pad-held); c14 / c16 the auth product header; c15 emucmp (A12's execution check) to §4 Tools; c17 0x565390's four dead size() reads (D272); c18 the emote-table header for session 5.
- **Traps filed** (6429bd33c and 42c49e654, 304c17a0c): 29 + 7 (FB19) in workflow.md §3.1.2 / §3.6 / §3.7 / §3.9 and the pacing skill; §4 pruned (24) and extended (8).
- **Verified vs not:** every landing's verify and link check; hc15 (d213f7216) clienttest 102 / 102, udpreplay alex3 usual, handshake 54 / 54, e2e 25 / 25 PASS; hc17 (54e84e8e5, after the land fix) e2e 25 / 25 PASS, 24 / 25 SAME against retail (world_entry's turning home planet, the wall clock); hc18 at b70d2be6e after the first pad sweep (e2e 25 / 25 PASS, 24 / 25 SAME: world_entry, the wall clock); hc19 at 9acaf6e5d, the handoff head (every library fresh; link 0 unresolved, clienttest 102 / 102 trace equal, udpreplay alex3 usual, handshake 54 / 54; e2e 25 / 25 PASS, 23 / 25 SAME: play1_p52 15 cells (the known playback race) and world_entry (the wall clock)). CS8's and CS9's live runs on retail and ours. Not run: ours of item 11 after the later landings (CS8's hold scripts; session 5).
- **After the handoff (no VM, to 06:15):** A13 and A14 (parked functions with few callees, 1,000 bytes and more / below, checked for behaviour by execution with A12's emulator; attempts rows on wt/A13, wt/A14): session 5's recovery lands their rows on the run branch.
- **For the user:** 1. **This PR needs** `/accept-d66 SHA` and `/verify-approved SHA`, SHA being this PR's head as the vc6-verify comment names it:
   - D66 (v) moves: the 15 cordcon pairs now held by app/wwudp/unknown_84df30.cpp (CordChannelClass and its pool split out of cordcon.cpp on the client's CRT padding and instantiation-block evidence, IM9A); D66 (i) shared holders: 0x84EE90 (cordcon -> unknown_84df30), 0x42D050 (ui_group, FB8).
   - /verify-approved: tools/re/auxroots.py (the handoff's D279 pad sweep: aux pad 62 -> 52, send pad 58 -> 14, in two sweeps).
   - No accepted-corrections.json change this run: no corrections PR.
2. **The tools PR #326 (tools/2026-11-26-night) needs** `/verify-approved 23503142407d194a6b3befced7bbf24bd10b2625`: d3d8shot's texture_life, texlife.py, pldcheck.py, five scenarios (sp_starmap, ui_cargo_equip, _sb_manufacture_exit, sp_land_pld, sp_land_pld_all), test-plan item 11 and the ledger rows B-03 / B-05 / B-06 / B-07 / B-12 / B-17 / B-29 / B-30, binary.md §5.7, §5.8, §5.9 and §5.10. Frozen: no further push.
3. **A link-order choice for you** (IM9, binary.md §5.7; the one client build's options did not change): our object order is LINK's breadth-first walk from _WinMain@16 (app.lib's member order plays no part). Retail's order needs either an `/include:` list in retail's order (a link option: 99.1 % of objects in order, +1,133 bytes in place) or the same lines as `.drectve` directives in main.obj (no link option, 645 lines of non-client source).
4. **The escalation this week (c1, provisional):** the Gemini week reached its 30 % floor, so no agy Neon round ran; Fable high took the round agy would have had (14 of 18 functions exact). Say if you want the agy round kept for after the Gemini reset instead.
5. **The baselines store** (`C:/EnBDevelopment/baselines`, uncommitted, as sessions 2 and 3's): this run added retail sp_starmap, ui_cargo_equip, _sb_manufacture_exit 3 runs each (156 MB, plus 344 MB of .staging logs): commit and push them with the earlier ones, or say to drop them.
6. An empty `C:\c` folder was left by a path conversion (the classifier refused its removal): delete it.
7. Nothing for progress.md §3.

### 2026-11-26 (evening; review session on a Mac, branch names/2026-11-26): the thunk-order names reviewed (HANDOFF.md brief A) and the review's rules built into the tools: the density model, anchor grades (4,519 confirmed, 197 probable of 4,716 on the order), the salted null; 248 of 257 class renames stand alone, 9 weak; then the local model's first rounds (10 classes, 4,764 on the order, 4,569 confirmed) and the unattended runner; no reconstruction change

- **Session** Fable 5.2 with the user (no model rounds, local compute only; no VM, no build). Brief A asked for a read-only review; the user then asked for its recommendations to be implemented.
- **Findings (binary.md §5.11, "The review"):** (1) the buckets [6856, 8192) are unsplit and hold double (2.45 slots per bucket against 1.20 / 1.23): every chance there was 1.84x optimistic and windows across the boundary were interpolated wrongly; (2) the hits file's `chance` is after selection (sum 0.6 over 1,450 hits) while tier1c's single-slot kinds run at 8-27 % null; (3) 2,791 base names and 479 propagated ones became anchors by lying in their window, never tested against a near part; 5 `Unknown` names were anchors (0x40158C, 0x401686, 0x403193, 0x40434F, 0x40E534); the 8 anchors lost along the way were all such base names; (4) the cross-class null is a search, not a null (its hits are siblings' true names).
- **Built:** `gapguess.py`: `prob()` / `near_part()` on the mass axis (an unsplit bucket counts twice), `Unknown` names out of the run, anchor grades (only confirmed anchors bound windows; the state gains a `grade` column); `permnull.py` + `tier2_eval.py --perm K --fwer F`: every candidate + two salt characters, K salts; `rescore.py`: each accepted rename with its own slots left out, the candidates tried counted (round 1's 291k tokens, the 1.86M dictionary); `export.py` writes the verdicts into class-renames.tsv (`near_alone`, `tries`, `chance_alone`, `verdict`) and regrades the state; tier1c's shifted null keeps its density region.
- **Measured:** the salted null (373 classes x 1,000 salts, 9.5M candidate draws): the modelled class chance is conservative, not optimistic (0.06-0.21x the nominal rate from 1e-3 to 1e-6); at 1e-4 the expected false classes per run are 0.008, so 1e-4 stands. Leave-one-out near coverage of the confirmed anchors: 99.7 % split, 98.8 % unsplit at equal chance. Re-score: 248 renames keep (expected false among them 6e-4), 9 weak: MessageFilterClass -> Subscription, LoginGalaxyClass -> GalaxyInfoClass (1 of 4 anchors near without its siblings), NLPLexiconClass -> NLPLexicon, LandPatchRecordClass -> DecorationStruct, FontManagerClass -> FontManager, LookupTableManagerClass -> LookupTableClass, OrbitalObject -> OrbitalObjectClass, GadgetListManagerClass -> GadgetListManager, SoundDefClass -> SoundDefinition.
- **Found on the way (not applied, for brief B):** HtmlViewClass -> `HTMLViewer` (a salted candidate, `HTMLView` + `er`, hit 5 of 21 slots with constructor and destructor at 1.5e-11); TextCursorClass -> FontSysCursor (3 of 9, 8e-6) and SlotDataShortcutGadgetClass -> SlotDataShortcutGadget (3 of 10, 4e-6) accept on the regraded state; the cross-class hit StringValueClass -> KVStringAccessorClass (1.2e-7) is a candidate, not accepted.
- **Calls:** `coordinator (D246)` in the user's session: an anchor bounds windows only when confirmed; the grades' rules (gapguess.py's comment: single-slot weak kinds, one-anchor renames, untested names outside their near part, rescore's weak renames); `Unknown` names are never anchors; the class threshold stays 1e-4 against the salted null; builders take class-renames.tsv's `keep` rows only.
- **The local model (the user's request, later the same evening):** another session tuned a local server (Qwen3.8-27B Q8, 16 parallel requests, `http://127.0.0.1:8080`). Built: `tier2_local.py` (class candidates), `tier2_methods.py` (method names for `Unknown_XX` methods of confirmed classes: override groups confirmed, single slots probable), `round_local.py`, and `run_local.py`, the unattended coordinator (a script: the model only proposes). Measured: class pilot 23 of 42 round-3 names recovered at 6 samples with thinking off (13 at 1 sample; thinking `low` 16 at 12x the time); class round `local1` over 454 open classes: 10 classes accepted at 1e-4 (expected false 0.006), 8 of them new, HTMLViewer among them; method pilot 35 of 80 hidden names recovered, 21 in the first 4 candidates; method trial on 240 targets: 13 single-slot hits where the null expects 1.9 false. Applied by `run_local.py --prefix n1 --pending local1` (settle +3, `local1` +45): **4,764 on the order, 4,569 confirmed, 195 probable**.
- **Trap found (for workflow.md §3.6, Thunk-order names):** `tier2_eval.py` reads every file under `proposals/`, METHOD lines included, and its old method rule emitted every single-slot near hit with no threshold: scoring a class round applied 32 method names from the method trial's file. Caught by a dry run, the data rebuilt from the committed state; the rule is now behind `--methods` (off), and `tier2_methods.py` is the only scorer of method names.
- **Calls (the local rounds):** a single-slot method name from a model's list is probable, never confirmed (`t2-lmethod`, and the older `t2-method`); the single-slot rule tests the first 5 candidates of each round at candidates x forms x prob <= 0.03; local proposals are tracked like the cloud ones (they are what was tried and count in every later chance).
- **Verified vs not:** `export.py` run twice gives the same files; `mangle.py` and `permnull.py` self-tests; `loop.py`, the class round and the apply path through `run_local.py`; the method path through `score` (its apply shares the class rounds' code but was not run on method guesses). Not run: classsearch2's dictionary path, `tier1a.py` after its edit, anything on Windows.
- **For the user:** nothing committed (the working tree holds the tools, the proposals `local1` and `mpilot`, and the regenerated docs/data); brief B (`tools/re/thunknames/HANDOFF.md`) is a runbook for a smaller model: one command, `run_local.py --prefix n2`.

### 2026-11-26 (18:45 PST, day; run 2026-11-26, week plan session 3, PR #311): behaviour first (the NOT EXACT entries never checked, the standing audits rerun with listings, a new jump-table audit, the test plan's retail-vs-ours differences traced to the client), the test plan's P0 cases SP-01 to SP-03, UI-01, UI-02 and AU-01 live, the image's last CRT initialisers: 32 functions made exact (55,472 bytes, companions included), six behaviour fixes (camera matrix row order, a combo box's Init argument, a registration table's end, a request packet's lifetime, Delta ID order), the default replay set 25 / 25 SAME against retail at ceb43bb09; +39 pairs over the run's baseline, 0 lost outright beyond five D240 and the D66 moves / shared holders the PR's /accept-d66 covers

- **Session** Opus coordinator, unattended (week plan session 3, D284), 07:15 -> 18:45; started clean (session 2's handoff present; #308, #309, #310 merged). run/2026-11-26 from origin/master 3a69e9d20, baseline .work/imports.3a69e9d20.json, plan log `.work/run-2026-11-26/plan.md` (calls c1-c31 in `calls.md`, briefs beside them); kinds C and D tools on `tools/2026-11-26` from master. Weekly meter 60 % -> 78 % at 16:39 (floor 78, cap 80; 1.9 points an hour). Gemini: 5h windows spent twice (reset 12:25), week 78.8 % -> 30.6 % left.
- **Builders by kind and model** (tokens from the reports / agy streams): A: A1, A3, A9 (Opus medium, 0.15-0.18M), A2, A4, A5, A6, A7, A8 (Opus high, 0.15-0.28M), AT1 (Opus high, ~0.24M, tools); B: B14, B15, B16, B17, B18 (Opus high, 0.16-0.4M), FB9, FB10, FB11 (Fable high, 0.33-1.1M), GN13-GN21 (agy gemini-4-neon-high, 0.36-0.9M total tokens each); C: CS5, CS6, CS7 (Opus high, 0.25-1.1M); D: IM8 (Opus high, ~0.45M); Sonnet: landers (13), checkers hc10, hc11, hc12, hc13 (the handoff), doc-filer, GV13 (verified GN13's uncommitted cuts after its timeout).
- **Behaviour bugs fixed** (address: what a user saw; test-plan case):
  - 0x7987F0, 0x7981B0 CameraController02Class: each row of the frame * offset products summed (M00X + M02Z) + M01Y where the client sums (M02Z + M01Y) + M00X (VC6 orders the row by how the vector was built): last-bit camera positions, which in 0x7981B0 could flip the nearer-candidate choice on a tie (A3, A5). B-26: needs a new case (the camera module's position bits against retail at a fixed seed).
  - 0x5789E0 UIComboBoxClass: Init 0x5790C0 got the owner where the client passes its SClient parameter (Init tests it for NULL; every game caller passes a live SClient: nothing visible) (A4, found by the args audit with listings). B-24: UI-04 / UI-05.
  - 0xB85F08 RegistrationPages[24]: ended with two "None" pointers where the client has NULL / NULL (state 0x18 returns before reading it: nothing visible) (A2, behaudit data). B-25.
  - 0x58FBA0 UIFriendsClass: the friends request packet (0x18) destroyed at the block's end where the client destroys it right after Send_Packet (memory lifetime only) (B17). B-27.
  - 0x585090 ui_cpit's initialiser: the Delta globals' ID numbers from the counter 0xBE3B44 in another order than the client's (unique, compared for equality only) (A8). B-28; the same fix for ui_line_display's 0x5AA540 / 0x5AADA0 (A8: the mission classes parsed before the skill's, a new aux_mission.h split by auxroots.py's NESTED_SPLITS) landed at the handoff (c31).
- **Retail against ours (kind C):** SP-01 sp_gate (stargate jump), SP-02 sp_land (landing and take-off), SP-03 sp_dock: packets SAME, the cameras' held places SAME per frame (camtrack.py), the warp camera's two kinds of end seen on both clients; B-01 / B-02 not reachable on the local Net-7 (no CAMERA_CONTROL 1 on a landing: §4 Tools, antprox) (CS5). UI-01 ui_charcreate: the stored character equal to retail's (48 rows in 9 tables), B-04's voice lines in order, B-14 confirmed; UI-02 ui_account: packets SAME over every back-out (CS6). AU-01 over the stored sets: default 22 SAME, the rest RETAIL-UNSTABLE or playback timing; the login greeting (time % 3, 0x5ADA50) now one random set (CS7). CS6's two candidate differences (the narrator's eyes on code_back, the hangar ambience rate) traced to exact code: retail's own spread and a longer dwell (A6). Tools: camtrack.py, e2e --db-snapshot schema, audio events, db dumps compared, warp_kind; 395 tool tests OK.
- **Audits (kind A):** behaudit all at the head twice (A2 morning, A9 afternoon on a fresh build with listings): 0 open rows beyond the known; the args check with /FAs listings (A4: 3,444 unproven rows -> 2,411, one wrong argument found); a new `tables` check (A7: objmatch masks jump tables; 224 exact functions with 247 tables, 0 wrong bodies); the rep-prefix and ledger-fallback fixes (AT1). 17 never-checked NOT EXACT entries in seven files: all codegen only, ten stale comments removed (A1, A3).
- **Bytes:** made exact (32, 55,472 bytes): 0x7987F0, 0x545190, 0x5458B0 (+0x5466A0, 0x546710), 0x5443F0, 0x5F3770 (18.8 KB), 0x726100, 0x5946D0, 0x5789E0, 0x80CA30, 0x4691D0, 0x783B50, 0x74CA90, 0x586F60, 0x534CA0, 0x58FBA0, 0x5913E0, 0x5439F0, 0x545610, 0x7436A0, 0x544D80, 0x58AE90, 0x61A4D0, 0x5C25C0, 0x446E60, 0x75BB50 (+0x48E910), 0x5404E0 (+0x531590), 0x547FD0, 0x6661F0. By model: agy Neon 15 + 2 companions (GN15 0x5F3770, GN16 2, GN17 2, GN18 0x7436A0, GN19 2, GN20 3 + 0x48E910, GN21 3 + 0x531590), Fable high 4 (FB9 0x726100, 0x5946D0; FB11 0x783B50, 0x74CA90), Opus 11 (A3, A4, B14 3 + 2 companions, B16 2, B17 2, B18 1). Cut: ui_registration 0x5FBD30 691 -> 72 and 0x600000 302 -> 167 (GN14 then FB10), 0x7981B0 raw 42 -> 4, 0x6D64C0 155 -> 145, 0x84BE60 32 -> 23, 0x79BFC0 6 -> 4; GN21 (agy Neon) made 0x5404E0 (+ companion 0x531590), 0x547FD0 and 0x6661F0 exact at the end.
- **The image (D):** app CRT initialisers 942 -> 940 = **retail's count** (ui_mfd_extended_context_base.h; WinMain compiled inside main.cpp's object with the four generators in unknown_4441e0.cpp: D66 moves and five D240 crediting losses on the client's main.obj run and CRT table; the g_assert statics). Measured: CRT zero slots are per-object padding after objects with two or more XCU entries; object order = the project's source folders, alphabetical inside (bounds 86 of 108 unknown_* names); thunk table in LINK's hash order, retail ~260 more externals; trials without .rsrc 15.05 % (binary.md §5.6). imagediff of the one client build: **118,648 of 8,642,625 client bytes in place (1.37 %)** at a13d03491 (hc14; 119,005 at session 2's end).
- **behaviour.tsv:** 305 rows (81 added this session: 70 codegen only, 8 bug fixed, 1 false (0x7058C0, a misplaced deleting-dtor credit), 2 open: pkmessageline's duration.h `__FILE__` placement, 0x7981B0's A3 row superseded by A5's fix)
- **Pads (D279):** the handoff sweep at 6dd0dd892 (after c31's landing; the earlier one at ee4040aee, reverted under c30, is superseded): aux pad 60 -> 62 (window 60..63 and 0, all five watched co constructors exact), send pad 57 -> 58 (window 55..62; 0x758210, 0x702240, 0x74D990 exact), a13d03491; verify 0 errors, 0 pad-held
- **Calls (D246):** c1-c31 in `.work/run-2026-11-26/calls.md`; among them: c11 / c25 / c26 / c30 held three client-evidenced commits and the pad sweep off the PR so it could pass by itself, reversed by c31 (the user at 16:41: finished work goes in the PR; they landed at the handoff: D66 moves, shared holders and five D240 entries, so the PR waits for the corrections PR and /accept-d66); c5 / c16 / c17 / c21 client-evidenced forms (the matrix row order, the jump-table case order, ClientClass's Vector2 members provisional, the ellipsis objects); c23 0x600000's eight D272 reads (the bytes decide); c26 0x5C25C0's site-local volatile read as a provisional device.
- **Traps filed** (5574f23d9 and the handoff's doc commit): 17 in workflow.md §3 (§3.1.2's register / inline-budget / frame / constructor classes, §3.4, §3.7, §3.9), §4 pruned (~25) and extended (12), test-plan §5 ledger B-24..B-28.
- **Verified vs not:** every landing's verify and link check; hc10 (e89b24c6e) 25 / 25 PASS, 23 / 25 SAME; hc11 (ceb43bb09) 25 / 25 PASS, **25 / 25 SAME**; hc12 (523963ed2) 25 / 25 PASS, 24 / 25 SAME (play1: the known playback race); hc14 at a13d03491 after the pad sweep (every library fresh; link 0 unresolved, clienttest 102 / 102 trace equal, udpreplay alex3 usual, handshake 54 / 54; default set 25 / 25 PASS, 24 / 25 SAME: play1, the known playback race (CLIENT_CHAT_REQUEST x1 / x2), its draw log RETAIL-UNSTABLE); CS5 / CS6 / CS7's live runs on retail and ours; tool tests 395 OK (tools/re's own 171: 2 pre-existing objmatch failures). Not run: B-01 / B-02 live (not reachable on the local server); a client run of the Delta ID order fix (no visible effect).
- **For the user:** 1. **The corrections PR first** (D268: accept-corrections-run-2026-11-26, opened by `run_branch.py ready`): five D240 entries 0x4442C0, 0x444380, 0x445260, 0x445300, 0x445540 (WinMain compiled inside main.cpp's object: identical bytes, a crediting loss). Merge it, then this PR re-verifies.
2. **This PR then needs** `/accept-d66 SHA` (D66 (v) moves 0x526DE0, 0x4441E0, 0x444200, 0x444220, 0x444240, 0x4E93B0, 0x4E93E0; D66 (i) shared holders 0x48C500 / 0x510CC0) and `/verify-approved SHA` (tools/re/auxroots.py: the pads and A8's NESTED_SPLITS), SHA being this PR's head as the vc6-verify comment names it.
3. **PR #315 (tools/2026-11-26) needs** `/verify-approved c17d3d39e1f404dda5ab869c44dc59cfad76b8e2`. docs/test-plan.md is edited there (§7 rows 9 / 10) and here (§5's ledger B-24..B-28): the second to merge takes both sides.
4. **The baselines store** (`C:/EnBDevelopment/baselines`, uncommitted, as session 2's): this run added retail sp_gate 6 runs, sp_land 3, sp_dock 3, ui_charcreate 3 (with db-created.sql), ui_account 3 (about 446 MB): commit and push them with session 2's, or say to drop them.
5. Nothing for progress.md §3.

### 2026-11-26 (14:30 PST, day; interactive session on a Mac, branch names/2026-11-26): thunk-order name recovery: 2,797 -> 4,720 slots on LINK's order (retail-exact decorated names), 257 class renames confirmed (1,503 slots) plus 422 other per-slot corrections, two renaming bugs found and fixed, the tools tracked as `tools/re/thunknames/` with the state in docs/data; no reconstruction change

- **Session** Opus 5.5 with the user on a Mac (no VM, no build: names can be found here, not verified), from IM3's `namecheck.tsv` (§5.2) and a round-1 dictionary search done earlier the same morning on Windows (`.work/names` bundle). Model use the user approved: a 20-class Haiku / Sonnet pilot, then Sonnet for 298 and 414 classes (36 agents, about 2.3M tokens); local compute unlimited.
- **Method and results:** [binary.md](binary.md) §5.11, [tools/re/thunknames/README.md](../tools/re/thunknames/README.md). Each proposed name is tested against its slot's window and near part; accepted at modelled chance < 1e-4 against a null (random names, a shifted window, or 300 other classes' candidates); every hit cascades. Steps: tier 1 without a model (vtable relatives +21, `Class::Method` strings +11, convention variants +266), Sonnet class names (+85), propagation, then the two bug fixes and their re-scoring of the saved proposals (+450, +388), Sonnet round 3 (+225). Retail's spellings: `<X>Interface` for the UI screens, `Class` dropped in many app classes, abbreviations spelled out, `GPS` / `PIP` / `MFD`.
- **Bugs found (workflow.md §3.6, Thunk-order names):** the class rename missed names after `??0` / `??1` / `??_G` / `??_E`, and class names after their type code (`PAVFoo@@`): both from one boundary pattern copied into three scripts; now one module, `mangle.py`, with a self-test (which also caught a third case: a method named like the class). The cross-class null's sample used Python's randomized `hash()`: made deterministic, it shows 2 null hits under 1e-4 in 5 seeds (StringValueClass / KVStringAccessorClass 1.1e-7, DeltaClass / DeltaItem 1.9e-6).
- **Data (tracked, generated by `export.py` / `loop.py --write`):** `docs/data/thunk-names.tsv` (the state), `thunk-name-hits.tsv` (1,450 accepted hits in order), `class-renames.tsv` (257 renames: confidence A 241, B 2, C 14; 2 split suspects). Model proposals in `tools/re/thunknames/proposals/` (12,546 class candidates).
- **Calls:** the acceptance threshold and the null are left to the review (the user), not recorded as a decision; `propagate.py` now skips a rename when an anchor still spells our class (ProjectorManagerClass, RawPacketClass); the hit SlotDataShortcutGadgetClass -> SlotDataShortcutGadget found by the ported tools is left for the next session.
- **Verified vs not:** on the branch from a clean state: `gapguess.py state` 4,720, `loop.py` settles with 0 new hits, the saved proposals re-score, `mangle.py`'s self-test. Not verified: anything on Windows (no build, no symbols.json regeneration); 8 anchors of earlier steps are off in the final state (in the review brief).
- **For the user:** the review (`tools/re/thunknames/HANDOFF.md` brief A), then the continuation (brief B); the PR waits until both. The Mac VM tools are on their own branch, `mac-parallels-vm-tools` (pushed, no PR).


### 2026-11-26 (06:15 PST, night; run 2026-11-25-evening, week plan session 2, PR #308): behaviour first (the last functional / D64 entries, the partial queue by the escalation order the user set at 19:40), the test plan's M1 captures and verdicts, the image's CRT initialisers: 24 functions made exact (45,280 bytes, companions included), one behaviour fix (the equipment pip's orbit camera sums), two faithful client bugs recorded for the fork, the default replay set 25 / 25 SAME against retail in one run (23-24 / 25 at the end: the three timing-sensitive scenarios vary run to run), Next Target shown to be the client's; +24 pairs over the run's baseline, 0 lost outright beyond four D240

- **Session** Opus coordinator, unattended (week plan session 2, D284), 19:15 -> 06:45; started clean (session 1's handoff present; #306 and #307 merged by the user; #298 green with the user's /accept-d66, merged by the coordinator at 19:18, f45938332). run/2026-11-25-evening from origin/master f45938332, baseline .work/imports.f45938332.json, plan log `.work/run-2026-11-25-evening/plan.md` (calls c1-c30 in `calls.md`, briefs beside them); kind C on `tools/2026-11-25-evening` from master. Weekly meter 42 % -> 60 % at 04:45 (floor 60, cap 62; 1.9 points an hour). The user, by Remote Control at 19:40: escalation order Opus medium -> Opus high -> agy Neon -> Fable high (no Opus max round). Gemini: a new agy week arrived at 23:26 (99 % left; 5h windows spent twice).
- **Builders by kind and model** (tokens from the reports / agy streams): A: A1, A2, A3 (Opus medium, 0.11-0.25M); B: B7, B13 (Opus medium, 0.18-0.2M), B8, B9, B10, B11, B12 (Opus high, 0.25-0.45M), FB4, FB5, FB6, FB7, FB8 (Fable high, 0.3-0.9M), GN6-GN12 (agy gemini-4-neon-high, 0.33-0.88M total tokens each); C: CS, CS2, CS3, CS4 (Opus high, 0.3-0.6M); D: IM7 (Opus high, ~0.7M); Sonnet: landers (10), checkers hc5, hc6, doc-filer, pad sweep.
- **Behaviour bugs fixed** (address: what a user saw; test-plan case):
  - 0x542A10 ShipEquipPipClass: the orbit camera's six Translate rows summed (m2z + m1y) + m0x where the client sums (m0x + m2z) + m1y (W3DView's to_object form): a last-bit difference in the equipment pip's camera while the ship is dragged (FB6, Fable high). B-22: UI-05.
  - IM7's five objects (loadingview, unknown_644e50, unknown_646170, udp.obj, fp_ita) ran a PermStringInit nifty counter the client's objects do not: no visible effect (the table is built earlier). Needs the CRT census case (binary.md §5.5).
- **Faithful client bugs kept for the fork (B-23):** 0x7D4E30 Add_Param reads `*Query.rend()`, the VC6 string's refcount byte `_Ptr[-1]` (UI-12); 0x81AEB0 sorts guild members with wcscoll on narrow strings (two bytes at a time, may read one past an odd-length name; UI-13).
- **Retail against ours (kind C):** default replay set at b2630a8bd **25 / 25 SAME** in one run (hc6; session 1 22 / 25); at the final head 24, 23, 23 / 25 in three runs (hc7, hc9: play1, play1_windows, world_entry with a different first difference each run: c29). Station and space sets live against the store recaptured with the input cut (CS3): every scenario PASS, every DIFF retail's own variation (RETAIL-UNSTABLE now its own verdict, CS2), the server's job board, random idles / ambient, or timing. sp_combat passes on retail (the store's hotbar is shortcut.ini's) with a PDA-dragged Rally / Repair Equipment step. Next Target after a kill (CS4, sp_nexttarget): the client's rule in 37 of 37 runs (hulk first iff within ~218 of our ship); ours' higher rate follows where the mob dies (antprox's placement path for ours: §4 Tools). Tools: baseline.py RETAIL-UNSTABLE (exit 4), packets / audio leave-one-out, sound families, slices cut at the next input, messages.log filtered over 1 MB, `capture --set` argparse fix; e2e tick_input; 366 tool tests.
- **Bytes:** made exact (24): 0x65CCD0, 0x842A60, 0x63F490, 0x640F50, 0x63E930, 0x68CCC0, 0x576AC0, 0x5B5320, 0x61DF80, 0x561030 (+0x561B80), 0x7D4E30, 0x42D050, 0x447E20, 0x5C77A0, 0x665F20, 0x521C10 (+0x47D010), 0x542250, 0x542A10, 0x6FDBD0, 0x5821C0, 0x7E6860, 0x6BCFB0. By model: agy Neon 16 (GN6 1, GN8 3, GN9 5 and GN10 5 with a companion each, GN11 1, GN12 1), Fable high 3 (FB4 0x68CCC0, FB6 0x542250 / 0x542A10), Opus 5 (A1 0x6BCFB0, B7 0x842A60, B8 0x42D050, B10 0x7D4E30, B13 0x7E6860). The escalation measured (D285's order): of the functions given an agy Neon round after their Opus rounds, 16 pairs; Fable high after Neon 3 of 9 made exact. Cut: 0x7BCA70 73 -> 27, 0x73B150 272 -> 218, 0x84E260 270 -> 28, 0x474B30 221 -> 139, 0x576AC0's family, 0x600000 341 -> 302, 0x7E87C0 raw 33 -> 10, 0x574710 15 -> 5, 0x7710D0 218 -> 205 and more (plan log).
- **The image (D):** app CRT initialisers 947 -> 942 (retail 940; IM7: header splits on the .CRT$XCU table's runs, three D240 crediting losses 0x8C0660, 0x448BE0, 0x448C10). imagediff of the one client build: **119,005 of 8,642,625 client bytes in place (1.38 %)** at 6885980db (hc7; 118,946 at session 1's end). §5's question (1): 513 of 514 app objects' runs whole (0x4B0860 is ours).
- **behaviour.tsv:** 224 rows (105 added): 213 codegen only, 11 bug fixed, 0 open (debrsint's two closed: exact since #299 / #305).
- **Pads (D279):** the handoff sweep (6885980db) set the aux pad 38 -> 60 (window: 60 only, where all five watched co constructors are exact) and kept the send pad at 57 (window 17, 19..30, 42..59); verify 0 errors, +24 over the baseline, 0 lost, 0 pad-held
- **Calls (D246):** c1-c30 in `.work/run-2026-11-25-evening/calls.md`; among them: c15 / c25 the four D240 losses on client evidence (CRT table runs and .bss order; the client's inlined Find_Valid<bool> at 0x6FDBD0); c2 / c7 / c9 RETAIL-UNSTABLE as a verdict, not a tolerance; c10 / c11 / c17 / c18 client evaluation orders and FB4's no-byte device kept; c27 FB7's four-label exact form of 0x7E87C0 rejected (D272: no client form); c29 the end-of-run play1 / play1_windows / world_entry DIFFs recorded as run-to-run variation (§4 item); c30 wt/FB8 (0x596770 69 -> 11 with a D66 holder move of 0x42D050) left unlanded so PR #308 needs no /accept-d66.
- **Traps filed** (872a46ec2, 5ff72000a): 11 bullets in workflow.md §3.1.2, notes in §3.0 / §3.4 / §3.6 / §3.7 / §3.9, two landing traps in the coordinator-pacing skill; §4 pruned (~30 addresses) and new items added.
- **Verified vs not:** every landing's verify and link check; hc5 (aceedcf09) and hc6 (b2630a8bd) harness and default set; hc7 at 6885980db after the pad sweep (every library fresh; clienttest 102 / 102 trace equal, udpreplay alex3 usual, handshake 54 / 54, link 0 unresolved; default set 25 / 25 PASS, 24 / 25 SAME: play1 DIFF (play1_p52's draw log); hc9's two more full runs at the same head read 23 / 25 each: play1 DIFF in both and play1_windows / world_entry once each, with a different first difference and field set every run (blend states on the 32x32 fvf 0x312 group in two runs, an fvf 0x112 quad and world matrices in another): the three scenarios session 1 named timing-sensitive; hc6's 25 / 25 at b2630a8bd was one run. Not attributed to a landing (§4: three runs at each head to tell)); CS / CS2 / CS3 / CS4's live runs on retail and ours; 366 tool tests. Not run: the B-22 fix live (UI-05 not yet a scenario); the agy Neon queue left for next session.
- **For the user:** (1) the corrections PR (accept-corrections-run-2026-11-25-evening, opened by run_branch.py ready) first (D268: 0x8C0660, 0x448BE0, 0x448C10, 0x705450 under D240), then PR #308 (no D66 move: it can pass by itself); (2) tools/2026-11-25-evening's PR #309 needs `/verify-approved 65b288f472399b60832b0a29ccc0241417224b2d` (frozen until then); (3) the baselines store: the new retail runs with the input cut (sp_combat 5, space 5, station 5, sb_emote_dock 3, sb_manufacture_make 3; 596 MB) and session 1's three default-set runs are written but uncommitted in C:\EnBDevelopment\baselines (the classifier refuses the commit / push): commit and push them, or say to drop them; the superseded runs are in .work/cs3/store-replaced/ and .work/cs2/store-replaced/. Nothing for section 3.

### 2026-11-25 (15:50 PST, day; run 2026-11-25, week plan session 1, PR #298): behaviour first, the test plan's capture tools and P0 station cases, the image: two behaviour bugs fixed (a scaled font's line height, channel chat requests' channel field), ours against retail SAME on the Vault, the starbase rooms, recording 10's cameras and 22 / 25 of the default set (every remaining DIFF timing, now shown), 12 parked functions made exact by the week's escalation (Opus max, agy Neon, Fable high), the standing behaviour audit as a tool; +11 pairs over the run's baseline, 0 lost outright beyond two D240

- **Session** Opus coordinator, unattended (week plan session 1, D284), 07:15 -> 15:50; started clean (session 0's handoff present; #294, #295, #297 merged before the start; nothing frozen). run/2026-11-25 from origin/master 9cd27adf5, baseline .work/imports.9cd27adf5.json, plan log `.work/run-2026-11-25/plan.md` (calls in `calls.md`, briefs beside them); kinds C / D on `tools/2026-11-25` from master. Weekly meter 24 % -> 42 % at 15:41 (the floor; the handoff written early to stay under the cap) (floor 42, cap 44): 24 -> 34 by 10:17 (four Opus-max builders burned about 2.3x the fit), so the Claude launch window closed at 10:17 except three bounded Fable rounds; agy Neon builders (Gemini week 94 % -> about 85 % left) carried the rest. Builders by kind: A: FA, DK, SD (medium), SE (medium), AU, DR (Opus high); B: B3, B4, B5, B6 (Opus max), GN1-GN5 (agy gemini-4-neon-high), FB1, FB2, FB3 (Fable high); C: CV, C6, R10, U4, PH (Opus high); D: IM4, IM5, IM6 (Opus high); Sonnet: checkers hc1-hc4, landers, doc-filer, pad sweep. Tokens per builder in the plan log (Opus 0.09-0.67M, Fable 0.3-0.5M a round, agy 0.33-0.59M total).
- **Behaviour bugs fixed** (address: what a user saw; test-plan case):
  - 0x6D64C0 FontSys::Update_Text: line height as ((float)U * Scale) * 480 / H where the client computes (Scale * 480) * U / H (0x6D664D); VC6 reassociates an unparenthesised float chain with a literal, and D3D8's single-precision FPU can round a scaled font's line one pixel taller or shorter (B3, Opus max). B-20: UI-10 and a new scaled-font case.
  - 0x749ED0 SClient::Unknown_749ED0: the channel name of /gen /ooc /mkt /new /jen /ter /pro /exp /tra /war /sen /def /enf /rad went into the chat request's +0x14 string (the tell recipient) where the client stores +0x24 (0x74A789): channel lines went out with an empty channel field (FB3, Fable high, found by `trybatch --slots` after four rounds had called it codegen only). B-21: UI-08's new `/gen hi` packet step (not yet run live).
- **Retail against ours (kind C / A), no difference left that is not timing:** pda_faction's HIGHLIGHT (already fixed by a40056d6b; SAME), sector 4505 "darker" and Jupiter's space_entered (shot phase / database state; equal at the same playback point), draw 53 (a particle point group whose 8-10 quads follow the frame clock on retail too), world_entry's planet (time from first tick to CLIENT_SET_TIME on both), sb_jobs_accept (a random job board without an Explore job; both pass live), sb_vault (Shift+I / Ctrl+I) and sb_vault_ops (deposit, withdraw, five sorts: windows 0 cells different, server answers identical), sb_rooms (four rooms, five terminals, launch and dock back: every shot inside retail's spread), recording 10's held cameras (dock, warp, starbase, sector entries equal to 0.1 unit; the stargate, landing and take-off cameras are not on that recording: SP-01 / SP-02 live, session 3). Checks of HEAD: hc1 a9fa08ee3, hc2 8d6bc8823 (21 / 25 SAME), hc3 8f5dd9da0 (25 / 25 PASS, 22 / 25 SAME: play1, play1_windows, world_entry timing), hc4 0c881ab48 after the pad sweep (every library fresh; clienttest 102 / 102 trace equal, udpreplay alex3, handshake 54 / 54, link 0 unresolved; default set 25 / 25 PASS, 21 / 25 SAME: play1, play1_windows timing, browser_petition_billing / option_pages draw 53's particle count).
- **Tools (tools/2026-11-25, PR #306):** C6 modifier keys / chords / held keys in e2e and the d3d8shot proxy (the client reads them through GetKeyState in 0x4307A0), CV baseline.py verify reads the --out folder and names every skipped scenario, R10 e2e --camera-track, PH play1's shot at a fixed playback point, a multiset draw-log compare, NOT COMPARABLE for another scenario order, `_play10` shots after the load, U4 sb_vault_ops / sb_rooms and d3d8shot's trigger re-read, AU tools/re/behaudit.py (lit, rel, imm, fpu, args, data, seeds; 14 tests; known file), IM4-IM6 rsrc.py / rich.py / members.py / objsizes.py and binary.md §5.3-5.5, test-plan §5 B-20 / B-21, §7 rows 5, 6, 9 (UI-03, UI-04) done.
- **Bytes:** made exact (12 by builders): 0x799E40 (agy Neon, after Opus max), 0x8099B0 and 0x46CAE0 (Fable high, after Opus max and Neon), 0x4F45A0 OrbitalManager::Update (Opus max), 0x5C5DB0, 0x5646A0 and 0x43A1F0 (Fable high; the first two by no-byte devices: a statement repeated before VC6's tail merge, a goto-shared call, kept under D272), 0x53BD40 and 0x7C5690 (agy Neon), 0x741180 SClient::Init (Opus max 109 -> 19, then agy Neon), plus 0x6A1180, 0x5CE830 and co's template constructors as companions. Cut: 0x50E6E0 159 -> 35, 0x453F10 151 -> 18, 0x713670 79 -> 6, 0x6FF4B0 132 -> 64, 0x853A30 43 -> 32, 0x7BCA70 114 -> 73, 0x749ED0 21 -> 4, 0x5F3770's frame now the client's. The escalation measured (week plan §2 B): of 22 functions given one Opus max round, 1 became exact (and 0x741180 cut 109 -> 19); agy Neon then made 4 of 13 exact; Fable high made 5 of 8 exact (FB3's two not, but one bug found).
- **The image (D):** imagediff of the one client build at 0c881ab48: **118,946 of 8,642,625 client bytes in place (1.38 %)**; the best trial link (every app object, retail's library order, VC6 DDRAW.LIB, a long-format mss32.lib, retail's resources, the /pdb path, an incremental update) 1,274,523 (14.75 %). Ours ran 40 more app CRT initialisers than retail: IM6's header splits on the CRT table's evidence cut 980 -> 947 (retail 940). Dropped as code retail lacks: hanimmgr's exclusion-list functions and w3dexclusionlist.cpp, three GTH functions (light, chunkio). The e_lfanew rule read from link.exe. The 47 objects retail has more hold no code, data or assert of their own.
- **behaviour.tsv:** 119 rows (39 added): 107 codegen only, 10 bug fixed, 2 open (debrsint, in #293). The standing audit (`behaudit.py all`) at 0c881ab48: 0 open rows in lit / rel / imm / fpu / args / data (known file: 254 classified rows), 15 seeds rows (stash variants scoring above the tree).
- **Pads (D279):** the handoff sweep (0c881ab48) set the aux pad 28 -> 38 (window 36..39) and kept the send pad at 57 (window 17, 19..30, 42..59 with sclient.h's DurationClass member; its middle 50 loses skill_data 0x4A0880 / 0x6A4F40, which sendpad.py does not watch): +5 co pairs, all 9 pad-held pairs exact.
- **Calls (D246):** c1-c22 in `.work/run-2026-11-25/calls.md`; among them: IM6A's two D240 losses 0x6BF330 (fontdatabase, codegen) and 0x4BDFB0 (message_filter's <string> guard credit) on the CRT table's evidence; IM5B's GTH removals on retail's neighbouring functions; FB2's two no-byte devices kept (D272); B4's invented dead-branch device for 0x853A30 rejected; sb_vault joins the station set; a keyboard-faithful hold only as a new IN-01 step; IM4 / IM5's link-option proposals go to the user (the week freezes the link).
- **D66 for the maintainer's /accept-d66 (D202):** shared-holder changes only: 0x9A7AE0 / 0x9A7DF0 now held by assetstatus alone (w3dexclusionlist NOT_LINKED), 0x42B320's holders (IM6A's header splits), sclient's pad-held addresses; lost outright [].
- **Traps filed** (4eb3a82ca): 15 bullets new or extended in workflow.md §3.1.2 / §3.6 / §3.7; §4 pruned (pda_faction, sector 4505) and 12 open items added.
- **Verified vs not:** every landing's verify and link check; hc2 / hc3 / hc4 harness and default-set checks; CV / C6 / U4's live station runs on retail and ours; tools unit tests (366 on PH's branch). Not run: the two bug fixes live (B-20, B-21 have no case run yet); the camctrl landing / take-off cameras (no recording reaches them).
- **For the user:** (1) the corrections PR (accept-corrections-run-2026-11-25, opened by run_branch.py ready) first (D268: 0x6BF330, 0x4BDFB0 under D240), then PR #298 (/accept-d66 for the holder changes above); (2) tools/2026-11-25's PR #306 needs `/verify-approved` on its head (frozen until then); (3) the baselines store: three retail default-set runs (play1_p52) and noise.json are written but uncommitted in C:\EnBDevelopment\baselines: my commit / push to Open-EnB/baselines was refused by the permission classifier: commit and push them, or say to drop them; (4) IM4 / IM5's link proposal for the one client build (every app object on the link line, retail's library order, VC6 DDRAW.LIB, long-format mss32.lib, retail's .res, the /pdb path: 1.38 % -> 14.75 % of retail's bytes in place), for after this week; (5) sb_rooms opens the Intergalactic Net terminal, which loads a live net-7 page (closed at once). Nothing for section 3.

### 2026-11-25 (06:45 PST, night; run 2026-11-24-night, week plan session 0, PR #294): behaviour first: the parameter-slot audit, the field-offset / functional entries, and four new audits of what byte matching masks (literals, relocation targets, callback type descriptors, double-mapped globals): 22 real behaviour differences fixed on client.exe's evidence (the petition terminal's three pages, a chat-panel drag handler, a starmap texture leak, Random Appearance, ...), behaviour.tsv's 80 rows checked (70 codegen only, 8 bug fixed, 2 open in #293), the default replay set against retail's stored baselines on a fresh HEAD build (19 / 25 SAME, the rest shot timing or retail noise); ++10 pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, unattended (week plan session 0, D284), 22:30 -> 06:45; started clean (the planning session's handoff present; plan PR #292 merged). run/2026-11-24-night from origin/master 44cfc8af0, baseline .work/imports.44cfc8af0.json, plan log `.work/run-2026-11-24-night/plan.md`, briefs beside it. Weekly meter 12 % -> 23 at 05:13 (24 by the handoff at the coordinator's rate) % (floor 24, cap 26); the five-hour window was never the limit. Builders by kind: A (behaviour) Opus high: PS, SC, LD, SB, CM, R1-R7 (readers, no VM), P1-P3 (verify the readers' patches), D1, D2, M1, G1, S2, N1 (names), AR (Sonnet, attempts rows); B (parked) B1 Opus max, B2 Opus high; D (image) IM, IM2, IM3 Opus high; C none (the test-suite baselines session `enb-3d` held the test tooling, the local Net-7 server and the replays until 01:18, by the user's message at 23:00). Tokens per builder in the plan log (~0.1-0.4M each; about 30 builder runs in all, with landers / checkers / doc-filer on Sonnet).
- **The user's message (23:00):** the "Test suite baselines plan" session holds the Net-7 server and replays; no tests before 02:00 except by coordinating with it; test-tooling failures go to that session, never fixed here. Followed: messages with `enb-3d` at each step; the harness check after behaviour landings waited until its release at 01:18 (one check then covered every landing).
- **Recovery note:** the main tree held uncommitted test-plan tool work at 22:35 (baseline.py, machine.py, mss32log.c, audiolog.py, d3d8shot, e2e, test-plan draft 5). I took it for the killed launcher test session's and committed it unchanged as 45aea77ad on local `tools/2026-11-24` before starting the run branch; it was `enb-3d`'s live work. Nothing lost (it checked 45aea77ad); it then worked in `.work/wt/TP` on that branch. A session must ask the peer sessions (ListAgents) before touching uncommitted work in the main tree.
- **Behaviour bugs fixed** (address: what a user saw; the test-plan case):
  - ui_ptmis / ui_ptnew / ui_ptppl 0x5DED10 / 0x5DFDE0 / 0x5E0E00: widget-name formats with an extra `_` (`Mission_%02d_PT_MIS`, `B_%02d`, `S_%02d`): the petition terminal's Missions / News / People rows never found, a NULL `S_00` released (P2). UI-09.
  - 0x56DEE0 chat panel's back-gadget callbacks typed DestroyGadgetEvent where the client's are MovableUIBackGadget(Moved) (RTTI 0xB7D5C0 / 0xB7D688): dragging a chat-panel window by its back never laid out the option-font sliders (P3). UI-08 + a new step.
  - 0x7BEF50 StarmapDataClass::Create_Mesh used Create_Peek where the client calls Create_Get 0x51A6F0: one starmap texture leaked per mesh (P3). SP-05 + a new case.
  - 0x466B20 Unknown_466920Class::Render tested IsSortingEnabled where the client reads AreStaticSortListsEnabled 0xBFAE50: the nav map's two scroll-extent lines drew under the UI with wrong blend / cull / z states; starmap_open now has retail's 193 draws in retail's order (P3, D1). e2e `starmap`.
  - 0x557290 Random Appearance passed `0.0f` as `bool random` (VC6: a garbage non-zero imm8) where the client pushes 0: the head / body blend pulls were randomised too, four extra RNG draws (R1, P1). UI-01.
  - 0x64BCA0 talk tree took `frame01` with Create_Get where the client's 0x404C8C is Create_Peek (AddRef): frame01 freed early (R3, P1). sb_ talk (B-09).
  - 0x5C77A0 ui_mount: two undefined externs are Matrix3D::Identity 0xBF9330 and RotateZ90 0xBF92D0 (the matrix initialisers' order) (R6, P3). New case: the mount window in each view.
  - 0x74ABC0 /resetship confirmation text (client string 0xB9A12C) (R5, SC). New case.
  - `""` where the client passes `" "` (0xB6E948) or `"?"`: chat font label 0x56C7E0 and ChatFontSys 0x67E670 (UI-08), trade texts 0x68FE10 / 0x6902E0, the ephemeral-line ini defaults 0x5A4B50 / 0x5A5DA0 (new case), starbase light labels 0x6474C0 (UI-03), a nameless skill 0x817070 (UI-07), "Dest: ?" 0x7C91A0 (SP-05) (R5, P2).
  - Constants as packed bytes: 1/255 0x3B808080 in Get_Vertex_Color 0x470EF0 and its 27 copies in 0x470F80 (R3, LD; new case: land vertex colours), 0.7071068f in 0x473780 / 0x473BC0, float-widened tolerances in fp_tt 0x449540 / 0x449EA0, 0x447E20, ui_mount, 0x8494C0 and the exact double in ship_pip 0x80CE10 (invisible).
  - Smaller: AssetManager 0xBDADC0 vs WW3DAssetManager::TheInstance read in 0x6FD7A0 / 0x685E80 (G1; same object at run time), input.h's assert line 174 (0x42F3A0, PS), FAIL_IF text `!co` (0x7BDD50, PS), assert text "0" (0x6A6550), ui_starbase's x87 order and NaN clamp (SB), html Draw_Line_16 / _32 0x777EE0 / 0x7778E0 were missing from the tree (B2; not yet reachable: their callers are not rebuilt; UI-11).
  - Each goes in docs/test-plan.md §5's bug ledger (on tools/2026-11-24: session 1).
- **The audits (tools in .work, one standing tool proposed):** PS's slot audit of 376 not-exact functions (none wrong but the two asserts; positive control 0x7AC130 flagged); R5's literal scan (15,049 functions: 53 of 54 rows in masked-exact functions real); R6's relscan (relocation targets and constants of 306 not-exact + 2,694 uncredited functions; 11 functions real); M1's callback screen (23 tables, all Event_Type / Sender_Type now the client's; four receiver classes renamed: ScannerInterface, ItemOptionObject, GadgetInvSlider, ToolTipClass); G1's double-mapped data symbols in called.json (33 -> 7; the 7 are Delta numbering order, no behaviour). R1 / R2 / R7 read 60 functional / field-offset functions: all codegen but the above. AR recorded 55 "semantics checked" attempts rows.
- **behaviour.tsv** (`.work/week-2026-11-24/behaviour.tsv`): 80 rows: 70 codegen only, 8 bug fixed, 2 open (debrsint 0x53D250 TheInstance vs AssetManager, 0x53D9F0 x0.6666667f vs the client's double 2/3: inside vessellaj's claim #293, for its holder).
- **Bytes:** made exact: avatar 0x782200, landdmap 0x468760, px_collision 0x454730 (B1, Opus max: the definition-count lever), html Draw_Line_16 / _32, 0x466B20; cut: 0x63E930 161 -> 7, 0x63F490 143 -> 29, 0x640F50 72 -> 9, 0x745750 132 -> 42, 0x750F70 36 -> 0 masked, 0x74BFB0 81 -> 47, 0x6E2CC0 23 -> 11, 0x46CAE0 64 -> 4, 0x799E40 14 -> 6, 0x45AD90 22 -> 15.
- **Names (N1, S2, K1):** 67 of IM3's 82 thunk-order decorated-name corrections applied in source declarations (access 38, const 14, int 6, pointer cv 3, pointer to reference 6; all 31 class-consistent; 5 rejected on compile / override evidence, 10 need friends or templates), plus 5 Xtime / Wtime operators: no code change, no pair moved; wlib / wnet headers touched (rebuild both before a link). symbols.json's swapped Set_Color names (0x969300 SegmentedLineClass, 0x9988B0 BoxRenderObjClass) and two effect-class setters (0x6E5460 / 0x6E54A0 from vtable 0xB0009C) corrected; spln_db now calls crc.cpp's CRC::String 0x9D4840 as the client's 36 sites do; KernelClass::Run_One_Cycle / Process_Input protected. kerneltest compiles again but does not link (LNK2005 AssetManager, Unknown_Get_Ticks: broken since earlier app changes, §4).
- **Pads (D279):** the handoff sweep set SEND_SYMBOL_PAD 46 -> 57 (window 54..60): 0x758210 regained, sclient 0x701D70 gained (578451f9d).
- **The image (D, tools/2026-11-24):** retail's .text is one full incremental link (2004-02-05) updated once (2004-03-17): app slots on up16(S + S/4) at 99.65 %, the update's marks in ui_registration, main.obj's area, pkdirlock, the packet constructors, six doubled thunks (binary.md §5, PE stamp corrected to 0x4057AE00). The thunk table is LINK 6.00's linear-hash external-symbol table (read from link.exe 0x432343; 99.76 % of an objects trial's pairs): `build.py link --tag T --objs LIST` trial: 7.47 % of retail's bytes in place (§5.1); so the table is a name check: 2,791 of 10,675 named slots on the order, 7 of 3,602 Unknown ones; `tools/re/thunkname.py` proposes 82 decorated-name corrections (§5.2; N1 applies them). imagediff of the one client build (8162828a2): **119,237 of 8,642,625 client bytes in place (1.38 %)**.
- **Against retail's baselines (enb-3d's store, its tools):** a fresh build of every library and the client at 8162828a2 and again at 63dc61c18: clienttest 102 / 102 trace equal, udpreplay alex3 equal, handshake 54 / 54, link 0 unresolved; default replay set 25 / 25 pass, verify 19 SAME / 6 DIFF (the stale 11-21 exe had 18 / 7). The DIFFs: a moving object's world matrix in draws 7-9 (shot timing from process launch, D2: our motion matches retail's) in options / pda_pages / starmap / world_entry; play1 / play1_windows within retail's own run-to-run spread (trail ribbons 2-17 per shot). Live station set 8 / 9 pass (sb_jobs_accept: JOB_DESCRIPTION not seen in 10 s; open). The 11-21 exe had pruned `_AIL_open_3D_listener@4` only through `/incremental:no` (no gap).
- **Calls (D246):** the plan log's Calls lines c1-c17: among them: `__FILE__` takes the client's spelling (`app\Client\` for 257 files; a Tools item, conventions.md when it lands); readers' patches verified by VM builders before landing; harness check deferred to 02:00 per the user's message; D1's branch superseded by P3's identical fix (not landed); B1's dead copies of real AABox members kept as D272 devices; AssetManager / TheInstance are two globals (assert string, constructor store); the 82 thunk-order names applied in source declarations, never symbols.json alone.
- **D66 for the maintainer's /accept-d66 (D202):** 0x474080 leaves ui_talkt; 0x728480, 0x729240 leave sclient (client.cpp holds); 0x58E9C0 leaves starmap_data (decal, ship_stats_display, ui_faction, ui_trade hold). Each still held exact elsewhere: lost outright [].
- **Traps filed** (5a5b7967d): 15 bullets new or extended in workflow.md §3 (float -> bool garbage, the definition-count lever, MemberCallback descriptors, called.json double mappings, short strings in client.py dis, stale objects in audits, OR chains read last to first, draw-log DIFFs from shot timing, ...). §4 got the leftovers (Tools: the standing literal / relocation / argument audit; names; behaviour items; parked rows; placements).
- **Verified vs not:** every landing's verify and link check; the HEAD checks at 8162828a2, 63dc61c18 and f64c5f198 (the last after the name changes: clienttest 102 / 102, udpreplay alex3, handshake 54 / 54, default set 25 / 25, verify 19 / 6); tools tests (unittest) on tools/2026-11-24. Not run after K1 / K2's last landings (access labels, a ui_scan test, names: no code change but ui_scan's, pairs +0); kerneltest (does not link); live checks of the fixes (the petition terminal, the chat-panel drag, the mount window: their cases are new).
- **For the user:** `/verify-approved` on PR #294's head (the run touches Python: the pad in tools/re/auxroots.py, tools/harness/kerneltest.py; the PR is frozen until then) and /accept-d66 for the moves above; tools/2026-11-24 (enb-3d's baseline tools and the image tools, local, unpushed: session 1 opens its PR, D284); vessellaj (#293) owns debrsint 0x53D250 / 0x53D9F0's two behaviour differences; whether the image work should go on to reproducing retail's thunk table (it needs retail's exact names, its symbol count and object order: §5.1-5.2); nothing for section 3.

### 2026-11-25 (02:00 PST, night; interactive test session on tools/2026-11-24): the baseline store (`Open-EnB/baselines`, private) with retail's default, station and space sets three times each, the per-machine config, `baseline.py`, the draw and camera log per shot, the MSS32 logging proxy, Net-7's in-place database restore; no reconstruction change

- **Session** Fable 5.2 with the user, 2026-11-24 evening to 02:00; Opus and Sonnet builders did the tool work and the captures. The night run (session 0) took the main checkout at 22:30 and kept this session's uncommitted work as 45aea77ad on `tools/2026-11-24`; the work went on in the worktree `.work/wt/TP` (plain `git worktree add`, no junctions). Nothing of `tools/2026-11-24` is pushed.
- **Decided by the user:** the store is the private repository `Open-EnB/baselines`, not encrypted; replay captures, record tracks and database snapshots go in it; all three runs' frames are kept; tools, scenarios and the plan stay in the public tree; tools and store usable on any device from the start. antprox is ported to Rust (AntaresProxy-Rust): the harness's live proxy is the Rust build 1.2, changes to antprox go there; replay runs use the C# antprox 1.1.0 with antreplay 1.1.0 until the Rust proxy replays. No duplicated accounts or baselines (2026-11-25): supporting accounts only later, for player groups, formation flying and the proxy's authoritative-positioning case, the baseline always from the admin account.
- **The plan:** [test-plan.md](test-plan.md) draft 5: two repositories, logs cross devices and frames stay per capture environment, §7's order with its status cells, §10's decisions. No retail baseline of the default set, `_play7-10` or sp_* existed on this machine before tonight (checked).
- **Per-machine config:** `tools/harness/machine.py` (environment, then `ENB_MACHINE` / `~/.enb/machine.json`, then defaults beside the main checkout; `machine.example.json`). `clientrun.py` and `e2e.py` hold no paths. Keys: the POC folders, the install, `antprox` (Rust, live), `antprox_replay` / `antreplay` (C#, temporary), the Net-7 folder and control port, the store, captures, recordings.
- **`tools/harness/baseline.py`** `capture|verify|list|inputs|tools`: runs under `runs/<client>/<env>/<scenario or set>/<UTC run>/` with `manifest.json` (file hashes, client, data, settings, GPU, driver, OS, proxies, scenario commit, the server's restore mode) and `noise.json` (16 x 16 cell differences per shot between runs, packet and verdict stability, draw-log identity, per-draw matrix spread, audio stability). `capture --set SET NAMES` is one e2e session a run; `SESSION_OWN` scenarios (sb_emote_dock, sb_manufacture_make) run alone; `--restart` (default for sp_*) restarts Net7.exe with the database state. `verify` needs neither retail nor Windows; `verify --run` on our exe refuses a stale build (`STALE BUILD`, `--allow-stale`). `inputs` and `tools` fetch the run inputs and the proxy binaries from the store.
- **C3, draw and camera log per shot:** d3d8shot writes `shot_NAME_<frame>.json` (`D3D8SHOT_DRAWLOG`): every draw with its matrices, textures named by their creation parameters and an FNV-1a 64 of level 0. Matrix tolerance is the stored spread x 1.5 + 1e-4.
- **C2, audio:** `tools/harness/mss32log.c` is a proxy MSS32.DLL (344 exports, 64 logged, Miles 6.1a) with frame numbers from d3d8shot's `D3d8shot_Frame`; `audiolog.py summary|sequence|diff`; `e2e.py --audio`. A baseline holds `audio-NAME.json`. Streams and 3D sounds compare strictly, 2D UI sounds by count.
- **Net-7's control port** (the server session's rework, UDP 127.0.0.1:3810, STATUS / QUIESCE / RESUME): `e2e.py`'s `db_restore` quiesces, runs the scripts and resumes in 0.6 to 0.8 s; a restart restore takes 6.2 s. World state (MOBs, asteroids, the job board) and the guild roster stay in the server's memory through an in-place restore, so guild scenarios and sp_* use the restart mode. Net7.exe is started outside the harness's process tree.
- **The store** at 2efe4b9: retail sets `default` (25 replay scenarios, 55 shots, sessions of 284 to 308 s), `station` (9 sb_*, 33 shots, 751 to 793 s, in-place restore), `space` (sp_chat_private, sp_flight, sp_galaxymap, sp_warp, 24 shots, 227 to 229 s, restart each), sb_emote_dock and sb_manufacture_make alone; three runs each with draw logs and audio. Packets equal in every stored scenario. Worst pixel noise 94 / 256 cells (station, sb_vendor), 254 (default, play1's flight), 218 (space, sp_warp). Streams and 3D audio identical in 22 of 25 default, 1 of 4 space, 0 of 9 station scenarios (random footstep and greeting samples). Inputs: ten replay captures (38 MB), five record tracks, `inputs/db/` (account 1, avatars 6 to 8); `tools/antprox/` holds the three proxy binaries. `.gitattributes` is `* -text` with LFS for png, bmp, pcap(ng), exe. A fresh clone verified 15 runs, 1083 files.
- **Retail's three station failures of 2026-11-24 (B-08):** sb_buysell and sb_dismantle were avatar 6's cargo drifting between runs (gone with the canonical database state before each run); sb_emote_dock and sb_manufacture_make cannot share a session with the others.
- **Not stored:** `sp_combat` fails on retail tonight (in the set twice at step 32, `sent OBJECT_EFFECT` not seen after Rally; alone at step 31, no SKILL_ABILITY, and at step 21, no CREATE after `/createmob`).
- **Ours against the store, on the stale exe of 2026-11-21 14:49 only (151 app commits behind, not findings):** default 18 SAME, 7 DIFF (play1 packets 10 against 11, pda_faction 205 against 217 draws, starmap 4 unpartnered draws, petition audio, option_control / play1_windows / browser_petition_bug draws or matrices); station 0 of 9 SAME, three of them only in the strict 3D audio retail itself varies in. Session 0 rebuilt at the run's head (8162828a2, worktree hc0) and repeated it at 01:55: default e2e 25 / 25 PASS, 19 SAME, 6 DIFF (option_control draw 53; pda_pages' shot pda_character not taken; play1 646 against 652 draws; play1_windows w_cargo 743 against 585; starmap_open 4 unpartnered draws from 61; world_entry world matrices in 3 draws); pda_faction, petition and the shots group_friends, help_commands, options_fonts are SAME. Station live 8 / 9 PASS: sb_jobs_accept fails at line 43 ('sent JOB_DESCRIPTION' not seen, 4 packets against 9). None of the six is traced yet. Two tool faults from that run are open: `verify --run` takes only the run's `-session` subfolder, not the `--out` folder, and `verify --set station` compared 5 of 9 scenarios without naming the 4 it left out.
- **Calls (D246):** frames compare per capture environment, logs across devices; sets are one session a run; the tolerance of a shot is its stored noise; textures are identified by content hash, not pointer; the instance's exe copy gets `enb_mutex_lock` renamed to a same-length name (the source stays the client's); `test_baseline.py` lives in `tools/` so CI's discover runs it.
- **Verified vs not:** 341 unit tests and docs_check in the worktree; every stored run PASS; the fresh-clone verify; the restore procedure against the running server (in place and restart). Not done: the ours-vs-retail compare on a HEAD build; sp_combat; C6 modifier keys; recording 10's pose capture; the relaxed 3D-audio compare for station scenes; the patched exe's hashes in the manifest; the space runs' `messages.log` (49 to 58 MB each in plain git) to LFS or capped.
- **For the user:** review `tools/2026-11-24` (unpushed; session 0's image-builder commits share it) and say how it reaches master; the Net-7 session's world-reset command needs your go-ahead; LFS quota after the first full capture.

### 2026-11-24 (22:00 PST, evening; planning session on plan/2026-11-24): the whole-image diff (tools/re/imagediff.py: 1.38 % of retail's bytes in place, 2.64 % with an incremental trial link), the test plan as a tracked working copy (draft 4), the week's plan for two allowances with the user away until Saturday (D284); no reconstruction change

- **Session** Fable 5.2, with the user, the last interactive session before the user's return on Saturday 2026-11-28 09:00.
- **Decided by the user (D284):** unattended from tonight 22:30 to Saturday 08:30; the week's allowance spent to 100 % by Friday 06:30, the user's reset about 07:00, then 100 % again by Tuesday 2026-12-01 11:59; Opus only while partial or functional work is open, then on parked work Opus max, agy Neon, Fable high in that order; D261's merging renewed to Saturday 12:00; first priority the behaviour order of 2026-11-24; the baseline store a private repository of its own (no encryption while private); the local Net-7 database may be snapshotted and restored around UI-01 / UI-02; recording 10 holds a stargate jump, a planet landing and a takeoff, and no scripted movie shipped live.
- **The whole-image diff:** `python tools/re/imagediff.py` compares the linked client with retail: every header field, each section byte for byte at the same RVA, the differing ranges with who holds them in each image, and a layout table pairing symbols.json's names with our map's (in place, runs of one displacement, steps in the client's order); summary on stdout, the rest in `.work/imagediff/` (summary.json, ranges.tsv, layout.tsv, headers.tsv). The one client build: **119,039 of 8,642,625 bytes in place (1.38 %)**, 4.83 MB against 8.64 MB, three sections against six, no name in place. `build.py link` gained `--tag T --link-flag=-opt` for trial links that leave the one client build alone (write `-` for `/` in Git Bash).
- **What the image shows:** retail is an incremental `/debug` link (the thunk table, `.idata` / `.rsrc` / `.reloc`, a 65-byte NB10 record after the last section naming main.pdb). A trial link `/debug /incremental:yes /fixed:no` gives 7.86 MB, five of the six sections (no `.rsrc`), 19,572 names paired (9,387 before: the `j_` thunks appear), 2.64 % in place. Retail's NB10 says age 2 with signature 0x4021A831 (2004-02-05), the debug directory entry carries the same stamp, and the file header's stamp is 0x4057AE00 (2004-03-17 00:28 UTC); our clean incremental link says age 1. So retail's PDB is older than its image: whether the layout is a full link's or was updated by later incremental links is the image builder's first question (week plan §2 D). Either way the code bytes come from the final sources only: no older source state is needed, the cost is in reproducing placement. binary.md gives the PE stamp as 0x40575E00: the header reads 0x4057AE00 (to correct when the image builder edits binary.md).
- **The test plan:** [test-plan.md](test-plan.md) is the tracked working copy of the published page (draft 4): five layers of evidence (bytes, static audits, trace programs, replay, live), build-identity cases IMG-01..03, the bug ledger (B-01..B-06: run 2026-11-24's six behaviour fixes, all "fixed, not exercised" with the case that will reach each), this week's order and status (§7), the freeze criteria (§9), the user's three answers (§10). Page generator scripts: `.work/testplan/edit4.py`, `html2md.py`.
- **The week's plan:** [week-plan-2026-11-24.md](week-plan-2026-11-24.md): sessions 0-6 (tonight 22:30 to Saturday 08:30), floors 24 / 42 / 60 / 78 / 99 then 13 / 29 of the second allowance (1.55 points an hour for the first: nine to ten Opus builders, those beyond memory's seven without VMs), kinds A (behaviour) to D (the image builder), a tools branch so run PRs can pass by themselves, the reset check of session 5. The old plan is [archive/week-plan-2026-11-17.md](archive/week-plan-2026-11-17.md). Launcher and tasks, untracked: `.work/week-2026-11-24/launcher/`.
- **Calls (D246):** imagediff counts a byte only at the same RVA and masks nothing (the time stamp and checksum count until set); ranges closer than 16 equal bytes read as one; a static name that occurs twice in our map pairs with nothing; the image builder runs trial links only this week (the user asked what reproducing the link implies before giving it more).
- **Verified vs not:** imagediff ran on the one client build of 2026-11-21 and on the trial link; `python -m unittest` over tools/ as in the commit; the scheduled tasks registered and listed. Not run: a fresh link of today's HEAD (the figures are the 2026-11-21 build's), any session of the plan. Meter 9 % at 17:20.
- **For the user:** `/verify-approved` on the plan's PR (it changes tools/vc6/build.py and adds tools/re/imagediff.py); the reset on Friday about 07:00; the private repository for the baseline store on return.

### 2026-11-24 (17:00 PST, day; run 2026-11-24, PR #289): hub helpers, then (the user's order change at 13:35) the field-offset and functional (D64) entries checked for behaviour: 34 pairs gained (29 functions made exact by builders, 5 shared companions), four real behaviour bugs fixed (planet-landing and takeoff cameras, galaxy-map gate lines, a missing tutorial voice line, a missing gadget call in ui_manu), unadopted seed forms found and adopted; +34 pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, 12:25 -> 17:00, the user's goal: 20 % of the weekly limit by 17:00 with another session also spending; memory the constraint; partial / parked functions in hubs.py order. run/2026-11-24 from origin/master 74ecbbfc1, baseline .work/imports.74ecbbfc1.json, plan log `.work/run-2026-11-24/plan.md`. Weekly usage 1 % -> 9 % (this session's share; the 20 % goal rested on the other session). Up to seven Opus (high) builders; memory (4-7 GB free, seven pool VMs) and then the importer lock (landings queued 20-40 minutes behind builders' verifies) set the pace.
- **Order change (Calls):** at 13:35 a peer session relayed the user's new order: after in-flight items, the NOT EXACT entries marked field-offset first (is the [reg + N] difference a real layout / wrong-member error?), then the ~100 functional (D64) entries, shape entries with call-count differences joining when they share a file; the goal is behaviour provably the client's (a planned modernization fork: OpenAL / FFmpeg for RAD, SDL for DX8). D271 still applies. progress.md §4 carries the order at its top.
- **Hubs order (C builders):** C1 orbitalmanager 0x4F2CB0 36 -> 10, 0x4F45A0 parked (one fadd order). C2 +1 (sclient /reply 0x749A70), /tell 0x749590 21 -> 3, 0x749ED0 parked. C3 +4 (ui_talkt 0x64E7A0, inv_transaction 0x690D20, gadget 0x6609A0, shared 0x56F040). C4 +3 (ui_combobox Add_Item 0x57B000, Queue_Themes 0x43B1C0, html Get_Font 0x76EB70). C5 +1 (ui_ship_cust 0x61E8E0), 0x75B8F0 parked. C6 0x5F3770 432 -> 422, parked (case 0xC's 0x6092D0 cut cannot be moved by budget). C7 landdmap 0x466F60 68 -> 23, 0x6FF7A0 parked. C8 +3 (ui_chat_panel 0x5689D0, 0x567DF0, MusicManager Update 0x43AE30), 0x56B700 90 -> 7. C9 +4 (0x690AA0, ui_manu 0x5B2480 / 0x5B2BD0, shared 0x4A58C0).
- **Field-offset / functional (F, D builders):** F1 camctrl pland / stargate / takeoff (seeds adopted after audit, 0.21-0.33 -> 0.71-0.87, all four parked on registers). F2 +1 (SteeringClass::Evade 0x447690), Seek 23 -> 13; enbscene / 0x4991F0 parked. D1 +1 (ui_shipcust 0x621530), constructor 0x622180 361 -> 306, 0x624E50 74 -> 21, 0x621390 182 -> 12. D2 +2 (galaxy_map_render 0x7A7D70, 0x7AC130). D3 +5 (optdlg: the whole file but the D69 stand-in). D4 ui_starbase's five outside #287: no behaviour difference, all parked. D5 seeds adopted (camctrl_dock 0x792750 36 -> 18, camctrl_land 0x793CE0 82 -> 23, avatar 0x781EA0 78 -> 30; +1 Vector4 ctor). D6 +3 (chatgadg 0x65E840, 0x65E5E0, Cast 0x5469C0). D7 +3 (ui_vault ctor 0x656FF0, 0x657AA0, ui_pda_cargo ctor 0x5CF9B0). D8 +2 (shiputils 0x80EAF0, shared 0x75DA20). Checked for field-offset errors and found codegen only: 0x5FA0B0, 0x6FEC40 (already exact, stale marker), 0x75F8B0, 0x75FB00, Seek / Evade, 0x4991F0, 0x795C80, optdlg, chatgadg, ui_vault, ui_pda_cargo, shiputils, ui_starbase.
- **Behaviour bugs fixed (semantic findings, each on client.exe's own code):** (1) planet-landing camera 0x794A90: SZ 1250 -> 5000, speeds 0 -> 100, Unknown_28(false), world-space start tangent, spline end key the ship's position, end tangent, Unknown718510's constructor arguments; (2) takeoff 0x796920 sweeps the ship's model box (OBBox) along dir * 1e6, ours the camera near-clip box; 0x796440 dropped NULL checks the client does not make; (3) galaxy map 0x7AC130 passed the wrong two flags to 0x7AD090: the wrong gate lines were shown / hidden in every view; (4) ship customisation's constructor 0x622180 skipped the fourth tutorial voice line 1492_00_303se.mp3; (5) ui_manu 0x5B2480 lacked Unknown0CC[1]->Unknown_40(true); (6) inv_transaction 0x690D20 did not reset State = 0 on an active non-dump query. Smaller: FAIL_IF text '!sector' (galaxy map), a NaN branch and an FP sum order.
- **Unadopted seeds (S1 audit, `.work/s1/unadopted.md`):** earlier runs' stashed SEED PATCH forms were never put into the tree for six camera / avatar functions (F1, D5 adopted them). The score-gap part of the audit is noisy; the patch diff (`.work/s1/seedcheck.py`) is the reliable signal.
- **Calls (D246):** the order change above; seed adoptions on byte-equivalence at every non-register row; parameter renames in 0x7AC130 / 0x7AD090 (pushes 0x7AC1E8 / 0x7AC1EF, 0x7AD0EE); `bool unknown2` in 0x622180 (byte test 0x62239A); the 303 line; `#pragma auto_inline(off)` restored around optdlg's 0x846D10 (the client's 0x8476C0 calls it; budgetdev's --freeset had dropped it); inline SelectGadgetClass::Set_Max in gd_selct.h; Is_Unknown2C_03 -> Is_Unknown2C_02_03; D272 dead reads (<= 6) in several functions; PROVISIONAL (§4 item 8): sclient Unknown_Player_Avatar's env local and /reply's id local; parked under D271: the list in §4 item 10's new bullet; accepted proposals queued in §4 item 9: the parameter-slot audit (a wrong argument hides as slot rows under masked residue), budgetdev measuring every function's residue, naming the Create_Get<HAnimClass> twin 0x57B6B0, relabelling chatgadg's two D64 markers. Launched D5 over an allowance of 0 (two idle running VMs, no clone start).
- **Traps filed** (workflow.md §3, 787e692f8): 24, among them: a wrong argument shows only as stack-slot rows; fewer instruction rows than the client is a missing statement; `return F()` vs `result = F(); return result;`; `||` returns cross-jump FAIL_IF tails; EH state numbers give case order; dead vector size() reads cut where string reads do not; a budget device "free" for exact functions can hold a NOT EXACT cut; diff a partly adopted seed hunk by hunk.
- **D66 for the maintainer's /accept-d66 (D202):** 0x4F6160 leaves camctrl_pland; 0x432C30 / 0x47E480 / 0x47E4D0 leave ui_combobox; 0x6A25E0 leaves ui_talkt; 0x75D000 / 0x604ED0 leave shiputils; 0x42D050, 0x8810F0, 0x881130, 0x881150, 0x8811A0, 0x8811E0, 0x881250 leave ui_shipcust (each still held exact elsewhere: pairs_cmp lost outright [] over the baseline, 14 shared-holder rows).
- **Verified vs not:** every landing's verify and link check; the checker at 4065c17b8 (after the camera landing): clienttest 102 / 102 trace equal, udpreplay alex3 equal, handshake 54 / 54, client link 0 unresolved, e2e 25 / 25. Not run: a landing / takeoff scenario (none in the replay set: the camera fixes are not exercised yet; §4), live scenarios. Pads (D279): pairs_cmp over the baseline shows no pad-held pair at 1fc81dfeb, so no sweep was run.
- **Side request (the user, via the SDL3 port-plan session):** client.exe's embedded type library (read as data, LoadTypeLibEx REGKIND_NONE): GAMEDISPATCHLib {B361E6D5-FC4E-4F45-8876-114831D88D51}, one dual dispatch interface IGameDispatch {12FE6B61-2669-4F9B-A86C-BDF027B6C822} (the GUID at 0xB072A0) with one member, AudioInfo (propget BSTR, DISPID 0x60020000, 0x7C96F0 -> 0x7CB4E0: a copy of the string at WWAudioClass::_theInstance + 0xBC). The agent pip-installed comtypes 1.5.0 for it (an outside input, for the user's note).
- **For the user:** /accept-d66 for the moves above before the run PR; a live landing / takeoff check of the camera fixes when a live session is free; nothing for section 3.

### 2026-11-22 (17:00 PST, day; run 2026-11-22, PR #251): partial / parked functions in hub order (tools/re/hubs.py), the font cluster first; 26 functions made exact by builders (+5 shared companions), a dozen cut, eight parked after their second round; the first Gemini 4 Argon builder measured; +35 pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, 10:10 -> 17:00, the user's goal: Claude weekly usage floor 87 %, cap 90 % by 17:00; work in hubs.py order (the font cluster, then the top rows by near / gain, the reopened delta_template trio, the folded blocked dependents). run/2026-11-22 from origin/master a6aee2de6 with tools/hubs merged (4b524fd99; the local branch deleted). Baseline .work/imports.a6aee2de6.json. Plan log `.work/run-2026-11-22/plan.md`. Weekly usage 81 % -> 85 %. Up to six Opus builders; memory held the run to three until about 11:50 (a desktop game took ~10 GB of the host).
- **Builders, Opus** (medium unless said): F1 +2 (FontSys::FontSys 0x6D47C0 by per-loop counters in FontStringStruct::operator= + a cached Info.Wait; sbaseview 0x6A1180). F1B (high) +4 (0x6D0A70, FontSys 0x6D4C70: FontStringStruct's Offset / Target / BoxOffset are `TPoint2D<float>` and its operator= the compiler's: Load_String 0x6C0430's struct stores, the member-wise inlined copy; this replaces F1's written-out operator=). F3 +2 (fontmanager 0x6D1010 under `#pragma inline_depth(0)`, 0x6D1600 by a declared-then-assigned iterator and dead Styles.size() reads), 0x6CCE60 90 -> 10, 0x6D28C0 found exact. F2 +2 (ui_trade 0x650A40 with 0x653A80's body in place, the client's differing copy; 0x47D2E0); Change_Text 0x6CDBC0 unchanged at 25, F2B (high) parked it (104 forms). D3 +3 (DeltaTemplateClass<MoneyClass>::Assign 0x4A7120 / operator= 0x4A71A0, DeltaTemplateClass<DurationClass>::Get_Value 0x60ECD0: the aux constructors that blocked them are pad-held since D279; one combination of in-class declaration, inline-after-class definition and the money members measured +3 / -0). B4 +1 (0x552FC0: AvatarRObj typed RefCountPtr<CharacterViewAvatarClass>, the client's Create_NEW instance 0x53CF50). B5 +6 (chat_filter 0x4E2040 with 0x4E2B20 map(pred, al) and 0x4E2D60 _Tree::insert: two dead reads in the inlined Get_Child; ui_pda_equip 0x5D2C50 with 0x5D2F90 erase and 0x436980: a memset UnknownMountSlotStruct constructor). B11 (high) +1 (0x5D1A00: 0x5D2EB0 a plain clear(), the dead read in 0x5D2C50); 0x5C5DB0 parked at 6. B8 +2 (~AttribDirCollective 0x4DBFD0 with Detach_Owned_Mods's body in place, so clear() inlines _M_delete_node and emits 0x4DF850). B10 +1 (sclient 0x744C10 by a file-static flag accessor); 0x744560 9 -> 7 and 0x744D80 parked. B9 co 0x6FF7A0 136 -> 0 masked (14 raw frame-slot rows; co.cpp's Unknown_Find_Valid layer + a D272 type test), +0x514BD0. B6 inv_render 0x68C6B0 27 -> 8 (two file-static layers + a dead read), R1 (high) parked it. B6B (high) env_map 0x760770 106 -> 75, parked. B7 starmap_pip 0x7C2850 185 -> 39 (Is_Grouped through auxdata.h's Unknown_Find_Set_Field), R2 (high) +3 (0x7C2D00 ??_G and 0x7C2DF0 erase by file-static Delete_Labels / Delete_Label layers; 0x7C30E0 by Find_Set_Field's if / if body, its own bytes) and 0x7C2850 -> 16, parked. MV2 MainView Update 0x50F1B0 unchanged at 4 (one x87 add order). After the drain (weekly usage under the floor, the window reopened 15:25 for four bounded items): Q2 +1 (0x6CCE60: the `+=` wrapped in a file-static one-liner Add_Dots, so += / Get_Length / Store_Length go out of line), Q4 (high) +1 (sclient 0x744D80: a volatile store at the site pins the client's 12B0 / 12B4 store order), Q1 Is_Grouped 0x7C2760 and Q3 0x6D5C10 unchanged, Q5 Change_Text with Q2's lever unchanged (a layer over operator= sends operator= itself out; parked).
- **Builder, agy Gemini 4 Argon (high)** (the user's request, a first try of Argon's own quota): AR1 on mainview.cpp, 10:21 -> 11:57, 1,646,166 stream tokens: +2 (0x50D060, 0x50D520), Update 0x50F1B0 10 -> 4. Argon's weekly bucket is its own (no 5h window): 100 % -> 36.2 % for that one item (about 3.9 points per 100k tokens, ~2.6M tokens a week: one or two items of that size, or about five bounded ones). The shared "Gemini Models" bucket moved by about one point at the session start (50.37 -> 49.36 %, 5h 100 -> 98.99 %) and refilled since; the stream names only the Argon model. Samples `.work/run-2026-11-22/argon-samples.log`.
- **hubs.py top 10 (after: at 15:00, before the late items):** before Change_Text 0x6CDBC0 (43 open / 9 near), Get_Style 0x6D25D0 (26 / 5), 0x6D0A70, 0x744560, 0x50D060, 0x50D520, 0x50F1B0, 0x6FF7A0, 0x760770, 0x68C6B0 (142 helpers with open callers). After: Change_Text (41 / 7), Get_Style (24 / 3), 0x6FF7A0, 0x744560, 0x50F1B0, 0x760770, 0x68C6B0, 0x5F3770, 0x46B3C0, 0x4F2CB0 (127 helpers). Callers moved by the landed helpers: 0x650A40 (Change_Text's near caller) exact; the others are called, not inlined, so their callers' scores did not move (FontSys 0x6D47C0's 43 callers, 0x6FF7A0's, 0x6D1600's, 0x744C10's); 0x7C30E0's caller 0x7C2850 0.86 -> 0.94, Is_Grouped 0x7C2760 0.78 -> 0.92.
- **Calls (D246):** kept on client bytes: F1B's TPoint2D retype, B4's AvatarRObj type, B5's dead reads and memset constructor, B8's in-place body, F3's inline_depth(0) and dead reads, R2's auxdata.h body; kept PROVISIONAL (§4 item 8): inv_render's Unknown_Cannot_Use / Unknown_Refresh layers, sclient's Unknown_Chase_Flag accessor and 0x744D80's site volatile store; accepted B6B's d29d4b2e1 (block 1's fold comes back, masked rows fall overall, 0 lost); parked under D271: 0x6CDBC0, 0x6D25D0, 0x5C5DB0, 0x68C6B0, 0x760770, 0x744560, 0x744D80, 0x7C2850; queued (§4): the matcher tie-break by relocation target for byte-identical ??_E (0x47CCE0 / 0x47CDA0), the FontSys +0x2B4 sub-object for 0x6D5170, Is_Grouped 0x7C2760, the file-wide Cast<DeltaTemplateClass<int>> lead in sclient.cpp.
- **Traps filed** (workflow.md §3, 2cccc4b8c): trybatch compiles the tree of the path it is started from and its header hunks may not apply even from the worktree (measure header forms in a worktree with the header committed); a one-line same-file helper call spends a whole inline layer; dead reads inside an inlined callee right after the nested site move the cut up a layer; nested layers plus one dead read; one helper can need two source forms at its callers; a member-wise inlined copy means the implicit operator=; inline_depth(0) also sends implicit operator= out of line; masked calls can make a wrong template instance look exact; a pre-loop row copy folds the read pointer; never wrap a verify in `timeout`; a volatile store at the site pins a store VC6 sinks (never on the member declaration: it moves the constructor's EH-state store); a one-line helper around one statement moves the cut a whole layer where dead reads fall short. Pacing skill: a stale `.work/vc6_hosts.json` in a fresh worktree.
- **D66 for the maintainer's /accept-d66 (D202):** 0x441480 basic_string::compare leaves fontmanager (COMDAT, D66 (i), other holders keep it). No corrections PR: 0x5CE830 / 0x5E9410 came back exact in some landings but are not exact at the end, so their entries stay.
- **Pads (D279):** at the drain, no builder running (main tree, --hold --pool 1): aux pad 39 -> 28 (window 27..29, all five aux constructors exact), send pad 31 -> 46 (windows 4..13, 16..17, 38..54). +4 regained (co 0x701D70, 0x702240, 0x7045F0; sclient 0x74D990), 0 lost (e9d1e5fc9); after the late landings sclient 0x701D70 is pad-held (co holds it exact).
- **Verified vs not:** every landing's verify and link check (client, clienttest, udpreplay); the checker at c4d3fc6a9: clienttest 102 / 102 trace equal, udpreplay alex3 equal, handshake 54 / 54, client link 0 unresolved. The checker again at e9d1e5fc9 (after the pads): clienttest 102 / 102 trace equal, handshake 54 / 54, udpreplay alex3 7 of 8 sessions equal (as after last night's pads), client link 0 unresolved, e2e 25 / 25 (297 s). The late landings (Q1-Q5: two functions, attempts rows) passed their landing verify and link check. Not run: e2e and live scenarios (no behaviour change intended).
- **Side question (the user):** Windows Sandbox for the VC6 builds instead of pool VMs: not viable as the pool (one Sandbox instance at a time per Microsoft's FAQ; the feature is off here; it runs the host's OS build, not the proven Win10 21H2; an estimated 0.3-0.8 GB saved for that one slot). The real saving is host builds through vc6.py's local mode (`ENB_VC6_LOCAL=1`, ~1.1 GB a slot, 7-8 GB for seven, with a lock or per-session `subst E:`), which D48 (the user's) rules out today, or several compile slots per VM. Not queued: it is the user's call.
- **Coordinator notes:** the importer lock set the landing pace again (a landing queued 10-40 minutes behind builders' verifies; one lander timed out waiting): landing finished branches in batches of up to seven, one verify each, kept up. Order-only flips 0x5CE830 / 0x5E9410 toggled with header changes through the day.
- **For the user:** /accept-d66 for 0x441480 and the corrections PR (if any) before the run PR; the Sandbox / host-build question above; nothing for section 3.

### 2026-11-22 (day; review session on branch tools/hubs): PR merge order (#249, #247, then #248 through its landing), tools/re/hubs.py, the blocked rows reviewed, D41 rescinded (D283), .work cleaned; no reconstruction change

- **PRs:** #249 (corrections) before #247 (run) per D268; #248 (vessellaj) verified +11 / 0 lost on master's own merge, no rebase needed (the service regenerates the two conflicting generated documents). `/land` needs the head SHA (`/land 87f2680`); a bare `/land` is ignored. A contributor PR's own `checks` never runs from the fork; its landing PR's does.
- **tools/re/hubs.py:** the partial / parked / blocked functions ranked by their callers that are not exact (open, scored, near >= 0.8, score sum); `--show ADDR` lists one helper's callers. The lead: the font family (0x6CDBC0 Change_Text 43 open callers / 9 near, 0x6D25D0 Get_Style, 0x6D0A70, 0x6D47C0 FontSys); their last rows sit in shared inlined code (std::string's terminator store, FontStringStruct::operator='s loops). The next run works in hubs order.
- **Blocked rows:** 125 of the 146 `blocked` functions were exact (their last row predated it): each got an `exact` row naming its ledger holder. 0x4A7120, 0x4A71A0, 0x60ECD0 reopened as partial (their aux_roots losses are pad-held since D279). 18 stay blocked: six wait for the parent that inlines them (0x4DBFD0, 0x4E2040, 0x5D2C50, 0x7C2850), two tied vector deleting destructors (0x47CCE0, 0x47CDA0; their closures are exact now, a re-match is cheap), nine unreferenced shorts (D188), 0x4C32D0 (D283's item).
- **.work:** 33 -> 20 GB: build output in unreferenced scratch untouched since 2026-11-15, the landed worktrees' build/ folders, POC shots and e2e runs before 2026-11-22 (kept: the six `*-record` recordings and the cited 170034-session), 886 empty folder trees. Kept: eadata (EA's data, the only copy), the attempt log's and docs' cited folders, junction targets.
- **Calls:** none by the coordinator; D283 is the user's.

### 2026-11-22 (06:30 PST, night; run 2026-11-21-night, PR #247): the past five days' next items, then stuck and partial functions by bytes with tonight's inline-budget levers: 18 functions made exact by builders (+10 companions and shared helpers), about 45 cut by a third or more (cordcon handlePacket 1890 -> 661, ui_registration 0x5FBD30 900 -> 691, fp_tt 0x449EA0 510 -> 185, sclient 0x7436A0 485 -> 209); +33 pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, 21:44 -> 06:30, the user's goal: Claude weekly to 80 % (floor) and at most 85 % by 07:00; agy (Gemini 4 Hydrogen high) through two 5h windows or up to 50 % of the agy week; the past five days' "Next items" first, then stuck and partial functions by bytes. run/2026-11-21-night from origin/master 52c54b562 (baseline .work/imports.52c54b562.json). Plan log `.work/run-2026-11-21-night/plan.md`. Weekly usage 74 % -> 80 %; agy week 100 % -> 50.4 % left (window 1 spent by 00:20, window 2 from 02:52).
- **Builders, Opus** (medium unless said; round one of D271 on tonight's levers as new evidence): T0B +1 (dbgconn 0x824540: the file open as a static helper so the base constructor inlines), Set_Font 0x6C38F0 116 -> 78. T0A +3 (cpacket 0x738970 regained by the sibling's `?:`, its D240 entry deleted; sclient 0x747AF0; 0x55D8A0), 0x55D060 202 -> 32, 0x64D770 45 -> 7, 0x74ABC0 123 -> 48. GV3 (high, round two) +2 (ui_chat_panel 0x56C180 by inlining 0x56C6A0's body; ui_power 0x5DBFC0 by a plain base + `#pragma inline_depth(2)` at the file end) + six shared. GV4 +4 (ui_experience 0x58C450 / 0x58CB50, the chat panel destructor 0x562440, 0x5D6BC0) + four shared. RG: ui_registration 0x5FBD30 900 -> 691 (member reads for the inline accessor), 0x600000 384 -> 341, 0x5F3770 435 -> 432. LD: 0x46F120 327 -> 321; LandClass Render, 0x47A2F0, 0x470F80 parked. FS: FontSys 0x6CA0C0 183 -> 134; Update_Text parked. IB +1 (co 0x6F66E0 by dead code in the callee 0x6F8C70), 0x522860 58 -> 56. SH +1 (0x8568A0), cordcon handlePacket 1890 -> 661. HV: pdaint 0x693E70 78 -> 44; htmlview 0x7710D0 unchanged. SB: ui_starbase 0x634140 67 -> 20. SX +1 (0x42D050), env_map_manager 0x760770 170 -> 106, sclient 0x7436A0 485 -> 209, 0x74CA90 379 -> 321. IB2 +1 (ui_manu 0x5B4850), 0x5B5320 120 -> 0 and 0x61DF80 134 -> 0 masked (frames left), 0x5443F0 190 -> 57. SP +1 (extrap 0x70F630), 0x650A40 13 -> 5, 0x7E3A20 46 -> 4. RX: 0x5C5DB0 155 -> 6, 0x68E360 123 -> 15, 0x65F780 143 -> 22, 0x7A8B70 352 -> 317.
- **Builders, agy** (Hydrogen high, 12.8M stream tokens in all): A1 0x6E2CC0 38 -> 23, unknown_82ecb0.h in eff_seek / eff_o. A2 relocaudit's rows (ui_ping 0x5D7D60 and ui_faction 0x58E6F0 call the client's targets, three names), trybatch refuses case-only form names. A3 +1 (ui_ship_cust 0x618CA0), 0x5821C0 masked 4 -> 0, 0x5946D0 18 -> 10. A4 ui_mount 0x5C77A0 172 -> 3, influence 0x7E87C0 32 -> 8, fp_tt 0x449EA0 510 -> 185. A5 OrbitalManager 0x4F45A0 119 -> 0 masked, 0x80D5E0 116 -> 31, 0x75DEE0 to 2 raw bytes. A6 mainview 0x510D40 124 -> 0 masked, 0x50F1B0 39 -> 10. A7 +2 (ui_attrb_skill_panel 0x548D60, chatgadg 0x65BFD0), 0x542250 185 -> 29. A8 +5 (stars 0x481DB0, co 0x6FE1E0, co 0x6FBEF0 by two-layer find helpers).
- **Calls (D246):** rejected A2's `#line 205 "..\shared\duration.h"` around pkmessageline's Clamp_Int (a faked file name; reverted in its branch; §4: Clamp_Int into duration.h with an aux pad check); kept PROVISIONAL (§4 item 8): 0x5821C0's inline copy of 0x584000, unknown_6ca0c0.cpp's static Append_Dots copy, 0x693E70's second play block, 0x7E3A20's dead pos copy, 0x75DEE0's D272 devices, ui_starbase's file-static accessors, ui_manu's explicit UnknownRTTIClass instantiation; kept on client bytes: GV3's / GV4's plain bases and file-end pragmas, the textgadg.h setters, SH's wlib getPointer on the CordListClass stand-in, SX's sprintf argument and Z case; names NAME 1: Open_Log, Set_Unknown244, UnknownPowerParentClass, UnknownExperienceParentClass, Set_Unknown3B, Set_Unknown58, Unknown_Experience_Find, Unknown_Register_Key, Unknown_View_Layer, Unknown_Map_Manager; RX's kernel.h Is_Alt() dropped for `(bool)event.Alt` (the header line moved pairs); queued: crt_registered_starts misses atexit through incremental thunks, bytematch-ww3d2.json's stale Z / R duplicates (the generator's filter).
- **Levers filed (workflow.md §3.1.2, 17 new bullets):** VC6 inlines a same-file function by its own IL size (a static helper for its call-heavy part; dead code in the callee cuts inline sites, dead reads in the caller add them); a member read for an inline accessor spends no budget and its reverse is the client's form where it reads through one; a client out-of-line call can be a whole same-file function inlined; a file-end `inline_depth` governs templates' nested calls and one more file-local layer under it sends a find out of line at one site; the member id into a local before a packet; a pointer-local store as an alias barrier; jump-target blocks after their last jumper; an earlier cut can compensate for a missing accessor.
- **D66 moves for the maintainer's /accept-d66 (D202):** 0x56CBE0 (to ui_chat_panel), 0x5BF350 (leaves ui_power), 0x433A10 (leaves ui_chat_panel, 18 holders), 0x7C4FF0 (enbdazzle -> target_find). **Corrections PR first (D268):** accept-corrections-run-2026-11-21-night: the 0x738970 D240 entry deleted (regained).
- **Pads (D279):** at the drain, no builder running (main tree, --hold --pool 1): aux pad 9 -> 39 (the only value with all five aux constructors exact after tonight's co.cpp edits; 36-38 hold four), send pad 53 -> 31 (no value keeps all six watched; 27..34 keeps 0x74D990 / 0x758210 with 0x702240 in co): +6 regained, 0 lost (db64fd95c).
- **Verified vs not:** every landing's verify and link check (client, clienttest, udpreplay); the checker at 9ed06bbf8: clienttest 102 / 102 trace equal, udpreplay alex3 equal, handshake 54 / 54, client link 0 unresolved, e2e 25 / 25 (282 s). The checker again at db64fd95c (after the pads): clienttest 102 / 102 trace equal, udpreplay alex3 the same comparison as at 9ed06bbf8 (message blocks 7 of 8 sessions, as before), handshake 54 / 54, client link 0 unresolved, e2e 25 / 25 (297 s). Not run: live scenarios (no behaviour change intended).
- **Coordinator notes:** the importer lock set the night's landing pace (bring-overs waited 10-30 minutes behind builders' verifies; nine landings in eight batches); agy's first window went in 2.5 h with three builders (~35 % of the agy week per window), so the 50 % cap allowed about 1.4 windows; three agy builders hit the quota mid-item and resumed from their worktrees at 02:52.
- **For the user:** the four D66 moves (/accept-d66) and the corrections PR before the run PR; nothing for section 3.
- **Next items:** (1) the frames of 0x5B5320 (0x160 vs 0x140) and 0x61DF80 (0x94 vs 0xA0), both masked 0; (2) 0x510D40 / 0x5C77A0 / 0x4F45A0 / 0x75DEE0's last raw rows; (3) cordcon handlePacket 661 (Ready_.push_back's insert inlined at the other site); (4) ui_registration 0x5FBD30 691 (case 0xD's tail, case 0xC's pointer in ebx); (5) the provisional forms of §4 item 8; (6) Clamp_Int into duration.h with an aux pad check.

### 2026-11-21 (22:00 PST, evening; run 2026-11-21b, PR #246): stuck functions by their exact siblings and the Get_View() lever: 12 functions made exact, nine cut, the dsp generator's stale projects; +12 pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, 18:05 -> 22:00, the user's goal: outstanding items until 22:00 with no more than two subagents at once (builders, the checker). run/2026-11-21b from origin/master 67c6da79e (baseline .work/imports.67c6da79e.json). Plan log `.work/run-2026-11-21b/plan.md`. Weekly usage 73 % -> 74 %.
- **Builders** (Opus, medium; round one of D271 unless said): SC (ui_scut, boolpars, kernel): +2, kernel 0x443270 Cycle_Focus returns bool, ui_scut 0x610F80 through Get_View(); parked 0x49A430, 0x611300, 0x611710. PX (px, px_callback_accurate): +4, 0x44E470 Overlap, 0x44F6E0 On_Exit (Overlap's exit half), 0x44F8F0 / 0x44FAD0 (`pos + Extent`); 0x44C2E0 / 0x44C520 / 0x44C690 / 0x450620 were already exact (stale markers); 0x44C900 parked at 88. GV (the Get_View() lever over 29 functions reading InterfaceClass's View): +4, ui_group 0x594040 / 0x595530 / 0x597650, ui_interrupt 0x59E2C0; six cut. AU (audio): +2, unknown_431e30 0x4328B0 Update and its const_iterator conversion 0x432C00 (D272 devices); musiclist 0x437C30 38 -> 31; 0x43A1F0 parked. V2 (round two of GV's cuts): 0 / 0, 0x5689D0 61 -> 37, 0x618CA0 29 -> 24, 0x6120E0 parked (the lever dead there).
- **Tools:** dsp.py's write deletes the generated .dsp / .dsw it no longer makes and the folders that leaves empty (the retired stand-in program's programs/clientpoc/clientpoc.dsp outlived D280; the user); test_dsp 12 / 12.
- **Calls (D246):** C1 Cycle_Focus returns bool (the client's `mov al,1` store-and-return); C2 Get_View() at InterfaceClass view reads, bare `View` too (four functions exact by it); C3 On_Exit written as Overlap's exit half (the client loads Callback once); C4 dead-read devices kept in 0x4328B0 / 0x437C30 / 0x44F6E0 (D272); C5 0x6120E0's mask passed uncast (the client reads a dword); rejected: AU's `?:` form (setcc the client lacks), V2's idx / Vector2 forms (mov copies, another frame); the partial cuts kept (verify neutral).
- **Pads (D279):** at the drain, no builder running (main tree, --hold --pool 1): aux pad window 8..10, stays 9; send pad window 50..57, stays 53; no change, nothing regained or lost.
- **Verified vs not:** every landing's verify and link check; the checker at 25744c4e0: linkgate (client 0 unresolved), clienttest 102 / 102 trace equal, udpreplay alex3 equal, handshake 54 / 54, e2e 25 / 25 (283 s). V2's landing (source forms only, 0 / 0) after it: its link check. Not run: live scenarios (no behaviour change intended).
- **Coordinator notes:** a game on the host (11.8 GB) left 0.5 GB free at 18:50: the four free VMs were stopped (`stop-idle --minutes 0`); the pool's 4 GB lease floor then held the builders.
- **For the user:** nothing for section 3.
- **Next items:** (1) the sibling table's remaining tier-0 leads (0x738970, 0x64D770, 0x824540, 0x74ABC0, 0x7ACBB0, 0x45BC30, 0x55D060, 0x6C38F0; §4); (2) the Get_View() lever's partial cuts, second round (§4); (3) relocaudit's rows; (4) tools: trybatch flags case-only form-name collisions.

### 2026-11-21 (17:00 PST, day; run 2026-11-21, PR #242): the user's nine client gaps (six fixed on our build and one already working, live; two the server's), one client build for all testing (D280: every stand-in retired, programs/clientpoc deleted), the effect path mapped and its last near misses cut, the data-relocation audit (D281) and the sibling check (D282); +16 pairs over the run's baseline, 0 lost outright beyond one D246

- **Session** Opus coordinator, 11:25 -> 17:00, the user's goals: the nine gaps they found playing our build (effects first: map the effect functions on the app's path and make them exact), then non-exact functions, spending +7 % of the week by 17:00 (67 % at 11:25 -> 73 % at 15:49 (target 74)). run/2026-11-21 from origin/master 8377691ac (baseline .work/imports.8377691ac.json), sp_flight's three commits cherry-picked. Plan log `.work/run-2026-11-21/plan.md`. Gap tests on the local Net-7 server only (the user; memory gap-tests-live-only), one live run at a time under `.work/coord/live.py`.
- **The gaps** (live, retail against ours): (3) starbase emotes, (4) the refinery's ore list, (5) the manufacturing drill-down, (6) ability area effects, (7) ability sounds, (8) the galaxy map's opaque planet picture, (9) the warp slipstream: fixed or confirmed working (the user confirmed 3 and 7); (1) private chat Join -> New and (2) Join -> Existing's input: the server's behaviour (the user): Net-7's CCE_INSERT_CHANNEL answers nothing, so no window and the client's pending flag (+0x225) blocks later joins; Existing's box is digits-only (edit flags 0xC4) on retail too.
  - 6 / 7 / 9 (WARP, EMAP's map): the POC's hand stand-in for 0x725AD0 returned the mount's local matrix, not the owner's slot +0x28 transform times it, so every positioned effect and its 3-D sound sat at the sector origin; unknown_725050.cpp's four functions exact (+4). sp_warp (Enrage Group's area effect, the slipstream and the camera's lag as retail).
  - 4 / 5 (TERM): ui_manu.cpp's UI aux classes had their own zero `UnknownGlobal` statics; since the template globals were numbered every Cast failed (auxdata.h(155) asserts); they derive from the real Delta types. sb_refinery / sb_manufacture* assert the lists (e2e `expect-ink`).
  - 8 (GMAP): starmap_data 0x7BEAD0 and galaxy_map_robj 0x7B3770 used Alpha2D where the client copies 0xC01180, Additive2D: exact functions with the wrong preset (D281). sp_galaxymap; d3d8shot's `shot dump_NAME` draw dump.
  - 3 (EMOTE), 1 / 2 (CHAT): not reproduced on the run head; sb_emote*, sp_chat_private added.
- **One client build (D280; NOSTUB, TOOLS, combined as NT):** the 21 generated stand-ins and 13 null globals were mostly callers declaring the wrong class (fixed to the real one) and globals placed by .data / .bss order; hand stand-ins retired (0x744240, 0x6CE420, 0x846C90 exact); programs/clientpoc deleted; `build.py link --program client` fails on any unresolved symbol; clientpoc.py -> clientrun.py; linkgate, wt.py, dsp / msdev, build_client and the docs moved; dialogs and CRASH lines in the d3d8shot proxy. NT's checks: client 0 unresolved, 286 tools tests, e2e 25 / 25.
- **Effect path (EMAP's map `.work/run-2026-11-21/effects-map.md`):** 342 functions from the effect packets down, 335 exact at the start. Made exact: unknown_725050's four (WARP), eff_robj 0x6EF740, eff_seek 0x6F1390 / 0x6F1AD0 (EFX), soundlib 0x43D3E0 + 0x4406E0 (SND: also a behaviour fix, SoundSecsBetweenCalls in ms). Cut: eff_line 0x6E6030 173 -> 0 masked (stack slots only; EFX, EFX2), cameraeffects 0x6E2CC0 63 -> 38 (CAM). Parked: eff_seek 0x6F0D40 (the user's form tested: res 23; reads through point res 3 with the kept product lost), sectorsound 0x43C780 (SND2, SND3: the sibling's nesting refuted by the client's own return path).
- **Wrong objects (PRESET, D281):** objmatch masks relocated fields; 12 wrong-object sites fixed (presets in proj_man, mainview, dynamic_window_icon / _toggle; strings in skillnam, gd_attrb_skills, avatar_desc; mousetbl's AssetManager; ww3d2 SimpleScene Add_Tail; ...); tools/re/relocaudit.py (27 exact functions flagged on the head).
- **Siblings (D282; the user):** tools/re/siblings.py and `.work/run-2026-11-21/siblings.md` (308 parked / blocked: 273 with an exact sibling, 37 tier-0 leads). First rounds: musicmanager Load_INI 0x43A1F0 188 -> 6 (+2; SIBA), PxList::Set_Corners 0x44C900 724 -> 88 (+2; SIBB), both by inline-budget levers rather than the sibling's shape: a sibling row can be the function's caller (SIBB) and already the client's form (SIBA).
- **Calls (D246):** C1 / D280 the one client build's design (the user's direction, the ClientPOC data folder kept); C3 the `if (0) { dead call; }` budget device; C4 0xC01180 is Additive2D; C6 the UI aux classes derive from the Delta types; C7 the watchdog start at process start; C8 NOSTUB's global placements (0xBE350C observer.cpp, 0xB08C90 gadget.cpp, 0xBA8C20 ui_chat_panel.cpp interim, D137); C9 / D281 relocaudit is a report; C11 **D246 0x5E9410** (ui_radio_main, send-pad correlated in WARP's landing, +4 / -1; its regain round is the pad sweep); C12 the two arms of 0x6E6030 differ by the client's bytes.
- **Pads (D279):** at the handoff, no builder running (main tree, --hold --pool 1): aux pad 11 -> 9 (window 8..10), send pad 37 -> 53 (window 50..57), +3 (co 0x6FB1E0, sclient 0x702240, 0x758210), 0 lost; 0x5E9410 not regained (its D246 entry stays).
- **Verified vs not:** every landing's verify; the checker at 19799942d (the first one-client commit): linkgate (client 0 unresolved, no stand-in), clienttest 102 / 102 trace equal, udpreplay alex3, handshake 54 / 54, e2e 25 / 25 (301 s), live sp_warp PASS; the client linked again at c2bb0648e; SIBA / SIBB landed with the full link check. Each gap's live retail / ours runs are in the builders' worktrees' .work/e2e (plan log). Not run: retail under the new CRASH watch; a long POC / play session on the client build.
- **Coordinator errors:** a TaskStop on a lander with queued branches killed SND3 / CAM / SIB's landing mid-verify (relanded; trap in the pacing skill); that relaunch passed --no-link on an app change (the checker linked the head after).
- **For the user:** (1) merge the corrections PR #245 (D268: +0x5E9410), then #242; (2) the untracked programs/clientpoc/ (clientpoc.dsp, gen/) left in the main tree by the old generators can be deleted; (3) nothing for §3.
- **Next items:** (1) the sibling table's tier-0 leads (`siblings.py ADDR --shape`, check `refs` and `attempts.py show` first); (2) relocaudit's rows (§4 item 1); (3) 0x6E6030's q form, 0x6E2CC0's r24 / r26, 0x44C900's last two insert sites, 0x43A1F0's this / name swap; (4) live.py's FIFO ticket; (5) the unknown_82ecb0.h include in eff_seek / eff_o / unknown_7979a0.

### 2026-11-21 (10:20 PST, day; e2e session on run/2026-11-20-night): `sp_flight`, every flight input and a warp to a distant nav point; retail and ours pass with the same packets; arrow keys now posted as a keyboard does; no reconstruction change

**Done.** `tools/harness/e2e/sp_flight.scn` (named only, `--live --db-snapshot 7`): the thrust gadget's upper half
(forward, again stops) and lower half (reverse, again stops), A / Z held, the four arrow keys, the right button held
with the pointer left / right / above / below, then W, the target panel's >> twice (Nav Group Shrine, 54.95k) and Q;
each manoeuvre asserts its packet (MOVE / TURN / TILT; WARP, then WARP_INDEX) and the pose change on the camera.
e2e.py: `hold VK for S` (a fixed count of downs, 50 ms apart), `rdrag X,Y for S`, `pose-mark`, `expect-pose KIND
MIN`. clientpoc.py: `key_lparam` gives posted keys their scan code and the extended bit (the arrows had none, so
the client read numpad keys and nothing turned). shot_mask.txt: the shots after the turns are `skip` (heading and
brightness vary between two retail runs). README "Space" has the details.

**Calls.** W's nearest nav point is ~1.35k off where the manoeuvres end, and the server refuses Q (a
MESSAGE_STRING, no warp; run 094456), so the scenario steps to a distant one with the target panel's >>.

**Verified.** Retail PASS (runs 095049, 100027); ours (ClientPOC\release\client.exe of 06:14) PASS (100439), no
gen stand-ins hit, `compare`: SAME 201 packets. The default replay set on ours with the new key lParams: 25 / 25
(100944-session). Found: in Jupiter ours is 5-8 of 255 darker than retail at the fixed start pose (space_entered
49.8 against 55.9 / 57.5), the sector brightness fault E2 filed for sector 4505 (§4), so not a new item.
Not run: `e2e.py retail` (the paired runner) on sp_flight; the run's retail check of the other scenarios.
The user then saw the warp slipstream missing on ours: sp_flight shoots warping_3s / warping_8s (runs 101901 retail, 102315 ours, both PASS); filed in §4 (the shots differ in the camera too, the assets load on both).
- **Next step:** the warp item in §4: compare what retail and ours create for the WARP (OBJECT_EFFECT DIDs in antprox.out, then WarpEffectClass / the camera), starting from runs 101901 / 102315.
- **Traps:** an arrow key posted with lParam 1 is the numpad's (README 'Extended keys'); W's nearest nav point can be too close to warp (the server's MESSAGE_STRING, no WARP_INDEX); a heredoc mangles backslashes in Python (write the script with the Write tool).
- **Outside git:** runs under `.work/e2e/*-sp_flight` (retail 093925, 094456, 095049, 100027, 101901; ours 095533, 100439, 102315), `.work/warpfiles.py`; Net7.exe running (restarted by each `--db-snapshot`); no VM leased. `tools/eol.py fix` turned docs/workflow.md (committed CRLF) to LF: left uncommitted.

### 2026-11-21 (07:00 PST, night; run 2026-11-20-night, PR #237): progress.md §4.1 pruned to open work, sp_combat passing on our build (the asserts are the client's own; the stops were the harness), and the near-miss functions by bytes: 12 functions made exact by builders (+2 out-of-line companions), +21 pairs over the run's baseline, 0 lost outright beyond one D240

- **Session** Opus coordinator, 00:29 -> ~07:00, the user's three goals: reach 70 % of the week by 07:00 (61 % at the start, 67 % at the end); prune §4.1 of completed items; continue the stuck / not-exact functions; resolve sp_combat's failure on our build. run/2026-11-20-night (PR #237) brought up to origin/master e6b2e3555 (baseline .work/imports.e6b2e3555.json). Plan log `.work/run-2026-11-20-night/plan.md`.
- **§4.1 pruned** (589e8dead): 448 -> 391 lines, each item checked against not-exact.md, the ledger shards, attempts.csv and the tree (`.work/pr/chk.py`); ~20 items deleted, ~45 cut, the dated / per-run bullets refiled by file. Later refreshes from the reports: 9aeae6d85, 54b7a1ae2, 3d7fd6a4f; doc-filer d8bd82e39 (levers and traps).
- **sp_combat** (ES, d88834cf9; SL): passes on ours (run 012729) and retail (013051). The effect_description asserts (266 / 318 / 348) are the client's own on Net-7's data: retail's messages.log has them too, InvRenderClass 0x68C6B0 rebuilds the item properties every frame and its skip test matches the client's bytes; ours logs ~3x as many only at ~3x the frame rate. The stop was `wait-quiet proxy` never going quiet: the stub log reopened stubs.log per line (a CreateFileA in d3d8shot.log each): e2e.py filters its own opens, and stubs/stub_log.cpp now opens once and writes stderr as whole lines (SL: clienttest 102 / 102, e2e 25 / 25). Second stop: Next Target picks our own ship when the hulk is within the radii sum (targeting code exact): the scenario presses N until the hulk's one-verb VERB_UPDATE.
- **Made exact** (builders, Opus high; masked rows before): 0x553AF0 ui_avatr ctor (4; NM), 0x63CA50 (14), 0x642740 (56), 0x63AAF0 (20), 0x63D280 (28) ui_starbase (SB), 0x63E2B0 (14), 0x640360 (48) (SB2), 0x625A60 ui_shipcust (177; SC), 0x5EF0B0 (6), 0x603A60 (19), 0x5F9460 (100) ui_registration (RG, U1), 0x54CBC0 ui_avatar_cust (29; U3), plus the companions 0x5FFFE0 (Get_Selected's COMDAT), 0x609310 (always.h min<int>), shared 0x47D010 / 0x47D440 / 0x47D640.
- **Cut, not exact** (before -> after): 0x6CA0C0 FontSys effect 430 -> 183 (FX), 0x65CCD0 chatgadg 550 -> 85 (NB, NB2), 0x61BD80 174 -> 49 (SC; SC2 no cut), 0x6366A0 121 -> 12, 0x63AC60 10 -> 1 (SB2), 0x749ED0 40 -> 21 (SX), 0x5946D0 29 -> 18 (NB), 0x522860 66 -> 58 (CB), 0x5F3770 454 -> 435 (U1), 0x474B30 223 -> 221 (RD). Worse for an exact companion (RG, kept): 0x5FBD30 589 -> 900, 0x600000 363 -> 384. Parked (second round without a cut, D271): 0x7C5690, 0x7BB570, 0x7BCA70, 0x7EDCB0, 0x641FA0. No cut, partial: 0x512BB0, 0x5821C0, 0x574710, 0x639630, 0x6D64C0, 0x68CCC0, 0x521C10.
- **Levers proven** (filed in workflow.md §3.1.2): an inline constructor in a mem-initializer list as a scheduling barrier, fixed by a member struct with its own inline ctor (NM, RG); a file / class accessor at the first off-by-one register site (SB, SX, NB2: an accessor read is evaluated before call-valued arguments and kept callee-saved); one inline layer around the nested std call the client makes out of line (SB's bucket_count()); accessors combining non-additively with re-swept dead reads (SC); dead reads move the budget in discrete steps: map each site's call mix before a sweep (SC2); a shared tail written once at the end and reached by goto from the first case (U3); a Matrix3D copy with ??_H at one site only is a missing inline layer with a copy-constructed local (SB2); always.h `min<T>` for a by-value out-of-line min (U1); a float local's `fstp st(0)` (RD). Dead ends: inline_depth(1..3) (= default), explicit specializations to keep calls out of line (SX).
- **Landed** (one lander at a time; per batch in the plan log): ES; NM (+1); SB (+4); SC + FX (+1); RD + SX + NB + SL + RG (+4, 0x5CE830 under D240); SB2 + SC2 (+2); NB2 + CB + FS + U3 + U2 (+4, D66 move 0x6D5B10 unknown_6ca0c0 -> fontsys); U1 (+2).
- **Calls (D246):** C1 sp_combat's asserts are client behaviour (no app change); C2 UIAvatrPartSel {Part, Metal} at ui_avatr +0x1BC; C3 SC's accessors and the B08CC4 | B08CB8 order from the client's loads (no other site has the swapped form); C4 Set_Complete stays file-local (FS: as a FontSys member it flipped 0x5CE830 on a base without RG; retry is §4's item), 0x6D5B10 to fontsys.cpp by the client's order; C5 **D240 0x5CE830** (ui_option_quit; UIComboBoxClass::Get_Selected is the client's out-of-line getter 0x5FFFE0, callers 0x5FEF96 / 0x5FF0E3), and RG's exact forms kept over 0x5FBD30 / 0x600000's residue rise; the regained D240 0x6A4F40 (skill_data) entry deleted; CB's RefCountPtr<ClientItemPropertyClass> retype by the funclets 0xAAC3C0.. / 0xAAB9B0.. with its losses regained.
- **Pads (D279):** at the handoff, no builder running (d65e7ae73): aux pad 11 kept (window 9..11), send pad 41 -> 37 (a single-value window), +3 pairs (sclient 0x701D70, 0x74D990, 0x758210), 0 lost; `--lockfree` refuses outside a worktree, so both sweeps ran `--hold --pool 1` (noted in the skill).
- **Builders** (Opus high unless named; subagent tokens): PR §4.1 ~167k (medium), ES ~253k, NM ~259k, SB ~333k, SC ~349k, FX ~468k, RD ~324k, SX ~228k, NB ~322k, RG ~450k, SC2 ~235k, SB2 ~272k, NB2 ~216k, FS ~167k, CB ~171k, U1 ~176k, U2 ~202k, U3 ~156k; Sonnet: SL ~59k, landers (7), doc-filer ~88k, checker ~54k.
- **Meter:** 61 % at 00:29 -> 66 % at 03:45 -> 67 % at the handoff (target 70): the burn fell to ~0.5 %/h with three to five builders after 03:00; the last launches (04:24, 04:57) were bounded by the landing capacity before 07:00, not by usage.
- **PRs:** #237 (this run) and its corrections PR (D268: +0x5CE830 D240, -0x6A4F40): #239 (corrections, +1 / -1) waits for the user's merge; #237 ready after it, with one D66 move for `/accept-d66`.
- **Verified vs not:** every landing's verify, stand-in and link checks; SL's clienttest / e2e on its branch; the checker at 0f84cd1ed: clienttest 102 / 102 trace equal, udpreplay alex3 7 of 8 (baseline), handshake 54 / 54, e2e 25 / 25; sp_combat on the run head's client (with SL's stub log) PASS (run 062035, 64 s). Not run: a POC session.
- **For the user:** (1) merge the corrections PR, then `/accept-d66` on #237's head (the 0x6D5B10 move); (2) the meter ended at 67 % against the 70 target; (3) no decision parked for §3.
- **Next items:** (1) 0x63AC60 (1 row), 0x5821C0 (4), 0x6366A0 (12), 0x749ED0 (21), 0x5946D0 (18), 0x61BD80 (49) with their §4 leads; (2) 0x65CCD0 (85: sclient's weight) and 0x6CA0C0 (183: STRETCH's operator=); (3) 0x68CCC0's function-wide append state; (4) 0x5FBD30's frame / temporaries now that 0x603A60 is exact; (5) Set_Complete as a FontSys member on the current base; (6) `sp_warp` as a scenario; (7) the budget-device and tool items of §4.9.

### 2026-11-20 (23:45 PST, night; e2e session on run/2026-11-20-night, PR #237): the first live space scenario, `sp_combat`, from the user's recording; retail passes, ours stops in an effect_description.cpp assert loop on entering space; no reconstruction change

**Done.** The local Net-7 server restarted after the host's reboot (Docker Desktop, `net7-mysql`, Net7.exe; a launch
through start_server.bat died while MySQL warmed up, Net7.exe launched directly works). A test character, Elanor
(avatar 7, slot 1, Terran Enforcer), set in the DB by hand at the user's request: 50/50/50, hull upgrade 6 (72,000
hull, 5 / 4 slots, assets per Player::ShipUpgrade case 6), every Enforcer skill at its net7.skills cap (19), docked
at Jove's Fury (starbase 44, station sector 10701); script `.work/elanor_max.sql`, the rows before it
`.work/elanor_backup_20261120.sql`. The user recorded a space session (`.work/e2e/223904-record`: /createmob 1993,
skills, fire all, loot, warp, a second fight). a0368c85d: `sp_combat.scn` (spawn, E, hotbar slots 4 / 5, F to the
kill, N, loot until the hulk is empty), `_login_space.scn` (`_login_live_account.scn` split out of `_login_live`,
plus `select.slot1`), e2e.py `key VK until ...` and `sp_*` scenarios only when named; README section "Space".

**Verified.** Retail: sp_combat PASS (run 232121: 2 SKILL_ABILITY, 1 kill, 6 INVENTORY_MOVE; 65 s, 149 s with
`--db-snapshot 7`'s restore). Ours (ClientPOC\release\client.exe of 11:00): FAIL at `_login_space:11` (run 232902):
the assert flood in §4's new item. Parse check: sp_combat, sb_refinery, hot_keys unchanged in their step counts.
Not done: the recording's warp and second fight as a scenario (`sp_warp`).

**Calls.** `sp_*` names the live space scenarios, outside both default sets (a second character; the `sb_*` set
plays Zanor docked). The PDA drag from the recording dropped for the hotbar the rows hold (a replayed drag missed).
Net7Proxy comparison for the user's steering-lock report: the user found it does not recur under antprox and
dropped it; the login host trap (auth.ini, VirtualStore) is in workflow.md §3.7.

**State outside git.** Net7.exe / Net7SSL.exe running (local server), `net7-mysql` up; the user edited the install's
`Data\common\network.ini` to localhost (backup `network.ini.sunrise-bak`); untracked `antprox_2026-11-20_*` logs in
the repo root (antprox runs with the repo as working folder).

### 2026-11-20 (19:45 PST, evening; review session): the first outside contribution (#226, #228 by vessellaj, Codex / gpt-6.1-sol) reviewed, their conflicts with master resolved, and the verify service taught to solve such conflicts itself (D278); no reconstruction change of ours

- **Reviewed:** #226 (`Opposed_Roll_Odds` 0x4F25D0 exact through a separate accumulator; `vc6-verify` +1 pair, 0 lost) and #228
  (drag_mouse.cpp's 0x684F20 and 0x685060 through a `Vector2 Position` member at +0x08; not yet verified). Both follow
  the conventions (NAME tags, attempts.csv rows, notes, model and accountable person). The contributor builds with
  VC6 under Wine, which D146's documents do not cover.
- **The process against github-plan.md §4.5.7:** claim and verify worked as planned; see the note added there for
  what did not (first-time contributors' `checks` wait for approval; #224 merged between verify and landing, so
  both PRs conflicted in names-review.md / not-exact.md; the stale test merge verified on every pass; #228's stash
  `.txt` gated).
- **Done:** master merged into both contributor branches with the two documents regenerated (62e52d91e on #226,
  5d1555c2a on #228; "Allow edits by maintainers"), a comment on each. Tools PR: verify_pr.py's own merge for
  conflicts confined to the generated documents, regeneration in the verify worktree, the gate's stash rule,
  tests (tools/test_verify_pr.py), CONTRIBUTING.md, github-plan.md §4.5.5 / §4.5.7, workflow.md §3.
- **Calls (D246):** D278 (above). Not changed: verify_watch.py's `BOT_FILES` (a PR with a stash file still needs
  `/land`), since what lands by itself is the user's.
- **For the user:** `/land` on #226 and #228 once verified at their new heads (the rehearsal's sub-step 3; #228 needs
  `/verify-approved 5d1555c` until the tools PR is on master); whether first-time contributors' `checks` should
  need approval (repository setting); Wine as a documented VC6 route (D146).

### 2026-11-20 (17:50 PST, day; run 2026-11-20, week plan session 7): stuck and partial functions by bytes plus a $42.98 Batch API variant run (the user's $45 to 2026-12-01): the card's NOT EXACT 933,056 -> 844,368 (-88,688 bytes), byte-exact 5,103,504 -> 5,201,824 (+98,320), exact functions 25,998 -> 26,095 (+97: 21 by builders, 71 by Batch API variants, the rest companions); +111 pairs over the run's baseline (the card 42,619 -> 42,726), 0 lost outright; the week's review below

- **Session** Opus coordinator, launcher start 07:15. How it started: clean (session 6's handoff present). #223 (S6's corrections PR, green by itself) merged by the coordinator (D261); #222 frozen, so run/2026-11-20 was stacked on run/2026-11-19b (baseline .work/imports.21177f4e1.json); the user merged #222 at 07:43 and joined by Remote Control from about 07:40 (questions on the Batch API, the $45 budget, `max_size`'s 146 holders).
- **Batch API (the user's call, 07:55: $45 left to 2026-12-01; D184 / D185's variants.py, run `s7`):** every resolvable NOT EXACT entry (705) ranked by `.work/coord/s7_rank.py` (newest attempts residue / similarity / rounds / size <= 3 KB; held functions out; each request carries its newest attempts evidence as a clue); round 1 281 requests ($25.57), round 2 the 153 nearest misses ($17.41); `try --fit` on the pool: **round 1 57 exact (52 clean), round 2 20 more (all clean): 71 functions applied (VAP, VAP2), 28,487 bytes, +77 pairs, 0 lost**. About $0.60 per function made exact, outside the weekly meter. $2.02 left. `.work/variants/s7/` (pick, rank.tsv, clues, requests, results, cost.log).
- **Builders' stuck / partial functions (D271-D275), made exact (21, ~70 KB with the companions):** 0x619470 / 0x623080 ship customisation (SCU), 0x6B9BF0 DebrisFieldClass::Render 6.2 KB (NX), 0x5806E0 ui_cpit (CP), 0x75BE00 decal Load (SD), 0x745FF0 / 0x747FA0 sclient (SCL), 0x78FCB0 / 0x8335D0 / 0x56FD30 / 0x78E330 (FL, SD's loop lever), 0x554E80 avatar creation (AV), 0x5790C0 combobox Init (PU), 0x5AFFC0 ui_manu (RM), 0x54BD30 starbase avatar (SA, first source), 0x63A100 / 0x637130 / 0x637A90 / 0x63C590 / 0x6390A0 / 0x63B630 ui_starbase (UB). Cut, not exact (masked before -> after): 0x7710D0 htmlview Parse 244 -> 218, 0x6CA0C0 FontSys effect 3291 -> 430 (11.7 KB, never worked before), 0x600000 597 -> 363, 0x5FBD30 672 -> 589, 0x5EF0B0 45 -> 6, 0x474B30 257 -> 223, 0x6D64C0 Update_Text 413 -> 158, 0x625A60 741 -> 177, 0x61BD80 279 -> 174, 0x5821C0 313 -> 4, 0x642740 293 -> 56, 0x65CCD0 913 -> 550, 0x749ED0 391 -> 40, 0x7EDCB0 145 -> 123, 0x553AF0 43 -> 4, 0x5946D0 125 -> 29, 0x54CBC0 83 -> 31, 0x512BB0 15 -> 0 masked (raw 14), 0x574710 313 -> 24, 0x7BCA70 73 -> 66, 0x7BB570 77 -> 47, 0x639630 279 -> 3, 0x63CA50 166 -> 14. No cut: 0x5F3770, 0x470F80, 0x46F120, 0x522860, 0x73B150, 0x812390, 0x68CCC0, 0x53BD40, 0x7C5690, 0x693E70. Parked list 148 / 98,832 -> 139 / 93,632 bytes (31 of 1 KB or more, 49,760).
- **Levers proven today** (filed in workflow.md §3.1.2 by the doc-filer, df8c4fcb8): `for (x; true; y)` keeps a loop VC6 would rotate top-tested (SD; FL made four exact with it; a scan found no other place); per-case `...; return(true);` tails where the client merged identical tails (AV); duplicated tails merged by VC6 behind a jump-table entry inside another case (RG7); an inline accessor at one call site in place of a member read spends the budget and fixes register ties (PU, HS, AV, SA, UB's Peek_Render_Obj()); implicit `"X"` literals instead of `std::string("X")` move the budget (UB); index-derived loop pointers are set up in reverse order of first use (RM); a trailing `else { dead store; }` flips a chain's branch sense, a separate `if` keeps a block apart, one `goto` return site (SCL); per-block loop indices and structs built by fields (NX); a value between `new`'s allocation and its constructor is the new-expression's argument (FL). Dead ends: the htmlview Parse callee-saved rotation (HV), Update_Text's zero register (FC), dead accessor reads never moved FX1's inline cuts.
- **Landed** (run/2026-11-20; per branch in `.work/run-2026-11-20/plan.md`): HV (0), FX1 (0), SCU + LND + RG7 (+2, holder move 0x42D120), VAP + NX (+58), CP (+1), FC (0, holder move 0x6B7230), SD (+3), VAP2 (+19), SCL (+2, holder moves 0x42D050 / 0x701D70; pad 22 -> 43), FL + AV + HS + PU + RM (+12, holder move 0x51A6F0), SA (+6), VAP2's last (+1; pad 43 -> 41), UB (+6); docs df8c4fcb8, regenerated ec72eed8f; head at the handoff in the PR.
- **Calls (D246):** C1-C19 in the plan log. Of note: C1 functions held by the frozen #222 continued without new claims; C2 #223 merged under D261; C6 / C9 SCU's `Empty_Wrap` and CP's `Unknown_Cpit_Engine` / `Unknown_Cpit_Find_Set_Field2` are interim budget devices without client evidence (§4 Tools: budget-devices.json); C10 Update_Text's parameter is `int` (0x6D6500 compares a dword with 1); C14 the send-pad record refusal repaired by rebase + `sendpad.py --watch-from run/2026-11-20 --hold` (twice: SCL 43, VAP2 41); C18 StarbaseAvatarCreationInterface +0x30C..+0x314 retyped as one Vector3 (0x54BD30's copy, 0x54F390's hand-back). Shared-holder moves (D66 (i), `/accept-d66`): 0x42D120, 0x6B7230, 0x42D050, 0x701D70, 0x51A6F0. No loss in D246's valve; accepted-corrections.json unchanged.
- **Pairs and bytes per point:** ~8 points of the week (51 % -> 59 %): +111 pairs and +98,320 byte-exact bytes, ~14 pairs and ~12 KB a point (sessions 5 and 6: ~2.9 and ~2.5 KB a point); of the bytes, ~28.5 KB came from the Batch API ($42.98, off the meter) and ~70 KB from 24 Opus builder sessions.
- **Builders** (Opus; subagent tokens): RG7 ~430k, HV ~280k, FX1 ~415k (medium), SCU ~365k (medium), LND ~265k, NX ~325k, CP ~480k, FC ~445k, SD ~290k (medium), VAP ~100k (medium), VAP2 ~90k (medium), SCL ~305k (medium), FL ~240k (medium), AV ~380k, HS ~330k, RM ~305k, PU ~220k (medium), SA ~310k, UB ~365k (medium); Sonnet: week-review drafter ~125k, landers (11), checkers (2), doc-filer ~130k. No agy (the Gemini week resets 2026-11-21).
- **Meter:** 51 % at 07:15 -> 59 % at 15:40 (floor 60, cap 63; the reading at the handoff is in the PR). The projection sat at 62-63 % from 10:00 with three or four builders; the launch window closed at 13:51 for landing capacity (eight branches to land through the importer lock), not usage.
- **PRs:** #223 merged (coordinator, D261); #222 merged by the user 07:43; **#224** ready at the handoff: no tool changed, no corrections, so it waits only for the user's `/accept-d66` on its head (five shared-holder moves above).
- **Verified vs not:** every landing's verify, stand-in and link checks; checker at b5eb7a8e2 (after VAP + NX): clienttest 102/102 trace equal, udpreplay alex3 7 of 8 (baseline), handshake 54/54, e2e 25/25; the final checker at the run head: in the PR summary. Not run: a POC session.
- **Traps found** (filed): variants.py try workers hung on ssh 50 minutes (kill, clear stale `.claim` markers, rerun); a TaskStop-ped verify queued for the lock leaves an `importer-<pid>` lease (SD's held enb-vc6-04 for 40 minutes); shared-lease app builds died "no object, no error" (a private `--pool 1` lease works); the send-pad record refusal hit twice after sclient.cpp edits (the skill's repair works).
- **For the user:** (1) post `/accept-d66` on #224's head (SHA atop its summary); (2) the floor for this session (60) is about reached (the handoff reading in the PR); (3) no decision parked for §3; the Batch API budget is spent ($2.02 left to 12-01).
- **Next ten items:** (1) the near-exact cut functions, smallest residue first: 0x639630 (3), 0x553AF0 (4), 0x5821C0 (4), 0x5EF0B0 (6), 0x512BB0 (raw 14), 0x63CA50 (14), 0x7C5690 (13); (2) RM's loop-init-order scan over near misses with a swapped pointer-setup pair; (3) UB's Peek_Render_Obj() lever on 0x61BD80 / 0x625A60; (4) the budget-device entries for SCU's / CP's layers and budgetdev.py's not-exact-caller check (AV's finding); (5) trybatch's raw-row option (HS); (6) the largest cut functions' leads (0x7710D0's rotation, 0x6CA0C0's Store_Length cuts, 0x600000 / 0x5FBD30); (7) the 189 unplaced NOT EXACT comments (now 171) placed by progress.py; (8) relaudit's false credits; (9) the send pad as an enum at sclient.cpp's top (the record refusal cost two repairs today); (10) agy on untried functions once the Gemini week resets (2026-11-21).

**The week so far (the review for the user; sessions 0-7, 2026-11-17 04:00 to 2026-11-20 18:15; draft with sources `.work/run-2026-11-20/week-review.md`):**
- **Per session** (pairs over its baseline / points / pairs per point; all eight started clean, no recovery was needed): S0 +77 / 1 (old week) / ~77; S1 +356 / 5 / ~70; S2 +461 / 7 / ~65; S3 +708 / 9 / ~79; S4 +119 / 6 / ~20; S5 +64 / 12 / ~5 (~2.9 KB a point); S6 +36 / 12 / ~3 (~2.5 KB); S7 +111 / ~8-9 / ~13 (~12 KB a point, a third of it from the Batch API). Card net over the week (history rows): pairs 41,267 -> 42,726 (+1,459), byte-exact 4,945,392 -> 5,201,824 (+256,432), exact functions 25,040 -> 26,095 (+1,055).
- **By kind** (the entries' landing figures, which overlap): static initialisers / headers / new files ~973 (S1-S5), crediting 540 (S0-S4), retypes / names ~123, finishing ~77, stuck / partial functions 85 (S5, S6) + 111 today (S7, with the Batch API's 77), placement 2 (+213 D66 moves), harness 1 (+3 behaviour faults byte matching could not see), tools 0. Points are not split by kind in the entries: S1-S4's measured order of worth was static initialisers ~131 pairs a point, crediting ~104, new files ~81, retypes ~39, finishing ~13, stuck ~5; from S5 stuck work is ranked by bytes (the user's change).
- **The parked list's bytes:** 241 functions / ~245 KB at session 5's start -> 164 / ~131 KB (S5 end) -> 148 / ~99 KB (S6 end) -> 139 / 93,632 bytes now (31 of 1 KB or more, 49,760). The card's NOT EXACT (parked + partial + unplaced comments, D275): 960,480 at S6's start -> 933,056 -> 844,368 now.
- **Exact counts and unattributed bytes by session 1's kinds** (Tue noon -> this morning, `.work/S1-U/split.py` rerun read-only; the card's rules changed in between, so fill and tail fell mostly by accounting): card unattributed 876,158 (12.12 %) -> 44,909 (0.62 %) -> 35,277 (0.49 %) now; no-name functions 471 / 360,054 raw -> 230 / 171,885; named without a tree claim 15 / 10,544 -> 13 / 5,216; census siblings 170 / 15,824 -> 22 / 1,120; alignment fill 659,012 -> 18,510; unplaced NOT EXACT charged 302,511 -> 158,576 (171 comments now).
- **PRs:** #210-#221, #223 merged (run PRs by the user after `/accept-d66` / `/verify-approved`, corrections PRs before them, D268); #222 merged by the user today 07:43; **#224 waits for `/accept-d66`** (the only one open). No PR parked past the valve all week.
- **§3 proposals:** none added all week (every session's "For the user" said so); the week's one proposal, P-D72-1, became D263 the same morning. Decisions D261-D277 (progress.md §2): D261, D263-D265, D268-D274 by the user; D262, D266, D267, D275-D277 by coordinators (D246); none added today.
- **Worktrees kept:** none unlanded from S0-S7 (`wt.py list --unlanded` empty at this handoff); enb-live (antprox) and the verifier copies are standing worktrees.
- **Stuck functions since session 5** (functions / bytes made exact; parked list then -> now): S5 33 / ~34.8 KB (8.9M builder tokens); S6 36 / +29,712 (8.0M); S7 21 by builders (~70 KB with companions, ~6.3M tokens) + 71 by Batch API variants (28,487 bytes, $42.98); parked 241 / ~245 KB -> 139 / ~94 KB. Levers: S5's dead accessor reads (D272), the `/FAs` slot map, scope widening, running indices, chained zero stores; S6's flattened members, the class's own accessors, expansion depth and order, switch source order; S7's above. Dead ends: same-liveness slot tie-swaps, jump threading between loops, tail merge in general, and today's htmlview rotation and Update_Text zero register.
- **Proposed layout for the week's remaining points** (the meter resets 2026-11-24 12:00; about 40 points left after this session; the Batch API is spent to 12-01; agy's Gemini week resets 2026-11-21): ~20 points of Opus rounds on the cut functions smallest residue first (today's ~12 KB a point came from functions already cut close; the next ten items' (1)-(3)); ~8 points on the largest partial functions by bytes with today's levers (round one at medium for the never-worked ones, as FX1's 11.7 KB went 3291 -> 430); ~4 points of tools (budget-device entries and budgetdev's caller check, trybatch raw rows, the send pad as an enum); ~3 points of Sonnet landers / checkers / doc-filing; ~5 points of reserve for the user's own items and handoffs; agy (Gemini) on files' untried functions from 2026-11-21, outside the Claude meter.

### 2026-11-20 (06:30 PST, night; run 2026-11-19b, week plan session 6): stuck and partial functions by bytes (the card's NOT EXACT 960,480 -> 933,056, -27,424 bytes; byte-exact +29,712 bytes, 36 more exact functions), the aux constructors generated into co.cpp where the client compiled them (aux pad 42 -> 11, aux_roots.cpp retired), the pad measured, the budget-device audit (budgetdev.py, 50 devices removed), trybatch's multi-VM path and SCAN's no-op failures, SR6's forms back (the packet difference was a playback race); +36 pairs over the run's baseline (42,583 -> 42,619), 0 lost outright

- **Session** Opus coordinator; launcher start 19:15. How it started: clean (session 5's handoff written; #219 and #221 merged by the user at 18:19 / 18:40 PST), so run/2026-11-19b started from origin/master d5adbd7c9; draft PR #222; baseline .work/imports.d5adbd7c9.json. The user joined by Remote Control from about 21:30 and asked four questions (below); P2 was started at the user's prompt.
- **The user's questions:** (1) why the card shows ~1 MB NOT EXACT when the parked list was 245 KB: measured (`.work/coord/ne_breakdown.py`): the card's 960 KB were 118 parked (111 KB) + 446 *partial* functions (662 KB: attempts rows, rounds left, never worked as stuck) + 189 NOT EXACT comments the card cannot place (charged the 848-byte median, ~160 KB; `.work/coord/ne_unresolved.py`, e.g. musiclist's Update 0x437C30, counted twice); stuck work is chosen and reported by the card's bytes from now on (D275). (2) the pad measurement in depth (PAD's findings below). (3) how long P2 would take: launched as COM at 22:31, landed 00:30. (4) whether Westwood generated the aux code: no evidence either way in client.exe (the framework headers `..\shared\auxdata\*.h` are real; the roots' constructors sit inside co.cpp's object); auxroots.py is our tool.
- **Bytes:** the card at d5adbd7c9: byte-exact 5,073,792, NOT EXACT 960,480, exact functions 25,962, pairs 42,583; at the handoff head 521409dd2: byte-exact 5,103,504, 933,056, exact functions 25,998, 42,619. Parked list (attempts) 164 / ~131 KB -> 148 / ~99 KB (34 of 1 KB or more, ~53 KB). Made exact tonight: 0x74EDB0 SClient (2 KB), 0x4909D0 (2.2 KB), 0x569A00 ui_chat_panel (5.9 KB), 0x5F1A10 / 0x5F2280 / 0x5FB9F0 / 0x5F8130 and six helpers in ui_registration, 0x7683F0 / 0x769E70 tsk_login (2.6 KB), 0x5629E0 (1.4 KB), 0x7B2B30 (1.4 KB), 0x46E670 (1.3 KB), 0x6C5C60 (1.2 KB), 0x6C2890, 0x5B5CD0, 0x5EE460, 0x84C470 / 0x84C450, 0x448BE0 / 0x448C10, htmlview's add and four growVector copies, 0x73F680, 0x6D8080. Cut, not exact (masked residue before -> after): 0x522860 235 -> 66 (17.7 KB, frame the client's), 0x7710D0 htmlview Parse 2336 -> 244 (18.7 KB), 0x5F3770 3028 -> 454 (18.8 KB), 0x5FBD30 2205 -> 672 (17 KB), 0x474B30 LandClass::Render 2279 -> 257 (13 KB, frame the client's), 0x634140 1444 -> 67 (parked after PT11) (9.2 KB, every slot the client's), 0x47A2F0 40 -> 5 (8.8 KB), 0x600000 3897 -> 597, 0x73B150 908 -> 272, 0x6D64C0 1404 -> 413, 0x512BB0 245 -> 15, 0x6B9BF0 192 -> 10, 0x7B63C0 77 -> 11, 0x553AF0 49 -> 43, 0x6C2A10 28 -> 2; the rest in progress.md §4 item 10's current-residue bullet.
- **Levers proven tonight** (filed in workflow.md §3.1 by DOCS6 / DOCS7): a file written from pseudocode with its own members flattened (the client calls them and /Ob2 inlines them, so nested std helpers go out of line inside the inlined copies; sign: an inlined member's parameter stored back into the caller's argument slot: PT1, PT4, PT7); the class's own inline accessor for a member read (SC1, SC2, LVAC); a counter reused as the loop index (LVAC, FU4); a dead read's cost is its expansion depth and kind, at exact counts (SC4, PT1, PT6, PT7); VC6 cuts inline expansions deepest-nested first, then earliest site first (PT2; settles C10's conflict); switch layout: jump table targets by address = source order, `goto` into `default:` (PT1, NL1); a function-scope array shared by sibling blocks (NL1); a missing inline layer around a std::string range constructor (PT6).
- **Placement and tools:** COM (P2): `tools/re/auxroots.py` generates the aux constructors into co.cpp's region (client order, marker lines, never hand-edited), aux_roots.cpp retired (no such client object), the pad CoSymbolPadType 11 (window 10..12), clienttest compiles co.cpp itself without the factory, 213 D66 moves aux_roots -> co, 0 lost outright, D240 entries 0x7045F0 / 0x701D70 deleted (both held by co). PAD: what the pad counts (enumerator / typedef / extern / forward declaration / local 1, prototype 1 + params, inline definition 2 + params, class 8 + members, #define 0), the lego-before-ship parse order from the client's numbering initialisers (aux pad 42 -> 8 before COM, +1), sendpad / auxpad `--lockfree`, tools/re/relaudit.py (credited functions whose masked relocations point at other globals: seven false credits found, §4). AUD: tools/re/budgetdev.py and docs/data/budget-devices.json (788 devices; 168 hold 264 pairs, source unproven; 13 client-evidenced), 50 devices removed at 0 / 0, matchaudit's budget-held class (265 pairs; workaround-held static 9,302). TB3: trybatch resolves header template members and marker-less addresses (14 of SCAN's 15 measure), lease retry and early release, multi-VM live (lease ~37 s: one VM is as fast for 5-s compiles); 0x448BE0 / 0x448C10 credited by placement (fp_ita.cpp includes permstr.h). SR6F: play1 / play1_windows' CLIENT_CHAT_REQUEST at the hand-off is a race on retail (1 of 8) and ours (2 of 8); SR6's two forms back (+2).
- **Landed** (run/2026-11-19b; per branch in `.work/run-2026-11-19b/plan.md`): SR7 (0), TB3 (+2), SR6F + SC2 (+4), SC1 + SC3 (+3, send pad 25 -> 22), SC4 + LVAC + NL1 (+7), PAD (+1), FU3 (+6), COM (213 moves), FU4 (0), AUD + PT2 + PT3 (+6), PT1 (+10), DOCS6, PT6 (+1), PT4 + PT5 (+5), PT7 + PT8 (0), DOCS7, PT9 + PT11 (+1), PT10 (0); head 521409dd2, then the handoff.
- **Calls (D246):** C1-C78 in the plan log; the ones that make a rule are D275-D277 (§2). Others of note: C7 the memory allowance (a builder adds no VM when the whole pool already runs); C8 / C39 FU2's forwarder rejected again (no client evidence); C22 the largest partial functions taken with the parked ones; C41 aux_roots.cpp retired; C49 the 58 holding pragmas reclassified as layer / file-placement items; C65 / C72 interim inline layers (cpacket Group_Status, fontsys helpers: D137, on the budget-device list); C75 0x73B150's panel reads at the sites are against the client's prologue stores: provisional, §4. Names: Get_Kernel, Get_Unknown1138, Get_Unknown3C, Get_Instance (NAME 1-2), HtmlBlockClass's six inline members (NAME 1). Shared-holder drops (D66 (i), /accept-d66): 0x5B7210, 0x533C30, 0x5365E0, 0x4FC540, 0x490070, 0x47D640, and COM's 213 moves. No loss in D246's valve.
- **Pairs and bytes per point:** +36 pairs and +29,712 byte-exact bytes for ~12 points of the week (39 % -> 51 %): ~3 pairs and ~2.5 KB a point; by kind: stuck / partial functions +34 pairs and ~29,712 bytes; placement (COM, TB3's fp_ita) +2 and 213 moves; tools (PAD, AUD, TB3) 0 pairs.
- **Builders** (Opus; subagent tokens): TB3 ~200k (medium), SR6F ~120k, SC1 ~290k, SC2 ~215k, SC3 ~250k, SC4 ~180k, LVAC ~215k, NL1 ~260k (medium), PAD ~550k, FU3 ~390k, FU4 ~305k, COM ~240k, AUD ~450k, PT1 ~700k, PT2 ~500k, PT3 ~900k, PT4 ~365k, PT5 ~400k, PT6 ~450k, PT7 ~275k, PT8 ~190k, PT9 ~185k, PT10 ~200k, PT11 ~165k; Sonnet: landers (14), checkers (3), doc-filers (2). No agy (the Gemini week resets 2026-11-21).
- **Meter:** week 39 % at 19:15 -> 51 % at the handoff (floor 51, cap 53). The projection sat at the cap from 20:00 to 02:00 with five or six builders; COM (the user's P2) ran half a point over for an hour, offset by not refilling one slot.
- **PRs:** #219 and #221 merged by the user (2026-11-20 02:19 / 02:40 UTC); **#222** ready at the handoff, frozen: it changes tools (trybatch.py, auxroots.py, auxpad.py, sendpad.py, budgetdev.py, relaudit.py, matchaudit.py, clienttest.py, auxreplay) and moves 213 functions (D66), so it waits for the user's `/verify-approved` and `/accept-d66` on its head; the corrections PR (COM's two deleted D240 entries) first (D268). The next session stacks on run/2026-11-19b.
- **Verified vs not:** every landing's verify, stand-in and link checks; checkers at ef42ad90b, 426bfb162 (after COM) and ad3bb9024: clienttest 102/102 trace equal, udpreplay alex3 7 of 8 (baseline), handshake 54/54, auxreplay 0 failed but capture_1's known Hulk row, clientpoc link clean, e2e 25/25, retail 22/25 (the known DIFFs; play1_entered's brightness and play1_stopped's 2 cells also in session 5's check: run-dependent); the last checker at 521409dd2 (all landings in): the same results (clienttest 102/102 trace equal, udpreplay 7 of 8, handshake 54/54, auxreplay baseline, clientpoc link clean, e2e 25/25, retail 22/25 with the known DIFFs, no packet diff); auxreplay's build prints Unknown_B08C90 / B08C94 / B08CA0 unresolved yet builds and runs equal (the per-object const ints PAD named: a §4 Tools note, not checked whether it predates COM)
- **For the user:** (1) merge the corrections PR, then post `/verify-approved` and `/accept-d66` on #222 (SHA atop its summary); (2) the week's floor for this session (51) was reached (51 % at the handoff, the cap 53 unused by about two points: the projection sat at the cap most of the night and the work drained early); (3) no decision parked for §3; D275-D277 are coordinator rows.
- **Next ten items:** (1) the 189 unplaced NOT EXACT comments placed by progress.py (§4 Tools: an honest NOT EXACT figure first); (2) the largest partial functions by bytes (`.work/coord/ne_breakdown.py`: 446 functions, ~660 KB at the start), the flattened-member cause first in files written from pseudocode; (3) ui_registration's leftovers (0x600000, 0x5F3770, 0x5FBD30, 0x5EF0B0); (4) relaudit's false credits withdrawn and relaudit as a verify-side check; (5) the send pad as an enum at sclient.cpp's top (P1) and bring-over's retune --lockfree, watching co.cpp's pad; (6) the pad-forced shapes retried (P-L5-1, P-D1-1, the retypes blocked by the aux pad); (7) the 168 holding budget devices (the 58 pragmas first) as layer / placement items; (8) 0x521C10 / 0x5285A0 retyped by FU3's funclet evidence; (9) 0x73B150's provisional panel reads replaced (C75); (10) E2's two app faults (pda_faction, sector 4505 brightness: PT6's debris Render work is in the second lead's path).

### 2026-11-19 (18:45 PST, day; run 2026-11-19, week plan session 5): stuck large functions as the week's focus (the user, 07:50), D271-D274 (the D89 register / order bar lifted, rounds as Opus medium then high with progress not counting, D130 rescinded, the round cap a checkpoint), tools/re/trybatch.py (batched hypothesis rounds) and SCAN's region measure of every parked register / order function; 33 parked or partial functions made exact (~34.8 KB of the client) and most of the five largest cut by half or more; +64 pairs (+183 over origin/master b8efe89ab, of which #219's +119), 0 lost outright

- **Session** Opus coordinator; launcher start 07:15. How it started: clean (session 4's handoff written; #220 merged by the user 07:05; #219 frozen
  for the user's /verify-approved and /accept-d66), so run/2026-11-19 is stacked on run/2026-11-18b (run_branch.py start then merged origin/master
  b8efe89ab); draft PR #221; baseline .work/imports.b8efe89ab.json. The user joined by Remote Control from 07:20 and redirected the session.
- **The user's decisions (progress.md §2):** D271 (D89's register / order bar lifted for every size, its per-round limits kept; a round that cuts
  the masked residue does not count toward parking; round one Opus medium, round two Opus high; CLAUDE.md's parking line amended); D272 (D130
  rescinded: dead code is the client's when its own classes and helpers support it, no cap, no mark); D273 (the round cap counts hypothesis
  batches, not compiles; local compute unlimited); D274 (8 batches are a checkpoint: go on while gaining or with an evidence-backed lead, stop after
  three batches in a row that cut nothing). The week plan rewritten for sessions 5-7 (§2 "How stuck work runs"; usage bands raised so the week
  spends at least 60 by Friday's handoff: S5 41 / 43, S6 51 / 53, S7 60 / 63). Queued for session 6 at the user's request: the budget-device audit and
  the pad measurement (progress.md §4).
- **Item 0 (pairs per point, sessions 1-4, Sonnet table):** static initialisers / headers ~131 a point, crediting ~104, new files ~81 (0 in S3 / S4:
  dry), retypes ~39, finishing ~13, untried / stuck ~5, harness ~1; the week ~61 (1,644 pairs, 27 points). The user's reading: pairs per point
  favours crediting, which moves credit without rebuilding code, and counts a 20-byte thunk like a 17.8 KB function; stuck work is ranked by bytes from
  this session on.
- **Stuck functions by bytes:** at 07:40 the parked list was 241 functions, ~245 KB (71 of 1 KB or more: ~172 KB); now 164 / ~131 KB.
  Made exact today: DX8Caps::Compute_Caps 0x9B0160 (5.3 KB, BG6: a statement the client lacks shifted allocation everywhere), LV-IB's 11 (9.9 KB: 0x57DD20 UICpit 3.7 KB, 0x57D6C0, 0x597E40, 0x567760, 0x6D28C0, 0x531080, 0x58B160, 0x7179A0, 0x83CA30, 0x5786C0, 0x5E85F0), LV-SH's 5 (9.2 KB: 0x7EB4D0, 0x7EA190, 0x45B550, 0x4B6B60, 0x4B8DC0), 0x5723B0 (2.6 KB), 0x7A7560 GalaxyMapRender + 0x7B1A80 (1.8 KB, SR2: one logic difference), 0x58F450, 0x6F3FA0 (SR3), 0x5FB0C0, 0x44F5D0 (LV2), 0x82A470 TCPListenerClass::Listen (AP, trybatch's first run), 0x514B00 (BG7), 0x4634F0, 0x7B43F0, 0x7BE3A0 (SR4), 0x83F490, 0x83F710, 0x728010, 0x7251C0 (SR5). Cut but not exact (masked residue before -> after): 0x522860 315 -> 309 (BG1), 0x47A2F0 0.74 -> 0.87, every frame slot
  the client's (BG2, +14 helpers), 0x9961E0 133 -> 124 and its frame cause (BG3), 0x470F80 2042 -> 293 (BG4, FU1), 0x46F120 1555 -> 327 (BG5, FU1),
  0x50F1B0 432 -> 47, frame the client's (BG7), 0x4691D0 16 -> 0 masked, slot ties left (BG8), 0x7BCA70 220 -> 73 (SR1), 0x9182C0 294 -> 5 (SR2: the tree
  had Renegade's body; now ZH's plus E&B's jpg case, a real fault fixed), 0x918B20 20 -> 5, 0x553AF0 254 -> 49 (LV-SH, FU2), 0x5646A0 89 -> 1 real row,
  0x7AD850 125 -> 105, 0x5ACB80 12 -> 8, 0x6C5C60 11 -> 8; the rest in progress.md §4 item 10's 2026-11-19 bullet.
- **Tools:** tools/re/trybatch.py (TB; TB2: switch tables cut out of the residue, a `branch` class, symbol / file resolution, a base mode, --file-check,
  ASSERT-TEXT, VMs until the pool refuses; 29 tests); attempts.py's LIMIT test per D271 (one builder session is one round; progress by `residue N` or the
  score; 178 -> 0 LIMIT REACHED at the change); pool.py's lease lock retries Windows' delete-pending EACCES (it refused a landing with nine builders);
  e2e.py retail / compare (E2: 22 of 25 scenarios the same as retail, three real faults in ours filed: the faction panel, sector 4505's brightness).
  SCAN (`.work/scan/regions.tsv`): 98 parked register / order functions measured by region; a region whose row count differs is a source difference
  (BG6's DX8Caps::Compute_Caps 5.3 KB exact so; SR2-SR4 several more).
- **Landed** (run/2026-11-19; per branch in `.work/run-2026-11-19/plan.md`): BG4, BG5 / BG2 / BG3 / E2 (+15), BG1 / AP / TB / LV-IB / LV-SH (+23), BG6 / BG9 (+1), SI alone with the send pad at 25 (+9; Network_INI into app/common/network_ini.h, two CRT statics defined, USE_SI_XCU_OWN_DATA / LINKED, two stand-ins retired), BG7 / BG8 / SR1 / NX1 / SR2 / LV2 (+8), SR3 (+2), FU2 (0), FU1 / TB2 (0), NX2 / SR4 / DOCS (+3), SR5 (+4), SR6 (+2, then reverted: see Verified); wt/SR7 kept unlanded (its landing stopped before its verify for the revert; it lands first in session 6); head 325faa51c, then the handoff. Decisions 7670125c2, a3f282be5, 2cc5a732f, 418add701, a670e4c7c; week plan 51212b7b4, b4b7e8568, ba67b3ff6, 01d7243d3; pool.py fix 104cab1ec.
- **Calls (D246):** C1 attempts.py counts one builder session as one round; C2 pool.py's lock fix; C3 e2e retail as a checker smoke check with the
  three known DIFFs; C4 the two faults as §4 app items; C5 rows carry `residue N`; C6 trybatch's VM cap by memory; C7 the bare
  `std::char_traits<char>::length;` statement first on the budget-device audit; C8 FU2's invented inline forwarder kept out (no client evidence, no
  pair); C9 FU1's Land_Normalize helper kept (client slot / copy-in bytes) and listed for the audit; C10 switch block order: two builders' evidence
  conflicts, the dead-end row provisional; C11 workflow.md's "no Matrix3D temporary" line is contradicted by BG7. Names: SupportDistortion (NAME 2,
  BG6), Find_Nearest_Second, NetworkINIClass, `store` (NAME 1). No loss in the valve; accepted-corrections.json unchanged.
- **Pairs per point:** +64 pairs and ~34.8 KB made exact for ~12 points of the week (27 % -> 39 %): ~5 pairs, ~2.9 KB a point; by kind: stuck / lever work +51 (~34.8 KB
  exact), static initialisers +9 (SI), crediting 0 (CR8 measured its rule at 0), tools / harness 0 pairs (trybatch, SCAN, e2e retail).
- **Builders** (subagent tokens, Opus unless marked): SI ~255k, CR8 ~150k, CR9 stopped at start, E2 ~250k + 3 sub-agents ~460k, LV-IB ~600k, LV-SH ~1.5M
  processed, BG1 ~230k, BG2 ~370k, BG3 ~330k, BG4 ~390k, BG5 ~275k, BG6 ~180k, BG7 ~440k, BG8 ~205k, BG9 ~205k, TB ~170k, AP ~70k (medium), SR1 ~310k,
  SR2 ~305k, SR3 ~265k, SR4 ~235k, NX1 ~150k (medium), NX2 ~315k, LV2 ~235k (medium), FU1 ~345k, FU2 ~260k, TB2 ~230k (medium), SR5 ~130k; Sonnet:
  the table ~52k, SCAN ~72k, the pad research ~62k, landers (11), checkers (3), the doc-filer ~126k. No agy (the Gemini week resets 2026-11-21).
- **Meter:** week 27 % at 07:15 -> 39 % at the handoff (the band, raised by the user at 12:00: floor 41, cap 43). Burn about 1.2 points
  an hour with 4-9 Opus builders; the fit's projection held within a point.
- **PRs:** #220 (corrections of run 2026-11-18b) merged by the user at 07:05; #219 waits for the user's comments (the verify service ran on it
  during the day); **#221** ready at the handoff, frozen from it: it changes tools (attempts.py, trybatch.py, explain.py, pool.py, objmatch.py's USE_SI_*, auxroots.py's send pad 4 -> 25, e2e.py) and drops one shared holder (ui_cpit's 0x7079B0, co.cpp keeps it: D66 (i) / (v)), so it waits for the user's `/verify-approved` and `/accept-d66` on its head, after #219's; no corrections PR (accepted-corrections.json unchanged). The next session stacks on run/2026-11-19.
- **Verified vs not:** every landing's verify, stand-in and link checks; checkers at 755982875 and 033d169fc (SI's retired stand-ins): clienttest
  102/102 trace equal, udpreplay alex3 7 of 8 (baseline), handshake 54/54, auxreplay 37601/37601, clientpoc link clean, e2e 25/25, retail 22/25 (the
  three known DIFFs); at the handoff: at 35c82d1c6 clienttest 102/102 trace equal, udpreplay 7 of 8 (baseline), handshake 54/54, auxreplay capture_2 / capture_3 / alex3 / alex7 0 failed and capture_1 1 failed (the Hulk tree row: pre-existing, the same at origin/master b8efe89ab), clientpoc link clean, e2e 25/25, retail 22/25; that check found **play1_windows sending one CLIENT_CHAT_REQUEST fewer than retail**, bisected to SR6 (absent at e0bb18a3c, present twice at 35c82d1c6): SR6's three commits reverted (ccf425ef7, c5c0a72b8, 325faa51c), the tree equal to e0bb18a3c's code, where the bisect run was clean (the revert itself was not re-run through the whole set)
- **For the user:** (1) post `/verify-approved` and `/accept-d66` on #219, then on #221 (SHA at the top of its summary); (2) the session's floor (41, raised by you at 12:00) was missed by about two points (39 at the handoff): the day's last builders' landings, not usage, ended the session; (3) no decision parked for §3; your decisions of today are D271-D274 in §2
- **Next ten items:** (0) land wt/SR7, then find which of SR6's two reverted changes alters play1_windows' packets (§4); (1) the budget-device audit (§4); (2) the pad measurement (§4); (3) SCAN's remaining source-difference rows, re-measured by
  TB2 (`.work/scan/regions.tsv`, the appended rows); (4) the three functions exact at their address but not credited (0x448BE0, 0x4EB1B0, 0x867250);
  (5) 0x470F80's zero-offset load order (the statement before h[2]) and 0x46F120's slot packing; (6) 0x50F1B0's x87 / slot packing and 0x47A2F0's x87
  order; (7) 0x522860's source layer around the Modes Create; (8) the next largest parked functions without a D271 round (`.work/coord/parked_sizes.py`);
  (9) E2's two app faults (pda_faction, sector 4505 brightness); (10) trybatch's multi-VM path live (the pool had one free VM all day).

### 2026-11-19 (04:45 PST, night; run 2026-11-18b, week plan session 4): the evidence-backed retypes (FontSys in cpacket, the starbase window's floats / Matrix3D / RefCountPtr, cpacket's real effect class with 0x738970 under D240, LandPatchRecordClass's buffers, control_keys_manager's guarded static), the Delta-numbering placement rule (DE, +61 at its landing with the kv_acc split), CR7's four crediting streams (+20), sclient's client include order with the send pad at 4 (0x755C60 regained), the progress card's NOT EXACT placement and D27's app call starts, finishing (LY2, U2, U3, F1, F2, F4, F5); +119 pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, unattended (D261); launcher start 19:15. How it started: clean (session 3's handoff 17:15; #216, #217, #218
  merged before the start); `run_branch.py cleanup` deleted 19 merged branches; run/2026-11-18b from origin/master d570e1b6c, PR #219.
- **Item 1 (retypes), state found:** AR's aux_roots retype had landed in session 0 and co.h's PositionalStateClass rename was already in co.h,
  both stale in the plan; done tonight: cpacket's Unknown6D47C0Class as FontSys (R1, +1), the starbase window's retypes (R2: FogStart / FogEnd floats,
  +0x1BC Matrix3D, +0x1F8 RefCountPtr<UIStarbaseUnknown1F8Class>, +2), cpacket's Unknown6EF4C0Class as eff_robj.h's real class (R3, R4: 0x738970
  lost, D240), CR7's two source leads (R5: LandPatchRecordClass's buffers, control_keys_manager's guarded atexit stub, +4), the small §4 items (R6:
  Add_Button's type, the pip views onto ship_pip.h, clientimage's thunk-table starts, +1). No retype was forced: every pad held or retuned.
- **Item 2 (new files):** none left. N1 found only ~12 KB of app code without a file (every "absent" object has one); the slot went to the card
  (P1 of N1: NOT EXACT rows placed by their own address, app functions sized to the next verified start) and D27's app direct-call starts.
- **Landed** (run/2026-11-18b; per branch in `.work/run-2026-11-18b/plan.md`): R1 4f3528cee (+1); N1 abacd6692 / bdbd1f4fb / 13396a2e6 (14
  unmarked NOT EXACT functions marked, progress.py, USE_APP_DIRECT_CALL_STARTS +38 starts; 0 / 0); R2 6b4c40e65 (+2); R3 323d840c1 + R4 652f8ab20
  (0x738970 D240, 8e9692d17); CR7 6e427d2c3 (+20: USE_CR7_CALLEE_LOCATED / POOL_ALIGN / FUNCLETS / ADDR_REFS); R5 e78e1b48e (+4); LY2 0ed4cc334
  (+4: uncalled layers in ui_chat_panel, tsk_game.h's bool getter, drag_slot_data's fmul / fadd); DE b752d3830 / d4dd404db (+61 with 24 D66 moves:
  Delta numbering by template depth in 13 objects, kv_acc split into kv_acc / kv_acc_string / kv_acc_time, aux_decoration.h / aux_shake.h /
  aux_roots_decoration.h, auxroots.py SPLITS / SPLITS_KEPT; 0x72D5F0 regained in one round); R6 2f2bcfb20 (+1); U1 3c064b9f3 (attempts); U2
  ea97f8b7a (+6: ui_manu / ui_analyze, D164 instantiations); P1 cb6237edb (+2: aux_ship_player.h back to the client's order, SEND_SYMBOL_PAD 23 -> 4,
  0x755C60 regained); U3 5df9ee901 (+2: ui_manu 0x5B1ED0, spln_db Save_Hermite 0x4883A0); F2 40cc5017c (+2: ui_chat_window 0x5719A0 / 0x570FF0, a __UI_CHAT_WINDOW_MEMBERS declaration guard); F1 4eb0785e2 (+5: scriptedmovie 0x804290, 0x8008B0, 0x80AE80, 0x80AF50, ui_talkt 0x64D400, D130 dead reads marked); F5 2ff968be1 (+2: ui_guild 0x81A420, ui_chat_panel 0x565F60); F4 ec72b98d9 / e8ee02968 (+8: px_callback_accurate's fill-value constructors, landdmap's Planes as D3DXVECTOR4[4]); F3 nothing eligible (cordcon / heightfield all parked); filing f1a1dea57, 169fc7413; doc-filer 144d898c2; decisions 14d2defcf; corrections 8e9692d17, 796853ca1.
- **Calls (D246):** C1-C16 in the plan log. Rules: D27 amended (app direct-call starts; the thunk-table slots dropped), D267 amended (CR7's
  streams). Losses: 0x738970 D240 (the real effect class; two rounds, 52 forms, parked). Regained and deleted: 0x755C60 (D246), 0x5CE830 (D240).
  0x6A1180 (sbaseview, order-only flip) toggles with header changes: its D246 entry stays (C14). Interim placements: UIStarbaseUnknown1F8Class in
  sbaseview.h, DE's five provisional files, ControlKeysInstancesClass (NAME 1). Kept, not landed, then landed: R3 (C9 revised by C10 after R4).
  Coordinator miss: F3's two files held only parked / LIMIT / two-round functions (`open_rows.py` counts them as open, and it rewrites
  its tsv): filter with `attempts.py show` before a finishing brief, or let the builder filter (F5 did).
- **Pairs per point:** about +119 for 6 points of the week (21 % -> 27 %). By kind (landing figures): static initialisers / headers ~63
  (DE 61, P1 2); crediting rules 20 (CR7); retypes 12 (R1 1, R2 2, R5 4, R6 1, R3 -1 with its D240, plus the regains they enabled); finishing 29
  (LY2 4, U2 6, U3 2, F1 5, F2 2, F4 8, F5 2); untried functions 0 (U1: Build_Decorations parked at 8 masked rows); card / tools 0 pairs (N1: the card's unattributed share
  2.88 % -> ~0.96 %).
- **Builders** (Opus, subagent tokens): R1-R3 ~222k, N1 ~180k, CR7 ~310k, R4 ~134k, LY2 ~389k, R5 ~147k, DE ~398k, R6 ~150k, U1 ~414k, U2 ~441k,
  P1 ~157k, U3 ~240k, F1 ~215k, F2 ~172k, F3 ~68k, F4 ~187k, F5 ~150k; Sonnet landers (9), checkers (7) and a doc-filer ~0.9M. No agy (the Gemini week resets 2026-11-21).
- **Meter:** week 21 % at 19:15 -> 27 % at the handoff (floor 29, cap 31): the floor missed by 2. Observed burn about 0.65 a point an hour with 2-3 Opus builders, under the fit's projection; more builders needed eligible items, and the queue's new-file rows were spent (F3 found none in its files).
- **PRs:** none merged or frozen at the start; **#219** ready at the handoff: it changes tools (objmatch.py's CR7 rules, clientimage.py, progress.py,
  auxroots.py, app_inventory.py) and moves holders (D66: DE's kv_acc split 24, shared holders 0x54B540, 0x514990), so the service waits for the
  user's `/verify-approved` and `/accept-d66` on its head, after the corrections PR (accept-corrections-run-2026-11-18b: D240 0x738970 added;
  0x755C60, 0x5CE830 deleted) is merged; frozen from the handoff. The next session stacks on run/2026-11-18b.
- **Verified vs not:** every landing's verify, stand-in and link checks (CR7 --no-link, tools only); checker after R1, R2, R3 / R4, R5, DE, R6 and P1
  (the last at 796853ca1): clienttest 102/102 trace equal, udpreplay alex3 7 of 8 (baseline), handshake 54/54, auxreplay 37601/37601, clientpoc link
  clean, e2e 25/25 (~305-309 s); at the handoff: e8ee02968: clienttest 102/102 trace equal; udpreplay alex3 7 of 8; handshake 54/54; auxreplay 37601/37601; clientpoc link clean; e2e 25/25 in 304 s.
- **For the user:** (1) merge the corrections PR first, then post `/verify-approved SHA` and `/accept-d66 SHA` on #219 (SHA at the top of its
  summary); (2) nothing parked past the valve; no new decision for §3.
- **Next ten items:** (1) the 26 `$E` multiples: KVEncoderClass out of delta.h (no pairs; fewer multiples); (2) the agy batch after the Gemini reset
  (2026-11-21 19:26 PST) on the queue's untried rows; (3) the card's P3 / P4 (Ghidra body lengths into app-functions.json; name the ~193 unplaced NOT
  EXACT entries); (4) spln_db's four thunkless helpers (verified starts now) (U3: Save_Hermite exact; Save_Curve 0.73 shape, Save_Entry inline-budget left); (5) ui_manu 0x5B16C0 / 0x5B1ED0 / 0x5B3640 / 0x5B1230's
  inline notch; (6) the send pad's one-value window (4): a second pad between aux_roots_hull.h and aux_roots_player.h in aux_ship_player.h;
  (7) the symbol chat menu's own header (UIStarbaseUnknown1F8Class) once its file name is known; (8) an inline getter where the client tests a bool in
  al (register-only cases are D89's); (9) the live set's state drift (a mysqldump snapshot / restore around a run); (10) the provisional names of
  the day (§4 item 8).

### 2026-11-18 (17:15 PST, day; run 2026-11-18, week plan session 3): the live station set on our build (buy / sell, jobs with accept and forfeit, refinery, manufacturing with a real Vesta 4P, dismantling: retail and ours 9 / 9, same packets; three faults in ours fixed), the aux_roots.h split by family (AS, AB, DN), the static initialisers (PS PermStringInit 60 -> 80 of 82, SG `<string>` guards 41 -> 11, S2 main.cpp by its strings and ui_starbase's two objects, PH permstr.h cut from 156 objects), crediting rules (CR6, SG, NB, OB), the progress card over E&B's own code (D269), the local Net-7 server serving jobs (D270); +708 (+1,169 over the baseline e99f16fac, which predates #214's +461) pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, unattended (D261) with the user on Remote Control from 07:30; launcher start 07:15. How it started: clean (session 2's
  handoff 04:32); #214 merged at 07:46 after the user's /accept-d66 and a green vc6-verify; run/2026-11-18 stacked on run/2026-11-17c, PR #216.
- **Landed** (run/2026-11-18; per branch in `.work/run-2026-11-18/plan.md`): H1 faa06bb67 / 4a8b65431 / 0a7720703 (live sb_buysell, sb_jobs,
  _sb_dock, sb_refinery, sb_manufacture, sb_dismantle, sb_jobs_accept, sb_manufacture_make; e2e.py compare reads live lines, down / up drags,
  record logs button-ups; faults fixed: the dismantling terminal built a generated stand-in (0x69F8F0 case 6 -> UIAnalyzeClass), ui_analyze
  0x544090 / 0x544270 called local stand-ins, ui_manu 0x5B0BB0's sort scope; +1); AS c0d8b5914 (aux_roots.h split by family, macro-gated
  ctor bodies, DT's three changes, +96, send pad 37); CR6 7180b2700 (named / located / string-located callers, shorts, +9); PS 7184d3b9f
  (PermStringInit 60 -> 80 of 82, kv_filter_encoder.cpp, ui_attrb_skill_panel.cpp, +107); AB e15d7337e (auxroots.py generate reproduces the
  layout, DeltaDerivedItemArrayClass<T> for Elements / Buffs, aux pad 26, +17, send pad 31); FN 0e68e6995 (galaxy_map_render via uncalled
  layers, +8); PG 49fd0f497 (D269); TL 6bd6b544f (auxreplay links again; test_objmatch fixtures from fresh objects); LY 3174497a6 (uncalled
  layers in ui_group / ui_registration, +5); DN c69259be0 (group-first headers, SPLITS table, aux pad 17, send pad 23, +5); SG f58a4ff54
  (`<string>` guards 41 -> 11, six new files, USE_SG_*, +320); S2 931982095 (main.cpp by its Main.cpp: strings, ui_starbase's two objects,
  mainview's tail, +159); NB 3df3278a7 (USE_NB_XCU_STRETCH, 0 / 0); PH 415626e7c (permstr.h cut from objects whose client stretch lacks PermStringInit, unknown_aeadc8.h, aux pad 42, +19); OB b8ad34d1f (USE_OB_XCU_ONE_PER_ENTRY, 0 / 0); PM 927ffeb49 (permstr.cpp's extra PermStringInit dropped, 0 / 0); SR 8b1f06622 (e2e.py --live --db-snapshot); doc-filer 528f86870; corrections 4a57c637f, 7bebce71f, 36115cde7, b07744d92.
- **Live station e2e (the session's item 1):** retail and ours pass sb_buysell, sb_jobs, sb_jobs_accept, sb_refinery, sb_manufacture,
  sb_manufacture_make, sb_dismantle, sb_vendor, sb_talk in one session; `e2e.py compare` same packets for each. What each found: dismantling
  crashed ours (generated stand-in) and could not take a drag (two local stand-ins); manufacturing's sort scope was a local stand-in; buy /
  sell, jobs, refinery, a real manufacture (Vesta 4P, "Attempt Succeeded") found nothing. Jobs needed the server (the user's request, D270):
  missions 425-427, Joves Fury's terminal level 10, GetJobList's Category % 3 for the Combat tab. State drift per run: warheads +1, a Deploy
  Satellite job item, spare components, credits.
- **Calls (D246):** C1-C16 in the plan log. Rules: D267 amended (CR6's callers, SG's XCU rules); D197 refuted (0x646120 / 0x648380 are two
  objects, both regained); D265 amended and D269 (the card); D270 (the Net-7 server). Losses: 0x646120 D240 (AS) regained by S2; 0x72D5F0
  D246 (AB) regained by DN; 0x755C60 D246 (AB) open: sclient's client-order numbering leaves no send-pad window (DN); 0x6974F0 / 0x5CE830 D240
  (PH: permstr.h cut where the client's CRT stretch has no PermStringInit; lost until regained); 0x7014B0 kept by aux pad 42 (a one-value window). Rejected: the non-template Cast form
  (C10), USE_CR6_FOLD. Coordinator misses: the morning's log times were guessed (corrected); two queue rows stale at launch (ui_combobox,
  ui_slot_data / client_item_property_builder): open_rows.py before a finishing launch.
- **Pairs per point:** about +708 for 9 points of the week (12 % -> 21 %): ~79 a point. By kind (landing figures, overlapping through moves): static initialisers, headers and file splits ~723 (AS 96, PS 107, AB 17, DN 5, SG 320, S2 159, PH 19); crediting rules 9 (CR6; NB / OB correctness only); finishing levers 13 (FN 8, LY 5); harness 1 (H1, plus the three behaviour faults byte matching could not see); tools 0 (PG, TL).
- **Builders** (Opus, tokens): H1 ~700k, SG ~520k, DN ~380k, AB ~345k, LY ~350k, AS ~330k, FN ~300k, PS ~280k, CR6 ~290k, S2 ~250k, PH ~240k
  + PH2 ~70k, TL ~230k, NJ ~140k, NB ~140k, OB ~105k, PG ~90k, NF ~65k, SR ~100k, PM ~60k; Sonnet landers / checkers / doc-filer ~1.0M. No agy (the Gemini week
  resets 2026-11-21).
- **Meter:** week 12 % at 07:30 -> 21 % at the handoff (floor 21, cap 23; the two regain rounds of DN / SG and PG ran past the
  projection with the user's leave for PG).
- **PRs:** #214 merged 07:46; **#216** ready at the handoff: it changes tools (objmatch rules, auxroots.py, progress.py, e2e.py) and moves holders (D66: SG 179 + 61, S2 67, PS 16 + 28, DN / AS / NB / PH holders), so the service waits for the user's `/verify-approved` and `/accept-d66` on its head, after the corrections PR (accept-corrections-run-2026-11-18: D240 0x6974F0 / 0x5CE830, D246 0x755C60 added; 0x646120 / 0x648380 deleted) is merged; frozen from the handoff (no further push). The next session stacks on run/2026-11-18.
- **Verified vs not:** every landing's verify, stand-in and link checks (tools-only landings --no-link); checker after AS, PS, AB / FN / H1,
  DN / SG, S2 (and at the handoff): clienttest 102/102 trace equal, udpreplay alex3 7 of 8 (baseline), handshake 54/54, auxreplay alex3
  37601/37601 (links again since TL), e2e 25/25 (~306-310 s), clientpoc link clean. At the handoff (b07744d92, before PM's 0 / 0 line-neutral edit and SR's harness option): clienttest 102/102 trace equal; udpreplay alex3 7 of 8; handshake 54/54; auxreplay 37601/37601; e2e 25/25 in 311 s; clientpoc link clean.
- **Host:** the user had the Adobe processes stopped (+1.1 GB); MySQL tuned and WSL capped (vmmemWSL 2.2 GB -> ~1.3 GB, MySQL 498 -> 60 MB);
  Ubuntu no longer started by Docker. Kernel paged pool 4.7 GB + nonpaged 1.5 GB after 7 days' uptime: likely a driver pool leak (For the
  user: RAMMap / poolmon tags).
- **For the user:** (1) merge the corrections PR first, then post `/verify-approved SHA` and `/accept-d66 SHA` on #216 (SHA at the top of its summary); (2) the host's kernel pools (paged 4.7 GB, nonpaged 1.5 GB after 7 days): RAMMap or poolmon by tag; a reboot clears them (agents never reboot); (3) the local Net-7 server changed as you allowed (D270): backups `*.bak-2026-11-18` beside each file and `bin_local/backup-jobs-2026-11-18.sql`; Net7.exe runs the GetJobList build; (4) nothing parked past the valve.
- **Next ten items:** (1) 0x755C60: an sclient include order matching the client's numbering that keeps a send-pad window; (2) the agy batch
  after the Gemini reset (2026-11-21 19:26 PST); (3) permstr.cpp's file-scope PermStringInitInstance (OB: 0x4AE3B0 is policy.obj's); (4) the
  13 delta-typeid-init batching rows (T<float> / A<InvSlot> in the ctype guard) with a client-backed form; (5) kv 0x4B0C60 / 0x4B1130 and
  inv_data_peek 0x68B2C0; (6) CR6's 177 app multiples: locate their not-exact callers (STL 31, Create_NEW / Get 25, RefCountPtr 13); (7) the
  uncalled-layer lever over the rest of LY's scan (`.work/ly/scan8.py`); (8) NB's proposal A: 0x7BDF40 (CRT entry 654) when radar_system is
  worked; (9) the live set's state drift (a mysqldump snapshot / restore around a run); (10) the provisional names of the day (§4 item 8).

### 2026-11-18 (04:32 PST, night; run 2026-11-17c, week plan session 2): crediting from the client's own targets, data and CRT table (D267: CR1, CR2, CR4, CR5, +290), D27's verified starts widened (+4,080 starts, verify neutral), the static initialisers' forms (XI, PX; two new files), aux_roots' delta value types retyped (KV +30, 0x7045F0 under D240), the census siblings (SIB), the "define after its users" EH lever (RG, LV); +461 pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, unattended (D261), launcher start 19:15. How it started: clean (#212 merged by the user at 18:04
  after /accept-d66; nothing frozen); run/2026-11-17c from origin/master b1509f0fc, PR #214.
- **Landed** (run/2026-11-17c; per branch in `.work/run-2026-11-17c/plan.md`): NFS fe907c857 (surfacetypes / display / item_effect /
  sound_manager / unknown_phoneme, new unknown_7196c0.cpp, +16); CR1 d9a354d0b (USE_CR1_NAMED_TARGETS, appfile.py match's crediting
  status, +12); SIB e81acc505 (FormationState rows, ExprMathEval ??_G names by stored vtables, RegistrationInterface vector<long>,
  +36, 3 D66 moves line2d -> unknown_6e1ab0); INST cc378947d (Listener3DClass slot order +8, wwlib/_mono.cpp imported, MonoClass
  stand-ins retired); F1 + SN 18afbb581 (pal_mgr 0x848C80 +2; ~265 stale symbols.json names fixed, 0 pairs); CR2 69c2b84e2
  (TILING / LATE_ORDER / DATA_AGREE / XCU_STARTS / EXTERN_DATA / XCU_KNOWN, +183); SX b81d61cc5 (D27 starts: jmp rel32 + padding,
  CRT-registered; jump-table guard; 0 / 0); e32f3c57f fill table (26,692 -> 30,690 runs); KV 41c1b9418 (aux_roots.h's delta value
  types ProfessionType / RaceType / unsigned int, 42 symbols_named rows, aux pad 29, +30, 0x7045F0 D240 4ba180646); RG 3e8e2f202
  (0x48CF90 regained: hashtemplate.h's Get_Hash_Value<StringClass> declared first, defined after its users; wt/Q1's forms);
  LV 344a85ec0 (the same lever in listnode.h: spln_db 0x485C10 / 0x487400, +2); deaa121b8 (D246 entries 0x5CE830 / 0x6B55D0
  regained); CR4 53f8b0a75 (USE_CR4_XCU_SPARSE, +86); XI 4f0b55b11 (statics as class members, Delta numbering counter in policy.cpp,
  new unknown_4a2690.cpp and kernel/unknown_4441e0.cpp, send pad 19 -> 46, +60, 15 D66 moves gclass -> unknown_4a2690, 0x758210
  held again); LV2 + IN 2dba6373b (unique_design_id_lookup's id unsigned +2; ui_registration's inline ~SubsBundleStruct: 0x449CC0
  +2); CR5 952333de5 (FOLD_HELD / FOLD_VTBL / FOLD_ROUNDS, +9); PX cd5212d60 (px / px_process statics as wrapper classes over
  std::vector, +10; sclient's shared holder of 0x702240 dropped, aux_roots holds it); HM 77e621aaf (skill_ability_names' flat hashtable specialisation, +1); XA 804e3293d (static initialisers in dbgmgr, unknown_memregistry, ui_manu, event, ui_pda_equip, cpacket, +12).
- **Measured, no change:** UR (ui_registration.cpp is one client object: one __FILE__, one CRT group with its guard last, one
  template tail); CB (0x472C80 / 0x4708F0 / 0x472910 are ui_registration's instances moved into unknown_46c730's holes by an
  incremental relink); DT (the rule for where VC6 puts template-static numbering initialisers; the trial +7 / -44 reverted: the
  aux_roots.h split is the next item); IS (0xB016DC already InvSlotStruct since 2026-11-16).
- **Calls (D246):** C1-C39 in the plan log. Rules: D267 (crediting from the client's own targets, data and CRT table); D27 widened
  (its §2 row amended). Others: the provisional placements (unknown_7196c0.cpp, unknown_4a2690.cpp, kernel/unknown_4441e0.cpp,
  pal_mgr 0x848C80, policy.cpp's DeltaUnknownCounter, PxBoxVector / PxProcessStack NAME 2); 0x7045F0 under D240 (client-evidenced
  retype, no aux pad value keeps all six); XI's 0x702240 "D240" refused (a send-pad address: the pad, retuned to 46); the D246
  valve: 6 open entries at the start -> 2 (0x6B5620 view, 0x6A1180 sbaseview): 0x48CF90, 0x758210, 0x5CE830, 0x6B55D0 regained;
  CR4's include-removal idea dropped (IN: 36 of its 39 objects are delta numbering). Coordinator misses: two briefs on stale leads
  (CB: 0x605650 already credited; IS: already retyped): check a builder's lead against the run branch (`git log -S`, the ledger)
  before briefing it.
- **Pairs per point:** +461 pairs for about 7 points of the week (5 % at 19:22 -> 12 % at the handoff): about 65 a point.
  By kind: crediting rules 290 (CR1 12, CR2 183, CR4 86, CR5 9) and names / instances 74 (SIB 36, INST 8, KV 30); static
  initialisers and new files 98 (NFS 16, XI 60, PX 10, XA 12); finishing levers 10 (F1 2, RG 1, LV 2, LV2 2, IN 2, HM 1); landing figures, which overlap through shared and moved pairs: the net is +461. Builders
  (Opus, tokens): CR2 ~400k, XI ~430k, SIB ~380k, NFS ~330k, SN ~300k, CR4 ~300k, LV ~250k, KV ~250k, CR1 ~230k, INST ~210k,
  PX ~180k, RG ~170k, F1 ~150k, SX ~150k, DT ~150k, IN ~130k, LV2 ~120k, CR5 ~90k, CB ~75k, UR ~70k, IS ~45k, XA ~250k, HM ~90k; Sonnet
  landers / checkers / doc-filers ~1.2M. No agy (the Gemini week resets 2026-11-21).
- **Meter:** week 5 % at 19:22 -> 12 % at the handoff (floor 13, cap 15).
- **PRs:** #212 merged by the user before the session. **#214** ready for review at the handoff, waiting for the user: it changes tools (objmatch / clientimage crediting rules, D267, D27) and moves holders (D66), so the service waits for `/verify-approved` and `/accept-d66` on its head; frozen from the handoff (no further push).
- **Verified vs not:** every landing's verify, stand-in and link checks (tools-only landings --no-link); checker after each
  landing that retired a stand-in or moved code across files: fe907c857, e81acc505, cc378947d, 18afbb581, 41c1b9418, 4f0b55b11,
  cd5212d60: clienttest 102/102 trace equal, udpreplay alex3 7 of 8 (baseline), handshake 54/54, e2e 25/25 (~308 s), clientpoc
  link clean each time. At the handoff (804e3293d, after HM and XA): clienttest 102/102 trace equal; udpreplay alex3 7 of 8; handshake 54/54; e2e 25/25 in 307 s; clientpoc link clean.
- **The queue:** untried 18 open / 5 done; known-pattern and unique new files 0 open (5 done); finishing 199 open / 46 parked;
  stuck 2 / 82 parked; crediting 9 open; harness 15; tools 14; names 9 (`.work/week-2026-11-17/queue.md`).
- **Next ten items:** (1) split aux_roots.h by root class with DT's three changes (in-class DeltaTemplateClass ctor, a whole-class
  DeltaTemplateClass<DurationClass>, the counters), one builder with pad checks (§4); (2) the agy batch after the Gemini reset
  (2026-11-21 19:26 PST); (3) the live e2e station scenarios (session 3); (4) XI's list after (1): 115 <string> guard copies
  (D196 / D197), 82 PermString pairs; (5) the next crediting rule from CR4's multiples table (289 app; 35 held ties without own
  evidence); (6) the tools moves (sib / SN / LV / CB / CR scripts into tools/re) and test_objmatch.FuncletBeyond's failure on fresh
  objects; (7) Set_Corners 0x44C900 with the PxBoxVector lead; (8) 0x719670 (postate ids); (9) the provisional names above;
  (10) the queue's next finishing rows (ui_combobox, gd_buffgadg, ...).

### 2026-11-17 (17:30 PST, evening; run 2026-11-17b, week plan session 1, the map): the week's queue (718 rows, 134 stale found), the unattributed bytes split (alignment fill 9.1 % of .text, now charged on the card: unattributed 11.74 % -> 3.73 %), crediting by client vtables (CK2V, VX, WA / EN), gap rules (EX), the flat hash_map form at 18 sites (CD, FL), new file unknown_65a020.cpp; +356 pairs over the run's baseline, 0 lost outright except 0x48CF90 (D246 valve)

- **Session** Opus coordinator, unattended (D261), launcher start 12:15. How it started: clean (session 0's handoff; #210 merged
  by the user's /accept-d66). The user joined by Remote Control: STL question (answered), D264 (STL downloads), "shoot for the
  ceiling" (spend to the 7 % cap), D265 (fill on the card, today, over the cap if needed).
- **The map (items 0, 1):** S1-U's split of the unattributed 12.1 % (876,158 B at ea9e11e50): alignment fill 659,012 B (75 %),
  tail bytes / jump tables / data 50,843 B, no-name functions 471 / ~142 KB, exact-but-uncredited copies 204 / 19,360 B (most bytes
  a point), written-not-exact 3. S1-Q's queue `.work/week-2026-11-17/queue.md` / `queue.tsv` / `state.tsv` (rerun:
  `.work/S1-Q/fold.py`, `p4.py`, `build_queue.py`; build_queue now applies state.tsv's states): 1,144 open app functions, 1,008
  inside existing files' homes, 136 between; triage hints spent. Rows: untried 23 (116 fn), known-pattern new file 2 (11), unique
  new file 3 (7), finishing 214 + 40 parked (851), stuck 2 + 82 parked (159), crediting 17, harness 16, tools 14, names 11
  (+109 exact-but-unnamed); agy-suitable 25 rows (127 fn). S1-ST's staleness sweep: of 224 small / §4 rows 11 stale, 17 partly
  done; EX then found 79 rows the 2026-11-13b audit called exact are not exact.
- **Landed** (run/2026-11-17b): NF65 6cc881fb8 unknown_65a020.cpp (starbase web window, +34); CK2V 4e4bfbc8b callseq vtable-slot
  locations (+11); CD 1d692d564 co_data's flat hashtable constructors (+15); U1 84d9be640 ~SlotDataInterface + 3 (+10); EX
  4860676e6..7ca3a0272 gap_edges (+57); FL fada1e720 the flat form at 13 more sites (+22); SO d2b176478 source order (+4); VX
  fe49579eb..a3f947170 client-vtable veto / D54 vtable compare (+43, 9 false pairs removed); U2 a37057f6f (+9); PF 66b0ade96
  the card's fill; CIPB 0246cae19..d32b071ac (+9); U3 b83ff9f6b..ecdd7d64d (+10, 0x48CF90 in the valve: 7c5532242); CR3
  4c0c7f4ca gap holder (+2); VL 119603561..774858b79 (+3); U4 f088554a2..1b889ff29 (+1); WA e06bf492a _LOGICAL_TYPE_STRUCT names
  + USE_NAMED_AWAY; CP 4730f7581 (0x522860 0.56 -> 0.62); CS 4295f0a4e..3e5ace52a (+1, Get_Signal_Map rename); EN a6f1553fb _ENUM_VALUE names (+32 shared, 15 false 0x9DA8C0 holders out); U5 d384e486a / CQ 50558409d attempts rows (Process_Key, Split, 0x522860 parked); NA 719537de4 USE_NAMED_AWAY_ALONE (4 wwsaveload false holders out); 93e0156e4 attempts 0x71DCE0 (the STL measure); e2b280010 conventions.md.
- **Not landed / measured nothing:** CK2P pushed / funclet location sources (0 credited; bound recorded in §4); CRS (all four
  §4 cases already credited: rows deleted); SL STL candidates (no swap, below).
- **STL (the user's question, D264):** the client's STL is VC6's Dinkumware (rtti.txt; conventions.md settled, e2b280010) with
  an SGI-lineage hash_map. SL fetched SGI 3.0, egcs 2.91.57, SGI 3.2x and STLport 4.5.3 into `C:\EnBDevelopment\SDK\stl-candidates\`
  (SOURCES.md): STLport fails three client fingerprints; SGI 3.0's node allocate loses 26 exact; nothing gives P-L21-1's B form, so
  the per-file flat specialisations stay. EASTL ruled out (2005+, namespace eastl). Recommendation to the user: no swap.
- **Calls (D246):** the plan log's C1-C23 (`.work/run-2026-11-17b/plan.md`). The rules: D266 (crediting from client vtables and
  gaps). Others: the plan's crediting items 3 / 4 stale; unknown_65a020 stays provisional (ui_web.cpp the candidate, D137);
  FL's `template<> inline`; CK2V / VX / EX / CR3 / WA / EN rules adopted; 0x48CF90 inside the valve (open D246 entries 5 -> 6);
  CP's Fable proposal rejected (D263: the D89 round on Opus); RenderObjClass unchanged (VL: symbols.json's duplicate labels).
- **Pairs per point:** +356 for about 5 points of the week (2 % at 13:12, 4 % at 15:42, 5 % at 16:46: about 70 pairs a point). By kind:
  crediting ~180 (CK2V 11, EX 57, VX 43, CR3 2, WA / EN ~65 shared holders), known pattern / new files ~80 (NF65 34, CD 15, FL 22,
  SO 4, U1 10), finishing ~25. Builders (Opus): CK2V ~230k, EX ~250k, VX ~300k, U3 ~260k, U4 ~260k, CD ~200k, S1-Q ~180k, U2 ~250k,
  CIPB ~150k, FL ~150k, U1 ~150k, CR3 ~160k, VL ~150k, CP ~150k, WA ~150k, CK2P ~110k, SL ~110k, NF65 ~95k, PF ~90k, EN ~90k, CRS
  ~75k, CS ~60k, U5 ~60k (+ CQ, NA); Sonnet S1-U ~80k, S1-ST ~140k, landers / checkers / doc-filer ~700k. No agy (Gemini week at
  33 % against its 30 % floor; P-S1Q-1's batch waits for the 2026-11-21 reset).
- **Meter:** week 0 % at 12:16 -> 5 % at 17:25 (about 5 points for the session) at the handoff (floor 5, cap 7; the user asked for the cap).
- **PRs:** #210 merged by the user before the session. **#212 frozen** for `/verify-approved` (tools: objmatch rules, progress.py)
  and `/accept-d66` (VX's 9 false pairs, WA / EN's 0x9DA8C0 holders, 0x8D6DE0, 0x514CF0, 0x83EDD0, wwaudio 0xA029F0 / 0xA02A00).
- **Verified vs not:** every landing's verify, link and stand-in checks; checker at 6cc881fb8 and edc7179be: clienttest 102/102,
  trace equal; udpreplay alex3 7 of 8 same set; handshake 54/54; e2e 25/25 (~306 s). At d384e486a (the last code landing): clienttest 102/102, trace equal; udpreplay alex3 7 of 8; handshake 54/54; e2e 25/25 in 308 s.
- **Next ten items:** (1) the agy batch of the queue's 25 rows after the Gemini reset (2026-11-21 19:26 PST); (2) the census's
  147 siblings: name / file their ~96 unnamed client callers (queue order); (3) symbols.json's duplicate labels (VL) and stale
  ExprMath / 0xB10ED0 names: a symbols.py regeneration naming identical copies by client vtable slot; (4) 0x48CF90's regain
  (Get_Hash_Value<StringClass> 0x48E940 compiled late: a wwlib hashtemplate.h form); (5) the live e2e station scenarios
  (session 3); (6) the queue's next finishing rows (`queue.md` from the top, Opus); (7) unknown_65a020.cpp's name; (8) 0x4DD240
  (Add_Member 0x4DC720's inline budget); (9) enbassetmgr 0x48CB40 / cameraeffects 0x6E2CC0 / 0x75AB50's deque ??_F;
  (10) the 267 fill runs ending at unverified table starts once those starts are verified.

### 2026-11-17 (06:25 PST, morning; run 2026-11-17, week plan session 0): the week of 2026-11-10's record (P-D72-1), progress.md §4 from the old queue, a readability pass, and bounded crediting to spend the old week: callseq_ties (D262, +41), AR's aux_roots retype landed after finding auxpad.py's regeneration bug (+32, 0x758210 in D246's valve), the match audit's bw_render duplicate (+2) and two typing fixes; +77 pairs over the run's baseline, 0 lost outright

- **Session** Opus coordinator, unattended (D261), started by the launcher at 04:00. How it started: clean (the planning
  entry is a handoff); stale `importer-1272` leases released; PR #209 (the week plan) merged, green with no human comment.
- **The week's record (item 1):** [archive/week-2026-11-10-record.md](archive/week-2026-11-10-record.md): exact functions
  20,414 -> 25,034, pairs 30,896 -> 41,260; Opus phase 105-111 pairs a point, Fable phase 40; by kind crediting ~430,
  new files ~100, finishing ~33, harness ~19, levers ~9, names alone ~1-2. From it §3 **P-D72-1**, approved by the user the same morning: D263.
  §4 refreshed (ea9308e31: 1 deleted, 15 cut, 10 added; the old queue pointed at for session 1).
- **Tracking proposal for `.work/week-2026-11-10/`** (nothing moved; Part B of `.work/week-2026-11-17/s0-s4-and-tracked.md`):
  queue.md, state.tsv, queue.tsv, opus-queue.tsv / .md, queue-a.md / -b.md, map-notes-a.md / -b.md, layout_b9.md,
  layout_a.md into `docs/archive/week-2026-11-10/`; libraries.md into docs/archive (three references follow); merge.py and
  opus_queue_s9.py into tools/re only if session 1 reuses them; the rest stays untracked.
- **Landed** (run/2026-11-17): 2b1c2eaa3 DynamicWindowHorizontalClass::Child_Changed written as the client's 0x519240
  (session 12's "identical copies under D80" were not identical: +1, a D66 move); 01467c8d4 RD's readability pass (3
  comments, 2 ledger descriptions, 0 pairs; libs/ and the D137 notes not read); 12e346bc1 TY2 ui_group's GroupInfo finds
  typed DeltaGroupInfoClass (+1); fa4fd1a22 / 6596cd0fc MA: ww3d2's bw_render.cpp NOT_LINKED (Generals' older copy; the
  client's one object is BWRenderClass's: +2, 9 D66 moves) and ~SubsBundleStruct inline (unknown_7cef30's 68 stray pairs
  classified, none false); a7b43c027..2626c8896 AR: aux_roots' 0xB00A00 Vector3 / 0xB016DC InvSlotStruct, aux pad 33,
  auxpad.py `set` no longer regenerates aux_roots.h (AR2: the drifted generator made both earlier send-pad sweeps compile
  failures, not "no window") (+32); fd790cc36 CK's callseq_ties (D262: +41 at 40 addresses, census 350 -> 306).
- **Calls (D246):** D80-by-self-name rejected (not a tie); RD launched as a Sonnet builder at Opus allowance 0; handoff
  moved 11:30 -> 08:30 so the old week's last points went to builders; session 12's items 3 / 4 dropped as stale (their
  addresses credited); TY2 skipped 0x760770's retype (the MipCountType names are stale Generals entries; §4 rewritten,
  refresh queued); bw_render NOT_LINKED; callseq_ties adopted (D262), object order for COMDATs rejected on CK's measure;
  **0x758210 accepted inside D246's valve** (sclient's send-pad address; AR +32, no value 0..63 keeps it; entry in
  accepted-corrections.json, §4 regain item).
- **Pairs per point:** +77 for about 1 (95 % -> 96 %) points of the old week (95 % at 04:02). By kind: crediting 41 (CK),
  retypes / names 34 (AR, TY2), match audit 2, source fix 1. Builders: Opus CK ~180k, MA ~120k, AR2 ~70k, TY2 ~60k
  tokens; Sonnet RD ~92k, helpers / doc-filer / landers / checkers ~600k together. No agy (Gemini week at its floor).
- **Meter:** old week 95 % -> 1 (95 % -> 96 %) at the handoff (floor / cap 99): the projection allowed builders only after the
  handoff moved; the measured burn was near zero for the first hour.
- **PRs:** #209 merged. **#210 frozen for `/accept-d66`** (D66 moves: 0x51F600, bw_render's nine, AR's sclient holders).
- **Verified vs not:** every landing's verify, link and stand-in checks; harness at 8438e173f green (clienttest 102 / 0,
  udpreplay alex3, handshake 54/54); at fd790cc36: clienttest 102 / 0 failed, trace equal; udpreplay alex3 exit 0 (7 of 8 same set), handshake 54/54; e2e 25 / 25 PASS in 308 s.
- **Unlanded:** wt/Q1 (ui_mfd / ui_chat_window forms; §4 item), untouched.
- **Next ten items** (session 1 maps first): (1) session 1's map and queue; (2) callseq_ties' next location sources
  (pushed / funclet refs, vptr vtable slots: 189 siblings); (3) sclient 0x758210's regain at the next header change;
  (4) auxroots.py `generate` brought back to the committed aux_roots.h; (5) symbols.json's stale exact names (0x925C50 /
  0x925CC0 first); (6) the live e2e scenarios of the 2026-11-15 recording; (7) FontSys::Update_Text 0x6D64C0;
  (8) the Unknown_Find_Field copies 0x5314D0 / 0x610370 typed; (9) ui_registration 0x6053F0 and ~SubsBundleStruct in the
  header; (10) the tracking proposal above at a quiet tree.

### 2026-11-16 (22:15 PST, evening; planning session): the unattended week's plan (D261): eight scheduled sessions from Tuesday 04:00 to Friday 18:15, the coordinator merging green PRs, the week plan of 2026-11-10 archived with its open items carried forward; no code change

- **Session** Fable 5.2, with the user, an hour before the user's departure (back Friday 2026-11-20 19:00).
- **Decided by the user (D261):** unattended from tonight; subscription Opus + Sonnet and agy builders, no Fable;
  scheduled sessions with Remote Control as the backup; the coordinator merges a run PR that `vc6-verify` passes
  by itself, the user keeps `/verify-approved` and `/accept-d66` (from GitHub, away).
- **What was written:** [week-plan-2026-11-17.md](archive/week-plan-2026-11-17.md) (sessions 0-7, their floors and caps,
  the recovery step, frozen PRs and stacked run branches, the prompts); the launcher and its tasks, untracked, in
  `.work/week-2026-11-17/launcher/` (`start-session.ps1`, `register-tasks.ps1`, `launcher.log`); the old plan moved
  to [archive/week-plan-2026-11-10.md](archive/week-plan-2026-11-10.md).
- **Carried forward** (the new plan's §2): session 12's next ten items, session 14's record of the week (totals,
  the D72 revision proposal, §4 from the queue, what of `.work/week-2026-11-10/` becomes tracked: session 0),
  the old queue's open and parked rows (folded into the new queue by session 1).
- **State at the start:** master a7e711730 (PRs #207 and #208 merged); the old week's meter 93 %, reset Tuesday
  11:59; the Gemini week 31 % left (floor 30 %).
- **Verified vs not:** the launcher started a test session's process (the log line, the pid); whether the
  session answered and showed under Remote Control is the user's check before leaving. No session of the plan has
  run yet: session 0 (Tuesday 04:00) is the first real one, and its recovery step is untried.
- **Next step:** nothing by hand; `EnB week S0` starts session 0 on Tuesday 04:00.

### 2026-11-16 (19:00 PST, evening; tools session on run/2026-11-16, second part): no Python on the host (tools/Build-Client.ps1), no download without the user's yes (D260); the cold run from no VM passes in 8 minutes with the media cached; no source change

- **Session** Opus 5.5 (the same session as the entry below); pool VM enb-vc6-01 for the warm runs, a throwaway
  VM `enb-cold-test` (made, rebuilt from nothing, removed) for the cold ones.
- **What landed:** `tools/Build-Client.ps1`, the newcomer's one command (Windows PowerShell, Hyper-V, OpenSSH,
  7-Zip; no Python, no git: a "Download ZIP" copy works): New-BuildVM.ps1 -NoBase when there is no VM, the SDKs
  (GitHub archive zips at the pinned commits), the embeddable Python 3.12.10 into the VM (C:\EnBTools\Python), the
  tree (committed files, docs aside but the ledger's shards) and the SDKs copied in, `build_client.py --local` run
  there, build/client copied back. `tools/vc6/setup/EnBSetup.ps1` replaces media.py and check_vm.py (deleted):
  `Get-VC6Media` (its ISOs byte-identical to media.py's), `Test-BuildVM` (+ `Test-BuildVM.ps1`), `Confirm-Download`
  (the notice and a y/N), `Save-Download`, `Get-SdkSha`. New-BuildVM.ps1 needs no Python, asks before its downloads
  (`-AcceptDownloads`), and removes the VC6 / SP4 DVD drives in every mode. vc6.py's local mode (`ENB_VC6_LOCAL=1`),
  build.py `tracked()` without git, build_client.py reduced to the build (downloads nothing).
- **Measured:** warm on enb-vc6-01 and cold twice; the second cold run from a deleted VM: VM made, Test-BuildVM PASS,
  98 unresolved in main, 48 generated stand-ins, client.exe back on the host, 8 minutes (media and Python cached).
  The GitHub archives' three RAD headers have LF where the recorded hashes are of CRLF files (this host's
  autocrlf=true checkout): headers are hashed CRLF-normalised (toolchain.md §2's note; the first part's
  `autocrlf=false` clone would have failed). 11 tests in tools/test_dsp.py.
- **Faults found and fixed:** the subst E: failed on a VM whose DVD drive held E: (msdev.py now names it);
  msdev kept the last stand-in exe so the first pass never linked (msdev.py deletes it); a failed `main` with no
  unresolved list now stops build_client.py; the VM copy lacked the ledger's shards (workflow.md 3.5 (e)-(h)).
- **Calls:** the decisions are the user's, D260.

### 2026-11-16 (17:30 PST, evening; tools session on run/2026-11-16): the generated VC6 workspace (D248's section 4 item): dsp.py, msdev.py, objcmp.py, the one-command build (tools/build_client.py) and its guide (docs/build-your-own.md, on the README); the IDE build gives build.py's exact pairs and its stand-in client passes the e2e set; no source change

- **Session** Opus 5.5, one pool VM (enb-vc6-01) and one for build.py's baseline; one checker (Sonnet) for the e2e run.
- **What landed:** `tools/vc6/dsp.py` writes `app\main\main.dsw` and 22 projects (10 EA libraries, 10 app-folder
  libraries, `main`, `clientpoc`) from libdefs.py's and build.py's tables; `tools/vc6/msdev.py` sends the tree to a
  VM and runs `msdev main.dsw /MAKE` through the E:\build\beta\G alias (`--project clientpoc` in link_program's two
  passes, `--deploy` into ClientPOC\release, `fetch-objs`); `tools/vc6/objcmp.py` compares two builds' objects;
  `tools/build_client.py` chains checks, New-BuildVM.ps1, the SDKs (cloned at their commits, autocrlf off, the nine
  hashes checked), mkmss32 / mkauthlogin, main and the stand-in build into build/client; `tools/test_dsp.py` (9
  tests); `vc6.SOURCE_EXT` carries .dsp / .dsw; .gitignore holds the generated files and `client_release/`.
- **Measured:** `msdev /MAKE` runs headless over SSH and names sources `e:\build\beta\G\...` (the client's form).
  A full rebuild of every library is 2.5 minutes on one VM. Over 1,019 objects against build.py's: 998 same
  sections and relocations, 19 COMDAT order only, tcpqueue.obj the client's `__FILE__` string (build.py: the
  clone's path), ui_avatr.obj two functions exact in neither; objmatch's exact (object, address) sets are the same in
  every library, 41,062 = 41,062. `main` links to 98 unresolved externals (the open work); clientpoc links with 48
  generated stand-ins (0 skipped); the e2e set on it: 25 of 25 PASS in 309 s (`.work/e2e/170034-session`).
  build_client.py ran end to end on the leased VM (the VM step skipped); the SDK clones match the hashes.
- **Calls** (coordinator, D246): D259. The first build had relative include paths, and 10 app objects differed
  in code (aux_roots.obj among them); absolute ones (build.py's) made them the same (workflow.md 3.5, the trap filed).
- **Not done:** see section 4 "Generated VC6 workspace".

### 2026-11-16 (16:30 PST, day; run 2026-11-16, week plan session 12): crediting first by the week's pairs per point (eight crediting builders: pushed references, funclets beyond ties, object-order placement, one call-tie rule, the xcu sub-run; D255-D257), the queue's last untried rows, the live station harness on the run branch and our build's first live vendor / talk pass after a ref-count crash fix; +2,156 pairs over the run's baseline, 0 lost outright

- **Session** Opus 5.5 coordinator from 08:20 on `run/2026-11-16` (PR #207, from master 73787f085). Opus builders CR1-CR8, QE, AR, F1, XC, LV, TT, NM; agy (Gemini 4 Hydrogen) A1, A2, A3 (A3 stopped at the AGY floor before a commit, its items to F1); Sonnet TF, landers, checkers, one doc-filer, the table's subagent. Plan log `.work/run-2026-11-16/plan.md` (calls C1-C26). The user relaxed the Claude usage limits at ~09:10 (another coordinator, antprox W33, shared the subscription from then); the week meter therefore mixes both sessions.
- **The table (handoff item 1; pairs per point of sessions 4-11, from their log entries):**

  | Kind of work | Pairs | Points (est.) | Pairs / point |
  |---|---|---|---|
  | Crediting rules and rounds | 1618 | ~2.3 | ~720 |
  | New files from queue rows | 3628 | ~31.5 | ~115 (~137 without S9's agy pairs) |
  | Names, renames, tools | 281 | ~2.7 | ~105 |
  | Finishing drafts / untried functions | 285 | ~8.7 | ~33 |
  | Harness, e2e, POC (by-products) | 112 | ~6.0 | ~19 |
  | Levers and stuck functions | 46 | ~9.7 | ~5 |

  Order taken: crediting, then the queue's open rows (36 untried functions in 24 rows were all that was left), names, finishing; no levers.
- **Pairs per point by kind today** (the meter's 10 points split by builder tokens, an upper bound per kind since the antprox coordinator shared the meter): crediting ~2,100 for ~5.5 points (~380 a point); the queue's last rows ~52 for ~1.8 (~30); names 3 landed (+33 kept on wt/AR) for ~1.3; the live harness and the crash fix 0 pairs for ~1.2 (one behaviour bug the byte comparison could not see).
- **What ran and what it gave (pairs landed; points split by builder tokens, the coordinator's and the shared meter's share not separable: week 80 % -> 90 %):**
  - Crediting (CR1-CR8, XC; ~1.66M builder tokens): **+~2,100 (pushed / funclet / object-order / call-tie / contribution rules; all 0 lost outright)**. CR3 pushed references (+728: D188's `pushed` kind; 0x42B320's 568 shared pairs kept, C9); CR4 pushed ties (+121) and own-object call ties (+381); CR1 / CR6 object-order placement (short / gap / edge order) and the cheap cross-library call map (docs/data/called.json; D257); CR2 / CR5 funclet evidence beyond ties; three call-tie variants built in parallel under one switch name, folded by CR7 into one rule (+659 for CR1 / CR2 / CR5 / CR6 / the fold on the landed head); XC xcu_position's sub-run rule and soundlib's RawFileFactoryClass static (+116, two kv_tripl copies under D246's valve); CR8 link-order contribution ties (+109: a COMDAT left tied credited at its one copy in a holder's contribution, shorts at the one verified start; D258); it also showed XC's two valve losses regained by the folded call ties, their D246 entries deleted (79da1ef01).
  - The queue's last untried rows and the Opus queue's list 1 (QE, A1, A2, F1): +~52 (QE 17, A1 + A2 29, F1 6) (enbdazzle.cpp, the Get_Priority renames, unknown_73fa60.cpp, unknown_4e4b00.cpp, unknown_8b3e70.cpp's Cord_CRC, ...). Most remaining untried functions are blocked by their callers (inline budget), unreferenced shorts or 'multiple' copies: the rows are spent.
  - Names (NM, AR): NM +3 (Child_Changed copies swapped in symbols.json, Unknown_Find_Field typed by its callers' strings); AR's aux_roots Vector3 / InvSlotStruct retype (+33 / 7 functions) is NOT landed (C23: no send-pad value keeps 0x74D990 0x758210 0x742B60 0x743380 0x744B60).
  - Live harness and the crash (LV, TT): harness/station-live on the run branch with the login fix and `--antprox-arg`; our build's crash at the vendor's first talk reply (EIP 0x3001 in HLodClass::Update_Sub_Object_Transforms) was ui_talkt 0x64E7A0 wrapping a peeked render object with Create_Get (one reference lost per hover frame); fixed with the client's 0x497300 (Create_Peek): **our build passes sb_vendor and sb_talk live** (223 s; retail 224 s). TT then took 0x64E7A0 from frame to register-only (10 rows) and parked it again.
  - Live checks for antprox W33 from this session (its own cannot log in): retail TCP and retail EA-UDP (/NOPATCHES) pass 2 / 2.
- **Calls (D246, plan log C1-C26):** C1 / C8 / C19 pushed evidence and ties (D255); C10 / C16 funclets (D256); C11 / C17 / C24 object order, call ties, EXTERN_CALLED (D257); C9 0x42B320's credit; C12 EXTERN_CALLED only without a second pass; C14 the POC watchdog starts in BufferStruct::Insert's stand-in; C15 / C21 XC's valve losses 0x4B7E00 / 0x4B7E30; C18 LV's 'CRASH regs:' line kept; C22 Create_Peek for 0x497300 when named; C23 AR deferred; C25 wt.py treats called.json as generated (fbfde23d2); C26 NM's names; C27 link-order contribution ties (D258) and XC's two D246 entries deleted once regained; C2 / C3 / C4 / C5 / C6 / C7 / C13 / C20 placements and queued items.
- **Rules made (§2):** D255, D256, D257, D258.
- **Landings:** QE; A2; CR3; CR4; A1 (after a watchdog conflict, C14, and clienttest's local stub of Unknown_73FDB0, TF); LV + TT + F1 + CR7 (one batch, after the memory reaper killed the first try and wt.py refused called.json); XC + NM (two symbols_named.json conflicts resolved by keeping both sides' appended rows); CR8 (after a test-file conflict, kept both). Refused and kept: AR (pad). Memory and the importer lock were the limits all day: three stale importer leases from dead processes held running VMs from 09:25 until 14:32.
- **Checks:** at 4eabdd93c, bf18bd7b5 and 908104426: clienttest 102 / 0 failed, trace equal; udpreplay alex3 7 of 8 sessions the same set, handshake 54 / 54; clientpoc linked; e2e 25 / 25 in 307-310 s. Final at dbee50557: clienttest 102 / 0 failed, trace equal; udpreplay alex3 7 of 8 sessions the same set, handshake 54 / 54; clientpoc linked; e2e 25 / 25 in 308 s.
- **Usage:** Claude week 80 % -> 90 % (floor 88 / cap 91, limits relaxed by the user; shared with the antprox coordinator from ~09:10). AGY (Gemini weekly) 56 % -> 31 % left (floor 30 %, A3 stopped at it). No Fable.
- **Builders (tokens by the harness):** Opus: CR1 ~250k, CR2 ~256k, CR3 ~131k, CR4 ~147k, CR5 ~197k, CR6 ~186k, CR7 ~162k, CR8 ~170k, XC ~159k, QE ~322k, AR ~233k, F1 ~230k, LV ~233k, TT ~124k, NM ~145k. Sonnet: TF ~55k, the table ~76k, landers ~45-95k, checkers ~50-85k, doc-filer ~76k. agy: A1, A2, A3 (stream totals not summed).
- **Kept / unlanded:** wt/AR (pad, C23); wt/CR1, wt/CR2, wt/CR5, wt/CR6 are superseded (their source landed through CR7's cherry-picks, their ledgers regenerated): removed; wt/Q1 (from run 2026-11-15); harness/station-live (superseded by LV's landing: delete with the user's say-so).
- **Next ten items:** (1) AR's aux_roots retype (wt/AR c823403b9) with a send-pad window found on this head (a sweep that writes the per-value table); (2) crediting: identical copies tied under D80 placed by the function's own symbols.json name (dynamic_window_horizontal 0x51F600 -> 0x519240, a D66 move; NM); (3) crediting: the range-end rule for kv_list / kv_tripl (0x4B7E00 / 0x4B7E30, D246 entries to delete when regained) and the census's remaining COMDAT siblings (CR8's leftovers); (4) cross-object call ties excluding addresses other objects' own calls reach (sbaseview 0x6A2650, sclient 0x7589C0; CR4); (5) e2e scenarios for the rest of the user's 2026-11-15 recording (buy / sell, manufacturing, refinery, jobs) to run code not reached yet, live on our build (LV's lead: the station tests found a behaviour bug byte matching could not); (6) ui_group.cpp's GroupInfo finds typed DeltaGroupInfoClass (NM) and ui_talkt's Unknown_497300 -> Create_Peek once 0x497300 is named (C22); (7) FontSys::Update_Text 0x6D64C0 as its own item (F1's leads); (8) unknown_7cef30's stray exact range 0x60A3E0-0x7DC8F0 and ww3d2's bw_render / bwrender duplicate (match audit); (9) env_map_manager 0x760770's nested TextureClass::MipCountType (ww3d2); (10) Monday night's choice: crediting gave ~380 (an upper-bound split: 10 meter points, part the antprox coordinator's, divided by builder tokens: crediting ~55 % of them) pairs a point today against ~30 for the queue's last rows; the rows are spent, so session 13 should stay on crediting and the live e2e set.
- **Head:** the commit before this entry.

### 2026-11-16 (05:45 PST, night; run 2026-11-15b, week plan session 11): the day's levers across their classes (block-shape +4; BS3's 570-function scan finds the sign narrow), the queue's untried rows (+273, packet sending constructors the richest), the funclet tie round for non-short bodies (FE, +423, D254), the library region's report items 9 and 10 (29 names, 320 runtime entries explained by their .lib); +716 pairs over the run's baseline, 0 lost outright

- **Session** Opus 5.5 coordinator from 22:38 on `run/2026-11-15b` (PR #206, from master 5cafe75b7); eleven Opus builder items (BS1, BS2, BS3, QA, QB, QC, QD, IB2, FN, FE, SD, SM, with QB's and QD's link fixes), Sonnet: LIB, FX, Q8, landers, checkers, one doc-filer. Plan log `.work/run-2026-11-15b/plan.md` (calls C1-C21). A safety-classifier outage (~00:05-00:28) blocked every shell call: BS2, BS3 and IB2 were cut off (BS2 reported, BS3 / IB2 resumed) and BS1's first lander was killed before its bring-over; nothing was lost. The plan log's times between ~00:30 and ~03:30 run 25-35 minutes fast.
- **The levers across their classes (handoff item 1; pairs per lever):**
  - Block-shape frame (D252) on the Opus queue's 35 frame members (BS1, BS2): **+4** (0x6762B0 if / else for a `?:` of two by-value calls; 0x53DDE0 three float locals; 0x478B50, parked, regained by early returns, with the shared 0x47D670) and 0x4E1300 (+1, a loop-carried find offset, not the lever). FN then brought 0x497700 to the client's frame and instruction count (order-only: parked, C16) and 0x63AC60 to 10 rows (FontSys::Set_Color), SM the same Set_Color form to 0x634140 / 0x63CA50: 0 pairs. BS3 measured the class: 570 NOT EXACT app functions scanned, slot moves 152 swap / 154 shift / 264 none, BS1's strict sign on 10, all at high residue or LIMIT; it tried 7 and made 3 exact (Follow 0x447180 by `Vector3 r; r = f();`; cargo / vault 0x5D0D20 / 0x657DA0 by the client's format strings): the lever's reach is spent (C20).
  - Value-class copy (inline-budget, LV1) on the class's 17 untried members (IB2): **0** from the lever's sign; +8 by other inline-budget forms (tooltip 0x6AC050, ui_cpit 0x583DC0 / 0x584F90, mv3dsnd 0x7EED40 / 0x7EEE00, three shorts: static inline layers, a dead container size(), a hand-written Add under inline_depth(0)). Most of the class's misses are callees whose client pattern is "multiple": credited only through an exact caller.
  - Value copy (frame, LV2): **0** (0x497700 reached order-only).
- **The queue's open rows (item 2; files written):** QA +30 (unknown_personality_manager 8, pkguildranknamesrequestclient 8 + 3 shared, pkinitrenderstate 4, g_assert 7 with its static std::map), QB +28 (packets' sending ctors, explicit empty virtual dtors, threadfac's launchers into unknown_8b5450.cpp, wlib ConfigFile::enumerate; udpreplay's one-TU preamble defines __CHATGADG_MEMBERS), QC +30 (unknown_root, unknown_msgbox, kv_encoder; new file app/shared/unknown_4f1e20.cpp, the number-to-words object), QD +184 (seventeen packet sending ctors, two Print strings; PacketClass::Get_Priority 0x52B2F0 credited in 163 files; NameDecal's member ColorRGB, as windows.h's RGB macro broke udpreplay's one-TU build), Q8 +1 (0x867010). 129 untried functions in 71 rows at the start; the rows' too-short and callerless functions are listed in the reports.
- **Library region (item 3, LIB, Sonnet):** 29 vtable short names (13 SimplePersistFactory Chunk_ID, 10 LoaderClass Chunk_Type, 6 others; FX fixed 13 mangled names carrying one '@' too many, which a fresh wwmath / wwaudio verify would have lost, +2); tools/re/rttile.py and coverage.md's per-library table: 320 of 382 runtime open entries explained by their .lib (LIBCPMT 152/166, LIBCMT 121/154, d3dx8 41/45, COMSUPP 6/11).
- **Crediting:** FE's funclet tie round (D254): +423 at 74 addresses (408 shared COMDATs: ~basic_string<char> 0x42A6C0 in ~200 files, RefCountPtr / vector dtors), 0 lost.
- **Strings:** SD: InvSlotStruct from the client string 0xB94480 (+1, 0x752170 a D66 move sclient -> aux_roots), ui_registration's literals, enbassetmgr's profile label, G_ASSERT(0); BS3's cargo / vault option keys were also a behaviour bug ('Inv_Sort_%d' was never registered). String fixes show 0 / 0 (verify credits a differing literal).
- **Calls (D246, plan log C1-C21):** C1 vtable names only where the neighbour slot is named and the tree's object has the symbol; C2 rtlib-tiling.json tracked; C5 threadfac's launchers stay in unknown_8b5450.cpp tonight (the wlib move queued); C6 / C14 placements (0x88BD40 pkguildranknamesrequestclient; enbdazzle as one item); C8 / C18 InvSlotStruct; C10 D254; C11 FX's fix; C16 0x497700 parked (order-only); C20 BS1's sweep lead closed; C21 0x842A60 not a Fable candidate (register, D89); C3, C4, C12, C13, C17, C19 queued in §4.
- **Rules made (§2):** D254 the funclet tie round.
- **Landings:** nine landed batches (LIB; BS1 / QA / BS2; IB2; BS3 / FE; QD; FX / FN / SD; QB; QC; SM; Q8). Refusals: LIB (CRLF-only dirty worktree); QB and QD at udpreplay's link (one-TU build: an include guard hid QB's define; windows.h's RGB macro met QD's member) — the lander retried QB's once as a flake before it was stopped; the BS3 / QD / FE batch refused for QD alone. Pad: SEND_SYMBOL_PAD 33 -> 19 by QD's sweep (window 12..26, 29..30, 46, 48..62); QB and QC needed no sweep after their rebases. For the maintainer's `/accept-d66`: 0x752170 (sclient -> aux_roots, SD), 0x595410 and 0x88D500 (QB, D66 (v)).
- **Checks:** at 515e22b47 and fb6321842: clienttest 102 / 0 failed, trace equal; udpreplay alex3 7 of 8 sessions the same set, handshake 54 / 54; clientpoc 0 unresolved; e2e 25 / 25 in 305-306 s. Final at 2dd895928: clienttest 102 / 0 failed, trace equal; udpreplay alex3 7 of 8 sessions the same set, handshake 54 / 54; clientpoc linked; e2e 25 / 25 in 304 s.
- **Usage:** the week 75 % -> 80 % at the drain (floor 81 / cap 84: about 1 point an hour with three to five Opus builders; the floor is passed by the handoff's hour). No Fable. The window was closed at 02:30 (the lock, not the meter, was the limit) and reopened at 04:29 for one bounded item.
- **Pairs per point by kind** (about 5.5 points): crediting (FE) 423; new code from the queue's rows 273 (163 of them QD's Get_Priority credit); levers and finishing 16 (BS1 4, BS2 1, BS3 3, IB2 8; FN, SM 0); names and tools 4 (LIB, FX, SD). About 130 pairs a point overall; crediting and the packet rows far ahead of the levers.
- **Builders (tokens by the harness):** Opus: BS1 269k, BS2 280k, BS3 288k, QA 236k, QB 259k (incl. fix), QC 365k, QD 262k (incl. fix), IB2 252k, FN 344k, FE 162k, SD 200k, SM 94k. Sonnet: LIB 137k, FX 56k, Q8 61k, landers ~45-100k each, checkers ~50k, the doc-filer 136k.
- **Kept / unlanded:** wt/Q1 (from run 2026-11-15; next item 9).
- **Next ten items:** (1) enbdazzle.cpp as one item (0x75DD00, its dtor 0x75DE70, vtable slot 0x75DEE0; the POC watchdog moves off poc_world.cpp's stand-in; C14); (2) the queue's remaining untried rows: aux_roots' 9 (pad-sensitive: one builder, the landing retunes) and a fresh `open_rows.py` / rows-untried pass for what tonight's files left; (3) the inline-budget class's "multiple" callees through their callers (0x780810's ColorizationHalfStruct copies, musicmanager's helpers via Load_INI, 0x56CC30 / 0x56CD50 via 0x56C180) with C3's crediting status shown in appfile first; (4) Tools: appfile's MARKER for `// 0xADDR` (272 files invisible to marker scans) and SD's lits.py / strscan.py into tools/re (C19); (5) symbols.json's 0x660D30 rename (C4) and the deque<int> element types (C12); (6) dx8wrapper.h's `_Create_DX8_Texture` overload for env_map_manager 0x760770 (C13); (7) unknown_8b5450.cpp -> libs/wwonline/wlib/threadfac.cpp at a quiet landing (C5); (8) the funclet evidence beyond ties (D250 / D254's funclet_targets for a NOT EXACT parent's other unwind states: measure first); (9) wt/Q1's ui_mfd / ui_chat_window forms rebased or dropped; (10) Monday's choice from the per-point figures: crediting and the packet rows brought ~120 pairs a point, the levers ~3.
- **Head:** the commit before this entry.

### 2026-11-15 (17:45 PST, day; run 2026-11-15, week plan session 10): the two Fable levers (inline-budget "value-class copy", frame "value copy") and a third, block-shape frame lever found by applying them; the funclet-only template destructors named (FD, FD2) and a funclet-jump crediting rule (TK, C21), the object-range ordering rule (SC, C24); the funclet type leads retyped (TY); step 9's and the queue's leftovers; antprox pinned to its 1.0.0 release; +956 pairs over the run's baseline, 0 lost outright

- **Session** Opus 5.5 coordinator from 08:32 on `run/2026-11-15` (PR #204, from master acedcc132); two Fable lever builders (LV1, LV2), twenty Opus builder items, Sonnet landers / checkers / one doc-filer, Sonnet and Explore helpers for the recordings and antprox questions. Plan log `.work/run-2026-11-15/plan.md` (calls C1-C48).
- **The levers (the prompt's handoff item 1):**
  - LV1, inline-budget, "value-class copy" (recipe `.work/run-2026-11-15/recipe-LV1.md`): a small value class whose implicit copy is bitwise gets user-written inline copy ctor + operator= where the client's bytes show it (immediates stored, `_Tidy(false)` out of line). Trial on time_string_format; applied by DU (duration.h's DurationTemplateClass, DurationClass's own operator= dropped, TimeStringFormatClass::Start): +13 (time_string_format 0x4FE780, 0x4FF390, 0x4FF490, 0x4FF590, 0x4FF6A0, 0x4FF9E0, 0x4FF940; gd_buffgadg 0x667230 / 0x667A60 / 0x667F70; client_item_property_builder 0x83EDD0; ui_buff 0x42D050). Its reach is narrow: the recipe's medium and low lists gained nothing (IB, DU): no other trivially copied value class sits near their residues (Vector3 already has a user operator=).
  - LV2, frame, "value copy" (recipe `recipe-LV2.md`, scanner `lv2_intcopy.py`): by-value Matrix3D / Vector3 copies whose dead stores VC6 removed, in-place operators. Trial: ui_starbase 0x641C00, 0x63FCB0 (+ 0x645510, a loop bound) = +3; FR applied it: +2 (galaxy_map_render 0x7AD5B0, starmap_pip 0x7C1770), misses in six files with attempts rows.
  - FR2's block-shape frame lever (a §3.1.2 row, C44): a temporary as a named local, `if (!p) return;` as `if (p) { }`, if-return with function-scope locals, an inline callee's `?:` as if / return: +5 (0x530AA0, 0x6C52B0, 0x54A640, 0x5CC9D0, shared 0x52F450) on JD's slot-only hits, where LV2's sign showed on none.
  - The levers' pairs: inline-budget value-class copy +13 (DU, LV1's trial included); frame value copy +5 (LV2 3, FR 2); block shape +5 (FR2): 23 pairs on the levers themselves, against about 2.5 points of builders (two Fable, five Opus appliers); the crediting work they led to brought far more (below).
- **Other work by item:**
  - Step 9 (§4 item 2): S9A co.h rename PositionalStateClass / PositionalState / Get_Type / CLIENT_SIDE_PROCEDURAL (FAIL_IF 0xBA147C / 0xBA1404; +1, 0x7014B0 regained) and 0x70E850 322 -> 51 rows; S9B cpacket SIMPLE 0x733DC0 (+1, reference helper), extrap's fchs form; SC sclient's string helpers and the 'megan_wlc.wav' static (+3) and P-SC-1 in objmatch (+32); packets 45 / 117 were already done (§4 item 3 cut to 0x867250).
  - Land and the views (§4 item 5): VW unknown_466920.cpp (a sorted Line3D object, +90); parked 0x514010, 0x463F00, 0x50B360 (attempts rows).
  - The funclet-only template destructors (§4 item 1, F2's lever): FD 186 names (+229), FD2 by whole unwind maps (+31), TK's crediting rule (+514 at 61 addresses, mostly shared COMDAT copies) landed (D250).
  - TY's type retypes from the funclets (+10; 0x706AF0 regained by a name swap) landed; VI's vector<int> -> vector<unsigned long> in five files (+7, -0x609080 D240) landed (SYMBOL_PAD 53 -> 29, SEND_SYMBOL_PAD retuned to 33 by its landing).
  - The queue's open rows: Q1 (+1, kept unlanded: superseded by JD in ui_analyze), Q2 (+1), Q3 (+8); ST retired _play7's two stand-ins (+3); JD's masked-identical sweep (+5); NM / NF: Vector3::Normalize's member form stays double (58 client sites; the single form loses 38), the free Normalize's copy-first form (0 / 0, 0x79C970 184 -> 18 rows); HT: the sgistl hash_map form already fits 110 of 114 callers (0 / 0).
- **Parked (attempts rows):** the list in progress.md §4 item 10 (filed by the doc-filer).
- **Calls (D246, the plan log's C1-C48):** C1 duration.h's user copy members (client bytes); C13 sbaseview 0x6A1180 in D246's valve (an order-only flip toggled by unrelated header changes); C16 ui_registration's auto_inline(off) on 0x5F86F0 with two D240 entries (19 out-of-line call sites); C21 / C24 / C44 rules (below); C27 0x706AF0 D240 (two client instantiations), C46 0x609080 D240; C9 / C14 0x7014B0's entry dropped (regained); C18 vector3.h's member Normalize unchanged; C33 / C34 / C35 / C40 / C42 queued (§4). Open entries: D246 4, D240 14.
- **Rules made (progress.md §2 rows, `coordinator (D246)`):** C21 a jmp from a matching unwind funclet of an exact parent is call evidence for a short function (objmatch USE_FUNCLET_CALLS); C24 objmatch's object_order cuts an own function's survivors to its object's range (USE_ORDER_IN_RANGE); C44 the block-shape frame lever as a §3.1.2 row.
- **Landings:** twelve lander runs, nine landed batches: VW; S9B / LV2 / ST / S9A / DU; FR / IB; NF / Q3 / Q2; FD / FD2 / JD / HT; SC / FR2; TK; TY; VI. Refusals: one order-only flip (0x6A1180) before its valve entry; symbols_named.json conflicts between branches appending rows (FD / SC twice; each rebased, `symbols.py --apply-named` re-run); accepted-corrections.json when a builder's branch carried an entry the coordinator had moved onto the target. For the maintainer's `/accept-d66`: ui_guild's shared hold of 0x4E2C00 (Q3).
- **Checks:** the checker after each stand-in / rename landing: at 41820e594, c917f6c8d, 3337fa5d8 (the first on antprox 1.0.0), fd4c927ef and fda0e9544: clienttest trace equal every time (102 checks), udpreplay alex3 exit 0 (7 of 8 sessions the same set) and handshake 54 / 54, clientpoc 0 unresolved (51 generated stand-ins at the last link), e2e 25 / 25 in 305-309 s with 0 generated stand-ins hit, `_play9` / `_play10` PASS at fd4c927ef; at fda0e9544 browser_petition_bug failed once at step 19 (expect-event fc_jweb01.ini within 10 s) and passed alone: a timing flake to watch. antprox: the harness now runs the frozen 1.0.0 release (`AntaresProxy\releases\antprox-1.0.0-win-x64\antprox.exe`, AntaresProxy 22ebc7a, tag v1.0.0; `ANTPROX_EXE` overrides; hashes checked); the first e2e on it: 25 / 25 in 309 s, gen 0, antprox.out's header '1.0.0.0'.
- **Recordings (the user's question):** recording 7 alone carries TALK_TREE x6, TALK_TREE_ACTION x27, JOB_LIST x16, JOB_DESCRIPTION x7, JOB_DELETE, JOB_ACCEPT_REPLY, STARBASE_AVATAR_CHANGE x18 and sectors 4510, 4520, 45201, 1910; `_play7` (~6400 s, mostly idle at one starbase) is off the handoff checks. antreplay replays on a timer in recorded order (Playback.cs), gated only at LOGIN and SERVER_HANDOFF; client frames are dropped (RecordingReader.cs:127), so starbase replies arrive unrequested. The user's options and the coordinator's read: a new recording without idle periods first; a request-gated replay (keep client frames, pair replies with the preceding request by opcode / order, wait with a timeout fallback) as the middle step; Net-7 live only after udpreplay, retail e2e and `e2e.py compare` agree, on a test account with a read-only script; AntaresProxy's milestone 10 (a request-driven local server, docs/local-server-plan.md, decided, not built) is option 3.
- **Usage:** the week 61 % -> 72 % at the drain (floor 72 / cap 75; from ~12:00 the user's other project shares the meter: the user authorised exceeding the targets for the projected work). Fable points: LV1 195k + LV2 190k harness tokens, about 1.35 of the 6 (0.9 spent before; about 3.75 left).
- **Pairs per point by kind** (11 points 61 -> 72, from ~12:00 shared with the user's other project, so the per-point figures are low estimates): crediting and names (FD / FD2 / TK / SC / TY / VI) ~827; new files (VW, ST, Q3) ~101; levers and finishing (DU, LV2, FR, FR2, S9A, S9B, JD, Q1, Q2, IB, NF) ~30; tools (TK's and SC's objmatch rules are inside the first figure). About 87 pairs a point overall.
- **Builders (tokens by the harness):** Fable: LV1 195k, LV2 190k. Opus: S9A 259k, S9B 229k, VW 217k, DU 223k, FD 199k (incl. FD2), ST 118k, FR 377k, SC 270k, IB 196k, NM 110k, TK 115k, Q1 276k, NF 197k, Q2 325k, TY 264k, Q3 202k, JD 196k, VI 228k, HT 141k, FR2 163k. Sonnet: landers, checkers, the doc-filer 93k, the recording helper 58k; Explore 34k.
- **Kept / unlanded:** wt/Q1 (its ui_analyze / ui_manu clear superseded by JD's landed form; ui_mfd 0x5BDC20's radius-sum and ui_chat_window's Vector3 tl forms gain 0 pairs: next item 5 rebases or drops them).
- **Next ten items:** (1) the funclet evidence for tied non-short bodies (C35: 0x56CCE0, 0x53CF80, 0x6A28E0, 0x700BC0 and their kind; the same unwind-map matching as D250); (2) a new starbase recording without idle periods (the user's), as `_playN` on retail first, replacing `_play7`; then a request-gated replay in antprox (keep client frames, pair replies with requests, wait with a timeout) if the user schedules it; (3) the block-shape frame lever (D252) across the frame class's remaining members, then the parked ones once each (0x478B50 first); (4) VI's vector<unsigned long> retypes if they did not land (pads retuned on the current head) and ui_registration's vector element types (0x609080's D240 entry); (5) Q1's left forms (ui_mfd 0x5BDC20's radius sum, ui_chat_window's Vector3 tl) rebased onto JD's ui_analyze / ui_manu, or dropped; (6) the SimpleSceneClass / SceneClass / RefCountClass names at 0x5C40C0 / 0x5149F0 / 0x514990 (TY's lead 5); (7) ui_registration 0x600000's 0x400-byte frame gap and 0x5FBD30's case-0 begin() (behind the auto_inline(off) on 0x5F86F0); (8) the Tools items of §4 item 9 (lv2_intcopy.py into tools/re, explain.py over list 3, the pushed-immediate callee name, String_Trim's symbols_named row); (9) the fld st(0) / fld mem operand order after Inv_Sqrt (NF: 0x79C970 18 rows, member Normalize sites too); (10) Monday's choice from the per-point figures: crediting and names brought ~827 pairs, new files ~101, the levers ~30.
- **Head:** the commit before this entry.

### 2026-11-15 (06:30 PST, night; run 2026-11-14, week plan session 9): twenty-three new files from the queue's last client-names, vtable and hint rows and from the leads they unlocked, sclient's B9-5..B9-7, every generated stand-in the e2e set and the recordings 9 / 10 hit retired, recordings 7-10 as named-only scenarios (retail first, played to their end and back home), agy builders on Gemini 4 Hydrogen from 19:26; +417 pairs over the run's baseline, 0 lost outright

- **Session** Opus 5.5 coordinator from 16:39 on `run/2026-11-14` (PR #202, from master a65f5867); twenty-two Opus builder items, eighteen agy items (Gemini 4 Hydrogen (high), the user's instruction at 19:20: untried files, renames, simple tasks; 100 % of each agy 5-hour window, at most 50 % of the agy week), Sonnet landers (fourteen runs), checkers (ten), two doc-filer passes, one Sonnet helper for the handoff's figures. Plan log `.work/run-2026-11-14/plan-s9.md`, agy run folder `.work/run-2026-11-14-agy`.
- **Files written (new):** eff_particlejet, viewbttn, ui_hdamg, fp_ita, opposed_roll_odds, item_timer_gauge, group_common (N1, N2); robj2texture (RObj2Texture from its profile string), unknown_42f360 (drag tracker), unknown_62a7c0 (shield gadget), unknown_59dea0 (founders window), camctl (V1); unknown_6b6050 (the starbase gadget), unknown_686010 (L1); unknown_685e80 (L2); proj_decal_manager (A7: retires the world-entry stand-in Load); pal_mgr, nav_type_enum (A1); unknown_82ecb0 (A4, with A8's D66 move of 0x82EF70); unknown_8b3e70 (CRC-32 / CRC-64), unknown_8b5450 (wlib threadfac's Runnable) (A5); unknown_4f5570, unknown_499180 (A11); the shared header unknown_6bb7e0.h (S1). Existing files with client names: policy (O5), intrlist / attrib_dir (O2), ui_scan / mainview (O3), ui_pda_equip (O4), gd_inv_slider / pdaint / ui_line_display (O6), sbaseview / cameraeffects (S1, CameraEffectsClass as SList), map_pip (S2), musicmanager's Update into the tree NOT EXACT (M1), ui_registration's 'Next' 0x5FBD30 and reply handler 0x600000, both NOT EXACT (O8, O9), sclient's B9-5 / B9-6 / B9-7 (B95, B96, B97), ui_chat_panel / avatar / tooltip / ui_group / cordmgr / spln_db / event (agy A2, A3, A13, A15), two packet constructors whose generated stand-ins built vptr-less packets and crashed the recordings' starbases (0x8A3600 E1, 0x8A75F0 E2).
- **Pairs per point by grade of row** (the helper's mapping, approximate): client names ~165, vtable ~72 plus most of S1's 34 (cameraeffects), hints only ~68 (agy's rows), hints checked 0 (its two new-file rows were stale or folded into others); ~100 not mappable to a row (leads without rows: L1 28, L2 4, S2 1, E1 / E2 2, N1's shared rows). The Claude meter 53 -> 61 % (~8 points; ~49 pairs a point, all kinds); agy is outside the Claude meter: ~255 of the pairs came from its items.
- **The queue** (state.tsv, 60 lines added, merge.py): open 235 -> 176, drafted 72 -> 110, exact 153 -> 166 (+6 'exact;'), parked 103 -> 102, merged 3 -> 12, taken 2. The open rows of every grade with a new file are done or stale (nine rows merged: 366, 462, 508, 219, 255, 446, 453, 510, 173; the unplaced rows 449 / 459 placed by A11, 538 stale); what is left open is hints-only rows on existing files with almost no untried function and drafted rows' residues. The week plan's known risk arrived: the queue's new-file yield is spent.
- **The Opus queue's list 3 by explain.py class (for Sunday's levers)** (opus_queue_s9.py, 315 functions): inline-budget 151 (co.cpp, sclient.cpp, ui_registration.cpp 10 each, ui_chat_panel.cpp 9, time_string_format.cpp 9), register 74 (avatar, ui_starbase 5 each), order 48 (ui_registration 5), frame 42 (ui_starbase 7). Lists 1 / 2: 197 / 216 (list 1's big entries are not work: co_data.cpp's 56 instances wait on the parked register-only Get 0x79E300; galaxy_map_render / avatar are D89 residues, now with attempts rows from A15).
- **e2e:** recordings 9 / 10 (E1) and 8 / 7 (E2) as named-only scenarios `_play9`, `_play10`, `_play8`, `_play7` (the smoke set stays the 25: the coordinator's call C1, +10 min per run otherwise); each plays to the recording's end and waits for the hand-off home. Retail passes 9, 10 and 8; ours passes them after the two packet constructors; compare: same packet counts (9: 22 / 22, 10: 32 / 32, 8: 20 / 20 SAME). `_play7` (8 sessions, ~6400 s) was stopped an hour into its 95-minute session 5 when the host ran low on memory (e2e.py kept every line: messages.log carries client.exe's own assert flood); agy A18's bounded e2e.py (landed after a checker ran the smoke set and _play9 with it). Generated stand-ins hit at the end: the 25 scenarios, `_play9`, `_play10` 0 (the night started with 7 in play1 alone); `_play8` 0 too after S3 wrote Unknown_496E90 in ro_funcs.cpp (exact); `_play7` Unknown_42EB20 and ViewUnknown34Class::Unknown_5896C0. F1: the effect_description.cpp asserts at 266 / 318 / 348 are retail's own (the same lines in the same 4:3:3 ratio per frame; the data has 3 values for 1-2 tags); O4: 'Mounts' / '!future_weapons' at sector entry are data-caused too.
- **Calls (D246, the plan log's C1-C23):** C1 the smoke set stays 25; C3 input.h includes g_assert.h; C4 view.cpp 0x6B55D0 / 0x6B5620 accepted in the D246 valve (N1's <string> initialiser; 3 D246 entries open); C7 co.h's inline Get_Decal_Name; C9 FastAllocator.h's friend SBaseViewClass, the CameraEffectsClass #ifdef view in sclient.h (provisional); C12 F1's verdict; C14 0x82EF70's D66 move; B95's SOptionsClass +0x1C float GlobalZ, B97's two bool statics (the old int externs wrote 4 bytes into DX8Wrapper / SortingRendererClass::_EnableTriangleDraw), O8's RegistrationButtonStruct +0x04 Id (before it the form's radio states could never advance); proposals queued in section 4 (C5, C6, C11, C12c, C16, C19-C23); rejected: C22(b).
- **Landings:** fourteen lander runs; three link-check refusals were VM sync flakes (stubs.rsp / sync.tar missing; the identical rerun passed each time: now in the pacing skill); three sclient branches needed the send pad retuned (B95 0 -> 32, B96 32 -> 10, B97 10 -> 19: the record check refuses a pad-only loss and wt.py rebase does not clear it; sendpad.py --watch-from run/2026-11-14 --hold --first-window --lock-wait 3000, then a verify in the branch). The importer lock queued up to 40 minutes behind agy builders' verifies. For the maintainer's `/accept-d66` at the merge: 0x702240 (O1), 0x42CAB0 (O4, string::assign), 0x82EF70 decal -> unknown_82ecb0 (A8), 0x42C4E0 (A13) and the batch's second move, 0x4334D0 (B97).
- **Checks:** the checker after every landing that retired a stand-in (eleven runs, A18's e2e.py checked in its worktree before it landed: 25 / 25, `_play9` PASS, 25 MB peak); the last at the final head 2352914f: clienttest 102 / 102 (trace equal), handshake 54 / 54, alex3 exit 0, clientpoc deployed (55 generated stand-ins at link), e2e 25 / 25 in 306 s, every scenario gen 0 hit; the full one at b0d5a03e: clienttest 102 / 102 (trace equal), udpreplay alex3 exit 0 (26465 / 26336 / 24771 equal in order, 7 of 8) + handshake 54 / 54, clientpoc 0 unresolved and deployed to ClientPOC\release, e2e 25 / 25 in 306 s, `_play8` / `_play9` / `_play10` 3 / 3.
- **Usage:** the Claude week 53 % -> 61 % at the drain (floor 64 / cap 67: under the floor by ~3 points; builders were held to one or two from 19:15 on the measured 1.6 points an hour, and the burn fell to ~0.5 an hour after 22:00); agy (Gemini group) week 0 -> ~45 % (cap 50 %), the 19:26-00:26 window spent (100 -> ~20 %, the rest by its reset), the 00:26-05:26 window to ~40 % left at the weekly cap. Hydrogen: ~1.2 % of the 5h window per 100k stream tokens, one 5h window ~ a third of the agy week, items 0.2-2.3M tokens in 20-50 minutes. No Fable points spent.
- **Builders (tokens by the harness / the stream):** Opus: E1 168k, N1 315k, N2 340k, V1 418k, O1 110k, O2 186k, O3 162k, O4 315k, O5 189k, O6 410k, S1 353k, F1 130k, L1 166k, L2 123k, M1 89k, B95 229k, B96 302k, S2 97k, O8 274k, O9 261k, B97 309k, E2 173k, S3 93k. agy (Hydrogen high): A1 577k, A2 1.11M, A3 2.29M, A4 877k, A5 528k, A6 256k, A7 836k, A8 174k, A9 331k, A10 730k, A11 924k, A12 580k, A13 1.24M, A14 277k, A15 1.50M, A16 648k, A17 677k, A18 335k.
- **For the user:** the agy model change: D187 now names Gemini 4 Hydrogen (high) (the user, 2026-11-15). The week's queue has run out of new files: Sunday's levers (list 3 above) and the recordings 2-6 are where the points go next.
- **Kept / unlanded:** none.
- **Next ten items:** (1) Sunday's levers on list 3's inline-budget class (151: co, sclient, ui_registration, ui_chat_panel, time_string_format); (2) recordings 2-6 as `_playN` scenarios, retail first, and `_play7` rerun to its end with the bounded e2e.py; (3) the stand-ins `_play7` hits: Unknown_42EB20, ViewUnknown34Class::Unknown_5896C0; (4) ours-only starbase render stalls > 5 s in `_play7` (SBaseViewClass::Unknown_0C into WW3D::Render); (5) the 55 generated stand-ins the link still writes (72 at the night's first deploying link) (none hit by the e2e set: a recording that reaches them); (6) UIStarmapPipViewClass onto MapPipClass (S2); (7) the two wlib placements (C16) and the CameraEffectsClass single declaration once sclient.h's pad allows; (8) symbols.json's regeneration on a quiet tree (P-T1b-2: the 44 W4UnknownB03970Enum entries, C19's auxroots.py metadata); (9) the Tools items C5 / C11 / C12c / C23; (10) the retail comparison of shots per step (session 8's item 1).
- **Head:** the commit before this entry.

### 2026-11-14 (15:45 PST, day; run 2026-11-14, week plan session 8 as changed by the user): the e2e set in one client session on events (25 scenarios, 5 minutes; the six were 7.5 minutes over six clients), the test hooks out of the exe and into the d3d8 proxy, the retail client driven by the same scenarios as the expected result, a recorded session (`/play 1`) passing end to end after nine faults, the data windows inside it matching retail; +112 pairs over the run's baseline, 0 lost outright

- **Session** Fable 5.2 coordinator (the user's `/model`) from 08:45 on `run/2026-11-14` (PR #201, from master 4f1f1761); seventeen Opus builder items, Sonnet landers (eleven runs), one checker, one doc-filer, one Sonnet audit and one Explore survey. The user changed the session's plan at the start (items 2 and 3 of the week plan's session 8 kept, new files from the queue left out) and steered it through the day; their instructions are in `.work/run-2026-11-14/plan.md`. Subscription only. Meter: 47 % at the start, 53 % at 15:20 (the session's floor 55, cap 58: the floor is not reached; the importer lock, not the allowance, limited the builders: two to five at a time, a verify queueing 10 to 30 minutes behind the others).
- **Decisions (the user's):** D248 (the 'POC' concept retired: the client build plus a stand-in layer; the exe carries no test code; e2e in one session on events; the generated .dsw / .dsp with `main.dsp` faithful and the stand-in build a second exe project, queued in section 4) and D249 (harness runs do not let the client register BrowserEngine.dll: the proxy no-ops `DllRegisterServer`).
- **The harness (the coordinator's commits a252ba6b, 8ea29897, 50085012, a317d7db and the last two):** e2e.py runs every scenario in one antprox /REPLAY client (the login once; a fresh client after a failure; the run stops at a second crash in the same place or a second login failure; only a PASS keeps the session); `wait-quiet SOURCE S` and `click ... until EVENT [redo K]` replace the timed waits; shots work again (build/d3d8shot's proxy was 2026-11-04's, without the trigger: nine shot steps had timed out at 15 s each since); programs/clientpoc/poc_input.cpp and poc_multi.cpp are gone: d3d8shot.c has the tagged virtual input, the cursor guard, the `mark NAME` trigger (stub_log.cpp's exported Stub_Log_Mark: each scenario of a session lists the stand-ins it hits) and the `DllRegisterServer` no-op; an instance's copy of the exe gets its own mutex name; `e2e.py run --retail` drives a copy of the retail client through the same scenarios and `e2e.py compare` prints per scenario whether both clients sent the same packets.
- **Scenarios:** 6 at the start, 25 now, all PASS on our build (306 s) and on the retail client (279 s), one client session each; compare: 24 of 25 send the same packets (play1_windows: ours sends one CLIENT_CHAT_REQUEST of 18 bytes more after the playback's first LOGIN, and its VERB_REQUEST falls on the other side of a MASTER_JOIN: section 4). New: the chat panel's windows (chat_windows, group_windows, group_looking, help_windows, petition, option_pages, options_combo, option_control, quit_menu), hot_keys, pda_faction, the six pop-up browser items (browser_*), and two inside a recorded session: play1 (`/play 1` on the Broadcast channel, which Backspace opens: the loading screen, the recording's starbase, sector 4505's combat scene, `/stop`, the hand-off home) and play1_windows (the PDA's Skills and Faction tabs, missions, equipment, cargo and the item details of a right-click).
- **Faults found by the scenarios and fixed in the client's form (never a null guard), in the order met:** inv_render 0x68C6B0 used Create_Get where the client has Create_Peek 0x630400 (a reference dropped per slot refresh; F1); UIStarbaseGadget6B6050Class's five functions (a generated constructor left no vtable; in the stand-in layer as an interim, D137; F1); ~Unknown8CClass 0x73FB20 (the client object's watchers never told; F1); pkoption.cpp's OptionPacketClass(int, int, bool) 0x89F490 (K1, exact); gd_key_press.cpp, KeyPressGadget 0x66A700-0x66ACD0 from the client's __FILE__ (G1, all 8 exact, +32); five files calling the settings store through phantom classes (the browser never destroyed; B1); loadingview.cpp's 0x691830, the loading screen at a handoff (L1, exact, 1865 bytes); segline_create.cpp, the segmented-line holder (H1, +12); eff_warp.cpp (WarpEffectClass, provisional name) and eff_attach.cpp (AttachEffectClass, from its __FILE__; E1, +26); cpacket.cpp's clock drift converted unsigned since Unknown10BC's retype of 2026-11-08 (the client: sub, then fild dword; T1 measured it, S2 fixed it: a session stalled in the extrapolator's 100 ms loop); navigation_data.cpp (a generated constructor left no vptr: a crash at the hand-off home; R1, +6); OrbitalObject::Update 0x4F2CB0's rotation order (Jupiter's moon Io was out of view and the sun on the wrong side: found only by the retail shot; V1); kv_util.cpp's KV-triple reader 0x4BB3F0 (the ability table empty: Befriend's icon row; X2, +3); ui_item_examination.cpp's phantom views of InvDataClass, InvDataPeekClass, ClientItemPropertyBuilderClass and the property router (the item details window; X1, +7).
- **Stand-ins retired otherwise (session 8's item 3):** S1: the hand stand-ins for 0x79B9E0 and 0x689DA0 / 0x68A720, ui_avsel.cpp onto charview.h / avatar.h / env_map_manager.h, ui_manu.cpp onto gadget.h (+21; D239's P-L13-2); S2: the five remaining local GadgetClass views (ui_group, ui_avatr, ui_avatar_cust, ui_chat_panel, cpacket), clienttest's two GadgetClass stubs, and GadgetClass slot +0x60 renamed Is_Enabled (gd_key_press.cpp's FAIL_IF text, D240) in 35 files. The clientpoc link's generated stand-ins: 133 at the morning's first clean link, 113 at the checker's run (before the last five landings).
- **Landings:** sixteen branches in eleven lander runs, every link check passed; one refusal (E1: a rebase conflict in the scenario file `_wip_play1.scn`, merged by hand by its builder). Shared-holder moves left for the maintainer's `/accept-d66`: 0x692720 (loadingview holds it alone since H1), 0x432D50 (client_item_property_builder gives it up; thirteen holders left), 0x52BFF0 (client_item_property_special_effect; two left).
- **Checks:** the checker at 8ad9993f: clienttest 102 / 102 (trace equal), udpreplay alex3 exit 0 (26336 blocks) + handshake 54 / 54, e2e 23 of 23. At the final head: every landing's link check; e2e 25 of 25 on our build and on retail. Not rerun at the final head: clienttest and udpreplay as programs (their links passed in each landing; R1's landing changed expected.txt by its 21 stand-in lines).
- **Calls (D246):** in the plan log's Calls lines: S1's guard `__CHARVIEW_AVSEL_MEMBERS`; the starbase gadget's interim placement; eff_warp.cpp's provisional name; the Is_Enabled rename; P2's rule that only a PASS keeps a session; the proposals queued in section 4 (sclient.h's LoadingViewClass +0x64, Add_Button's return type, NavigationDataClass's member names, the two pip views, the Unknown688830Item views' merge, D188 for two copies of one COMDAT).
- **For the user (not this repository's to fix):** antprox's hand-off home after `/stop` leaves the avatar without a ship and with the recording's slot items and chat lines, on the retail client as on ours (the user saw it on ours; retail's shot shows the same); its REQUEST_TIME answers run about 13.6 s behind sector session 2's positional TimeStamps in recording 1 (retail absorbs it with one resync).
- **For Saturday's review:** about 0.9 points an hour (47 -> 53 % in 6.6 h); 112 pairs for 6 points, none of them from the queue's rows: every file written today was named by a fault a scenario met (7 new files, about 85 of the pairs), the rest from retired views. Fable points: the coordinator's session only, no Fable builder.
- **Builders (Opus, tokens by the harness):** S1 236k, P1 195k, P2 144k, F1 231k, K1 94k, G1 165k, B1 90k, L1 210k, H1 254k, E1 233k, T1 163k, S2 263k, R1 122k, P3 127k, V1 135k, X1 169k, X2 134k; Sonnet: landers 45-145k each (eleven), the checker 50k, the doc-filer 105k, the stand-in audit 150k; Explore (the harness survey) 114k.
- **Kept / unlanded:** none.
- **Next ten items:** (1) the retail comparison's next step: shots compared per step, and the checker's `retail` check; (2) more recordings (`/play 2` .. `/play 10`: nine untried sessions, each a list of first faults); (3) the stand-ins still hit by play1: SBaseViewClass 0x6A24C0 / 0x6A2500 / 0x6A1180, CameraEffectsClass::Unknown_6E32E0, UnknownB007A4Class 0x6BB8E0 / 0x6BBA20, UIStarmapPipViewClass::Unknown_693040, ProjDecalManagerClass::Load; (4) the target's nameplate in space missing on ours, the asserts at each sector entry (inv_data_peek.cpp l.104 'Mounts', ui_pda_equip.cpp l.363 '!future_weapons'), play1_windows' extra CLIENT_CHAT_REQUEST; (5) the starbase gadget's own file 0x6B6050-0x6B6170; (6) kv_util.cpp's writer 0x4BB0E0; (7) the generated VC6 workspace (tools/vc6/dsp.py); (8) the week plan's queue: sclient's B9-5..B9-7 and the client-names rows (co.cpp, ui_registration, mainview, ui_manu, attrib_dir), untouched today; (9) the phantom-class sweep: grep casts of singleton accessors to file-local classes (three found today, each a window that did nothing); (10) poc_window.cpp's CRASH line and read-only registry out of the exe.
- **Head:** the commit before this entry.

### 2026-11-14 (05:25 PST, night; run 2026-11-13b, week plan session 7): thirty new files from the queue (the 3-D primitives line2d / linebox / bar2d / bar3d / gauge3d, influence, ui_commands, ui_treem, ui_test, ui_sinfo, gd_uisld as the shared scroll-bar header, musiclist as its own object, referral, the html image / gifload pair, a spline light, a client-side robot, a wlib object, the starmap / galaxy-map gadgets and more), the chat panel's two missing functions, the POC link at 0 unresolved and the e2e starmap scenario passing; +1529 pairs over the run's baseline, 0 lost outright

- **Session** Opus 5.5 coordinator from 19:40 on `run/2026-11-13b` (PR #200, from master 4634e0de); thirty Opus builder items (O1-O30, three at a time, two or one near the end), Sonnet landers, checkers, a queue audit and two doc-filer runs. Subscription only, no Fable builder. Meter: 38 % at the start, 46 % at the handoff (floor 47, cap 50: the floor missed by about one point; the run handed off at 05:25 with nothing left that could land before 06:30); the window was held at three builders from the first measured hour (1.0-1.2 points an hour), closed at 00:56 when the projection with three reached 50.6 %, and reopened at 01:51 for six bounded items when the reading allowed.
- **New files (30, about 436 functions exact and 30 NOT EXACT, all with attempts rows or parked under D89):** line2d.cpp + linebox.cpp (O2, 26 of 31, +209) with unknown_6e1ab0.cpp, Line2DClass's base (O9, 7 of 7, +109); bar2d.cpp + bar3d.cpp (O6, 32 of 34, +222); gauge3d.cpp (O7, 15 of 16, +111); time_string_format.cpp with duration.h as a unit template (O4, 11 of 18, +16; As_Int -> Get from the client's FAIL_IF); influence.cpp (O5, NebulaClass, 36 of 38, +38); debug_view_statistic.cpp (O8, 13 of 13); ui_commands.cpp (O10, 24 of 24, +56); ui_treem.cpp (O11, 18 of 20, +71); unknown_4dfbf0.cpp + unknown_4e0700.cpp after attrib_dir_collective (O13, 19 of 19, +34); musiclist.cpp, its own object, not musicmanager's (O14, 32 of 33, +33: P-L18-1's tools item dropped); unknown_586240.cpp + unknown_58b680.cpp (O15, 22 of 23, +76); gd_uisld.cpp, UISliderGadget, and the five window files switched to its header (O16, 14 of 16, +38); html image.cpp + gifload.cpp (O17, +27); ui_sinfo.cpp (O18, 17 of 17); ui_test.cpp (O20, 22 of 22, +53); unknown_761c80.cpp, the starbase light scene (O21, 23 of 24, +37); unknown_723210.cpp, a client-side robot (O22, 16 of 16, +53); game_action_validity.cpp (O24, 13 of 14, +24); referral.cpp (O25, 11 of 11: 0x49F300 real, clientpoc links with 0 unresolved for the first time); unknown_480b10.cpp + spline.inl (O26, all exact, +99); unknown_5dd960.cpp (O28, 9 of 10, +32); wlib unknown_8b45b0.cpp (O29, no EA copy; 11 of 12, +3 wlib); gd_starmap.cpp + gd_galaxy_map.cpp (O30, 13 of 13, +53: the POC's two gadget stand-ins retired, e2e starmap PASS, its XFAIL dropped).
- **Finishing:** fontsys.cpp's six setters (O1, +6); ui_option_control_keys 0x5CB000 / 0x5CC030 (O3, +2; the row was stale); Rect3DClass's constructor by Set_Force_Visible(true) (O12, +2, 0x6D80A0 accepted under D240); ui_trade.cpp's unwritten functions and ui_talkt's stand-in onto ui_trade.h (O23, +56); spline.cpp's ten functions (O27, all exact, +13); ui_chat_panel 0x5689D0 / 0x569A00 written NOT EXACT (O19: the five combos real, the options combo's fifteen windows; POC and cpacket stand-ins retired) and 0x568700 exact (O19c).
- **The pda_pages regression (health item, fixed in the run):** after O19 landed, e2e pda_pages crashed in 0x569A00 (the channel table: the client's 0xB7C530 has 17 entries filled by 0x568700) and then lost the U key to the new real combos: the client's gadget id counter 0xB8C9E0 starts at 0x8000, ours at 0, so row gadget ids equalled key codes. Both fixed in the client code (34bb5574); e2e back to 5 PASS + starmap XFAIL.
- **Landings:** twelve lander batches; three refusals, each resolved: O19's clienttest local stub of UIGroupFindClass::Unknown_59A400 (LNK2005 at the link check only), O25's pad-only record (rebase + sendpad --watch-from the target: HEAD gave a wrong pad), one VM sync flake. Send pad 16 -> 17 -> 48 -> 21 -> 0 over the night; the three pad addresses end held by sclient. One D66 move left for /accept-d66: 0x4E7690 event -> debug_view_statistic (its own $E thunk); holder notes 0x702240 (regained) and 0x6B71E0 (rect3d no longer, starmap_data / unknown_6e1ab0 hold it).
- **Checks:** the checker after each landing that retired a stand-in or renamed across files (seven runs); all equal to the baseline except the pda_pages failure above. Final at 0ab10bb0: clienttest 102 / 102 (trace equal, 2472 lines), udpreplay alex3 exit 0 + handshake 54 / 54, e2e 6 PASS (starmap included), clientpoc 0 unresolved.
- **Queue:** a Sonnet audit found 80 of the 320 open rows stale (0 functions left: marked exact); open rows with work left: 110 client names, 23 vtable, 107 hints (.work/coord/open_rows.tsv, open_rows.py). Rows taken tonight are marked in state.tsv (drafted / exact / merged); objects were often larger than their rows (claims extended for O6, O9, O13, O17, O21, O22).
- **Calls (D246):** in `.work/run-2026-11-13b/plan.md` under the Log's "Calls" lines: placements by guards / PermStringInit statics / object order, interim names (D137) where no string names a file, names from asserts and ini keys, the As_Int -> Get and Get_Bone_Index renames, duration.h's template, spline.h's retype, Cord_SHA's bool, the D240 entry 0x6D80A0, the clienttest step removal for 0x59A400. Proposals became section 4 items through the doc-filer (4b16a7eb, d7d38dc6).
- **For Saturday's review (points per hour; pairs per point by kind, points split by builder runs):** session 4: 0.75 an hour, 280 a point (tools 646 for about 1; new files and finishing 207 for 2); session 5: 1.0 an hour, new files 80, finishing 20; session 6: 1.4 an hour, new files about 104, finishing about 20; session 7 (tonight): about 0.85 an hour (38 -> 46 % in 10.8 h), about 170 pairs a point overall, new files about 1446 pairs for about 7.5 points (about 190 a point), finishing about 83 for about 1.5 (about 55 a point), no tools work. New files held up: the client-names rows are not running out yet (110 with work at the 00:00 audit), but most new-file rows left are "hints" or "extends" rows. Fable points spent of the 6: 0.9 (session 5's layout builder), none tonight.
- **Builders (Opus, tokens by the harness):** O1 202k, O2 280k, O3 164k, O4 270k, O5 311k, O6 337k, O7 169k, O8 144k, O9 158k, O10 204k, O11 281k, O12 145k, O13 221k, O14 211k, O15 343k, O16 230k (with its follow-up), O17 349k, O18 140k, O19 421k (with its two fixes), O20 171k, O21 220k, O22 220k, O23 332k, O24 185k, O25 129k, O26 164k, O27 128k, O28 121k, O29 223k, O30 158k; Sonnet: about fifteen lander runs of 50-90k, nine checker runs of 50-60k, the queue audit 51k, the doc-filer 143k + 81k.
- **Kept / unlanded:** none. Stale worktrees of earlier runs (wt/O1, wt/O3, wt/O5 ... holding the names) left for `run_branch.py cleanup` after the merge.
- **Next ten items:** (1) sclient's B9-5..B9-7 (layout_b9.md), one builder at a time; (2) the client-names rows with most work left: co.cpp (31 not exact), ui_registration (23), mainview (21), ui_manu (16), attrib_dir (14), ui_chat_panel's rest (13), ui_scan (12); (3) cpacket's Unknown6D47C0Class -> FontSys; (4) an e2e scenario that picks an options-combo item, so 0x569A00's windows run; (5) the shared RObj2Texture (Vector2i) and UIAvatrPullClass headers; (6) sclient.cpp onto unknown_723210.h and MainViewClass::Unknown_513600's retype, with a pad check; (7) the Tools items: auxroots.py generate no longer reproduces aux_roots.h / its stubs, ledger.py describe for non-app libraries, names.py over libs/wwonline; (8) app/shared/unknown_8b4560.cpp into wlib's unknown_8b45b0.cpp object; (9) client_item_property_builder.h's InvDataClass onto inv_data.h; (10) the 23 vtable rows of the queue.
- **Head:** 39ec77d8 (before this entry).

### 2026-11-13 (12:55 PST, day; run 2026-11-13, week plan session 6): sclient's B9-1..B9-4 on layout b-9, thirty-two new files from the queue's "client names" rows, the cl command-line limit found and fixed; +864 pairs over the run's baseline, 0 lost outright

- **Session** Opus 5.5 coordinator from 07:00 on `run/2026-11-13` (PR #199, from master 2f84cb07); seventeen Opus builders (O1-O17, never more than four at once), Sonnet landers, checkers and the doc-filer. Subscription only, no Fable builder. Meter: 30 % at the start, 38 % at the drain (floor 38, cap 41); the window was closed at 12:28 at 38 % when the projection with one builder reached 42 %, and the run handed off early instead of running to 17:30.
- **sclient on layout b-9 (one builder at a time):** B9-1 (O1, +14: the packet side the POC runs through, 0x743290 / 0x74B680 / 0x74BA30 / 0x74C530 / 0x7517E0 / 0x751850 / 0x755600 / 0x756820, ui_guild 0x81C630; 0x74BFB0 inline-budget), B9-2 (O9, +7: the emote / '/sethud' commands and unknown_764fd0's three chat colours; 0x747FA0 shape), B9-3 (O13, +11: 0x74C8D0, 0x755BD0 and 0x702240 back as an sclient holder; '/tell', '/reply', the channels NOT EXACT), B9-4 (O16, +3: '/latency', '/group', 0x747990; 0x745FF0 / 0x747AF0 shape; 0x743290 kept out of line in 0x74ABC0 by rebuilding the client's intermediate helpers, no pragma). B9-5..B9-7 are next (§4 item 1).
- **New files (the day's yield):** ui_petition_avatar_pip / ui_avatar_dialog (O2, +81), seven app/common tables guild_defs / guild_strings / interrupt_defs / skill_level_availability / starbase_defs / chat_defs / itemtype (O3, +35, all exact), debris / fp_tt (O4), callback_manager (O5, +35, exact) and timer_manager on it (O11, +11, exact), ui_petition / ui_petition_player (O6, +76, exact), ui_groupfind / ui_groupopt (O7, +105), ui_ptmis / ui_ptnew / ui_ptppl (O8, +103, exact), chat_filter + chat_filter_util (O10, +66: the row was two objects), manufacturing_category_ui_util / ui_manu_util (O12, +15; two hand stand-ins retired), pt_data / ui_pterm / unknown_5de6e0 (O14, +58, exact), ui_hot_keys / ui_cpit_inv / ui_interrupt (O15; POC stand-ins retired), safe_ptr / ui_string_list (O17, +45, exact). Landings (lander batches): +130, +154, +184, +116, +124, +11, +15, +88, +45, +3.
- **The cl command-line limit (O15):** from about 11:00 every app verify of a tree with 664 sources compiled nothing: the cl line reached 32786 characters, over CreateProcess's 32767, cl failed with "The system cannot execute the specified program", and verify reported "0 client functions" with 0 errors; bring-over then reported ~15,660 addresses "lost outright" (the O12+O13 batch, O17's first landing) and a rebase committed an emptied record. tools/vc6/vc6.py now passes a cl line over 8000 characters as a response file (149ec6c2; the coordinator's call under D246); every check since compiled. The skill and workflow.md say a 0-client-functions verify is a tool failure, never a loss.
- **Pad records (O1, O15, O16):** a branch whose committed ledger record loses a send-pad address outright is refused at bring-over's record check; a pad commit alone did not fix O1. The fix each time: rebase (or re-verify) on the run head, sendpad --watch-from HEAD, commit the pad and the re-verified shards. Pad 53 -> 21 -> 53 -> 35 -> 16 over the day; at the end 0x758210 / 0x702240 / 0x74D990 are all held by sclient (0x702240's holder was lost at the O6-O9 landing and regained by B9-3: no /accept-d66 left for it).
- **Checks:** the checker after every landing that retired a stand-in and once more at the end (six runs, the last at 96f5bf5b, all equal): clienttest 102 / 102 (O2 removed the INCAPACITANCE_DETAILS check: a fake-object test of four members that now link from app.lib; the coordinator's call), udpreplay alex3 exit 0 (26336 blocks vs capture 26465) + handshake 54 / 54, e2e 5 PASS + starmap XFAIL, clientpoc 1 unresolved (baseline). The clientpoc link baseline lost three resolved symbols (e23a76ba).
- **Calls (D246):** in `.work/run-2026-11-13/plan.md` under Calls: the vc6.py response file; the clienttest check removal; placements by guard bytes and object order (chat_filter's two objects, unknown_5de6e0 as its own object, the whole UIManuUnknownC0Class into ui_manu_util, callback_manager 0x49B920-0x49D2CF, skill_level_availability / starbase_defs bounds); names from FAIL_IF / tooltip / ini evidence; sclient.h's starbase flag typed bool. Proposals turned into section 4 items by the doc-filer (f537ea7d).
- **Points and yield against Thursday night's:** 38 - 30 points in the hours from 07:00 to 12:55; Thursday night was 1.0 points an hour and 80 pairs a point on new files, 20 on finishing drafted rows. Today: new files about 830 pairs, sclient's B9 items 35 (the finishing kind), one tool fix: about 108 pairs a point overall (8 points, 864 pairs), 1.4 points an hour; new files alone about 104 a point against Thursday night's 80, B9 items about 20 a point as finishing was. Builders (Opus, tokens by the harness): O1 349k, O2 387k, O3 293k, O4 393k, O5 265k, O6 234k, O7 419k, O8 303k, O9 230k, O10 322k, O11 122k, O12 272k, O13 354k, O14 258k, O15 439k, O16 280k, O17 262k; Sonnet: about fifteen lander / checker runs of 50-80k and the doc-filer 128k. Fable points spent: 0.
- **Kept / unlanded:** none. Stale local branches wt/hc, wt/chk1, wt/chk1113 removed at cleanup.
- **Next ten items:** (1) sclient's B9-5..B9-7 (layout_b9.md), one builder at a time; (2) the queue's open "client names" rows (183 left; most callers first: dynamic_window_multi_line_text, avatar_pip, camctrl_dock, split_string, ui_slot_data, ...); (3) ui_chat_panel 0x569A00 (makes UIPetitionClass and UIGroupOptClass, both now real); (4) the Tools items: auxroots.py ENUM_EXTERN, symbols_named rows for 0x73FEF0 / 0x740050, verify not pairing 0x5B7430, bring-over failing loudly on 0 client functions; (5) the const char * retype of ChatPanelInterface::Unknown_5638E0 / ChatWindowInterface::Unknown_B8 with a pad check; (6) sclient.cpp's local UIHotKeysClass -> include; (7) a shared scroll-bar gadget header; (8) the POC's chat colours checked against retail now that 0x765540 / 0x765BE0 / 0x765E40 are exact; (9) cpacket's UIChatPanelUnknownF890Class -> UIGroupOptClass; (10) fp_tt's 0x449CC0 / 0x44A980.
- **Head:** 96f5bf5b.

### 2026-11-13 (03:30 PST, night; run 2026-11-12b, week plan session 5): layout b-9 for sclient (the week's first Fable builder), the Opus queue's list 1 and 2 on land, shiputils, the audio family, ui_starbase, mv3dsnd, starmap_pip, avatar and galaxy_map_render, and twenty new files from the queue; +535 pairs over the run's baseline, 0 lost outright

- **Session** Opus 5.5 coordinator from 17:45 on `run/2026-11-12b` (PR #197, from master 2a7e3f64); one Fable builder (F1), nineteen Opus builders (O1-O19, never more than four at once), Sonnet landers, checkers, a pad helper (P1), the queue helper and the doc-filer. Subscription only. Meter: 20 % at the start, 30 % at the drain (floor 30, cap 33); the cap set the allowance all night (two to three builders at a time), memory never did.
- **Layout b-9 (F1, Fable, 248k tokens by the harness):** `.work/week-2026-11-10/layout_b9.md`: sclient.cpp's 79 open functions in 38 runs (3 already exact by D99, 25 drafted NOT EXACT, 21 template / inline instances, 30 writable now) and eight ordered Opus items B9-1..B9-7 for session 6 (POC-named first: 0x74BFB0, 0x755600, the chat commands). Header commits: SClient's four dead members and ui_guild.h's 0x81C380 / 0x81C630; Unknown764FD0Class's three chat-colour members (+3 nav_list_builder; ui_option_quit 0x5CE830 lost: D246 entry); aux_roots.h's UnknownB03970Enum named FormationState from the client's string 0xBA9734 (D240: eleven entries, none regained by the pads). The landing needed a pad committed in the branch (P1: send pad 4 in window 2..6; the batch retune then chose 1, later landings 22). Meter 20 -> 24 % over its run with three Opus builders and the coordinator alongside: about 0.9 of the week's 6 Fable points.
- **Finishing the drafted rows (list 1 / 2):** land.cpp +39 (O1: RefCountPtr members typed from ~LandClass's funclets; list 2 parked), shiputils +3 (O3: 0x80F470, 0x80FF20; 0x812390 rebuilt from 12 FAIL_IFs, 0.68), the audio family +4 (O2), ui_starbase +15 / +3 / +5 (O4, O7, O13: the symbol chat menu twin of the reply list), mv3dsnd / starmap_pip +7 (O5), avatar +1 (O6: the row was stuck work, nothing left but D89 residues), galaxy_map_render +7 (O9). Lists 2's functions got one round each and are parked with attempts rows; list 3 untouched (session 10).
- **New files (the night's yield):** unknown_431e30.cpp (the music player, +37, O2), selector.cpp (+19, O8), manufacturing_defs.cpp (+31, O10; aux_roots.h line-neutral under a money.h guard), recustomization_cost.cpp (+19, O11; queue row 249 is its constructors), unknown_56e170.cpp (the chat reply list, +45) and ui_symbolchat.cpp (+36) (O12), damtype.cpp (+27, O13), emote_data.cpp (+24; row 185 is its constructor run) and eff_line.cpp (+19) (O14), eff_pass.cpp (+20) and ui_vault.cpp (+46) (O15), the check box in unknown_7e7e00.cpp (+29) with color_common.cpp and a new distance_calc.cpp (+7) (O16), the steering file unknown_445740.cpp (+46, O17), ship_stats_display / shortcut_range_gauge / ship_equip_pip (+27, O18; 0x6A4550 a D66 (vi) holder change), sector_types / distance_calc_client / unknown_490900 (+17, O19, landed).
- **Checks:** a harness or smoke check after every landing that rebuilt app code; two health items, both fixed before the next landing: clienttest's expected.txt still held the retired recustomization-cost stand-in lines (26c80911), and an e2e failure at `_login:11` that was a check run without `--lib binkmovie` (not a regression). The last: at 8a9f2918: clienttest 103 / 0, udpreplay alex3 26106 + handshake 54 / 54, e2e 5 PASS + starmap XFAIL.
- **Calls (D246):** listed in `.work/run-2026-11-12b/plan.md` under Calls: the placements by guard bytes and object order (0x7E7E00 is emote_data's, color_common ends at its guard, sector_types' end, the steering object's end, the selector start at 0x49FA80), the names from FAIL_IF text / effect.ini / strings, the D240 and D246 entries above, the rejected crediting of the short 0x7C1C30 (D188), and these new section 4 items: co.h's PositionalStateClass rename (FAIL_IF 0xBA147C / 0xBA1404; pad-sensitive), 0x831950's D66 move into color_common.cpp, a shared header for UnknownB007A4Class with a RefCountPtr pass, skill_level_availability.cpp (0x84A470 / 0x84A4C0), musiclist.cpp as its own object (P-L18-1 revisited), the starbase retypes (fog floats, a Matrix3D, a RefCountPtr).
- **Traps filed** by the doc-filer (4123ee86): the bool / setne forms, destructors that store no own vtable, later-defined functions inlined by /Ob2, ctype guards inside queue ranges, C linkage for an int read as al, and three landing traps in the pacing skill (expected.txt lines and programs/clientpoc sections of retired stand-ins; binkmovie before every e2e run).
- **Points and yield (the week's reference figures):** 30 - 20 = about 10 points in 9.75 hours (17:45-03:30), 1.0 an hour. Pairs per point by kind, points split by builder tokens: new files about 449 pairs for about 5.5 points (80 a point); finishing drafted rows about 84 for about 4 (20 a point); the Fable layout about 5 pairs for 0.9 (its value is layout_b9.md). Builders (model, tokens by the harness): F1 Fable 248k; Opus O1 240k, O2 348k, O3 275k, O4 616k, O5 152k, O6 200k, O7 153k, O8 149k, O9 293k, O10 224k, O11 202k, O12 251k, O13 164k, O14 314k, O15 292k, O16 192k, O17 303k, O18 407k, O19 206k; Sonnet P1 90k and about 25 lander / checker runs of about 50k each.
- **Interruptions:** O17 and O19 stopped on an API 403 (`authentication_failed`, "Please run /login") between 01:50 and 02:30; both resumed and finished, nothing lost.
- **Kept / unlanded:** none. **The window** was closed at 01:56 with O19 as the last launch, earlier than the clock needed (the allowance still showed one builder at 03:06); the run handed off at 03:30 instead of using the hours to 06:30: the next sessions should close the window by the projection, not by an estimate of landing time.
- **Next ten items:** (1) sclient's B9-1..B9-7 from layout_b9.md, one builder at a time (session 6); (2) the queue's remaining new-file rows from the top (unknown_66c8f0.cpp, enbdazzle.cpp, manufacturing_category_ui_util.cpp, navigation_data.cpp, guild_strings.cpp, ...); (3) co.h's PositionalStateClass rename with a pad check and the smoke set; (4) 0x831950 into color_common.cpp (D66) and item_template.cpp's name; (5) UnknownB007A4Class's shared header with unknown_6bb7e0.cpp's 0x6BB8E0 / 0x6BBA20; (6) skill_level_availability.cpp; (7) regenerate symbols.json on a quiet tree (P-T1b-2) with FormationState's rows; (8) appfile.py show for unattributed new files (a --range option) and e2e.py refusing a client linked without binkmovie; (9) ui_manu.cpp onto gadget.h / the check box header (P-L13-2); (10) list 3 by class for session 10's levers.

### 2026-11-12 (17:45 PST, afternoon; run 2026-11-12, week plan session 4): the decks cleared: the kept branches landed (R1, L18, L21), D242's crediting rules (+646), the D243 / D244 renames, the Opus queue written, section 3's twenty old items settled; +853 pairs over the run's baseline, 0 lost outright

- **Session** Opus 5.5 coordinator from 13:14 on `run/2026-11-12` (PR #196, from master 5e8a0af9); Opus builders R1, L18, L21,
  T1, G1, C2, RN, C3, C4, C5, S1 and one Sonnet builder (Q1), never more than three at once; Sonnet lander, checker and
  doc-filer. Subscription only, no Fable. Meter: 17 % at the start, 20 % at the drain (floor 21, cap 23).
- **Kept branches of run 2026-11-11b:** wt/R1 (D239's renames) landed after a rebase and a pad commit (the first landing on
  an unmoved head must carry its pad); ui_radio_main 0x5E9410 came back with it, so D241's entry was deleted. wt/L18 (the
  audio family, +72) landed: the lone-file sweep and the verify disagreed because bring-over passed `--watch-from` only with a
  rebase record, and the branch's own verify commits had already recorded the pad loss (P-L18-3 / P-L18-4, tools fixed by
  T1). wt/L21 (control keys, +4: Add_Keys / Remove_Keys exact with `modifiers` as an int, the client's whole-word load)
  landed; its sgistl `hashtable(n)` edit was dropped (+52 / -128 outright) and S1 then showed why no header form fits (one
  `hash_map()` source gives two inline layers in the client: P-L21-1 parked, attempts row 0x71DCE0). wt/P3 and wt/P4
  removed (their attempts rows and stashes kept); the leftover packets W6, W8-W14 marked parked.
- **D242 (T1):** objmatch's `xcu_position` (P-C1-2, CRT initialiser table, +560) and `object_order` (P-C1-1, own functions
  only, +90) rounds: +646 together across nine libraries, 0 lost; tests test_objmatch_d242.py. The full verify found
  wwdebug 0x9EBF20 stale-lost since master's FastAllocator.h getters (an app-only verify); G1 regained it with a friend
  declaration (D247).
- **Renames (RN, D243 / D244):** `As_Space_Client` (233 uses, 53 files), `fontDatabase`, `RSLRegistryClass`,
  `AmbientSoundManagerClass` / `BridgeSoundManagerClass`, ClientItemPropertySpecialClass's slot +0x0C `Get_Tooltip` (the
  other slots stay neutral); linkgate.py builds udpreplay as its third program; the checker's definition runs e2e. Landed 0 / 0 after two rebases (symbols_named.json merged by hand; C4's new `Unknown_18` use renamed).
- **The Opus queue (Q1):** `.work/week-2026-11-10/opus-queue.tsv` / `.md` from the 40 drafted rows (script opus_queue.py),
  rerun after L18 landed: 236 functions, list 1 (not attempted) 116, list 2 (shape, literal, layout, source) 32, list 3
  (register, order, frame, inline-budget) 88. co_data's 56 list-1 functions all hang on Get 0x79E300 (C2: the wrappers are
  byte-identical to other files' and told apart only by their call target; P-L7-2 failed, Get parked).
- **New code from the queue:** ui_starbase +10 (C3; AmbientAvatar / NameTag / MAX_FACILITY from FAIL_IFs; a hand stand-in for
  the Matrix3D-returning 0x63E930), acticon +12, nav_list_line_draw +81 (NavLineClass; the nav functions are that file's by
  their asserts), mv3dsnd +1 (a provisional inline_depth(0) device) (C4), item_state.cpp (C5; by its FAIL_IF path; six
  funclet-only destructors named) (+8).
- **Section 3:** the twenty old builder proposals settled by the coordinator (D246): eighteen accepted, kept or queued in
  §4, P-P2-1's library-wide /Gf trial rejected (the client pools its strings), P-S1-3 deferred; P-EA1-1 stays the user's.
- **Calls (D246):** P-L18-3, P-L18-4, P-T1b-2 (regenerate symbols.json: 0xA049C0 is an initialiser, not
  DefinitionMgrClass::Name), P-C4-1 (D80's range end, measure first), P-RN-b and C5's aux_roots.h include accepted; P-L21-1
  parked; co_data's list 1 parked behind Get; L18's 0x436BD0 is BridgeSoundManagerClass::Update (assert); C5's item_state.cpp
  placement; C3's and C4's names (provisional NAME tags); the D242 rule details as T1 measured them. Rule row D247.
- **Checks:** a first smoke check at f9f93de4 failed on another builder's objects (a reused worktree name; not reproduced on
  a fresh worktree with its own lease); clienttest 103 / 0, udpreplay handshake 54 / 54 and e2e 5 PASS + starmap XFAIL at
  f9f93de4, ece9a374 (expected.txt lost L18's retired `gen BridgeSoundManager` line) and 61a20b8a. Again at 2dad1c03 after the renames; the last at b50d4b8a before the handoff: clienttest 103 / 0, handshake 54 / 54, e2e 5 PASS + starmap XFAIL.
- **Pairs:** R1 0, L18 +72, G1 + T1 + L21 +652 (pad 51 -> 61), C4 +94, C3 +10, RN 0, C5 +8: +853 over the baseline 5e8a0af9 (heartbeat); 0 lost outright; D66 (i) shared
  holders 0x48A060 / 0x48A120 (mv3dsnd) need `/accept-d66` at the merge.
- **Builders (model, approximate tokens):** R1 95k, L18 170k, L21 260k, T1 330k, G1 60k, C2 120k, RN 200k (+74k Sonnet
  helper), C3 400k, C4 350k, C5 150k, S1 75k (Opus); Q1 90k (Sonnet). Points of the week: 3 of the week in about 4 hours (17 -> 20 %, 0.75 an hour), about 280 pairs per point (most of it T1's crediting rules: tools 646 for about 1 point; new files and finishing 207). The floor was missed by one point: three builders at a time was the binding limit, not the meter.
- **Kept / unlanded:** none: every branch landed (R1, L18, L21, G1, T1, RN, C3, C4, C5); C2, S1 and Q1 left attempts rows / the queue only.
- **Next ten items** (session 5 and on): (1) layout b-9 for sclient (the week's Fable builder); (2) the Opus queue's list 1
  less co_data (60 functions: shiputils after 0x812390, the starmap_pip trio after 0x7C2850, ui_starbase's Unknown_58..74,
  0x6390A0, 0x639630, 0x63AC60, 0x63B630, 0x63E930, 0x63F0D0, 0x63F490); (3) the queue's next open rows from the top of
  queue.md; (4) regenerate symbols.json on a quiet tree (P-T1b-2); (5) P-C4-1 measured; (6) aux_roots.h onto
  common/item_state.h with a pad check; (7) list 2's shape / layout functions (32); (8) D239's leftovers P-L13-2 (ui_manu onto
  gadget.h) and P-L12-4; (9) the funclet-destructor sweep (skill_requirement first); (10) list 3 by class for session 10's
  levers.

### 2026-11-12 (13:15 PST, day): the week's plan revised after the Fable cap (D245); D241-D244 decided; who decides (D246); no code change

- **Session** Fable 5.2, the review only, on `run/2026-11-11` (PR #193 is merged); no builder. The meter read 17 % at 12:30
  (the reset was applied at 08:15): 82 points to Tuesday 11:30.
- **The plan** (docs/archive/week-plan-2026-11-10.md, §1 "The review" has the figures): phase A's pairs per point (Opus about 150 on
  known-pattern files, the Fable sessions 33-39, stuck single functions on Fable about 8); the cap came early because the
  floors were on the whole meter and did not stop a run. Sessions 4-14: Opus coordinator, a floor and a cap each, 6 Fable
  points for named builder items, session 4 a short Opus session (kept branches, the approved renames, the Opus queue),
  the libraries session replaced by one tools builder.
- **Decided:** D241 (P-R1-1), D242 (P-C1-1 for own functions only, P-C1-2), D243 (five renames), D244 (P-H1-1, P-T1-1),
  D245 (the plan). Their proposals moved from section 3 to section 4 item 1.
- **Who decides (D246; a second session the same afternoon, Fable 5.2, on `docs/week-replan-2026-11-12`, 3e4eca44):** the
  user asked why so many proposals reached them since the doc-filer (D226). Found: the 2026-11-01 grant (evidence-backed
  changes are the coordinator's call) was in no decision row and no brief, only in the coordinator's memory notes, which
  builders and subagents never read; CLAUDE.md, builders.md and the pacing skill said "the user's", and the doc-filer filed
  every proposal in section 3 verbatim (5 open items on 2026-11-10, 31 after two sessions, 21 now; 4 of the table's 250
  rows coordinator-decided). D246: the coordinator decides what client.exe's evidence, the verify or a measurement
  settles, tool design included; a loss with no client evidence lands inside a valve (the landing gains more than it
  loses, at most 5 such addresses per landing and 40 open, one regain round, an accepted-corrections entry with
  `"decision": "D246"`; the tools read that field as a free label); builders decide inside their item; a function not
  exact after two builder rounds is parked; the user keeps outside inputs, safety, `master`, the hard rules and what the
  valve stops. Changed with it: CLAUDE.md, builders.md, the doc-filer and lander briefs, the pacing and handoff skills;
  D66, D119, D137 and D240 marked amended; docs_check 0 problems.
- **Left for session 4's coordinator:** settle section 3's twenty items filed under the old rule (all but P-EA1-1) at
  its start, each as a call or a section 4 item.
- **Not checked:** whether `/accept-d66` was run for the 103 moved pairs of PR #193.
- **Next step:** session 4's prompt in the week plan, on Opus.

### 2026-11-12 (09:30 PST, morning; night run 2026-11-11b, week plan session 3): D236-D240 carried out, the three kept branches landed, five layouts and thirty-odd files drafted on them, the library region classified; +969 pairs over the run's baseline, 0 lost outright; the run was cut off at 03:05 by the usage credits and drained at 08:15

- **Session** Fable 5.2 coordinator, branch `run/2026-11-11` (a new branch of that name) from master b112bac0, PR #193, head 1112bf00
  before the handoff commits; plan log `.work/run-2026-11-11b/plan.md`. Builders: 9 Fable (C1 read-only, L15-L20 layouts and first
  drafts, P1 / P2 the parked leftovers), 21 Opus (tools, rebases, routine files, health items), Sonnet for the landers, the
  checker, the doc-filer and two small items (RR, X1). **Cut off:** at about 03:05 PST the account's usage credits for the model
  ran out (HTTP 429) for the coordinator and three Fable builders (L21, P3, P4) while the weekly meter read 64 %; nothing ran
  until the user restored credits at 08:15, so the 06:30 drain and the 07:00 handoff were missed. The drain (one landing of
  eight finished branches, the checks, the filing) ran from 08:15 with no new builder.
- **Item 1 (section 4 item 1).** D238: the importer lock is first-come (tools/vc6/lockq.py, `importer.py lock-status`), and a
  landing's pad retune holds the lock for its sweep and stops at the first window (`sendpad.py --hold --first-window`, T4: a
  retune went from over an hour to 1-7 minutes). D237: `tools/harness/e2e.py` with six event-driven scenarios (world entry,
  starmap, options, PDA pages, cargo, chat), injected input tagged, back-buffer shots on events; a click skips the start-up
  movie since binkmovie is E&B's (the 77 s were eb_sizzle.bik under a Play stand-in with no Stop). D236's first case:
  `Get_Size()` on DeltaCompoundClass (the client's FAIL_IF texts 0xB784AC, 0xB95290); it landed with four D240 losses, and all
  four were regained the same night (client_lego_root 0x732030 / 0x732790: a `__LINE__` shift from the removed `#define`;
  aux_roots 0x702240 / 0x7045F0: SYMBOL_PAD 58 -> 53) and their entries deleted. D239: carried out on wt/R1 except P-L12-4 and
  ui_manu.cpp's move onto gadget.h; NOT landed (below). D240's match audit: `tools/re/matchaudit.py`,
  `docs/data/match-audit.md`: of 32,315 exact pairs, 8 pad-held (partial sweeps), 6,602 in files carrying a device
  (unconfirmed; in the five files rebuilt without it 7 of 406 fell), 43 unstable; class 3 not built. The kept branches wt/E1,
  wt/L13, wt/L10 all landed (E1's loss was a rename L14's file had not followed; L13 needed its POC stand-ins on
  ChatPanelUIBase). P2's stand-ins: the four option windows are real files; the starmap's gadget input is left.
- **Item 2, files, exact / NOT EXACT** (own functions; every NOT EXACT has an attempts.py row; section 4 lists them):

  | File | Builder | Exact | NOT EXACT (explain.py's class) / open |
  |---|---|---|---|
  | unknown_4fac20.cpp, unknown_4fb810.cpp (new; a-L6: one object was two), 0x4A1590 | L15 | 8 of 8, 8 of 8, Bounded_Strcpy | none |
  | money.cpp | L15 | Amount_As_Text 0x4F00C0, 0x4F0320 | none |
  | mv3dview.cpp (new; b-8: mv3dview.h, observer.h's ObserverClass) | L16 | 33 of 33 | none |
  | bridge_int.cpp (new; a-L9: class BridgeInterface by RTTI) | L17, U3 | 16 of 19 + 11 instances | Do_Frame 0x53BD40 (order), Update_Avatar 0x53CB40, Play_Animation 0x53CD60 (shape) |
  | faction_and_reputation.cpp (new, 0x835860-0x835DC0) | L19 | 20 of 20 by appfile (6 counted by verify: D99) | none |
  | land.cpp split into land.cpp, unknown_46c730.cpp, unknown_474530.cpp | L20 | 0x47C580, 0x47D170, 0x47D640, 0x47E620, two deque instances | 0x46AA40 (register), 0x478B50 (frame), 0x47C6A0 (order), 0x479D00 (frame + inline-budget), 0x4691D0; ten not attempted |
  | starmap_pip.cpp | S1 | 9 + 4 statics | 0x7C0440 (shape), 0x7C2850 (inline-budget) |
  | nav_list_line_draw.cpp (new; NavListLineDrawClass), nav_list_builder.cpp | S1 | ctor, dtor, 0x7B9CD0; four instances | 0x7B99C0, 0x7B9DC0 open |
  | shiputils.cpp (now in the client's line order) | G2 | 11 | 0x80F470 (shape), 0x80EAF0 (inline-budget), 0x80FF20 (layout); 0x812390 open |
  | fonttexture.cpp | F2 | 4 of 4 | none |
  | fontdatabase.cpp | F2 | 8 paired by symbols_named rows (funclet-only destructors) | 7 parked as before |
  | item_effect_description.cpp, effect_description.cpp, item_effect.cpp, special_effect.cpp (wt/E1) | E1, U2 | 10 of 10; 28 of 29; converters; 13 of 13 | Fill_Values 0x8335D0 (register); 0x8348B0 with it |
  | ui_combobox.cpp (wt/L10) | L10 | 25 | seven, as in the day run's entry |
  | ui_option_main / _quit / _slider.cpp (new), ui_popup_browser | CP1 | 7 of 7, 9 of 9, 11 of 11, 0x5DB2D0 | ctor 0x5DAE90 (inline-budget) |
  | ui_option_control_keys.cpp (new) | CP2 | 10 + instances | 0x5CA9F0 (register), 0x5CB000 (shape), 0x5CC030 (inline-budget) |
  | ui_option_font.cpp (new; OptionFontInterface by RTTI), its maker 0x56C7E0 | CP2, CP3 | 9; the maker | ctor 0x5CC350 (inline-budget), 0x5CC9D0 (frame), 0x5CD780 (jump table) |
  | ui_petition_entry.cpp (new), ui_petition_stuck.cpp, ui_petition_player_entry.cpp | CP3 | 16 of 18; 16 of 21 together | 0x5D4890, 0x5D4C60, 0x5D6BC0 (shape), 0x5D7420, 0x5D6550 (register), 0x5D6EE0 (inline-budget) |
  | mclient.cpp (new mclient.h; Handle_Input 0x7ECA50 defined), meshsnd.cpp, mv3dsnd.cpp | M1 | 15 of 17; 11 of 12; 5 + instances | 0x7EC7C0 (register), 0x7ECDC0 (frame), 0x7ED6C0 (literal), 0x7EDCB0 (inline-budget), 0x7EE340 (frame) |
  | unknown_8b4560.cpp (+0x8B44C0, 0x8B44E0), binkmovie (E&B's fork) | H1, LB2 | 2; 12 functions + 2 initialisers (+18) | the two atexit stubs (D94 b) |
  | the audio family: ambientsoundmanager, sectorsound, starbasesound, musiccomponent, musictheme, musicmanager, bridgesounds (wt/L18, NOT LANDED) | L18 | 16 of 16; 5; 7; 2 of 2; 5 of 5; 10; +2 | 0x43C780 (frame), 0x436A60 (register), 0x43B1C0, 0x43B7D0; five open |

- **Item 3, the library region** (`.work/week-2026-11-10/libraries.md`, `lib/classes.tsv`; C1, read-only). 4,355 open entries of
  11,127 verified starts in 0x8C1B50-0xAE68DD:

  | Class | Entries | What |
  |---|---:|---|
  | (c) compiler-generated or not a function | 3,985 | 1,734 starts in linker int3 fill, 1,624 EH funclet groups, 190 short, 170 static-init, 79 twins, 71 atexit stubs, 47 import thunks, 70 others |
  | (a) not EA's published code | 352 | d3dx8 78, libcpmt 171, libcmt 75, comsupp 2, the old iostream library (LIBCIMT) 22, 4 others |
  | (b) a version difference | 16 | binkmovie 14, DX8Wrapper::Begin_Scene, CPUDetectClass::Init_Processor_Speed |
  | (d) E&B's own additions | 2 | JPEGWriterClass::Write / Encode_Component |

  3,358 are not functions; of 997 real entries 585 are Westwood's and the tree's objects reproduce 558 byte for byte without
  credit. **Its first recommended item, the metric fix, was carried out the same night** (LB1: `function_starts()` drops the
  fill, coverage.md lists the fill and the EH area apart: the region's open list 4,355 -> 996 without the EH groups), as were
  Begin_Scene (+1), binkmovie (+18; not a revision but an unpublished fork later than Renegade's), LIBCIMT in
  runtime_match.sh and the four stale runtime reports. Init_Processor_Speed is register-only, not a version difference.
  **What is left as the first item for the user:** the two crediting rules (P-C1-1 an order tie-break inside one object,
  about 110 pairs with WWProfileManager's Start_Profile / Stop_Profile; P-C1-2 `$E` initialisers by table position, about 240).
- **Item 4, the parked leftovers** (section 4 item 10; `.work/run-2026-11-11b/leftovers.md`: 219 addresses, 13 already exact, 79
  register- or order-only, 127 in packets W1-W14). P1 (W2, W4, W1): +17, spln_db / attrib_dir 8 and galaxy_map_render 8 exact;
  W1's seven tried all still NOT EXACT. P2 (W3, W5, W7): +11, unknown_7cef30's seven, ui_mesh 0x5B8330, 0x797B50. Fifteen
  levers recorded with candidates (workflow.md section 3.1.2). W6, W8-W14 not done (P3 and P4 were cut off without a commit).
- **Landings:** twelve lander runs. In: T2; LB1; L13 + L10 + T1 + LB2 (+88); T3 + RR; L15 (+48); S1 + L16 + E1 + CP1 + D1
  (+358); T4; H1 + A1 + F2 + G2 + P1 (+46); L19 (+7); X1 + D2 + P2 + L20 + M1 + CP2 + CP3 + L17 (+425). Send pad 29 -> 43
  (window 42..44); aux pad 58 -> 53. **Not landed, kept** (section 4 item 1 has each one's next step): wt/L18 (refused twice: the
  retune finds a window, the full verify after it still loses a pad address), wt/R1 (D239's renames: a symbols_named.json
  conflict at its rebase), wt/L21, wt/P3, wt/P4 (cut off).
- **D240 and D66 at the merge:** one D240 entry is on the branch for a loss that has NOT happened yet: ui_radio_main 0x5E9410,
  for wt/R1's removal of ui_mesh.h's interim forwarder (P-R1-1 in section 3: the coordinator's reading, on bytes and D239's
  wording, not a client string; ui_option_quit 0x5CE830 comes back with it). `/accept-d66` is needed for 103 pairs that moved
  or lost a holder: 70 are land's functions moving into its two new files; the rest include galaxy_map_render 0x6041C0 ->
  ui_registration, spln_db 0x71BCC0, cammod_chase 0x67A1D0, land 0x433A10 (other holders keep them), ui_combobox 0x57B6E0 (D235).
- **What went wrong, and what was changed:** (1) two regressions reached the pushed head 89856458 and were found by the
  first full check: udpreplay did not link (L15's rename missed three files only udpreplay compiles; the link gate does not
  link udpreplay: P-H1-1) and the POC crashed in Amount_As_Text (L15's commit removed two neighbouring hand stand-ins,
  generated ones returned null); both fixed by H1 with real code and confirmed at db5d7156. The e2e smoke set was not run at
  L15's landing although it retired stand-ins (D237's rule). (2) The first-come lock starved the worktrees made before it
  (one verify waited 100 minutes); then builders' dry pad sweeps, and later the landing's own per-value sweep, stalled the
  landings (3 pad values in 45 minutes): fixed by T4 and by forbidding builder sweeps. (3) The coordinator left an
  uncommitted edit in the main tree and a landing refused on it. (4) The harness flagged one builder (U3) for a possible test
  removal: the branch's diff under tests/, tools/, stubs/ and link_baseline.json showed renames only; the cause of the flag was
  not found. (5) The credit cut-off (above): the weekly meter does not show the credit balance. (6) The last landing brought two more regressions, found by the closing check and fixed by H3 before the handoff: clienttest crashed in the real BridgeInterface::Set_Avatar on its fake bridge (the unguarded bridge_int.h had been link-checked but not run through clienttest), and udpreplay did not link again (faction_and_reputation.cpp called Unknown_4A1590 under its old name).
- **Checks:** at db5d7156: clienttest 103 of 103, udpreplay 0 unresolved, alex3 exit 0 (26,106 messages against the
  reference's 26,078, none of the reference's undelivered: the 28 extra are not explained), handshake 54 of 54, e2e 6 of 6 as
  expected. The closing checks: e2e at e8722d79 6 of 6 as expected (world_entry, options, pda_pages, cargo, chat PASS; starmap expected-fail on the POC's GadgetStarmapClass; the real BridgeInterface runs at world entry); after H3's fixes, in its worktree at the head's code: clienttest 103 of 103 with the trace equal (2,494 lines), udpreplay 0 unresolved, handshake 54 of 54, alex3 as the README states except 24,771 message blocks equal in order for the README's 24,772, link gate and stand-in check passed, verify 0 gained / 0 lost. Not rerun after H3's landing: e2e (H3 changed tests/clienttest and line-neutral renames only).
- **Measured rates:** meter 36 % at 19:14, 46 % at 21:50 (the floor), 52 % at 23:11, 57 % at 00:15, 64 % at 02:16: 4.0 points an
  hour with two or three Fable and four to seven Opus builders, then the cut-off at 03:05; after the credits were restored the
  meter read 16 % (not comparable). Builders (the harness's figure at each one's end): Fable C1 274k, L15 340k, L16 341k (its
  own count 1.1M), L17 488k, L18 474k, L19 216k, L20 428k, P1 560k, P2 494k; Opus between 80k (H2) and 440k (G2), 21 builders,
  about 4.6M together.
- **The queue** (`state.tsv`, `merge.py` rerun): 26 rows exact, 40 drafted, 1 taken (control_keys_manager, wt/L21), 404 open,
  103 parked. **The next ten open rows:** sclient.cpp by run (79; the POC's stubs.log names first), fontsys.cpp (17), wlib's
  monod.cpp (2), co.cpp (36), env_map_manager.cpp (11), wlib's wdebug.cpp (9), avatar.cpp (22), client.cpp (16),
  manufacturing_defs.cpp (21, new), ui_registration.cpp (68, on the combo box). Layouts left: a-L7 is on wt/L18; b-9 (sclient
  by run) not started.
- **Open for the user:** the 17 proposals of the night in section 3 (P-R1-1 first: it gates wt/R1), `/accept-d66`, the PR.
- **Next step:** land wt/R1 and wt/L18 (their bullets in section 4 item 1), review wt/L21's cut-off work, then session 4 of the
  week plan.

### 2026-11-11 (17:35 PST, evening; day run 2026-11-11, week plan session 2): eight class layouts and shared headers, twenty-eight files drafted on them (five still on unlanded branches); +619 pairs over the run's baseline, 0 lost outright

- **Session** Fable 5.2 coordinator, branch `run/2026-11-11` from master 0185dca9 (PR #190 merged), PR #191, head
  ca8fead3 before the handoff commits; plan log `.work/run-2026-11-11/plan.md`. Builders: 8 Fable (L7-L14: a layout or shared header first, then
  its file's first draft), then 5 Opus (G1, E1, B1, X1 on the files those layouts unlocked; P2 on the POC); landers,
  the checker and the doc-filer on Sonnet. The Fable launch window closed at 13:48, when the floor was already met.
- **Layouts done** (D230's order; queue-a.md §3 and queue-b.md's list): a-L3 ChatPanelUIBase (L13), a-L4 the
  inventory strip (L9), a-L5 the item specials' base (L14), a-L11 UIComboBoxClass (L10); b-3 ItemBaseInfoClass
  (L11), b-4 sbase_info.h (L8), b-5 data_binder.h's templates (L7), b-6 the gadget classes (L12: the classes are
  laid out, the slot renames in gadget.h / gd_robj.h are comments only, P-L12-1). Left: a-L6 (string utilities),
  a-L7 (audio), a-L9 (bridge_int), b-8 (mv3dview.h), b-9 (sclient by run).
- **Files, exact / NOT EXACT** (own functions unless said; every NOT EXACT has an attempts.py row and its best form
  under `docs/attempts/<ADDR>/`; §4 item 10 lists them):

  | File | Builder | Exact | NOT EXACT (explain.py's class) |
  |---|---|---|---|
  | data_binder.h / co_data.cpp (templates) | L7 | Remove 0x79F980 + 4 twins, const Get_Value_Map 0x7A1050 + 4, 15 helpers | Get 0x79E300 + 4 twins (register; parked, ~70 forms); 57 identical instances wait on it |
  | sbase_info.cpp (new) | L8 | 14 of 14, 38 of 42 instances | 0x699150 hash_map(size_type) (inline-budget, libs/sgistl) |
  | ui_inv.cpp (strips) | L9 | 17 | 0x5A0740 (register, 0.36 -> 0.74), 0x59FE30, 0x5A0D00 (register) |
  | ui_combobox.cpp | L10 | 25 | 0x578350 (shape); 0x5786C0, 0x5789E0, 0x579DC0, 0x57A060, 0x57B000 (inline-budget); 0x5790C0 (register) |
  | item_info.cpp (new) | L11 | 50 of 53 | ctors 0x83F490, 0x83F710 (order); Apply_Delta 0x8417B0 (shape) |
  | gd_gauge.cpp (new) | L12 | 13 of 13 | none |
  | gd_pip_scene.cpp (new) | L12 | 6 of 6 | none |
  | gd_proxy.cpp (new; the map's unknown_66b4c0) | L12 | 16 of 16 | none |
  | ui_chat_panel_base.cpp | L13 | 3 of 3 | none |
  | client_item_property_special.cpp (new) | L14 | 6 of 6 | none |
  | client_item_property_special_effect.cpp (new) | L14 | 13 of 13 | none |
  | gd_scut_proxy.cpp (new, NAME 2) | G1 | 11 of 11 | none |
  | gd_ship_equip_pip.cpp (new) | G1 | 7 of 7 | none |
  | gd_selct.cpp (new) | G1 | 5 of 6 | 0x66D1E0 (shape) |
  | acticon.cpp (new, the warp button only) | G1 | 4 of 5 | 0x6762B0 (frame); the action entry and loader 0x6765D0-0x676A70+ not started |
  | item_effect_description.cpp (new) | E1 | 10 of 10 | none |
  | effect_description.cpp (new) | E1 | 26 of 29 | Fill_Values 0x8335D0, Find_Value_Tag 0x833880 (inline-budget); 0x832E00 not produced |
  | item_effect.cpp (new, name assumed) | E1 | the three EffectGeneratorUsageBF converters | end of the object not established |
  | ui_starbase.cpp | B1 | 16 more | 0x640360, 0x6452C0 (inline-budget); 0x640F50, 0x641C00, 0x645510, 0x642740 (frame); 0x644F80 (register) |
  | starbase_lights.cpp | B1 | 9 of 11 | 0x764AB0, 0x764CF0 (register) |
  | client_item_property_special_maker.cpp (new) | X1 | 5 + Create_NEW by tie-break | none |
  | ..._profession_requirement.cpp (new) | X1 | 5 of 6 | Is_Usable 0x52D900 (register) |
  | ..._race_requirement.cpp (new) | X1 | 5 of 6 | Is_Usable 0x52E500 (register) |
  | ..._skill_requirement.cpp (new) | X1 | 4 of 5 | Is_Usable 0x52F010 (inline-budget) |
  | ..._special_flag.cpp (new, NAME 2) | X1 | 6 of 6 | none |
  | ..._level_requirement.cpp (new) | X1 | 5 of 7 | Get_Lines 0x530AA0 (frame), Is_Usable 0x531080 (inline-budget) |
  | client_item_property_type.cpp (new, NAME 2) | X1 | 9 of 9 | none |
  | client_item_property_visitor.cpp (new, NAME 2) | X1 | 9 of 9 | none |

- **The map corrected by the builders:** unknown_66b4c0 is the client's gd_proxy.cpp (assert '!StickySave'), and
  table 0xAFA6E8 is its ProxyGadgetClass, not gd_pip_scene's; the inventory strip is three classes (a base and a
  template with two instances), and 0x59E970 belongs to a ui_scan.h class with no file; 0x52F9E0 is the flag
  property and 0x52FFB0 a type property that is no special; effect_description.cpp starts at 0x8320D0 and
  item_effect.cpp is a separate object from 0x834D30; sbase_info's object ends at 0x69ABC0; unknown_56e170 is not a
  chat-panel child.
- **Landings:** five lander runs, each batch one verify, 0 lost outright in all. Landed: L7 + L12 + L11 (record d2dbfd00, +194), L8 (d5de6a4c, +59), L9 + L14 (68d5336c, +52; pad 1 -> 39), B1 + G1 + X1 + P2 (ca8fead3, +314; pad 39 -> 29, window 10, 28..30). **Not landed, kept on their branches** (§4 item 1 has each one's next step): wt/E1 (rebased onto the run head it loses all 13 functions of L14's client_item_property_special_effect.cpp: an interaction of its ItemEffectClass change with that file, not looked into), wt/L13 (conflicts in ui_starbase.cpp with B1), wt/L10 (conflicts in poc_world3.cpp; D235's 0x57B6E0 needs its accepted-corrections entry first). Refusals on the way: L8 (the pad, see below), L13 twice and G1 and X1 once on conflicts, B1 + E1 on a stale rebase record, the batch of seven on E1's loss, which the coordinator had missed in E1's rebase log.
- **Decisions:** D235 (P-L10-1: ui_combobox's `RefCountPtr<HAnimClass>` form accepted, 0x57B6E0 ambiguous under
  D66 (vi) / D119) and D236 (a client-evidenced form is pursued even when it costs pairs at first, then the losses
  are worked on; first case `DeltaItemArrayClass::Get_Size`, §4 item 1). Moves needing `/accept-d66` at the merge:
  ui_starbase 0x47CE60 (D66 (i), 11+ other holders; L8); 0x57B6E0 (D235) when wt/L10 lands.
- **Checks:** the checker at 68d5336c: clienttest 103 of 103 with the trace equal, udpreplay alex3 24,771 blocks
  equal in order, handshake 54 of 54. The closing check at ca8fead3: clienttest 103 of 103 with the trace equal; udpreplay alex3 exit 0 with all sessions but one the same set (the README's expected result; the checker did not report the block count this time), handshake 54 of 54; two POC replays with P2's in-world clicks, the starmap button (140,946) and the options button (176,933): the world entered, the replayed click in the log, no CRASH after it, and every mouse line in both logs matched the input (no foreign click). Earlier in the day: The POC reached the world in both replays; the second crashed when
  **the user** clicked the PDA starmap button in the test window (the checker took it for a replayed click: the
  input, `.work/WE1/input.txt`, stops at the Enter click, so the check proves world entry only). The user then
  found a second crash on the options button. P2 (0ddf3368, POC stand-ins only): the starmap crash was the
  generated constructor of Unknown_466920Class (its Line3DClass base never built, the object freed at once; the
  printed stack's GadgetPipSceneClass frames were stale words), then the galaxy map gadget 0x668E30; the options
  crash was four chat-panel child windows with generated constructors (0x5CE240, 0x5CE700, 0x5CEDD0, 0x5DAE90),
  now empty windows. Proof: the run-head build crashes at a replayed click (140,946); the fixed build ran twice
  past it and once past the options click (176,933) with no CRASH; one in-world frame shows the power / shield
  gauges, the radar panel, the PDA's buttons, the ship and the chat window. Whether the starmap crash predates
  today's landings is not established. P-CO-2 proposes an end-to-end harness from this.
- **What went wrong in the coordination, and the traps filed in the pacing skill:** (1) the brief forbade
  committing the send pad, and the first landing (L8, on an unmoved run head) was refused for the pad's address:
  the first landing must carry its pad; (2) the brief named `tools/re/sendpad.py` (it is `tools/vc6/`); (3) the
  importer lock, not memory, limited the builders: with six running a verify waited 30 to 50 minutes, the lock is
  not first-come, a waiting verify keeps its VM, and report.py gave up on it for five builders; (4) builders
  stacked on unlanded branches (G1, E1, B1, X1) each needed a rebase with its own verify, two conflicted with other
  landed branches (ui_inv.cpp, client_item_property_builder.cpp), and B1 / E1, rebased before L14 landed, were
  refused for L14's 13 functions: a `wt.py rebase` record goes stale when another branch lands.
- **Measured rates:** meter 19 % at 12:22, 28 % at 13:48 (six Fable builders: about 6 points an hour, twice last
  night's rate), 32 % at 14:48, 34 % at 16:09, 35 % at the handoff. Builders (tokens from the harness): Fable
  2.4M (L7 395k, L8 340k, L9 286k, L10 371k, L11 313k, L12 351k, L13 227k, L14 130k, repairs included); Opus 1.9M
  (G1 391k, E1 441k, B1 479k, X1 391k, P2 161k); Sonnet about 0.6M (five lander runs, the checker, the
  doc-filer). The floor (27 %) was met at 13:48.
- **The queue** (`.work/week-2026-11-10/state.tsv`, `merge.py` rerun): 19 rows exact, 23 drafted, 429 open, 103
  parked. **The next ten open rows:** sclient.cpp by run (79; layout b-9), fontsys.cpp (17, stuck work), land.cpp
  (45), shiputils.cpp (11), fontdatabase.cpp (15), control_keys_manager.cpp (27), unknown_4fac20.cpp (18, new:
  layout a-L6), wlib's monod.cpp (2), starmap_pip.cpp (19; co_data.h's accessors are settled), co.cpp (36). Opus
  rows the day's layouts unlocked: the chat-panel child windows (ui_option_main / _quit / _slider / _font,
  ui_groupfind, ui_groupopt, the six ui_petition files, unknown_57bad0), ui_registration.cpp / ui_chat_panel.cpp /
  ui_pda_cargo.cpp on the combo box, ui_analyze / ui_jobs / ui_manu / ui_refinery / ui_ptrade on the strip, the
  gadget files gd_uisld, the check box 0x7E7E00, 0x6B56A0 / 0x6B6050, and acticon.cpp's rest.
- **Item 3 of the brief** (a stuck-round item a new layout unlocks): none was started; no layout of today touches
  0x71B1F0, 0x726100 or 0x6FBEF0.
- **Open for the user:** the 17 proposals in §3 from today's builders, P-CO-2 and D236's reading; `/accept-d66` for
  the moves above; the PR. Three branches wait unlanded (above).
- **Next step:** session 3 of the week plan; first D236's Get_Size item (§4 item 1), then the remaining layouts
  (a-L6, a-L7, a-L9, b-8) and the queue's top.

### 2026-11-11 (11:55 PST, day): D227-D232 decided; the tools PR for D227, D228 and D232; no code change outside tools/

- **Session** Opus 5.5 coordinator, branch `tools/2026-11-11` from master 84027c33 (PR #189 merged), PR #190.
  Two Opus builders in the shared tree on disjoint files, no VM used: BP1 (wt.py / sendpad.py, ~75k tokens),
  PL1 (pool.py, ~120k tokens).
- **Decisions:** the user approved P-CO-1, P-R2-1, P-L1-3 (with its no-dialog guard), P-M1-3, P-L1-4 and P-VM-2:
  D227-D232; D231 adds D66 kind (viii), an instance held for another object. The notes-and-tools proposals
  (P-M2-1, P-M2-2, P-M2-4, P-M1-1, P-M1-6) moved from §3 to §4 item 9 (5095d4da).
- **D227** (57492b43): bring-over's pad retune staged only aux_roots_send.h, while sendpad.py also rewrites
  auxroots.py's SEND_SYMBOL_PAD; both are now committed in the retune commit, any other changed file still refuses.
  **D228** (3b6b265c): sendpad.py `--watch-from REV`, and it watches the onto commit's ledger when HEAD is a
  `wt.py rebase` record commit; bring-over passes its target when the landing carries one. Tests:
  `tools/test_padretune.py` (9).
- **D232** (c092eb47, 6f4b76b5): `pool.py lease --wait S` (1800; 0 = the old exit) queues first come first served
  at the cap (tickets in `.work/pool/queue/`, dead waiters dropped); leases.lock held only to decide and save
  (clones, tidy's stops, create / destroy / stop-idle run unlocked under a per-VM `busy` mark); LOCK_STALE
  900 -> 300 s. Lock-file delete retried on Windows' sharing violation, the likely cause of 2026-11-01's
  15-minute hold (not proven). `--prune` now destroys only VMs already Off. Tests: `tools/test_pool_queue.py`
  (10, mocked Hyper-V); the full `unittest discover -s tools` passes 152.
- **Docs:** workflow.md §3.5's two pool-contention traps retired; wt.py's docstring names both pad outputs.
- **Later the same session:** D233 (P-VM-1 closed: rebuild the pool when its image expires) and D234
  (P-PL1-1: verify.py leases before the importer lock; `tools/test_verify_lease_order.py`; 154 tools tests pass).
- **Open for the user:** `/verify-approved` on PR #190. D229 (app code)
  and D230's layout-items-first order go to the next run.

### 2026-11-11 (09:22 PST, morning; night run 2026-11-10b, week plan session 1): the map of the app's unexplored code as the week's queue (574 rows), three stuck functions settled, eighteen new app files from the queue's top; +813 pairs over the run's baseline, 0 lost outright

- **Session** Fable 5.2 coordinator, branch `run/2026-11-10` from master a5a3fde4, PR #189, head 19772e12; plan log
  `.work/run-2026-11-10b/plan.md`. Builders: 11 Fable (the map, the stuck queue, layouts and first drafts) until
  the meter reached the floor at 23:05, then 10 Opus (new files of a known pattern, three landing repairs);
  landers, the checker and the doc-filer on Sonnet. A Windows reboot at about 01:30 cut the session, one lander
  and builder O6 off; the user resumed it at 07:11 ("continue the interrupted work, then handoff"), so the drain
  planned for 06:30 happened between 07:11 and 09:22 with no new items.
- **Item 1, the map (done):** `.work/week-2026-11-10/queue.md` (table) and `queue.tsv` (all columns), merged by
  `merge.py` from `queue-a.*` (M1, application functions below 0x640000) and `queue-b.*` (M2, at or above) on a
  shared score (callers from exact code, stand-ins retired, POC path, size); states in `state.tsv` (edit it,
  rerun `merge.py`). 574 rows, 4,643 functions not yet exact, 1,634 KB, 37 subsystems; at the handoff 10 rows exact, 8 drafted (functions left NOT EXACT), 453 open, 103 parked.
  Largest subsystems by bytes: object model / client core (13 rows, 283 functions, 140 KB), UI windows (21, 409,
  126 KB), UI login / character creation (11, 148, 125 KB), world render (17, 154, 92 KB), data tables (41, 300,
  86 KB), UI toolkit / gadgets (60, 288, 82 KB), world views / radar / starmap (19, 162, 80 KB), shared utilities
  (32, 317, 69 KB), UI starbase (5, 83, 63 KB), UI framework (30, 287, 59 KB); the full table is the queue's
  first section. 188 rows are files the tree lacks (2,369 functions, 547 KB). The layouts to do in series
  before drafts: queue-a.md §3 (L1-L11) and queue-b.md's list (1-9); done tonight: a-L1 (the mesh window base),
  a-L2 (the signal classes), a-L8 (ui_power), a-L10 (ui_dynamicwindow), b-1 (the settings store), b-2 (the
  effect bases), b-7 (both "tsi27a" GM windows). The map is a proposal: four of the rows taken tonight had a
  wrong boundary or class count (eff_robj's start, the signal classes as three objects, the 0x6AF220 window's
  base, the menu window's five options), each corrected from the client by its builder.
- **The next ten rows** (open, top first): sclient.cpp by run (79 functions; layout list b-9), fontsys.cpp (17,
  stuck work), land.cpp (45, mostly drafted), shiputils.cpp (11), fontdatabase.cpp (15), control_keys_manager.cpp
  (27), unknown_4fac20.cpp (18, new: the string utilities, layout a-L6 with 0x4A1590), wlib's monod.cpp (2),
  ui_combobox.cpp (34, layout a-L11), starmap_pip.cpp (19). For Fable's sessions 2-4 the unexplored ones among
  them and the remaining layouts (a-L3 ChatPanelUIBase, a-L4 ui_inv's 0xE0 class, a-L5
  client_item_property_special, a-L6, a-L7 the audio family, a-L9 bridge_int, a-L11; b-3 ItemBaseInfo /
  ItemTemplateInfo, b-4 sbase_info.h, b-5 data_binder.h, b-6 the gadget bases, b-8 mv3dview.h) come first; the
  windows that tonight's bases unlocked (queue-a.md §2b) are Opus work.
- **Item 2, the stuck round** (§4 item 7; D89's count limits lifted, D225):
  ClientLegoImplClass::Add 0x72B7F0 and Get_Lego_Transform 0x72B000 exact (S1; the cause was a fixed,
  function-wide shortfall of codeless source against the inline budget: seven read-units for Add; both carry two
  marked D130 dead reads, and P-S1-3's `Get_Name()` accessor would replace most of them);
  ControlKeysManager::Load_Definitions 0x71B1F0 233 -> 25 masked rows (S2: the out-of-line hash_map() is a
  missing inline layer, a struct deriving from the hash_map, not budget; two inline decisions left);
  ClientClass's constructor 0x726100 unchanged (S3: the three string arguments are implicit conversions, still
  one inlining notch too rich at four sites; the lead is header cost before the Add statement). CLIENT_DAMAGE
  0x738970 was already exact (2026-11-08) and is deleted from item 7. 0x6FBEF0 and item 10's leftovers were not
  started: the Fable budget went to the layouts instead.
- **Item 3, layouts and first drafts** (Fable): eff_o.h's effect bases settled, eff_robj.cpp (25 of 26) and
  eff_rs.cpp (L2), eff_seek.cpp (29 of 32, L4); Unknown5BB320Class in unknown_5bb250.h / .cpp, 13 of 13 (L3: the
  base of the map's 34 interface windows); the signal classes as unknown_signalbase.cpp, signal_list.cpp and
  signal_map.cpp, 17 of 17, with seven per-file views retired (L5; members behind `__SIGNAL_MEMBERS`, P-L5-1);
  the settings store Unknown_7CA2D0Class, 59 of 60 (L1), which lost five map<string,string> instances that belong
  to the neighbouring window: instead of a loss for the user, L6 drafted that window (unknown_6af220.cpp, the GM
  tools' player inventory, 21 of 21) in the same worktree and the two landed together at 0 lost.
- **Opus on the unlocked rows:** dynamic_window_icon.cpp, ui_faction_panel.cpp (O1), user_click_indicator.cpp,
  unknown_5b7ab0.cpp (O2), ui_dynamicwindow.cpp with its header completed (37 of 39, O3), ui_experience.cpp,
  ui_power.cpp with gd_gauge.h (O4), debrsint.cpp, frameint.cpp (O5), ui_skill_info.cpp, dynamic_window_move.cpp
  (O6; FontManagerClass::Add 0x6D1D80 / 0x6D1FB0 exact on the way), unknown_6b2460.cpp (the GM mission log, 23
  of 23 in one round from L6's file, O7). NOT EXACT functions and D130 dead reads left: §4 item 10.
- **Landings:** sixteen branches through the lander, each verified, 0 lost outright in all. Moves needing
  `/accept-d66` at the merge: 0x58F050 ui_friends -> ui_faction_panel (D66 v); 0x6B15E0, 0x6B1A40, 0x6B1EC0,
  0x6B1F40, 0x6B1FC0 settings_store -> unknown_6af220, 0x42DB80 (D66 i), 0x6B1AC0 / 0x6B2230 (D66 vii). Three
  landings (L1, O5, O4) were refused over the sclient send pad and needed a bounded Opus repair each (R1-R3):
  a branch that commits its own `SEND_SYMBOL_PAD` cannot land once that value does not hold on the run head
  (P-CO-1), and after a rebase sendpad.py's printed window is wrong (P-R2-1). **The pad is now 46, a one-value
  window** (0x758210 is exact only at 18 and 46 since ui_cpit.h's change): the next landing that touches a header
  sclient.cpp sees will need a sweep read from the per-value table, and may find no value at all.
- **Checks:** the checker at 2c3272a2 (22:34) and at 3986f2d9 (09:00): clienttest 103 of 103 with the trace equal, udpreplay alex3 24,771 blocks equal in order, handshake 54 of 54, both times. The POC replay (login, Karen, world entry) passed at 2c3272a2 and **crashed before the world at 3986f2d9**: the real DynamicWindowIconClass::Create got an empty texture name from the stand-in for 0x7EA190 and returned NULL as the client would. P1 gave the stand-in the client's own id -> texture table (stubs/app_stubs.cpp) and the POC enters the world again at 19772e12: the ship on the starfield, the chat window, the HUD bars and warp dial, the radar panel; only the weapon slots are empty. The check of a landed stand-in removal belongs in the same landing, not at the handoff.
- **Measured rates** (the plan's phase A rates were assumed): meter 4 % at 19:44, 15 % at 23:05 (the floor,
  7.5 h early), 17 % at 01:05, 18 % at 07:11, 19 % at the handoff. Fable phase 19:44-23:05: 11 points in
  3.35 h, **3.3 points an hour** with two to six Fable builders running, against the assumed 1.2 + 0.3 per
  builder (2.4-3.0); by tokens about 3.5 points per million Fable builder tokens with the coordinator included.
  Opus phase 23:05-01:05: 1 point an hour with two to four Opus builders and the Fable tail. Builders (tokens
  from the harness): Fable 11 runs, 3.04M (M1 419k, M2 288k, S1 254k, S2 238k, S3 184k, L1 425k, L2 264k, L3
  157k, L4 287k, L5 226k, L6 302k); Opus 10 runs, 2.1M (O1 196k, O2 229k, O3 230k, O4 353k, O5 351k, O6 330k, O7
  113k, R1 77k, R2 115k, R3 122k); Sonnet about 0.9M (fourteen lander runs, the checker, the doc-filer). Pairs
  per point: about 54 overall; Fable's builders about 360 pairs for about 11 points besides the map and the
  stuck round, Opus's about 456 for about 3. **For session 2:** at 3.3 points an hour the 12 points of a Fable
  session last under four hours of builders; plan the Fable items first and fill the rest with Opus rows, as
  tonight, and give pacing.py `--coordinator-rate 1.0 --weekly-rate 0.6` for Fable builders.
- **First use of the checker and the doc-filer** (D226): both worked from their definitions. The checker read
  two images where one is allowed and wrote its own replay input; the doc-filer filed 31 traps, 18 proposals
  and the §4 changes in one commit with docs_check at 0 problems.
- **Open for the user:** the 18 proposals in §3 (P-CO-1 and P-R2-1 are tools changes that would have saved
  three repair runs; P-L1-3 is a D69 question); `/accept-d66` for the moves above; the PR.
- **Next step:** session 2 of the week plan (its prompt in week-plan-2026-11-10.md §5), taking rows from the
  queue's top and marking `state.tsv`.

### 2026-11-10 (19:00 PST, evening): the week's plan for the Fable reset (D225): four Fable sessions, then ten on Opus, with the fourteen coordinator prompts; the checker and doc-filer subagents (D226); no code change

- **Session** Fable 5.2, no builders, no VM leased; branch `docs/fable-week-plan` from master 5fa9dc86 (PR #187
  merged). Docs and agent definitions only: no library, app or tools source, so no verify. Committed and
  pushed with its PR at the user's word.
- **The plan** ([week-plan-2026-11-10.md](archive/week-plan-2026-11-10.md)): the user spends a Fable usage reset this
  week (Fable capped at 50 % of the week; the reset subtracts the Fable usage), so about 150 points: sessions
  1-4 on Fable to its cap (3 points already spent on it today), the reset at Thursday evening's review, sessions
  5-14 on Opus at about 10 points each to 99 % by Tuesday 2026-11-17 11:30. Fable takes the map of the app's
  unexplored functions (the week's queue, `.work/week-2026-11-10/queue.md`), class layouts, shared headers,
  first drafts (two verify rounds per function, then NOT EXACT for Opus), the stuck queue with D89's count
  limits lifted, the library classification and a quality pass; Opus finishes the drafts and works down the
  queue; Sonnet lands, checks and files. Guide for the split: 60 % new app code, 15 % stuck, 15 % quality,
  10 % libraries and tools. Subscription only.
- **No measuring run** (the user): D93 had no Fable builder (Opus, Sonnet, Haiku only); the plan extends its
  result (the stronger model wins on reasoning-heavy files, ties on routine ones) one level up, and the Fable
  rates come from the ordinary heartbeats. pacing.py's phase A rates (`--coordinator-rate 1.2 --weekly-rate
  0.3`) are **assumed, not measured**; session 1's handoff reports the measured ones.
- **The two subagents** (`.claude/agents/checker.md`, `doc-filer.md`, both Sonnet): the checker runs D182's
  harness check and one POC run or replay and returns a line per program; the doc-filer files builders' traps,
  proposals and leftovers into workflow.md §3 and progress.md §3 / §4 and runs docs_check. Neither has run yet:
  session 1 is their first use, and their definitions were written from the skill's and the README's text, not
  from a trial.
- **Known risk:** phase B's 10 points a session needs the coordinator and about four Opus builders the whole
  time, the number host memory allowed on 2026-11-10. Sessions 5 and 6 report their rate; a second, unrefunded
  batch of Fable builders is the user's call at Saturday's review.
- **Open for the user:** the PR of `docs/fable-week-plan` (session 1 starts from master, so it has to merge
  first, or session 1's coordinator is pointed at the branch).
- **Next step:** session 1 of the plan (its prompt in the plan's §5).

### 2026-11-10 (17:40 PST, evening): eleven of the review's tool changes with tests (1-11); D189 (b)'s order test: holds for own functions (349 of 353 settled twin groups), not for inline COMDATs (608 of 700); no code change

- **Session** Fable 5.2, no builders, no VM leased; branch `tools/item9-tool-changes` from master af1c1654 (PR #186
  merged), pushed with its PR at the handoff: 544f0819 (changes 1, 4-10), acf64eaf and 9149244f (the order
  test's record), then changes 2, 3 and 11 with this entry. Tools, tests and docs only: no library or app source,
  so no verify.
- **Tool changes 2, 3, 11 (approved by the user in the session).** `wt.py bring-over` without `--target` lands
  on the main tree's branch when that is `run/*` and refuses on any other (it was master; `--target master` still
  works); the pad retune is on by default (`--no-sendpad` turns it off; `--sendpad` still parses); pacing.py
  projects usage in two parts, burnrate.py's fit: the coordinator 0.6 % of the week per hour plus 0.1 % per Opus
  builder (`--coordinator-rate`, `--weekly-rate`), both scaled to the burn observed since the previous heartbeat
  line; the old rule charged all burn to the builders. Its session-window rates are those times eight
  (`--session-ratio`): the old defaults' ratio, **assumed, not measured**. A live `heartbeat --no-log` ran clean
  (allowance 4, memory-bound). The lander's definition, the skill and workflow.md §3 say the new behaviour.
- **Tool changes 1, 4-10.** `wt.py new` copies build/art
  and build/d3d8shot (checked on a real worktree: 171 art files with MSS32.DLL, d3d8.dll; made and removed);
  `verify.py --lib a,b` splits on the comma and an unknown library exits; wt.py passes `--lock-wait` to its
  report.py step (report.py itself already took the flag: the gap was the caller); appfile.py's `markers()` skips
  `#pragma` lines; symbols.py with no arguments refuses (`--no-objs` to mean it); explain.py takes the function
  whose name equals the argument before those that contain it, and lists the candidates on a bad `--n`; sendpad.py's
  watch set comes from HEAD's ledger; `auxpad.py sweep --pool` is accepted. Tests: `tools/test_toolfixes.py`, 26
  for the eleven changes (of the first 18, 12 fail on the old code); the suite 133 OK. tools/re/test_explain.py: 1 failure before and after
  (0x826D00 reads `relocation`, the case expects `shape`: a stale case, not touched). The retired trap bullets
  shrank in workflow.md §3, the pacing skill and the harness README; docs_check 0 problems.
- **D189 (b)'s test** (`.work/audit/ordertest.py` on `dirs.json`'s objects, results in `ordertest.json` / `.log`;
  objmatch's rounds re-run read-only; the library objects are 2026-11-07's verify, app's 517 of 545 objects from
  2026-11-09 08:46). (1) Functions objmatch places uniquely, per object, in the object's order: own functions
  (not a COMDAT, or NODUPLICATES) 9,966 of 10,073 adjacent pairs ascend (98.9 %; every library but ww3d2 100 %,
  ww3d2 99.7 %, app 98.4 %), 688 of 740 objects wholly in order; inline, template and generated COMDATs 3,313 of
  3,617 (91.6 %; app 90.0 %, wwshade 73.8 %). (2) The direct test, byte-identical twins of one object that other
  evidence already settles (range, self name, D166's callers): own 349 of 353 groups in definition order
  (libraries 131 of 133, both exceptions dx8renderer.cpp's `_$E` initialisers; app 218 of 220: unknown_7cef30's
  `_$E` trio and pkguildplayeronline.cpp's three Print functions, 0x892090 / 0x892A90 / 0x8922F0, where our
  definition order is probably not the client's); COMDATs 608 of 700 (app 436 of 520). (3) The candidates: 94 rows
  in twins.json's N-over-N groups (the 86 plus the bw_render / bwrender duplicate): 57 library and 22 app rows are
  own functions, 2 library (vehiclecurve's two `ID`) and 13 app rows COMDATs; symbols.json holds no vtable, named
  or strings name of a group's own function at any candidate address, so nothing outside the rule confirms or
  refutes a single pairing (COMDAT rows only, outside the rule: vehiclecurve's two `ID` addresses carry another
  instantiation's vtable name, two sclient.cpp Next_Valid rows sit where another instantiation is exact; one own
  app row is permstr.cpp's `_$E7`, which the `_$E` exclusion drops: 21 app rows then).
  Conclusion for §3: the premise holds for own functions and not for COMDATs.
- **Traps of this session:** running the new tests against the old code (a `git stash` check) ran plain
  `symbols.py`, which regenerated symbols.json, ghidra_symbols.py and coverage.md in the tree: the very trap change
  7 removes; restored with `git checkout --` (the tree was clean). explain.py's verdicts depend on symbols.json:
  with the gutted file test_explain.py failed two other cases. Test a refusal on a copy or with `--out`.
- **State outside git:** `.work/item9/` (the edit scripts), `.work/audit/` (finddirs.py, dirs.json, ordertest.py,
  ordertest2.py, ordertest.json / .log), `.work/log/item9-*.log`. Pool: none leased.
- **The runners' packages (PR #187's first Checks run failed).** The three explain.py test cases import capstone,
  which the Checks runner did not have (`ModuleNotFoundError`, 3 errors; local runs passed because the package is
  installed here). Now `requirements.txt` at the root (capstone==5.0.9, pinned) and checks.yml installs it after
  actions/setup-python with its pip cache keyed on that file; the cases are skipped only where capstone is
  missing. claims.yml is unchanged: `claims.py` is standard library only and that job holds write permissions.
  pefile and anthropic (maintainer-side tools) are named in the file's comment, not installed.
- **Not done:** the new bring-over defaults and the pacing projection have not run in a coordinator run yet (the
  first one checks them: the pad retune on a landing that loses sclient pairs, the allowance against the run's
  real burn); the session ratio is unmeasured; D189 (b) was skipped at the user's word and stays open in §3.
- **Open for the user:** (1) the PR of `tools/item9-tool-changes` (tools changes: `/verify-approved`); (2) D189
  (b): adopt for own functions only, libraries first (recommend yes: 57 candidates; app's 21 rest on our own
  source order); (3) still open from the 16:30 entry: the harness checker and doc filer definitions (recommend
  yes, Sonnet), the coordinator's model (Opus per builders.md §4) before a run.
- **Next step:** D189 (b)'s round in objmatch behind a switch with a full verify (gain-only) once decided; else
  changes 12-14 of §4 item 9, or the next coordinator run from master after the PR merges.

### 2026-11-10 (16:30 PST, afternoon): the workflow review: traps 332 -> 196 KB with read-first and lookup parts, decision rows marked, the lander subagent (D223, D224); no code change

- **Session** Fable 5.2, no builders, no VM leased; branch `docs/trap-rewrite` from master c657ef37 (PR #185 merged),
  three commits, **not pushed**: 32f72c12 (decision markers, D223, the lander), 89b9e36b (the trap rewrite),
  cc13aa69 (the user's answers, D224). Docs, two skills' text and comment / docstring lines of explain.py and
  attempts.py only: no library or app source, so no verify.
- **Traps (D223 (a)).** workflow.md §3 332,524 -> 195,577 bytes. An app builder's startup set was about 260 KB against
  the 43 KB builders.md stated; now about 57 KB (builders.md §1's table re-measured). §3.1 = §3.1.1 Read first (7.6 KB)
  + §3.1.2 Look up by symptom (the lever table and lookup bullets under explain.py's classes, each under
  variants.py's 900-character cut; it took the generic VC6 forms out of §3.3); §3.3 = §3.3.1 Read first + §3.3.2
  Look up; §3.9 = one `####` heading per file or library. Coordinator-only traps went to the coordinator-pacing
  skill ("Landing and run-branch traps") with the filing rule that keeps §3 from growing back. Bullets for the
  importer and the single ledger file (D211) and for fixed tool bugs are deleted.
- **Decisions table (D223 (b), D224).** 11 superseded and 8 amended rows marked in place, no id renumbered or
  removed; 17 Why cells set to "user"; D199 without D1; D7 revisited (byte-exact stays the goal); P-API-5 closed
  (Batch rounds are the use of the API credit, the next at about 300 new not-exact functions). builders.md: D66's
  seven kinds, no Fable queue cap (D136). The pacing skill cites D96.
- **Lander (D223 (c)).** `.claude/agents/lander.md` (Sonnet): `wt.py bring-over --sendpad` in the background, a
  refusal table, one line back per branch; builders.md §4 and the skill's Launching section name it. Evidence: about
  25 bring-over refusals and 15 builder resumes in the last five runs' plans, in the coordinator's context, which
  burnrate.py's fit puts at about six times a builder's cost per hour.
- **Not adopted (D223 (d)):** Managed Agents' orchestration (hosted sandbox, API rates) and the advisor (no trial).
- **Verified:** `tools/docs_check.py` 0 problems; `variants.workflow_bullets` on the new §3.1 (six bullets, all
  under 900); every decision id, tool, flag and environment variable the old §3 cited that the new text does not
  was traced to a stale, fixed or reworded bullet (`.work/audit/losscheck.py`). **Not done:** no second reader
  proofread the rewritten text; 7 bullets are marked "not re-verified" and 14 "unresolved" (conflicting reports);
  the lander has landed nothing yet; §4 was not swept against the ledger (the 13:30 entry's sweep stands, nothing
  landed since).
- **D189 (b) measured** (`.work/audit/twins.py`, `classify.py`, `twins.json`; objmatch's rounds re-run read-only on
  the last verifies' objects): a source-order tie-break could settle 51 library functions (ww3d2 10 besides the
  bw_render / bwrender duplicate-object case, wwmath 14, wwlib 11, wwsaveload 8, wlib 4, wwaudio 2, binkmovie 2;
  of 195 ambiguous) and about 35 of app's 1,537 (40 of 545 app objects were older than the ledger: +-10 %). Its
  premise, definition order = ascending client address within an object, is untested: §3's D189 (b), §4 item 9.
- **Traps of this session:** an agent asked to "fix a stale comment" in tools/re/auxroots.py also changed a line
  the tool writes into aux_roots_send.h; reverted (a pointer bullet in §3.3.1 keeps the source comments that cite
  "workflow.md 3.3" for the pads valid). Give a generator's comment edits a `generate` diff, or leave them.
- **State outside git:** `.work/audit/` (the audit tables traps-*.md and decisions.md, the rewrite's inputs
  new-* / moved-* / final-*, assemble.py, losscheck.py, the twins files). Pool: enb-vc6-01 / -02 running and
  free, none leased.
- **Open for the user:** (1) push `docs/trap-rewrite` and open its PR (recommend yes, before the next run starts
  from master); (2) the tool changes of §4 item 9 that change behaviour: bring-over without a default target of
  master, `--sendpad` by default, pacing.py's allowance on burnrate.py's fit (recommend yes to all three);
  (3) D189 (b) after its test; (4) definitions for the harness checker and the doc filer like the lander's
  (recommend yes, Sonnet); (5) `/model` saved Fable as the default for new sessions while builders.md §4 has the
  coordinator on Opus: switch before a coordinator run.
- **Next step:** §4 item 9's tool changes 1-10 as one item on a branch from master (after this branch merges),
  each with its tool test; then D189 (b)'s order test (`python .work/audit/twins.py` is the starting point).

### 2026-11-10 (13:30 PST, day): the week's last 4 %: ui_friends, ui_stringentry, the dynamic window toggle and the item examination rows, the chat panel stand-ins retired, sendpad.py; +178 pairs over the run's baseline, 0 lost outright

- **Run** run/2026-11-10 (PR #185), coordinator Opus 5.5 on the subscription, base 041ad8cb, baseline `.work/imports.041ad8cb.json`,
  plan `.work/run-2026-11-10/plan.md`. The user: open progress.md items until the week's usage is spent (96 % at 09:00, reset
  12:00); at 10:40 "launch 2 more builders". Weekly 96 % -> 98 % at 11:14; the week reset at 12:00 (the old week ended at ~98-99 %);
  no launches into the new week, the last builders finished in it (~1 %). Builders: Opus FR2 ~272k, TC1 ~206k, DW1 ~236k, AP2 ~97k,
  CP2 ~230k, IE3 ~222k, SU1 ~305k; Sonnet SP1 ~107k, CA1 ~51k, HC1 ~52k.
- **HEAD against the baseline:** gained 178, 0 lost outright (pacing.py heartbeat at 8155b207); every landing passed wt.py's
  link checks.
- **Files:** FR2: ui_friends.cpp's ctor 0x58F210, slots +0x54 0x58F6B0 / +0x68 0x590020 (the 11-case key switch), 0x590E50,
  0x591C30 exact (+34); +0xB0 is a UIPTradeCreditsClass (AP2: 0x58F6B0's new(0xD0) and 0x649890), so ui_group.h's UISymbolChatClass
  lost 0x64A220 / 0x64A240. TC1: app/client/ui_stringentry.cpp (UIPTradeCreditsClass 0x649890-0x64A32F, the text entry window
  the guild / ignore / friends / trade windows use; file name from the tooltip section UI_STRINGENTRY; all 12 exact, +33), the class
  out of sclient.h. DW1: dynamic_window_toggle.cpp (ToggleButtonDynamicWindow, client RTTI and __FILE__, 0x51D790-0x51EADF),
  gd_dynamicelement.cpp (DynamicElementGadgetClass 0x6686F0, interim) and gadget_collection_interface.h (GadgetCollectionInterface /
  GadgetEvent, RTTI; was UIDynamicWindowUnknown84Class): 13 of 14 exact (+49). IE3: the item examination rows on them (attributes,
  options, specials: ctors, dtors, the toggle callback, MemberCallback slots, ToggleButtonStateEvent() 0x51E7F0, the three sorts):
  all exact (+49). SU1: ui_starbase.cpp's Init 0x634140 (9.2 KB) functional, NOT EXACT 0.55 (frame 0x1D0 vs 0x1A0), with the window's layouts (+0xCC entries with their FontSys texts, +0x1F8 / +0xB8 local classes, +0xB4 NPC slot / terminal lookups, +0xBC ExtraBones NAME 3), the lights block moved to the file's end (the client's order), 0x636520 inline exact; its first bring-over was refused by the link check (a header struct against the gen stubs' class), fixed (+13).
- **Stand-ins retired:** AP2: ui_chat_panel / ui_ptrade include avatar_pip.h. CP2: cpacket.cpp's ChatPanelInterface and four
  chat window stand-ins onto ui_chat_panel.h / ui_friends.h / ui_playeropt.h / ui_radio_list.h / ui_radio_admin.h; ui_guild.h
  (D137) for UIGuildClass (sclient's 0x81BF40 now links to ui_guild.cpp's real member); mainview.cpp's and sclient.cpp's
  ChatPanelInterface stand-ins onto ui_chat_panel.h; sclient.h's UIChatPanelUnknown138Class deleted; 0 / 0 each, four
  link_baseline symbols now resolved.
- **Tools:** SP1: tools/vc6/sendpad.py (the SEND_SYMBOL_PAD sweep through verify's path, ~5 min for 0..63) and
  `wt.py bring-over --sendpad` (opt-in; it ran on three bring-overs, none needed a retune: each builder had swept already).
  SEND_SYMBOL_PAD today: 4 -> 56 (TC1) -> 13 (CP2) -> SU1's value. CA1: the Claims Action's startup failures were 11 runs on
  2026-11-09 16:02Z-18:11Z only; no repository cause; §4 item 9 keeps a check at the next merge.
- **D182 harness:** HC1 at 89be45e6 (FR2 landed): build 542 / 542, clienttest 103 checks, 0 failed, trace equal (2510 lines),
  udpreplay alex3 24771 equal, handshake 54 / 54; no new asserts. HC2 at 8155b207 (the run's head): build 545 / 545, clienttest
  103 checks, 0 failed, trace equal (2510), udpreplay alex3 24771 equal, handshake 54 / 54; no new asserts. The POC was not run
  this run (tools/agy/poc_check.sh at the next run's start: TC1 / CP2 / SU1 changed POC-linked code).
- **Traps filed** (workflow.md §3.1, §3.3, §3.4, §3.6): byte-array member stand-ins break on a retype (grep the run branch's head
  too), struct vs class mangling against gen stubs, inline ctors with RefCountPtr members in shared headers, sendpad's watch set
  from a ledger that already lost 0x758210, split pad windows, the templated disconnect, operator< int locals for sorts,
  a shrunk callee getting inlined, MSYS `//` paths.
- **Proposal (D137, the coordinator's call, not done):** rename UIPTradeCreditsClass to UIStringEntryClass in one cross-cutting pass.

### 2026-11-10 (06:30 PST, night, 2026-11-09b): the world's windows react (mouse to gadgets, chat entry and keyboard, the PDA's character page like retail, cargo and equipment windows); +416 pairs over the run's baseline, 0 lost outright beyond D66 (vi)'s 0x65B900

- **Run** run/2026-11-09b (PR #183), coordinator Opus 5.5 on the subscription, base fecd64c8, baseline
  `.work/imports.fecd64c8.json`, plan `.work/run-2026-11-09b/plan.md`. The user: first whatever blocks interacting with the
  on-screen items after world entry (ship, chat windows, PDA visible but not clickable), then items that unlock stuck work or
  large unexplored functions with many callers, weekly usage 100 % by 07:00, subscription only (no agy, no API-key builders),
  hourly heartbeats, no blocking questions. Weekly usage 90 % -> 96 % (05:10; resets 11:59). Builders (Opus): IN1 ~194k tokens, PD1 ~96k
  (resumed twice for the pad sweeps), SB1 ~457k, SK1 ~450k, CE1 ~420k, AV1 ~150k, TX1 ~150k, PW1 ~400k, GS1 ~400k, ID1 ~250k,
  UV1 ~130k, ST1 ~150k, IT1 ~200k, SG1 ~140k; Sonnet: HC1-HC5 (D182 harness and POC checks), DOC (this entry's draft), BS1
  (a bisect, stopped once SG1 had the cause). Burn: about 0.5 % of the week per hour with two Opus builders and the coordinator.
- **HEAD against the baseline:** gained 416, 0 lost outright beyond D66 (vi)'s accepted 0x65B900 (pacing.py heartbeat at
  0c009e1c); every landing passed wt.py's link checks.
- **The in-world interaction chain** (each cause found by running the POC in the world and reading what the click or key
  reached): IN1 found why nothing was clickable: sclient.cpp's Do_Frame 0x742B60 called GadgetClass::Process_Input 0x65F780
  through a free declaration `Unknown_65F780`, which linked to a gen stand-in the POC had stubbed empty; PD1 applied it by name
  (the user agreed: sclient.cpp includes gadget.h and calls GadgetClass::Process_Input; +1 shared pair, sclient 0x702240), with
  the pad re-sweep. CE1: chatgadg.cpp ChatGadgetClass (0x65BFD0, 13 functions, client `__FILE__`): typed text shows in the chat
  entry and the second Return sends CLIENT_CHAT_REQUEST 0x00A3 (+37); the POC's 0x42A1A0 stand-in returned no key for
  control_keys.ini, so typed letters hit hotkeys. SK1: ui_skills.cpp (UISkillsClass, was Unknown62D1F0Class), ui_slot_data.cpp
  (SlotDataInterface), ui_slot_info.cpp, drag_mouse.cpp (SMouseDragClass), drag_slot_data.cpp (+166): the PDA's character button
  no longer crashes. AV1: SClientUnknown1394Class and Unknown77E3F0Class are both CharacterViewAvatarClass (ctor 0x77B870), the
  avatar's +0xE8 is Unknown_ChatStreamClass (0x7817E0 rebuilt): the ui_attrb.cpp(237) assert is gone (+3). TX1: Do_Frame called
  free `Unknown_918200`, a gen stub; the client calls WW3D::Sync there, so Get_Frame_Time stayed 0 in the world and every FontSys
  WIPE / FADE effect froze at step 0: the character page's level, class, rank, credits and bar labels draw as retail's
  (+1, ui_scut 0x612820; Set_Tooltip 0x65EFB0 / 0x65F340 and SoundLibraryClass::Apply_Volumes 0x43FD70 by name). GS1 swept the
  free `Unknown_` declarations that link to gen stand-ins (in-world hits 48 -> 35, the POC link's gen stand-ins 408 -> 380):
  SClient 0x743380 (keyboard events were dropped without a gadget source), 0x744B60, 0x744E50, 0x744560 (NOT EXACT) rebuilt,
  unknown_764fd0.cpp (chat colours at SClient +0x13CC), about 25 call sites onto real names (+8). PW1: ui_pda_cargo.cpp
  (UIPdaCargoClass), ui_pda_equip.cpp (UIPdaEquipClass), gd_inv_slider.cpp (+112): both windows open, Equip>> works. ID1:
  inv_data.cpp / inv_data.h, InvDataClass 0x688410-0x689100 (exact but 0x688B90), its POC stand-in dropped, ui_inv /
  inv_render / inv_manu_render / inv_trade_render / client_item_property_builder.h onto the real names (a stand-in class name
  `Unknown688830Class` had linked a NULL gen stub that crashed the POC's cargo window) (+30). HC1 / HC2 / HC3 at the heads of
  PD1, SK1 and GS1: the click toggles the chat split, the character window opens with its labels, the cargo and equipment windows
  show Equip>> / Credits / Sort, typed text shows. The replay's cargo is empty (retail too), so slots stay empty.
- **Other files:** SB1: ui_starbase.cpp's rest (+31; 21 functions exact in 0x633180-0x6437A1), sbaseview.h retypes (+0xEC list,
  +0xB8 / +0xF8 / +0x118 gadgets, +0xD4 SGI hash stand-in), pkstarbase_avatar_change.h ctor 0x8A3600, clienttest.py #defines and
  clienttest.cpp fakes renamed (Python: the PR needs /verify-approved). UV1: app/shared/uvcontrl.cpp / uvcontrl.h (D137): the
  texture mapper controllers, all 12 functions 0x4A0FB0-0x4A1550 exact (+13); the POC's UVController gen stand-ins are no longer
  hit. ST1: ui_avatar_cust.h (NAME 1) holds StarbaseAvatarCreationInterface (RTTI 0xB7AC88); sbaseview.h's
  SBaseViewUnknown19CClass stand-in is gone, AvatarUI retyped, so the starbase's avatar recustomization window is built from the
  real (exact) 0x54B7B0 / 0x551C40 (0 / 0; no replay reaches it yet). IT1: app/common/item_template.cpp (D137) the item templates
  (0x831340 ctor, 0x8316D0 dtor, 0x831840 icon, 0x8318B0 lookup, 0x831950 Mount parser, all exact, +14). The real lookup returns
  the Null Item for empty shortcut slots, and so does ID1's real inventory: the shortcut bar then built gadgets through a gen
  stand-in and every in-world replay crashed at 15d2b82d (HC4). SG1: gd_slot_data's exact 0x670E30 class was named
  Unknown_670E30Class while the callers used SlotDataShortcutGadgetClass (the client's name, ui_inv's FAIL_IF): renamed, the real
  ctor signature in ui_slot_scut.h (three symbols_named replaces rows keep its shorts), and the POC proxy-button stand-in gets
  slot +0xA4: no crash.
- **SEND_SYMBOL_PAD tonight:** 40 -> 12 (PD1: `#include "gadget.h"` in sclient.cpp, window 9..14) -> 37 (SB1's sbaseview.h,
  window 36..38) -> 41 (AV1's sclient.h names, 40..42) -> 43 (TX1, 42..44) -> 30 (GS1: ui_scut.h dropping its duplicate 0x5417D0, window 29..31) -> 47 (GS1's 0x744560, window 46..49) -> 4 (ST1's sbaseview.h, window 1..7; IT1 re-swept after rebasing: holds). Every edit to a
  header sclient.cpp includes moves the window; the bring-over refused SB1 once (cherry-picked onto the next head it lost sclient
  0x758210 outright), CE1's chatgadg.cpp (not included by sclient.cpp) needed no change. IN1's "byte-identical twin" reading of
  the 0x758210 loss was wrong (0x218 B vs 0x702240's 0x31C B). The sweep script
  (`.work/wt/GS1/.work/gs1/sendpad_imp.py`) should move into tools/ (§4 item 9).
- **D66 (vi):** CE1 loses uiview 0x65B900 (guarded atexit for 0x42B320) outright: the client's own chatgadg copy 0x65EC80 makes
  it ambiguous; accepted-corrections.json carries the entry (751cf3e6; precedent 0x5495A0, 0x604150), so the PR needs the
  maintainer's /accept-d66 (D202), and /verify-approved for clienttest.py.
- **D182 harness:** HC1 (ae75446d), HC2 (79edb986), HC3 (99168736): clienttest 103 checks, 0 failed, exit 0, trace equal (2605
  lines at HC3; GS1 updated expected.txt because the real code now runs); udpreplay alex3 as before (24771 equal in order),
  handshake 54; the POC no CRASH / STUB_CALLED. Asserts seen every run: soundlib(838) x4, interface_static_sort_list(503) (GS1:
  radar adds robjs before a current interface; harmless); new at HC3: dynamic_window_background.cpp(147) AnimationData x4; ID1:
  Mounts inv_data_peek.cpp(104) on the equipment list. HC4 (15d2b82d): harness passed, every in-world replay crashed (above);
  HC5 (0c009e1c, SG1's fix): the POC no CRASH (character page, cargo + equipment windows, typed text), udpreplay as before,
  ClientPOC\release\client.exe deployed from it; clienttest crashed after 38 checks: the real Mount parser 0x831950 (IT1) read
  the test data's short `Mount0=3 0,0,0 1 2`. CT1 (9f2c24fc, tests/ only): cbasset.ini's Mount0 is 12 floats, expected.txt
  regenerated by removals only (92 item-template stub lines and 3 `gen Unknown_831950` lines: the real code now runs): 103
  checks, 0 failed, exit 0, trace equal (2510 lines).
- **Traps filed** (workflow.md §3.1, §3.3, §3.4, §3.7, §3.8): free `Unknown_<ADDR>` declarations and callers' local stand-in class
  names link silently to gen stand-ins (the night's class), the SEND pad history and the re-sweep rule, D66 (vi) twins in
  pairs_cmp, POC shot timing (IN1's ~59 frames/s against the virtual-time counts), tail padding and auto_inline forms.

### 2026-11-09 (15:10 PST, day): §4 item 00 done (fontsys 0x6CE4E0 / 0x6CD6F0, ui_mfd 0x5BF350 exact; D221 revisited as P-FN3-1); twelve new window files (inv_data_peek, ui_mount, ui_option_account / _channel / _check, ui_refinery, ui_inv, ui_radio_main / _join / _entry / _list / _admin); +576 pairs over the run's baseline, 0 lost outright

- **Run** run/2026-11-09 (PR #182), coordinator Opus 5.5 on the subscription, base f0a28c6f (#180 merged) with c26bd2a9 /
  b983c485 cherry-picked (82210501, ca8f529b), baseline `.work/imports.f0a28c6f.json`, plan `.work/run-2026-11-09/plan.md`.
  The user: weekly usage at least 90 % by 16:00 (+/-1), subscription only, §4 item 00 first, then items that unlock stuck
  work or large unexplored functions with many callers, hourly heartbeats, no blocking questions. Weekly usage 86 % ->
  90 % (15:03). Builders (all Opus): FN3, FN4, MF1, RF1, MT1, OP1, UI1, CH1, CW1, EB1, SW1 (~3.5M tokens together). Burn: about 1 %
  of the week per hour with 2-3 builders and the coordinator (86 % flat for the first 70 minutes).
- **HEAD against the baseline:** gained 576 (364 shared), 0 lost outright, 0 moves; two addresses lost a shared holder,
  each still held by other files (D66 (i)): ui_cpit 0x6B2070 / 0x73F950 (EB1; cpacket and lego_identifier hold
  0x73F950); the PR needs the maintainer's /accept-d66 (D202). It touches Python (tools/harness/clienttest.py, SW1): it
  also needs /verify-approved. Every landing passed wt.py's link checks; D182's harness after each (clienttest 103 checks, 0 failed,
  trace equal; udpreplay alex3 as before; handshake 54); the POC at 33403b0b ran 40 s to the intro movie (startup only).
- **Item 00 (the user's):** FN3: 0x6CD6F0 and 0x6CDAB0 exact (the +0x303 clear as a byte loop: lea-first rep stos),
  0x6CE4E0 exact through a file-local inline layer Clip_Text (kept, the coordinator: the client's out-of-line += shows the
  deeper level, ~20 budget forms failed, D220's two-layer precedent); D221's evidence: still no sub-object (P-FN3-1, §3).
  FN4: 0x6CE7D0 exact, 0x6CD950 0.59 -> 0.71 (register, parked). MF1: ui_mfd Set_SP_Percent 0x5BE120 and Cast 0x5BF350
  exact in the two-layer find (DurationClass assigned, not constructed: a user operator= as a zero-code spender).
- **New files** (the 2026-11-08d ranking's top untouched pieces, then their neighbours): inv_data_peek.cpp (client
  asserts, +27; 0x68AFF0's 19 callers), ui_mount.cpp (+33), ui_option_account.cpp (+32) (MT1); ui_refinery.cpp (client
  assert, 29 exact, +72; RF1); ui_option_channel.cpp (+44), ui_option_check.cpp (+34), InvDataPeekClass declared once
  (OP1); ui_inv.cpp (client __FILE__, +61) with ui_inv.h's UIInvClass replacing ui_trade.h's / pdaint.h's two stand-ins
  and ui_slot_data.h's base (UI1); ui_radio_main.cpp / ui_radio_join.cpp (+91, CH1); ui_radio_entry.cpp (client FAIL_IF,
  16/16), ui_radio_list.cpp, ui_radio_admin.cpp (+163, CW1). Provisional names (D137) are in §4 item 8.
- **EB1 (the shared vector-erase blocker):** the client's vector<string>::erase 0x4FC7C0 call sits one inline layer below the call site (dtor -> own Unknown_5C -> clear helper -> clear(); push_back; ++it in sorted-insert loops): chat window dtors 0x5E76B0 / 0x5E4300, 0x5E8240 / 0x5E4F10, ui_cpit 0x584690 (parked since 10-31), ui_playeropt 0x5D9D10 exact, +11.
- **SW1 (the chat stand-ins onto the real headers):** ui_chat_panel.cpp's six window stand-ins and cpacket.cpp's three replaced by the real classes (UIRadioMain / Join / Entry / Admin / List, UIOptionCheck / Account, UIPlayerOpt) with the client's signatures; the POC and clienttest links kept (clienttest.py, poc_data.cpp, ui_avsel_stubs.cpp); 0 gained, 0 lost; cpacket 0x73CC90 0.48 -> 0.73.
- **Claims Action:** pull_request_target runs end in startup_failure since 2026-11-09 16:02Z, so a merged run PR's claims
  stay live until the hourly schedule or a manual `gh workflow run claims.yml` reconciles (09:10 today: #180's 39). §4 item 9.
- **Traps filed** (workflow.md §3.1, §3.3): fill and layer forms (FN3), assignment as a spender (MF1), loop / clamp / while
  forms (FN4, MT1), delta_array.h reaches aux_roots.h (MT1), spender and table forms (RF1), stopping an appfile loop
  (RF1), option page forms (OP1), include lines, temporaries and mangled names (UI1), chat window forms (CH1, CW1).

### 2026-11-09 (09:30 PST, morning): P-XR2-1 carried out on XP SP3's msxml.dll (D222); D218-D221 recorded

- **The user's decisions on last night's proposals:** P-IP1-1 yes (D218), P-IP1-2 yes (D219), P-IB2-2 no (D220),
  P-FN1-1 no for now (D221), with fontsys 0x6CE4E0 / 0x6CD6F0 and ui_mfd 0x5BF350 (two-layer form only) first in §4
  (item 00). D218 / D219 are not carried out yet (§4, client_item_property_builder.cpp).
- **P-XR2-1 (D222, c26bd2a9):** msxml.dll 8.00.7002.0 extracted from the user's Windows XP SP3 ISO
  (`I386\MSXML.DL_`, 7z + expand.exe; `.work/msxml/xp_sp3/`, also msxml2.dll 8.30 / msxml3.dll 8.90, never in the tree);
  VC6's `#import "msxml.dll"` on a pool VM (`.work/msxml/gentlh.py`), placed whole as app/client/msxml.tlh / .tli
  (`place.py`), namespace MSXML2 -> MSXML in unknown_7dfed0.*. Evidence (`.work/msxml/guids.py`): client.exe holds
  MSXML 2.0's DOMDocument CLSID 2933BF90 (0xBA0F90) and IIDs 2933BF80 / 81 / 82 / 83 / 8B, none of MSXML 3.0's; the
  hand-cut msxml3 header had compiled F6D90F11 (a different object than retail, invisible to pairs); the new object holds
  2933BF90. verify app against HEAD: 0 gained, 0 lost (0x5FA5F0 kept with the whole header); linkgate passed. Not run:
  the POC through the registration screen, clienttest's harness (D182).
- **Aside:** linkgate reports `Sub14CImplClass::Slot15` now resolved in the POC's baseline (likely XR2's, not this
  change); `linkgate.py check --write-baseline` drops it.
- **Trap filed** (workflow.md §3.1): `#import` the client's own type library, found by its GUIDs. Heredocs mangle
  backslashes in Python (CLAUDE.md's rule, hit again): write `.work/` scripts with the editor.

### 2026-11-09 (05:00 PST, night, 2026-11-08d): the inline-budget rule measured and applied; client_item_property_builder and the item property files, the subs-interface account client and the registration reader over MSXML, ui_jobs, ui_trade, ui_log, ui_guild and ui_guild_list new; 0x752170 back (D217); +735 pairs over the run's baseline, 0 lost outright beyond D66 (vi)'s 0x604150

- **Run** run/2026-11-08d (PR #180), coordinator Opus 5.5 on the subscription, base 3869e813 (#178 / #179 merged), baseline
  `.work/imports.3869e813.json`, plan `.work/run-2026-11-08d/plan.md`. The user: weekly usage at least 84 % by 07:00 (a floor,
  slightly over fine), subscription only (no agy, no API-key builders), items that unlock stuck work or large unexplored
  functions with many callers, hourly heartbeats, no blocking questions. Weekly usage 78 % -> 86 % (04:50). Builders (all
  Opus): SC2, IP1, XR1, FN1, IB1, JB1, TM1, IB2, XR2, CP2, GL1, FN2, IP2, IP3, TR1 (~5.3M tokens together); Sonnet: the item ranking
  (109k), DOC (the traps / §3 / §4 pass, 104k).
- **HEAD against the baseline:** gained 735 (338 shared) + 18 tie-break, 0 lost outright, 0 moves; 6 addresses lost a shared holder, each still held by another file (D66 (i)): 0x6CF410 (fontsys / unknown_6cce60; fontmanager, assetmgr, dazzle, rendobj hold it), 0x702240 (sclient; aux_roots), 0x585040 (skill_data, ui_scan; ui_cpit), 0x546710 (ui_mfd; ui_cpit, ui_manu, ui_scan), 0x818E90 (ui_registration; skillnam), 0x5469C0 (ui_scan; co, ui_analyze, ui_attrb, ui_starmap). One accepted loss in accepted-corrections.json (PR #181 to master,
  cherry-picked onto the run): 0x604150 (D66 (vi), the coordinator: ui_registration's ~_com_ptr_t<IXMLDOMDocument> is
  byte-identical to the client's own 0x7E1CA0 / 0x7E1CF0, now emitted by unknown_7dfed0). #181 merges before #180. The PR needs the maintainer's /accept-d66 for the six shared-holder rows (D202).
- **The ranking (the user's two criteria):** a scan of client.exe's direct call sites over the 3,727 app functions not in
  the tree (712 KB) ranked them by size x callers and grouped them by client file; §4 gave the unlock leads (.work/log/a5.log,
  a6.log). Tonight took the top of both lists.
- **The inline-budget rule (IB1, then IB2 / CP2 applied it):** each caller has its own budget, raised by its own non-inline
  code; a callee costs its source size (dead code included); top-level sites spend it in source order; inline calls after a
  site take that site's nested budget. Two levers reproduce the client's out-of-line finds (two inline layers with the
  NameClass in the inner one; one inline call after an inlined helper); Casts need the root by `char *const &`. Lab and
  census in `.work/ib1/`, IB2's variant runner `.work/ib2/vr.py`; workflow.md §3.1 has the rule. Exact by it: ui_analyze
  0x545E40, ui_manu 0x5B4680, skill_data 0x6A4C20, ui_cpit 0x583790, find / Cast copies in ui_buff, ui_scan, ui_mfd,
  ui_manu, ui_cpit; P-IB2-1 (ui_scan 0x60E6A0) carried out once ui_cpit held 0x585040; D130 dead spenders in 0x7C5690 /
  0x54A640 replaced by the lever.
- **New files:** client_item_property_builder.cpp (IP1, the client's `__FILE__`; 0x522860, the biggest unbuilt function, 17.8 KB,
  written functional with its 37 asserts in order; the property types and attribute ids are in the plan log);
  unknown_7cef30.cpp (XR1, provisional: the 'subs-interface' account-server client, 21 methodCall requests, +129);
  unknown_7dfed0.cpp (XR2, provisional: the registration reader over MSXML's DOMDocument, all 18 slots exact; msxml3.tlh /
  .tli cut to the DOM core, P-XR2-1) and unknown_7e1e40.cpp (the reply download over URL monikers, 23 of 24; build.py links
  URLMON.LIB); ui_jobs.cpp (JB1, `__FILE__`, 29 of 30); ui_log.cpp and ui_guild.cpp (TM1, provisional: 'UI_LOG' / 'UI_GUILD';
  the brief's "ui_login rest" and "time_mgr tail" were neither); ui_guild_list.cpp (GL1, provisional, 15 of 16).
- **Unlocked:** 0x752170 pairs again (SC2: UnknownB016DCType's copy constructor, MountBoneNames as DeltaItemArrayClass
  <DeltaStringClass>: 0x751BE0, 0x6F8880 and five more; aux_roots repadded SYMBOL_PAD 58, SEND_SYMBOL_PAD 40, auxroots.py
  DEF_ORDER); 0x42C330 and 0x7D3CC0 (XR1); the Sub14C stand-ins gone (XR2); FontSys's " " literal (FN1: 0x6D6390 exact and
  Change_Text's five sites, a functional fix for the POC), Play by value (+14 in unknown_fontsound).
- **Late items (03:00-05:30):** GL1: ui_guild_list.cpp 16 of 16 and ui_guild's 0x81C060 / 0x81C1F0 / 0x81CB90 (an Active
  test through the inline Is_Active() fixed three register swaps); IP2: the property files 0x529810-0x52B38F (icon by its
  `__FILE__`, its +0x08 a RefCountPtr<TextureClass>; option, name, description, auto fire), every own function exact, +94;
  IP3: the property base ClientItemPropertyClass and the attribute base with its six subclasses 0x51F900-0x521B1F, all exact
  or tie-break, +86 with shared; FN2: 0x6CD180 exact and a real bug fixed (FontSys's own Bits +0x2BC shadowed
  RenderObjClass::Bits in 0x6D60C0: the POC wrote the wrong field); TR1: ui_trade.cpp (`__FILE__`), 9 of 14, its base
  Unknown59F3D0Class = ui_inv.cpp's base (interim, merge with PDAInventoryWindowClass).
- **Burn rate:** 78 % -> 86 % over 9.3 h with 1-5 Opus builders (~0.8 %/h all in; ~2 %/h for the first hour with five
  builders and the ranking, ~0.5 %/h with two). The handoff drafts and §4 / traps pass went to one Sonnet agent.
- **Harness (D182):** at 95917583 (everything landed): clienttest 103 checks, 0 failed, trace equal to expected.txt (2,653 lines); udpreplay alex3 exit 0; handshakes 54 / 54 (also at 89a50e0c and a245e9a2).
- **Traps filed** (workflow.md §3.1-§3.8): the inline-budget rule; ctor / dtor and EH-state forms; argument and loop forms;
  two objects when one class inlines what another calls; large #import headers; gen_stubs and by-value std::string returns;
  pad windows (appfile vs the importer path; a header member for one caller moves sclient's window); appfile's overload and
  marker quirks; MSYS `//` arguments.

### 2026-11-08 (20:25 PST, evening, 2026-11-08c): D206 carried out; event.cpp and unknown_78a910.cpp whole, optdlg.cpp written, ui_attrb's attributes panel, Player's aux tree in sclient.cpp (D217) with clienttest's effect database, P-H13-2; section 4 audited and refiled; the real burn rate; +320 pairs and 10 tie-break over the run's baseline, 0 lost outright

- **Run** run/2026-11-08c (PR #178), coordinator Opus 5.5 on the subscription, base 3c0af6d0 (#176 merged), baseline
  `.work/imports.3c0af6d0.json`, plan `.work/run-2026-11-08c/plan.md`. The user: weekly usage to ~80 % by 20:00 (a
  target), agy may spend its whole Gemini 5-hour window, no API-key builders; land the items already in §4 and prune its
  stale ones. Weekly usage 73 % -> 78 %; agy's Gemini 5h window 100 % -> 9 % remaining. Builders: Opus K1, C1, W1,
  C2, K2, AT3, W2, SC1, OD1, G3F, LV1, OD2, AT4, LV2, HF1, AN2, SB3, PH1, WF1, VM1, OD3 (~4.0M tokens together); Flash (agy) G1-G8 (~9.4M stream
  tokens);
  Sonnet S4A (the §4 audit), RF1 (the refile), PF1 (pacing.py), SF1 (SC1's clienttest stand-ins), BQ1 (the
  progress chart's step).
- **HEAD against the baseline:** gained 320 + 10 tie-break (137 shared), 0 lost outright; 82 moves (SC1's aux functions aux_roots ->
  sclient, D66 (v)); 18 shared holders less (each still held by other files: D66 (i) / (v)). Two accepted losses, recorded in accepted-corrections.json (PR #179 to
  master, cherry-picked onto the run so bring-over accepts them): 0x752170 (D217, P-SC1-1, the user: a byte-identical
  copy constructor aux_roots held only by the range tie-break; it returns when sclient's 0x751BE0 is exact) and 0x5495A0
  (D66 (vi), the coordinator: two byte-identical static initialisers in the client's ui_attrb object, ours now credited
  to 0x548190). #179 merges before #178.
- **The burn rate (the user's question):** the skill's 2 % of the week per Opus builder-hour came from one run on
  2026-10-27; 22 runs' heartbeat lines (2026-10-30..11-08b) give 0.47 % per builder-hour with the coordinator included
  (`scripts/burnrate.py`; a fit gives the coordinator ~0.6 %/h, each builder ~0.1 %/h, loosely). pacing.py's default is now
  0.5 (29164c62); its projection read 0 % whenever the usage reply had only the weekly window (fixed, 5b0e11bf). This
  run: ~1 % per hour with 4-7 Opus builders.
- **§4 (the user):** S4A's audit found ~26 entries already done by 11-07 / 11-08 commits that no log entry named; removed
  after checking each in the ledger's in_tree lists (a02949ef): 0x55A1F0, 0x590DB0, 0x591A30, 0x4C7D80, 0x4CBCD0,
  0x442650, 0x4BCD30, 0x66FD80, 0x575D50, 0x77D7F0, 0x77D9F0, 0x495990, 0x5B9410, 0x814430 / 0x814620 / 0x814A30 /
  0x815720, 0x693230, TE1's 0x673EE0 / 0x84BCB0 / 0x84BDF0 / 0x84BE40 / 0x84C060, ro_funcs 0x495FD0-0x496620,
  starmap_pip's 0x7C3A90. Absence from not-exact.md is not proof (CH2's six had no marker and weren't paired). The 19
  dated per-run bullets above the numbered categories were refiled into them (b8d040d1, every address / D / P / file
  token kept), and the coordinator-pacing skill now says to file leads under their category.
- **Decisions carried out:** D206 (K1, 9022414b): DeltaChildVisitorClass -> KVEncoderClass with the client's pure slots
  (vtable 0xAEB460; the bodies are KVFilterEncoderClass's, 0xAEB6B8), aux_roots repadded (52, the only pad with 6 / 6),
  +1. CM2 was already done by D204.
- **New and finished files:** event.cpp (G3 drafted on agy, G3F finished: Listener / Subject 0x4E81B0-0x4E8E40 all exact,
  +24 with 8 tie-breaks); unknown_78a910.cpp's ctor / dtor / 0x78ACE0-0x78B660 all exact (OD1, +104); optdlg.cpp new
  (OD1 / OD2, the client's `__FILE__`): 0x846B80, 0x846CD0, 0x846D10, 0x8472E0, 0x847CD0 exact; 0x846FC0 (register),
  0x847630 (shape, 30 forms: its first test holds 0x847BB0 / 0x847C40 too), 0x8476C0 mapped, not written. WinMain's
  stand-ins 0x846C90 / 0x847D20 untouched (D69). ui_attrb's attributes panel Unknown546A80Class (AT3: 16 of 18 exact,
  +25; ui_attrb_skills.cpp on ui_attrb.h, AT4).
- **Near misses closed:** chat window split set-up 0x5723B0 rebuilt (register, 2 rows; POC stand-in gone) and 0x572EE0
  exact (W1); chat_window / _history 0x6821F0, 0x67E670, 0x6804E0, 0x6812C0 exact and FontSys::Font a
  RefCountPtr<Font32Class> (W2, +9); ui_starbase 0x63BDB0 (G4), 0x63C080 / 0x63D2F0 (G7), 0x646A00 (LV1); gd_buffgadg
  0x665940 / 0x6656A0 (LV1); ui_avatr 0x5582A0 (G5); 0x563260 (K2), 6 D99 rows (G1), 0x6F36F0 D99 (K2).
- **Evening addendum (the user: fix the effect database and its harness this session; 20:00 was the stop time, soft):**
  SC1 (D217) landed (df07a240): Player's aux tree compiled in sclient.cpp (D137 interim, auxroots.py
  SEND_HEADER_ROOTS) makes Player's dtor 0x7551D0 and RPGInfo's 0x753C60 exact, the testeffects loader 0x74CA90
  functional. Its loader links eff_o.obj into clienttest: SF1 dropped the colliding stand-ins, HF1 (098acdb9) gave
  clienttest an effect.ini fixture (EA's shipped EFFECT sections for alex3's 11 descs and their links), eff_ base
  assets in basset.ini, stand-ins for RObjEffect / WarpEffect / LineEffect on their real ends and the fake view's
  scene / camera in every section: trace equal again (expected.txt: 109 diff lines, each a removed stand-in line or
  the real loader / constructor lines). PH1 carried out P-H13-2 (UnknownCOClass is ClientObjectClass::
  Unknown_Create_Aux_Root 0x6F6000 in co.h) and P-H11-1's rest (sclient.cpp on control_keys_manager.h) with SB3's
  starbase work in one pad round: SYMBOL_PAD 16, SEND_SYMBOL_PAD 51 (window 41..61). WF1: FontSys's destructor
  implicit now holds with nothing lost (+4: SC1's declarations kept 0x74D990), so P-W2-1 closed without a loss.
  SB3: UIStarbaseClass's dtor 0x633B50, UIStarbaseUnknownCCClass's 0x632E50, money's operator>> 0x4F0780 exact (+6).
  AN2 / VM1: ui_analyze's six slots functional, the client's shared Mode / Validity types
  (DeltaTemplateClass<UnknownB013ECEnum> / <UnknownB01394Enum>, 0x6FA6F0) for ui_analyze and ui_manu, 0x546090
  exact (+6). OD3: optdlg's 0x8476C0 / 0x847BB0 / 0x847C40 functional with their tables. G8: gutter_radar 0x7B71D0.
- **Stand-ins and headers (0 / 0):** C1: TR1's skill_render / inv_render, LineDisplayWrapClass -> FontSplitStringClass,
  fontmanager.h in nine views, FontSys ctors take RenderObjClass *; C2: unknown_4be9d0.h, P-MU1-2, P-H11-1 in part, rs.h
  and rs_proj_sup.h, ui_popupmsg.h, ui_cpit on ui_scan.h; K2: aux_roots' Write / deleting pairs swapped by the client's
  vtables (+1), the root object from 0x4A3B40, srctree.py files asserts by the nearest `__FILE__` (249 rows),
  Unknown10BC unsigned. Not held: P-H13-2 and P-H11-1's rest (lose aux_roots ctors and sclient 0x74D990; one quiet-queue
  pad round), the strconv move (no pad 6 / 6: left where they are, the coordinator's call), P-H9-3 (its text is lost).
- **The progress history** is rebuilt at this handoff (`progress.py --history --rebuild`, the user): #176's 1.69-point
  step in bytes rebuilt was symbols.json's 4,145 new function lengths ending the old over-charge, not lost work.
- **Throughput:** the importer lock is global and not FIFO: with 6-9 builders verifies waited 20-50 minutes, three agy
  builders timed out in the queue (G3 / G4 / G5; their work was saved: G3F finished event.cpp, G4 / G5's commits landed
  and their unverified edits are patches in the run folder), and two batch landings gave up before `--lock-wait 6000`.
  More than ~5 builders adds queue time, not landings.
- **Harness (D182):** at 64cfeed3 (everything landed): the POC runs its videos and exits 0; clienttest 103 checks, 0 failed,
  trace equal to expected.txt (2,653 lines, HF1's effect fixture); udpreplay alex3 exit 0; handshakes 54 / 54.
- **Traps filed** (workflow.md §3.1, §3.3, §3.4, §3.6): dead size() reads and default-construct-then-assign; VC6's loop
  rewrites; inline copies in definition order and the explicit empty destructor's vptr stores; sclient 0x74D990's pad
  sensitivity; the lock (`--lock-wait 6000`, ENB_LOCK_WAIT for auxpad), accepted losses on the target branch, shared
  verify scratch, renames alone changing pairs; appfile.py's marker, stdin, include and line-count quirks.

### 2026-11-08 (13:35 PST, day, 2026-11-08b): P-IR3-1, P-CW1-1..3 carried out; a second Batch API round (b1108) applied; ChatPanelUIBase; symbols.json regenerated with two tools fixes; +247 pairs over the run's baseline, 0 lost outright

- **Run** run/2026-11-08b (PR #176), coordinator Opus 5.5 on the subscription, base 05a28def (#175 merged), baseline
  `.work/imports.05a28def.json`, plan `.work/run-2026-11-08b/plan.md`. The user (09:00): P-IR3-1 as recommended (V7d +
  (b)), P-CW1-1, P-CW1-2, P-CW1-3 approved (D212-D215); P-SB1-1 is the coordinator's call (D137: kept as proposed, the +0xD4
  stand-in stays until 0x633B50); P-CW2-1 not decided; then a single Batch API round on the $67 left (D216). Weekly usage
  71 % -> 73 %. Builders, all Opus: OM1, CW4, RT1, RN1, VB1, VB2, VB3, SY1 (~1.7M tokens together).
- **HEAD against the baseline:** gained 243 + 4 tie-break, 0 lost outright; 6 D66 moves (0x68FB60 / 0x68FC50 / 0x68FC80
  inv_render -> inv_trade_render, D209 (b); 0x4A8600 delta_time, 0x4F7700 / 0x4F7750 shipcust_desc -> aux_roots, with
  the symbols fixes); 6 shared holders less (0x68FC30 inv_render; 0x4B5740 chat_window_history; 0x42A970 / 0x42D050
  ui_chat_panel_base; 0x4B2AA0 kv_encoder; 0x703F40 sclient: each still held by other files); 0x68FAE0's loss accepted
  (D209 / D212: accepted-corrections.json, landed first as PR #177 because verify_pr.py reads the list from master). The
  merge needs the maintainer's `/accept-d66` on the head.
- **objmatch (OM1):** V7d (fb07b848, +35: app 28, ww3d2 4, wnet / wwaudio / wwmath 1; none of the unnarrowed rule's false
  gains came back); P-CW1-1 as two rules: the strongest of several range proposers (9c6cac86, +9, decided by the self-name
  test) and the refutation of a proposer whose call into its own object lands on other bytes (f69ae7e4, 0 / 0); with them
  CW1's ui_chat_panel SignalMap / MemberCallback retype holds (ed7d12da, +18). Switches `USE_XCU`, `USE_RANGE_EVIDENCE`.
- **Chat (CW4, RN1, SY1):** SClient 0x74D990 exact (74ed6384); clienttest traces the chat lines at its call of 0x563760
  through a `#define` seam in sclient's wrapper (a2d280d1; expected.txt's 55 chat lines now carry the client's prefixes,
  NOTE_CONTENT 184 counts 10); both stand-ins of 0x74D990 gone. 0x744E70 exact, 0x42C4E0 gained. Renames on client
  evidence, pairs unchanged: ChatPanelInterface (af0f630d; UIChatIntClass was already ChatWindowInterface) and
  ChatPanelUIBase (706e01e8: its MemberCallback type descriptor 0xB7D5E8 <- 0x56DF50 <- thunk 0x40535D <- table 0xAF0174,
  stored by our destructor 0x56D330). File names stay (the client's own `__FILE__`).
- **D185's leftovers (RT1):** the 11-01 `try` dropped blank lines inside a variant, so a right variant failed on its
  asserts' `__LINE__`; `variants.py try --fit` aligns them. Of 20 functions whose best variant lost pairs: 113 losses in
  15 were that line shift, 5 in 4 an out-of-line helper copy (0x44E470 / 0x450D60, 0x500760 / 0x42DB80, 0x584690 /
  0x47E4D0 + 0x73F950, 0x5B1ED0 / 0x5B7260), 1 placement (0x5B5320 / 0x5B70C0). +10 (0x44BC90, 0x712780, 0x738970,
  0x7A5400 exact; 0x726100's 'Null Item' gains three string copies). 33 only-closer variants are attempts rows with stashes.
  New: `try --fit / --answers / --keep-losers`, `pick --exclude-sent RUN --add FILE`, `build --clues FILE`.
- **Batch b1108 (D216):** `pick --all --exclude-sent full --add .work/rt1/rerun.json` 404 (30 re-runs with clues), 91
  skipped at build, 313 requests, **$35.76** (expected $31.31, ceiling $64.77); `try --fit`: 50 of 296 exact (48 losing
  nothing), 23 more gaining a pair. VB1 +37, VB2 +28, VB3 +39: about 60 functions exact. Not applied (attempts rows):
  invented helpers / forwarders / inline asm (0x7A6DD0, 0x546090, 0x583DC0, 0x6CE4E0, 0x455590 (a wrong pick:
  Vector3() at that address), 0x576AC0, 0x561030), gains that drop the function's own similarity by more than 0.1
  (0x7AD090, 0x75B8F0, 0x75FB00, 0x534CA0, 0x5C0350, 0x80CA30), and 0x5913E0 (its gain lost 0x592350 in the full verify).
  API credit left: about $31 (to 11-28).
- **symbols.json (SY1, P-RN1-1; 62f3a30b, tools):** the first regeneration (4cad4d7a, kept in history) lost 0x5156B0
  (InterfaceClass::Unknown_64, ~40 files) and 0x466BA0 outright in the landing's verify: SY1 had verified only before
  regenerating. Causes: symbols.py placed tables by slot alignment where an exact function's vptr store says otherwise
  (StarmapPipSupportClass at 0xAE8754, not 0xB06D60; also DeltaTemplateClass<B00A00>, DeltaCompoundClass, LightClass,
  DynamicMeshClass, DynamicWindowRenderObjectClass); objmatch's short_known took ChatPanelInterface's own empty +0x64
  (0x563260) as a second address of ?Unknown_64@InterfaceClass; and a symbol at several client functions (two classes of
  one name; linker-folded addresses, D193) got a self name. Fixes: symbols.py places a table by the vptr stores and gives
  no `proof` at such symbols; objmatch skips a vtable slot whose symbol is known at another address and keeps self names
  with one address only (as its docstring said). symbols.json 26,931 -> 36,217; all 11 libraries verified after it:
  +56, 0 lost outright (3 moves, 2 shared holders less, above). `.work/pseudo` refreshed (`--all`, `--check` 0).
- **Harness (D182):** at cffba3c0, 32893875 and 62f3a30b: clienttest 103 / 103 equal to expected.txt (2658 lines); udpreplay
  alex3 26336 of 26465, 7 of 8; handshakes 54. The POC was not replayed this run (P-OM1-1: the chat panel now registers
  its handler 0x56C730 for real); CW4's replay crashes after world entry in ViewClass::Unknown_14+0x44 (0x88), as the
  baseline exe does (§4).
- **Records:** traps in workflow.md §3.3, §3.4, §3.6, §3.7, §3.8. The earlier plan-log times before 11:42 were estimates.
- **Waiting on the user:** `/accept-d66` on PR #176's head (6 moves, 6 shared holders less); the merge. P-CW2-1 (0x56FD30 0.545 -> 0.606 in b1108, not
  exact).
- **Next session:** §4: SY1's retype lead (+0x9C MovableUIBackGadget*, 0x56DEE0's MovableUIBackGadgetMoved), the POC's
  world-entry crash, then the batch's leads (0x510D40 frame, 0x5913E0, 0x561030).

### 2026-11-08 (06:45 PST, night): the POC's PDA, chat window, PDA star map and the scanner's target lines on real code; rs_hanim and the 'link' render state exact; +298 pairs over the run's baseline, 0 lost outright

- **Run** run/2026-11-08 (PR #175), the user's goals: weekly usage 75% by 07:00 (66% at the start, 71% at the end) and the agy 5-hour window spent in full (it opened at 01:06 with the first launches and was at 17% remaining by 02:45; A1-A8 spent it: ~9.4M Flash stream tokens). Plan log `.work/run-2026-11-08/plan.md`. Claude builders (Opus): PD1, CW1, TL1, RH1, CW2, RH2, PD2, TL2, SB1, RH3, PD3, TL3; agy (Flash): A1-A8.
- **Setup fixes** (81c60f8d): `wt.py`'s junction removal passed `cmd rmdir` a forward-slash path (cleanup refused every worktree with junctions); `run_branch.py start` shadowed the repo name (crash opening the PR). **Unlanded branches** dropped, each tagged `archive/wt-<name>` locally: RS1 (landed as d0f9fee1), CC1 (superseded by 7fbc1220), HF2 (RT1's fix, landed), pins (an M4 measurement, not for master).
- **POC world entry:** pdaint.cpp PDAInterfaceClass (PD1, +42: 19 of 24 exact; the POC draws the PDA in world), ui_chat_panel's chat-line path and ui_combobox (CW1, +15; the classes' RTTI names: ChatWindowInterface, ChatPanelInterface, OptionFontInterface), ui_chat_window.cpp ChatWindowInterface (CW2, +51, 18 of 30 exact; the chat window draws both panes with the replay server's lines, a POC FontSys 0x6CE420 stand-in fills formatted text), ui_chat_window_split.cpp UIChatWindowSplitClass (CW3, +37: ctor and 9 more exact, the dtor and 0x572EE0 functional; the set-up 0x5723B0 still a POC stand-in), starmap_pip.cpp StarmapPipClass (PD2, +35, 23 of 27 exact; PDAInterfaceUnknownA0Class is StarmapPipClass), ui_scan's target lines 0x60EFE0 exact / 0x60F1A0 functional and five more exact (TL1, +19), the interrupt display 0x60E6A0 functional + setters (TL2, +5), 0x60FEE0 (TL3, +1), rs_hanim.cpp all exact + enbscene's land projectors 0x75F8B0 functional (RH1, +28), the 'link' state unknown_45a090.cpp all exact + 0x75FB00 functional (RH2, +22), UIStarbaseClass's ctor 0x6333E0 exact (SB1, +8) and its destructor 0x633B50 functional over an SGI-shaped +0xD4 table (SB2, +3: 0x633AC0, 0x6440F0, 0x644AE0), the 'sound' state unknown_45f390.cpp all exact (RH3, +27). New POC stand-ins for what the real set-ups create: poc_world3.cpp / poc_world4.cpp. starmap_pip 0x7C1350 exact, 0x7C1770 functional (PD3, +1), 0x7C3A90 exact, +0x58 ScaleMult (client name), +0x68 one Vector3 (PD4, +1).
- **agy near misses:** of ~45 parked functions retried, 3 went exact (ui_mfdm 0x5C2470, rs_list 0x45C430, galaxy_map_render 0x7A99F0); rows for the rest (0x75B8F0, 0x5DD3C0, 0x640810 now LIMIT REACHED). A6's behaviour rewrite of unknown_7979a0's four functions (0 pairs) was reverted by the coordinator (diff kept at `.work/run-2026-11-08/A6/`). Residues are mostly STL inline-budget and register / order.
- **Landing:** every landing through `wt.py bring-over` (single and batch), the link gate on each app landing (no refusals). The importer lock queued 15-25 minutes per verify with 4-5 builders. A landing outlived a 600 s shell timeout and kept running after its task was stopped (trap filed).
- **Harness (D182):** at 054e53fb (after PD1 / CW1): POC links (10 known unresolved), runs 40 s; clienttest 103 checks, 0 failed (2653 trace lines); udpreplay alex3 26106 vs 26078, reference's undelivered 0; handshakes 54. At the handoff: at ef6f30c0 (before CW3's landing): POC links (9 unresolved; link_baseline.json refreshed to 9 at the final HEAD, Unknown_765DF0 resolved), runs 40 s, exit 0; clienttest 103 checks, 0 failed (2653 trace lines); udpreplay alex3 26106 vs 26078, reference's undelivered 0; handshakes 54. CW3's landing and the final baseline refresh linked clientpoc and clienttest at the final HEAD.
- **Waiting on the user:** P-CW1-1, P-CW1-2, P-CW1-3, P-CW2-1, P-SB1-1 (§3); the merge of #175. The interim name unknown_45a090.cpp (RH2 proposes rs_link.cpp; no client evidence: D137 list).
- **Next session:** §4's POC world entry item (the chat split window's set-up 0x5723B0, the PDA's windows behind poc_world3.cpp, mainview's +0xA8 retype), then the near misses.

### 2026-11-07 (evening, 2026-11-07b): the EA freeze (D211) and the sharded ledger; pipeline-plan §3.0-§3.3 and items 1-6 landed; 0 gained, 0 lost at every step

- **Run** run/2026-11-07b (PR #174), the plan [pipeline-plan.md](pipeline-plan.md), serial work on a quiet tree: the coordinator, then one bounded builder at a time (docs, then §3.3). Baseline `.work/imports.9d9b2201.json`; every step's pairs_cmp against it: 0 gained, 0 lost.
- **§3.0:** `importer.py replay` 0 problems, 0 files differ at the base; no builder running (worktrees CC1, CC1b, RD1, RS1 left, unlanded).
- **Item 1** (8af20bf5): attempts.csv merges by line union (.gitattributes); docs_check.py flags a (date, address) twice (17 earlier same-day pairs allowed by name); `attempts.py record` refuses one.
- **§3.1 final refine pass** (evidence refreshed first, 7ec023ce: wwlib explains 725 client functions, up from 553; a run without `--pool` compiles nothing, all VMs being off): refine in a throwaway worktree proposed 3 splices, all ww3d2 (BoxRenderObjClass::Set_Color, DazzleRenderObjClass::Clone, SegLineRendererClass::Set_Texture from R); their text equals the tree's and a full ww3d2 verify gave 0 gained: single-file artifacts (0x48F6F0 claimed by two files). Kept nothing; the other six WW libraries proposed nothing; wlib, wnet, binkmovie have no evidence. Reported to the user, who gave the go-ahead.
- **§3.2 the freeze (D211):** 952f432f, one end-of-file block in each of 202 files, 1,012 `// EnB:` entries (.work/freeze/annotate.py: patches located by replaying each file's patches and mapping to the final text, since 44 had their text changed by later edits; 32 EA files without a final newline got one; one dead PATCHES entry on the RECONSTRUCTED unknown_distortion.cpp skipped); banner note reworded in 178 files; full verify of all 11 libraries 0 / 0, imports.json byte-identical. 323f258d deleted the machinery (also trial.py, trial_all.py, refresh_expected.py, mkspec.py); 9eda2a30 the docs (CLAUDE.md, conventions.md, workflow.md fix loop and traps, library-matching.md §7, READMEs).
- **§3.3** (builder): 7cf943ae importer.py split into libdefs.py, vc6lock.py, ledger.py, verify.py, report.py, importer.py a forwarding shim; 1ed1517c docs/data/imports.json becomes docs/data/imports/<lib>/ (1,714 shards; RECONSTRUCTED's 976 descriptions in them; `ledger.py export` equals the old file, stored counts equal the computed ones), consumers on `ledger.load`, full verify 0 / 0 with every shard byte-identical after it; c7ca0c35 docs and `ledger.py describe`. 69 tool tests pass.
- **Verify nondeterminism (trap filed, workflow.md §3.0):** one full verify credited 10 wwaudio/sound3dhandle pairs (ListenerHandleClass 0xA029B0-0xA02C00) with no text change; a library and a full rerun gave the baseline again.
- **Harness at the handoff (D182):** at c7ca0c35 (tools/agy/poc_check.sh, CHECK_HARNESS=1; the next commit is this log only): the POC links (10 known unresolved) and runs 40 s (the sizzle movie plays, shots at 60 s / 120 s); clienttest 103 checks, 0 failed (2654 trace lines); udpreplay alex3 26106 messages vs 26078, 0 of the reference's undelivered; handshakes 54. A first try was stopped by Claude Code for low host memory; its relative log path also wrote nowhere (poc_check.sh cds into its worktree: keep the default log).
- **Items 2-5** (one builder each for 2+5 and 3+4, the user's go-ahead after the D182 check): 046ebbc0 item 2 (single bring-over takes the target's side on generated files and regenerates; `wt.py rebase ID [--onto B] [--continue]`; rebase_gen.sh calls it); ef2a99fe item 5 (`wt.py remove` refuses unlanded commits without --force; `wt.py list --unlanded`, also in the heartbeat and the drain checklist; landed = on master / a run branch, the same author, author time and subject, or patch-equivalent; 4 unlanded today: CC1, HF2, RS1, pins); cbbe5b33 item 3 (a landing replays onto run-branch commits that touch none of its paths and no generated file, else refuses naming them); 89922f6d item 4 (`wt.py new C --base wt/P` records the parent; bring-over refuses C before P; `list` marks "parent landed: rebase"; `rebase C` replays only C's commits). 88 tool tests pass; the regeneration in a real rebase / landing has run only with the verify stubbed.
- **Item 6** (69c900c0, 520de67a): bring-over's pre-landing gate. (a) `tools/vc6/standins.py check [--rev A..B]`: a new app definition (or new pair) that a hand stand-in (poc_standins.cpp, poc_world*.cpp, poc_gadget_*.cpp, app_stubs.cpp, client_stubs.cpp) still defines refuses; over the 234 commits of PRs #168, #170-#173 it refused 5, 4 real (later fixed by hand) and 1 false (`Unknown_731FA0`, client_lego_root.cpp vs client_stubs.cpp:82; `// standins: keep` exempts one). (b) `tools/vc6/linkgate.py check`: links clientpoc and clienttest in the scratch worktree when app/, stubs/, programs/clientpoc/ or tests/clienttest/ changed; refuses on LNK2005 or an unresolved symbol not in `tools/vc6/link_baseline.json` (the POC's 10; refresh with `--write-baseline` when the set changes on purpose); `--no-link` skips it. Adds 2-5 min to an app landing. 107 tool tests pass.
- **.work/pseudo emptied, rebuilt:** this run's first `run_branch.py cleanup` (18:27) removed old worktrees with plain `git worktree remove`, which deletes .work/pseudo through the junction; cleanup now uses wt.py's drop_worktree (ef2a99fe). Rebuilt with `pseudocode.py --all`: 29,804 of 29,817 starts, `--check` clean.
- **Hosted verify on #174:** marking it ready started the service with master's tools; it crashed twice on the missing imports.json (no verdict posted), after the coordinator had released its two VM leases by mistake (`importer-<pid>` with no holder pid: check the pid before releasing). #174 is back in draft.
- **Merged:** PR #174 as ddba2306 (2026-11-08 00:38 PST) by the user. The hosted verify could not judge it (master's tools read docs/data/imports.json; it crashed four times, posting nothing), so the user ran `verify_pr.py 174 --pool 6 --approved --no-post` from the run branch: success, +0 pairs, 0 lost, NOT EXACT 624 -> 624, all 11 libraries, test merge 7136ea102; posted `vc6-verify` by hand with `gh api .../statuses/<head>` (master's ruleset requires `checks` and `vc6-verify`) and merged. CI first failed: six item-4 tests called `wt.py new`, whose junctions use `cmd /c mklink`, absent on CI's Linux; a3ae8405 stubs `furnish`. The verifier checkout moved to ddba2306 at the next scheduled launch. D182 rerun at 68450ecc: as before.
- **Waiting on the user:** two coordinator choices to confirm: libs_touched still picks libraries from changed importer.py / libdefs.py lines (flag changes need a verify); library fixes no longer add a library-matching.md §3.6.1 row (the `// EnB:` blocks replace it). Four unlanded branches (`wt.py list --unlanded`): CC1, HF2, RS1, pins: land or drop.
- **Next session:** §4's POC world entry item and the near misses, with the new landing tools (the first real `wt.py rebase`, regenerating bring-over and link gate on real data).

### 2026-11-07 (14:05 PST, day): D203-D210 carried out; the POC's world view past the loading screen, the player's ship drawn as retail's (50 draws on 18 transforms), the radar panel, the orbitals, the real scene and lights; +338 pairs over the run's baseline, 0 lost outright beyond D203's three

- **Run** run/2026-11-07 (PR #173), the user's goals: weekly usage 66% by 16:00 (60% at the start, 65% at the end), and at 10:25 the reset agy window spent in full (it ran out at 12:35: ~9.8M Flash tokens over eight items, about 1.0-1.2% per 100k). Plan log `.work/run-2026-11-07/plan.md`. Claude builders: IR3, GR3, GD2, GD3, CM2, WE2-WE9, TG3, NM1, GN1, GD4, HF1, HF2, AF1, RT1; agy (Flash): A1-A8.
- **Decisions:** D203 (coordinator: attempts.csv rows, a workflow.md 3.0 rule, the three in accepted-corrections.json when a batch landing dropped them); D204 / D205 (CM2: the six CameraManagerClass stand-ins in camera_manager.h, sclient.cpp on CameraModuleClass::Get_Signal_Map, 0 / 0 each); D207 (GR3, clientpoc.py's self-exit); D208 (GD3: UIBackGadget, unknown_674260.h folded into gd_uiback.h); D209 measured (IR3) and investigated at the user's request (NM1): P-IR3-1; P-GD3-1 investigated (GN1: two classes, 0x60 / 0x68 bytes) and decided as D210 (GD4: BoundedUIBackGadget). D206 waits for aux_roots' repad.
- **POC world entry (the user's item, SClient::Unknown_750B60):** 0x750B60 is the incapacitated test, not the loading gate: START drops the loading view as retail does; the "map on top" was the login's one-off splash left in the back buffer (space mode clears no colour) over an empty backdrop scene (WE2: backint.cpp, BackInterfaceClass, puts SERVER_PARAMETERS' backdrop in). Then: the chase camera 0x79BFC0 and modules 0x79C4A0 / 0x79C8E0 (WE3, the ship behind the camera; a gen Pre_Render answering false had hidden every hooked model); orbitalmanager.cpp (WE4: the Sun and the Galilean moons draw; Jupiter itself needs a CREATE + PLANET_POSITIONAL_UPDATE that the replay never sends: antprox coverage); co.h's AccelClass (WE5: an uninitialised stand-in rolled the ship 188 deg; the camera matched retail to 3 decimals), enbscene.cpp's planet day / night, the render hook 0x6BB7E0; the lego factory 0x7294D0 and LegoSplitStruct (WE6, the ship's parts); enbscene.cpp's MainViewSceneClass on ProjSceneClass (WE7: the POC light gone, the ship lit by mainview's +0x144 lights from OrbitalManager); client_lego_root.cpp (WE8: the ship's 50 draws on 18 transforms, group for group as retail, wings included; Init_Bone_Maps / Shutdown_Bone_Maps by name). Shots: WE2-090018, WE3-093842, WE5P-111307, WE7-122821, WE8-124356 (.work/poc/shots, or the builders' worktrees' .work/poc/shots). Sector draws: retail ~170, POC ~60 at WE7: the planet (data), the radar, target box, left bars and chat window (stand-ins).
- **Other app work:** TG3's five triage runs (money.cpp's operators, ui_popup_browser.cpp, circbuff's five, ui_starbase's lights, unknown_78a910.cpp the starbase avatar, PROVISIONAL), agy A1 (unknown_root policy helpers +10), A2 (bridgesounds.cpp +3), A4 (rs_eff_p.cpp +33), A5 (the camctrl stubs of states 3, 7, 9, functional), A7 (ui_popup_browser's dtors +4), A6 + AF1 (money.cpp's rest +41; MoneyClass's member declarations behind `__MONEY_MEMBERS`: with them visible aux_roots' pad lost 8). A3 and A8 landed nothing (A3: COMDAT copies tied to non-exact callers; A8 stopped on the agy 429).
- **Landing:** generated-file conflicts on almost every landing (imports.json); branches built on another builder's unlanded branch carried its commits again (rebase `--onto run <old tip>` the own commits only); two refusals by the coordinator's slips (a progress.md commit during a landing; a hand rebase taking the run's side of imports.json without regenerating). The importer lock queued 5-15 minutes per verify with 5-7 builders. Health: the POC link broke twice on landed code (MoneyClass stand-ins in three places, HF1; poc_world.cpp's Unknown458C10Class signature after rs_track.h, HF2) and clienttest once (shiputils / ui_talkt compiled twice, HF2).
- **Harness at the handoff (D182):** at 13d234bc (tools/agy/poc_check.sh, CHECK_HARNESS=1): the POC links (10 known unresolved) and runs 40 s; clienttest 103 checks, 0 failed (2654 trace lines); udpreplay alex3 26336 of 26465 first sendings, 7 of 8 sets; handshake 54. poc_check.sh now leases its VM before clienttest (it had ssh'ed to a stale IP).
- **Late results:** WE9 (ui_scan.cpp UIScanClass, the radar panel TSI08A: 4 exact, 5 NOT EXACT; +43 with D203's three back; POC draws 92 -> 114, shot WE9-133023 frame_320000); RT1 (co.h's +0xB4 is RefCountPtr<ClientLegoRootClass>, 0 / 0, and the stale Unknown458C10Class stand-ins that broke the POC compile and clienttest); HF2 duplicated RT1's fix, not landed (wt/HF2 kept). App 12,373 -> 12,544 in tree before A7, which landed last (8f4468ad), after the harness check.
- **Waiting on the user:** P-IR3-1 (V7d: +82 / 0 lost; recommend adopting it), the move of 0x68FB60 / 0x68FC50 / 0x68FC80 (P-IR3-1 (b)); `/accept-d66` on PR #173 for D203's three if the hosted check lists them; the merge.
- **Next session:** §4's POC world entry item (the HUD stand-ins, the planet's data), then the near misses.

### 2026-11-07 (06:30 PST, night): the POC client enters the world; galaxy_map_render / _robj, the camera (manager, modules, ten controllers), rs_list, ui_mesh, kv_encoder and neighbours, skillnam, time_mgr; app 12,373 in tree, +1,728 pairs over the run's baseline (+493 at the evening's close), 0 lost outright

- **Run** run/2026-11-06 (PR #172), continued from the evening; goal the user's: weekly usage at 56%, raised to 60% at 23:35 ("to help with" world entry), by 07:00 (54% at 23:35, 60% at 04:32). Plan log: `.work/run-2026-11-06c/plan.md`. Builders tonight: KV1, RD1, WE1, SN1, GM3, KV2, CM1, RS1, UM1, GM4, UP1, CS1, CC1 (all Opus).
- **POC world entry (WE1, the user's interest; memory replay-world-login):** login, Karen, Enter, GLOBAL_TICKET, the real MASTER_JOIN and LOGIN packets, the redirect, the sector connection, START / START_ACK; the main view draws space mode under the cockpit HUD (gutter, Warp, both shortcut bars) and the client stays in `SClient::Do_Frame` 90 s without a crash (shot `.work/poc/shots/WE1-010334/frame_344000.png`). The first crash was a gen null global: 0xC404D8 is `WWAudioClass::_theInstance` and the ctor's +0x19A5 its `m_Unknown19A5` (public in WWAudio.h's importer patch). The loading view's galaxy map stays on top until `SClient::Unknown_750B60` answers; no ship draws. RS1's rs_list stopped rs_track.cpp(876)'s per-frame `!primary`. The POC's link broke with UM1's ui_mesh.cpp (poc_world.cpp's UIMeshClass block): first item of §4.
- **New files, by client evidence (`__FILE__` unless PROVISIONAL):** projscen, kv_encoder, kv_acc, kv_time_adds (KV1, +162, several PROVISIONAL); radar_data, starmap_data, nav_list_builder's rest (RD1, +52); skillnam, skill_ability_names complete, time_mgr (SN1, +37); ui_chat_panel_base and WE1's world path (+15 plus functional code); galaxy_map_render 0x7A6020-0x7B2B30 (GM3, +148), galaxy_map_robj (GM4, +25); accel, delta_visitor (KV2, +15); camera_manager, cammod_chase, cammod, two controllers (CM1, +37 functions); rs_list, unknown_45d840, unknown_763e00 (RS1, +99); ui_mesh (UM1, +87); ui_proc, observer (UP1, +38 pairs); the state machine 0x799E40 and the warp controller functional, not exact (CS1); the camctrl_* controllers for states 1, 3-11 (CC1, +69 alone, +118 measured on the merge with CS1's retyped slot +0x08: states 1 and 10 fully real, 4, 5, 6, 8, 11 working with functional helpers, 3, 7, 9 still reach stubs 0x795C80, 0x794A90, 0x796440 / 0x796920). Counts are each builder's own; the measured total is in the title.
- **Landing:** builders based on another builder's unlanded branch (RS1, UM1, GM4, UP1, CS1, CC1) replayed that builder's commits on a plain rebase: landed with `.work/coord/rebase_onto.sh` (ONTO = the old tip) or as one net-diff commit on a fresh worktree (RS1b, CC1b) when their own commits conflicted. WE1 hand-edited wwaudio/WWAudio.h: moved into its importer patch. RS1 and UP1 lost nav_list_builder's 0x7B7EF0, 0x7B8ED0, 0x7B8F10 outright: 0x7B7EF0 is exact only with the exact text of the headers nav_list_builder.cpp includes (P-RS1-1); both kept those headers byte-equal and landed with 0 lost. clienttest broke three times on landed code (KV1's real Add against a stand-in, 12cdd42e; KV2's stage edit asserting the removed stand-in, 8d2a9124; CM1's real 0x79B2B0 on a NULL CameraManager, CS1's fake manager).
- **Harness at the handoff (D182):** see the last plan-log line; clienttest 103 / 103 equal to expected.txt, udpreplay alex3 26336 of 26465 first sendings, 7 of 8 sets, handshake 54 at 078ccdcf.
- **The coordinator's slips:** a `--split` claim repeated after a granted one (refused, harmless); read a two-branch landing log as both refused when CM1 had landed (corrected within minutes); an apostrophe in importer.py's patch text broke the file once (reverted before any commit).
- **Waiting on the user:** P-RS1-1, P-CM1-1, P-CM1-2, P-KV1-1, P-KV1-2 (§3); `/accept-d66` on PR #172's head if the hosted check lists the evening's D66 entries; the merge.
- **Next session:** §4's POC world entry item (the link, then 0x750B60 so the map drops and the ship can be looked for), then the near misses and leads.

### 2026-11-06 (16:55 PST, afternoon): kerneltest builds again, the data audit's first pass, 30 new app source files from the triage's leads; app 10,560 -> 11,265, +1,373 pairs, 0 lost outright

- **Run** run/2026-11-06 (PR #170, from master b9d8203b), goal the user's: weekly usage at 50% by 17:00 (42% at the start; 50% at 16:45). Plan log: `.work/run-2026-11-06b/plan.md`. Verify at 140d2c9c against the baseline: gained 1,373 (749 shared, 535 short at known addresses), 9 tie-breaks, **lost outright 0**, 5 D66 (v) moves and 21 shared-holder entries, all TE1's (below). Replay clean.
- **Harness at the handoff (D182):** clienttest 103 / 103, trace equal to expected.txt; udpreplay alex3 the same figures as this morning (26336 of 26465 first sendings, 7 of 8 sets); handshake 54, all at 140d2c9c. Link and run: kerneltest as above.
- **kerneltest (KT1, 66119f58):** builds and runs, 81 of 81 rerun by the coordinator. Two lines in taskstest.cpp; the BINKMovie and LNK2005 errors were fallout.
- **Data the pairs can't see (AU1, AU2):** a byte audit of 481 tables and 371 float constants against the client (`.work/au1/tablecmp.py`). Fixed: `MusicTypeNames` 0xBAF63C reversed after its first entry, `UIAvatarCustParts` 0xB7A324's three 15-character names, 1e-5f at 0x8ADB20 (three comparisons), 0.0001f widened at six sites. All read from the client's bytes by the coordinator; AU2's "exact double absent" check used wrong bytes, redone correctly. P-AU1-1 proposes the audit as a tool.
- **New files, placed by client evidence** (the triage hint was a lead; every file below has its __FILE__ or boundaries in its notes): galaxy_map_pip (GP1, +19), map_pip, galaxy_map_focal_point (MP1, +27), ui_mfd (MF1, +85), ui_mfd_extended_context + _harvestable + _strings, ui_mfdm (MM1, +111), verbmanager (VB1, +34), ui_verb (VB2, +84), chat_window, chat_window_history, unknown_67d430 (CH1, +135; CH2, +37), pip_scene, starmap_pip_support (PS1, +95), ui_scut_gadgets (SG1, +43), ui_slot_scut (SL1, +39), ui_starmap (ST1, +43), gd_attrb_skills (AS1, +43), gd_slot_data (GS1, +46), skill_render (SK1, +28), slot_data_render (SR1, +49), target_find (TF1, +23), ro_proxy (RP1, +142), ro_offset (RO1, +68), gd_text_editor (TE1, +70), ui_talkt_space (TS1, +28), ui_talkt (TK1, +64), stredit's rest, target_generator_summary (SE1, +17), inv_render's start (IR1, +35 verified alone). Counts are each builder's own, many at shared addresses; the total above is the measured one. XR1 put gd_attrb_skills on the real headers (+1).
- **Client facts:** VB1 and VB2 confirm 92's Drops (+0x10) / Adds (+0x20): a drop greys its button. SClient +0x12A4's class was misnamed UIStarmapClass: now TargetingClass (ST1, NAME 2), base TargetFindClass (TF1). ProxyRObj's Cast_* / Intersect_* call their own slot, not the proxied object's (kept: exact). 0xB9F7AC is target_find.cpp's, asserts.txt attributes it to starmap_pip_support.cpp.
- **The hint's boundaries were wrong more often than its file:** 0x67DB40 is not chat_window (CH1), 0x7C3F10-0x7C4211 not starmap_pip_support (PS1), 0x671300-0x672690 not gd_slot_data (GS1), 0x6A7420-0x6A7B50 not skill_render (SK1), 0x658090 / 0x6580A0 not ui_verb (VB2). `<string>`'s initialiser at each object's end (CH1) settled most.
- **Landing (workflow.md §3.3, the bullet of that name):** per-branch landings took 20-30 minutes behind the lock, so the coordinator batched: eight branches on one verify, +561. A batch lost `ui_group` 0x597080 outright where no builder had: order-only noise from a header state; LB1 swapped the compare's operands, stable across five header states. clienttest broke twice on landed code (HF1, one C2027; HF2, the real 0x64EED0 on a fake object), both fixed in tests / clienttest.py with expected.txt unchanged. `wt.py bring-over` refuses TE1's moves, so the last batches fast-forwarded after their own verify, replay and an empty `lost outright`.
- **The coordinator's slips:** removed CH1's worktree before reading a failed landing's exit (branch intact, nothing lost); overwrote an older `.work/coord/hc.sh` unread.
- **Host:** cpptools (VS Code's C++ extension) held 10.2 GB at 13:17 and memory fell to 0.8 GB free; it was gone by 13:30.
- **Waiting on the user:** `/accept-d66` on PR #170's head for TE1's 5 moves and 21 shared-holder entries, `/verify-approved` if the Python changes need it (tools/harness/clienttest.py, HF1 and HF2), then the merge. P-AU1-1, P-LAND-1 (§3).
- **Not run:** the POC, on any of this code (§4). Claims: ranges granted to builders whose work landed end with the PR.
- **After the PR (17:50, local commits on top of 0dbd837, for a PR of their own once #170 merges):** D201 and D202, the user's. `tools/re/datacmp.py` (DC1, 09921b13): first full run 739 of 932 symbols compared, 3 mismatches; it is run when wanted, not per run. Two of the mismatches were real and in this afternoon's exact ui_mfdm.cpp: 180.0 at 0xAF3BF0 where the source had 90.0, and 0.0001f widened at 0xAE7850 (c035711f, read from the client and the rebuilt object). `wt.py bring-over A B C..D` (LD1, 7dc74f7b): one verify over a batch, the D66 loss rule for batch and single forms, `--resume` after a hand fix; `rebase_gen.sh` passes `--lock-wait`; tested on throwaway branches with real verifies, `tools/test_wt.py` passes; `.work/coord/land_*.sh` are superseded. The single form keeps its 3-way merge over a dirty target (no work lost, conflicts refuse) where the batch form refuses one: LD1's call, kept. These tools have not yet run on a real run's branches.
- **Next session:** the POC link and replay over this code (§4), then §4's leads; `.work/triage/plan.md` has 33 runs left.

### 2026-11-06 (10:55 PST, morning): chartemplate.cpp whole, D198's message names, EA's final data proven and the POC shows EA's six classes; +48 pairs, 0 lost outright

- **Run** run/2026-11-06 (PR #168, from master 769dc288), builders CT1, RN1, EA1 and CARD1. Plan log: `.work/run-2026-11-06/plan.md`. Quiet-tree verify at dad1b5a6:
  app 10560 in tree, +48 vs the baseline, 0 lost outright, 1 corrected (D197, PR #169 merged), 37 moves and 8 shared-holder entries, all D198's file renames.
  Harness at dad1b5a6 (D182): clienttest 103 / 103 trace equal; udpreplay alex3 the same figures as CT1's run (26336 of 26465 first sendings, 7 of 8 sets), handshake 54.
- **Client-exact class screen (CT1, EA1):** chartemplate.cpp whole, all exact, with chartemplate.h (+38; 2c8b5e84 D197's patch, +10; 1452406b the ui_class flag tables 0xB7DC8C / 0xB7DC98 at the client's bytes; f7b6c290). The three hidden classes are the client's own bytes, NULL names and flags. Net-7's memory patch undoes them and its data adds the buttons: "retail shows nine" (my report during the run) described Net-7's data, not EA's.
- **EA's final data, without installing (EA1):** `eandb_demo.exe` (2002, Wise, unpacked by `.work/eadata/wise.py`) plus `enb-up.exe` (RTPatch through its own DLL on pool VM enb-vc6-01: 1281 patches, 0 ignored, 0 invalid) gives `.work/eadata/ea2004/`. Against EA's manifest of 2004-12-28: 1177 of 1187 files hash-exact, rechecked independently by `.work/coord/check_ea1.py`. Not proven: FA_PUB6.ini, fa_ptnews.ini, orbital4025.ini, dimple.dll (Castanet never updated them, so the 2002 bytes); fa_opt01a.ini, rs.ini, sounds.ini, mixfile_art_19.mix (same size, hash differs, unexplained); RESULTS.INI (local output); enb.exe (missing). Details in `.work/eadata/ea2004_provenance.tsv`.
- **D199, D200 (the user):** 249f8524 stays the target though it is EA's 82663b2f plus Net-7's URL edits. `C:\EnBDevelopment\ClientPOC_EA` is EA's set beside ClientPOC, used with `clientpoc.py --ea --instance NAME` (6fd9ac35). Copied from ea2004: 1015 files, 0 differing; three key files rechecked against the manifest.
- **The result, seen in the POC:** the last-built POC exe over ClientPOC_EA, antprox /REPLAY, `.work/ct1/in_class.txt`: one back-buffer shot, frame 300000 (`.work/poc/shots/EA1-105041/`), shows Enforcer, Tradesman, Sentinel / Warrior, Defender, Explorer: six buttons, the three absent, no code change. Login, character select and the class screen ran without a crash on EA's authlogin.dll; `combo_ffactory.cpp(101)`'s FAIL_IF fired x25 (x29 on ClientPOC in CT1's run, so not new). Only that path was run: the rest of EA's data, including sounds.ini and art_19, is untested.
- **D198 (RN1, 7082af70):** Message_Debug / Info / Warn / Error / Stat / Common (NAME 5), Message_Critical, G_Assert_Report, Fail_If_Report (NAME 2), g_assert.h/.cpp, message*.h/.cpp and the message classes. app 10560 = 10560, no lines moved.
- **Tools:** the progress card's caption split in two (CARD1, d41587cd). Traps filed in workflow.md §3.
- **Waiting on the user:** `/accept-d66` on PR #168's head for D198's moves, then the merge. P-EA1-1's remaining part (§3).
- **Next session:** kerneltest's build (§4, the first item below it). Game data never goes in git: ClientPOC_EA and `.work/eadata/` exist only on this machine.

### 2026-11-06 (04:30 PST, night): the expression library (10 files), the item examination window (7), ui_starbase / ui_friends / ui_ptrade / ui_ping / ui_playeropt / avatar_pip / ui_analyze / ui_attrb; +870 pairs, 0 lost

- **Run** run/2026-11-05-night (PR #167, from master ab992dba), 15 Opus builders (ST1, EX1-EX4, IE1 / IE2, FR1, PT1 / PT2, PG1,
  CP1, AP1, AN1, AT2) and 3 Sonnet (HC1-HC3) in the shared tree, one to three at a time; Claude subscription only. Items: the triage
  plan's runs naming files not in the tree (`.work/triage/plan.md`), each builder continuing into its object's free
  neighbours (claims recorded on the PR). Weekly usage 36% -> 42% (the user's goal 42% by 07:00; window closed at 41% at 02:18, reopened at 02:58 for AN1 / AT2 as
  nothing was running; 42% at 04:18);
  ~0.35% of the week per Opus builder-hour. Plan log: `.work/run-2026-11-05-night/plan.md`. Quiet-tree app verify at HEAD:
  10529 in tree, +870 vs the baseline (+8 tie-break, +360 shared), 0 lost, 0 lost outright, 0 moves.
- **The expression library (EX1-EX4, +346; app/shared/expr/):** expr_math_parser_impl.cpp, expr_math_tree.cpp,
  expr_math_parser_factory.cpp, expr_lexer_impl.cpp, expr_lexer_match_list.cpp (SGI hash_map), expr_math_lexer_factory.cpp,
  expr_lexer_matchers.cpp, expr_math_token.cpp, expr_math_float.cpp, expr_math_int.cpp, with their headers (expr_math_lexer.h /
  expr_math_tree.h real now; expr_math_eval_impl.h / expr_math_builder.h named by the client's __FILE__). 0x4C4980-0x4D42C0
  all exact but 9 (§4).
- **The item examination window (IE1 / IE2, +162):** ui_item_examination.cpp, _options, _attributes, _description, _title,
  _property_router, _specials; declaration-only ui_slot_info.h / ui_dynamicwindow.h / dynamic_window_icon.h; partial
  item/client_item_property_option / _attribute / _special.h. Row classes wait for dynamic_window_toggle and gadget 0x6686F0.
- **UI windows:** ui_starbase.cpp (ST1, +42: the starbase lights editor; the rest waits for P-ST1-1), ui_friends.cpp (FR1, +39),
  ui_ptrade.cpp (PT1 / PT2, +25 own: all exact but 0x5E2CE0; the TRADE 31 handlers landed with clienttest checking the real
  ones), ui_ping.cpp (PG1, +30, all exact), ui_playeropt.cpp (CP1, +30, ui_friends' twin, all but 0x5D9D10), avatar_pip.cpp
  (AP1, +12), ui_analyze.cpp (AN1, +15 own: ui_manu's near-copy), ui_attrb.cpp (AT2, +36: the skill panel; the
  attributes panel left).
- **Harnesses (D182):** HC1 found clienttest broken by FR1's real 0x5913E0 (LNK2005 against a stand-in): HC2 fixed it
  (97949a2f); PT2 replaced the TRADE 31 stand-ins (3490538c / 9572676a) and stubbed money.cpp's operators for clientpoc
  (84a95404: 24 -> 21 unresolved). HC3 at ef68e0c1: app 386/386 (one VM-sync flake on the first build), clienttest 103 / 103 trace equal, udpreplay alex3 ok, handshake 54/54, clientpoc 21 unresolved; AN1 / AT2 after it added no tests/ stand-in addresses.
- **Proposal for the user:** P-ST1-1 (§3: a duplicated ctype id initialiser flips 0x648380 to 0x646120 when ui_starbase.cpp's
  range moves; recommend accepting it as a D66 non-loss). Interim placements (D137, the coordinator's; listed in §4):
  ui_item_examination_attributes / _description / _specials.cpp, expr_lexer_matchers.cpp, expr_math_token.cpp,
  UIStarbaseLightsClass in ui_starbase.cpp, UIPTradeClass in sclient.h, ui_friends.h, ui_analyze.h. Traps filed in workflow.md §3.1 / §3.4 /
  §3.5 (one bullet per report). Section 4 gained one item per file with what is left.

### 2026-11-05 (21:45 PST, evening): PR #163's vc6-verify fixed: 0x6209D0 back in ui_ship_cust, D196 (objmatch's chained range) brings 0x620CA0 back; PRs #163 / #164 / #165 merged

- **Why #163 failed:** 13 lost against master: 11 D66 moves and 2 outright (ui_shipcust 0x6209D0 / 0x620CA0), false
  pairs master held while ui_ship_cust and ui_shipcust shared one map type. The coordinator had accepted them under
  D66 (iii) during the run (`--accept`); that ruling is the user's, and the verify service passes no outright loss
  (ruleset "Protect master (D148)" requires vc6-verify, no bypass; github-plan.md 4.5.5).
- **0x6209D0** (`_Tree<..., StarbaseShipCustGadgetStruct>::_Min`, called out of line from 0x61A4D0): SC3 (Opus)
  rewrote 0x61A4D0's group-0 loop (`while` with `it++` last, 4 dead size() reads; c3bd14d8), now in ui_ship_cust.
  Also 0x61A4D0 0.52 -> 0.76, ui_shipcust's twin 0x624270 0.46 -> 0.79, 0x61F250 0.34 -> 0.78, 0x61BD80 0.54 -> 0.64,
  0x619470 0.34 -> 0.49, +1 shared 0x55D8A0 (b745aeed); quiet-tree verify f59aaf04.
- **0x620CA0** (`<string>`'s guarded `std::ctype<unsigned short>::id` initialiser, one byte-identical copy per
  includer): no include was missing; objmatch's D114(b) range stopped 0x1000 short of it, after ui_ship_cust's map
  copies. D196 (the user's): the widening chains upwards through COMDATs a file alone is exact at (SC4; the two-way
  first version lost ui_shipcust 0x620CA0 / 0x628E40 on master's pre-split tree, RW1). Landed in three PRs, in order:
  #164 (accepted-corrections.json: ui_shipcust 0x620CA0 a decided loss, D196), #163 (+438, the user's `/accept-d66`
  for 12 moves), #165 (objmatch.py; full verify against a1a1d1dd: app +84, ww3d2 +7 shared, 0 lost, 0 moves;
  0x620CA0 in ui_ship_cust, ui_shipcust's own 0x62A6F0; app's tie-break by callers 433 -> 171). master ab992dba.
- Builders: SC3, SC4 (Opus), RW1 (Sonnet); claims ended with #163. The verify service once failed "compile errors?"
  on host memory (SC4's stopped verify kept two VMs leased; the service needs 6 GB free). Traps filed in workflow.md
  §3.1 / §3.4 / §3.5. Cleanup: worktrees rw1 / sc4 / corr removed, 21 merged branches deleted (wt/pins kept: a
  commit of its own; remote `claims-state` listed, not checked).

### 2026-11-05 (14:51 PST, day): avatar.cpp's out-of-line helpers explained (D195's unref.py), ui_ship_cust's ctor / dtor, the character info window's five files; +436 pairs, 0 lost outright

- **Run** run/2026-11-05-day (PR #163, from master 217fd903), 17 Opus builders (AR1-AR4, SC1 / SC2, BF1, LD7, SB2-SB4, TB1 /
  TB2, IM1, GS1, AT1) and 5 Sonnet (HC1-HC4, UR1) in the shared tree; Claude subscription only. The first two items (avatar.cpp's
  retypes, ui_ship_cust's ctor / dtor with decal.h) ran in series (shared headers), then three builders at a time. Weekly
  usage 27% -> 35% (the user's goal 35% by 16:00, reached 14:47; the window reopened twice at 34% for short items);
  ~0.5% of the week per Opus builder-hour. Plan log:
  `.work/run-2026-11-05-day/plan.md`. HEAD's imports.json: +436 vs the baseline, 0 lost outright (accepted under D66:
  0x6209D0 / 0x620CA0, false matches exposed by ui_ship_cust's own map instantiation, (iii); 0x618500 and avatar's copy
  of 0x6A2610, (i)).
- **avatar.cpp (AR1-AR4, ~+66 with nlp; copy ctor 0x77C8F0 via a pure-virtual base of the chat stream, avatar.h's pads dropped):** BodyObj / Unknown0C0[2] retyped as the client's RefCountPtrs; the out-of-line
  ??_G / clear / erase in 0x77C080 / 0x782200 / 0x784700 come from unreferenced members VC6 auto-inlines into callers
  (0x781C50, 0x781B20 / 0x781B50): with them in the tree AR1's interim inline_depth(0) went; ctor 0x77B870 / dtor 0x77C080
  exact; PlayerNLPClass's ctor / dtor out of line in nlp.cpp; 7 near misses left. D195 (P-AR2-1, the user): `tools/re/unref.py`
  lists a file's unreferenced members not in the tree (UR1, bd7bab67).
- **ui_ship_cust.cpp (SC1 / SC2, +83; SignalMap's connect<> as an inline layer):** ctor 0x6181B0 / dtor 0x6186A0 exact, 27 exact; SBaseViewUnknown1A0Class ->
  StarbaseShipCustomizeInterface in ui_ship_cust.h; decal.h's inline copies now emitted by ui_ship_cust.cpp (shared with
  ui_shipcust.cpp's identical COMDATs, nothing lost); 0x618CA0 is slot +0x54, not the ctor.
- **The character info window (BF1, TB1, TB2, IM1, AT1, +107; attrb Init 0x549AA0 exact):** ui_buff.cpp on gd_buffgadg.h; new ui_cinfo.cpp (UICinfoClass),
  ui_attrb_skills.cpp, ui_missn.cpp, ui_faction.cpp, each placed by the client's own strings (triage's hint was wrong for
  ui_cinfo); interim unknown_674260.h; Unknown5BB320Class::Mesh -> InterfaceMesh (the client's FAIL_IFs, conventions.md §5).
- **sbaseview.cpp / mainview.cpp (SB2-SB4, +15 and 13 tie-break):** 0x6A2120 / 0x69E6E0 / 0x69EF00 / 0x69DC80 / 0x69DFC0 /
  0x6A1C90, Init 0x69B5E0, the interface switcher 0x69F8F0, 0x69F710 and mainview's Init 0x50BA60 exact (two LIMIT REACHED
  rows cleared by `Get_Client()` in constructor arguments); ViewClass +0x18 a bool; MainViewUnknown1E4Class = UIPTradeClass;
  interim unknown_490900.h; UITalkTreeClass in sclient.h (interim until ui_talkt.h); UIManuClass's stray pack(4) dropped.
- **land.cpp (LD7):** no pair; 0x46F120 1784 -> 688 and 0x470F80 2298 -> 2042 masked rows, forms in docs/attempts.
- **gd_slider.cpp (GS1):** 0x66F330 / 0x66EF00 exact (18 of 19; +2), 0x66FD80 parked 0.59.
- **Harnesses (D182):** HC1 found clienttest broken by the ui_ship_cust rename (the real 0x61F250 on the test's 4-byte fake;
  money.cpp's operator>=): HC2 fixed it (fd2ddbf8; the test no longer checks 0x61F250's arguments); HC3 fixed SB2 / SB3's
  fallout (c79cd2d8: UIPTradeClass redefinition, GadgetClass void stand-ins, expected.txt's UITalkTreeClass line). HC4 at the end (5f66efb5): clienttest 103 / 103, trace equal; udpreplay alex3 ok, handshake 54; a final quiet-tree verify added the D188 shorts 0x462E30 / 50 / 70 in six files (bb6a86cd, +18 shared, 0 lost, replay 0).
- Interim placements (D137, the coordinator's): avatar.h's `Unknown_Block_Value`, 0x782FF0's raw tail, unknown_674260.h,
  unknown_490900.h, UITalkTreeClass in sclient.h, Unknown62D1F0Class in ui_attrb_skills.h. Traps filed in workflow.md
  §3.1 / §3.7 / §3.8 (one bullet per report). Section 4 trimmed to what is left.

### 2026-11-05 (06:30 PST, night): character select and creation toward exact; the class screen's effects and slider in the POC; D193 / D194; +203 pairs, 0 lost outright

- **Run** run/2026-11-05 (PR #162, from master 538199c6), 20 Opus builders (CS1-CS20) on disjoint files in the shared tree,
  one Opus research pass (RS1), two Sonnet harness passes (HC, HF); Claude subscription only (no API-key or agy builders).
  Weekly usage 19% -> 27% (the user's target 28-29%); ~0.7% of the week per Opus builder-hour. Plan log:
  `.work/run-2026-11-05/plan.md`. HEAD's imports.json: +203 pairs vs the baseline, 0 lost outright (moves and D66 (i)
  shares named in the commits).
- **Files:** ui_shipcust.cpp 43 -> 7 NOT EXACT (CS3 / CS7 / CS9 / CS13: Unknown620D20Class is ShipCustomizeInterface's
  second base, by-value Vector3 / Vector2 signatures, while-loop map walks); ui_shard.cpp 3 -> 18 of 20 exact (CS5);
  ui_class.cpp (CS2, CS10); ui_avsel.cpp's window rest exact up to ui_bio (CS2); ui_avatr.cpp / ui_avatar_cust.cpp (CS1,
  CS6, CS17: +20 in the last round, twins' forms ported; 0x5502F0 was a functional misread, now fixed); avatar.cpp
  (CS12 / CS15 / CS18: the file in the client's address order, padded to its `__LINE__`s; the client's RefCountPtr members
  and slot parameters; +39); tsk_login.cpp (CS10); unknown_585920.cpp all exact (CS13); decal.cpp 0x75CB10 exact and its
  interim inlines into decal.h (CS8 / CS19); gd_slider.cpp (CS14 / CS16); new ui_ship_cust.cpp, the starbase buy-ship
  window (CS21, 17 exact).
- **POC (the user's report, RS1):** the class screen lacked the avatar's teleport sparkle and the planet / ship turn.
  Causes: the ease 0x77B7D0 linked as a generated stand-in returning 0 (the angle jumped), and the teleport chain 0x788F90 /
  0x7896B0 / 0x788EF0 (av_tele04, W3DAnimSound.ini) empty or missing. CS12 rebuilt both; the user confirmed the sparkle, the
  turn and the race fade work. CS14's sweep: the only stand-ins called after login were the class screen's skill slider
  (gd_slider, never drawn): rebuilt, drawn (CS16's shot). The full creation flow calls no generated stand-in now.
- **Decisions:** D193 (P-CS1-1: folded short COMDATs credited to every proving file), D194 (P-CS4-1: the same in the caller
  tie-break). D195 (ClientPOC's release exe at handoff) was withdrawn the same night: not a new decision, `clientpoc.py
  --instance` / `--exe` already isolate builders' runs; builders.md's POC rule now states the check once and clientpoc.py
  refuses a missing `--exe` (a9acd2fe).
- **Harness check (D182) at HEAD:** udpreplay builds, alex3 rc 0, handshake 54/54. clienttest first failed to link
  (Unknown_B08C9C, defined only in the POC: 4f94141c), then faulted at GADGET 103: afa1bba5's correct
  Unknown_6603A0(bool, UIViewClass *) callers reached the real gadget.cpp function on the harness's zeroed gadget; d3f654e6
  fakes the gadget's slot +0x24 (the check now logs `6603A0(1)`): 103 checks, exit 0, trace equal.
- **Last builders (CS20 / CS21):** CS20 made four near-exact functions exact (0x785C00, 0x781570, 0x54EAD0, 0x55BFB0); CS21 started app/client/ui_ship_cust.cpp, which turned out to be the starbase's buy-ship window (StarbaseShipCustomizeInterface), with 17 exact; its ctor / dtor take over decal.h's inline copies next.
- Traps filed in workflow.md §3.1 / §3.4 / §3.7 / §3.8 (one bullet per builder report). Section 4 trimmed to what is left.
- **Next session:** after #162 merges, one item: avatar.cpp's parked BodyObj / Unknown0C0 RefCountPtr retypes (0x781410 / 0x782FF0
  block them; 0x7831C0 / 0x782200 wait on Unknown0C0), or ui_ship_cust.cpp's ctor 0x618CA0 / dtor 0x6186A0 (the new file, CS21),
  which take over decal.h's inline copies (a D66 move).

### 2026-11-04 (night): kerneltest links again (81 of 81); build.py builds wwlib again

- **Cause (`/VERBOSE` link):** c759a57b pointed kernel.cpp's Shutdown at `WW3DAssetManager::Get_Instance()`
  (`TheInstance`, 0xBFAEE0); kerneltest.cpp still defined the old `Unknown_BFAEE0`, so `TheInstance` pulled
  ww3d2.lib(assetmgr.obj), whose loaders and textures reach `WW3D::SyncTime`, i.e. ww3d.obj, which clashes with
  taskstest.cpp's WW3D::Begin_Render / End_Render / Unknown_Restore_Device (LNK2005).
- **Fix (tests/ only):** kerneltest.cpp defines `WW3DAssetManager::TheInstance` as its traced slot-0x10 object (Release_Unused_Assets);
  no ww3d2 object is linked now. `kerneltest.py run`: 81 of 81 expected lines in order.
- **build.py:** library builds stopped at wwlib since P-B2's FILE_FLAGS (rawfile.cpp `/GX`, 2026-11-02): one `cl` per
  flag set now. All eleven libraries built (0 failed). No library source changed, so no verify / pairs_cmp.
- Traps filed (workflow.md 3.7). PR on branch `kerneltest-link`.
- **Next session:** after #161 merges, one section 4 item: POC character creation's leftovers, starting with the smallest
  (ui_avatar_cust.cpp:63 declares 0x495FD0 `void`, ro_funcs's is `bool`: retype so it links to the real function, as
  c759a57b did for ui_avsel's 0x496110; check with `.work/coord/pocfull.sh`). The Create_Get item is done (#159).

### 2026-11-04 (evening): P-CGP-1 applied (D192); +58 pairs, +2 tie-break, 1 accepted loss

- **objmatch (D192):** the D100 range round keeps only survivors the object's own exact functions' relocated calls to the
  symbol reach, when they reach any (`obj_called`). ui_cpit's Create_Peek<FontSys> 0x546510 no longer competes with the
  same-bytes Create_Peek<VertexMaterialClass> for 0x584DF0, which stays held.
- **ui_cpit:** 0x584110 (WARP / DISTRESS / SPACE_CPIT) and 0x5845A0 (WARP_CPIT) peek Get_Style's FontSys as the client
  does (Create_Peek 0x546510): Create_Get released a reference it never took.
- **Pairs** (full verify vs d9b9a17b): +58 (app, ww3d2: attrib_dir, client_lego_impl, co_player_relationship, fontmanager,
  ui_line_display, ringobj and others), tie-break +2 (avatar 0x62A5D0, client_lego_impl 0x730090); lost outright 0x780AC0
  (avatar), as the proposal measured and D192 accepts. The proposal's +91 was measured on an earlier base. The CGP
  worktree's patches were gone (worktree removed); both were rewritten from the proposal's text.
- **Verified:** full `importer.py verify --pool 1` + pairs_cmp (above). Not run: clienttest, udpreplay, POC (the ui_cpit
  change is a runtime refcount fix in the cockpit's warp / distress text, not reached by the POC's flow). PR #159
  (branch `pcgp1`, ff0c5213 and this entry) waits for `vc6-verify` and the user's merge.
- **Next session:** after #159 merges, one section 4 item: kerneltest's link failure (ww3d.obj pulled in; `/VERBOSE` link
  to find the symbol), the smallest open item.

### 2026-11-04 (15:45 PST, day): nineteen builders on NOT EXACT code and strong-hint files; five new files; +570 pairs (+801 in PR #158), 0 lost outright

Coordinator Opus 5.5 (the user away; weekly 12 % -> 19 %, goal 21 % by 16:00); branch run/2026-11-04 (PR #158, back in
draft for the day, `ready` at the handoff), plan log `.work/run-2026-11-04/plan.md` (Day session section). The user approved
P-LIGHT-1 and P-QUIT-2 (D190, D191) and set no focus: cheap NOT EXACT refinements and new functions with strong hints.
Builders (Opus unless noted): TOOLS (Sonnet), CGP, UAC, AUXR, REG, CLS, REG2, EAM, AVS2, NET, SBV, BIO, SCI, BUFF, GADG, STRC,
PIP, HTML, LINES (Sonnet).

- **Tools (D190 / D191):** `clientpoc.py replay --retail` (a copy of the retail client under d3d8shot's user32 hooks, BM_CLICK
  on I Agree: retail character select on the POC's replay input), `tools/harness/dumpcmp.py` (draw dumps), and `replay`'s
  `client exit:` line. d3d8shot must be rebuilt for the hooks (`run_reference.py build`).
- **New files:** ui_buff.cpp (the client's __FILE__), gd_buffgadg.cpp (the client's __FILE__), strconv_lib.cpp (the client's
  __FILE__) and, interim (D137): ui_bio.cpp (the character info window's bio tab), unknown_strconv.cpp (the conversions
  0x4A30A0-0x4A3640), headers delta_money.h and aux_roots_send.h.
- **Toward exact:** ui_avatar_cust.cpp rebased on Unknown5BB320Class (ctor / dtors / per-frame exact, UAC); ui_registration
  (REG / REG2: second base at +0x84, 0x5FA900 / 0x5F8FD0 / combo fillers exact); ui_class 0x576360 / 0x5767F0 D64 -> exact
  and the planet turn (CLS); aux_roots gaps and SClient 0x7518A0 / 0x7555B0 with the Hull root (AUXR), USER_DTOR /
  delta_money (SCI); ENBAssetManager Create_Render_Obj / 0x48ECA0 (EAM); sbaseview's ctor / dtor / Shutdown / render (SBV);
  cordmgr Pump_Releases, cordcon pumpInternal 0.18 -> 0.76 (NET); ShipPip 0x80E260 / 0x80E530 (PIP); ui_avsel 0x55F140
  (AVS2); htmlview renames (HTML).
- **Create_Get / Create_Peek:** ui_manu / ui_chat_panel fixed (CGP); ui_cpit's waits for P-CGP-1 (§3).
- **Pairs:** +801 vs a302d4d3 for the PR (+570 today), 0 lost outright; D66 moves: 0x4A3CD0 to unknown_root alone (AUXR, D66 (v): the PR needs
  `/accept-d66`, D169), 0x4A7100 into delta_money (SCI, D66 (i)). Harness: udpreplay alex3 (messages equal) and handshake 54 at b62513b9; clienttest 103, trace equal after CTDAY's stand-ins (c366a207: ui_buff.cpp pulled aux_roots.obj and three symbols of its local gadget names). POC full creation flow at
  b62513b9: antprox receives GLOBAL_CREATE_CHARACTER 0x0072 (539 bytes; `.work/poc/shots/coord-152245`).
- **Proposals:** P-CGP-1 (objmatch: drop a D100 candidate an exact caller's call contradicts; +91 / 1 loss).
- **Coordinator traps:** plain `git worktree remove` on a wt.py worktree deleted the main tree's `.work/pseudo` through its
  junction twice (restored from `.work/pseudo-backup/`; use `wt.py remove`); builders' worktree POC links deploy to the shared
  ClientPOC\release (REG overwrote it); landing a branch by fast-forward skips bring-over's replay check (SCI's delta_money.h
  was unregistered and blocked every later landing); an importer.py SyntaxWarning reads as a replay difference; two builders
  on aux_roots' inputs move the SYMBOL_PAD window (STRC re-swept after SCI); builders finished in 0.5-1.5 h, faster than
  briefed: plan a second item per brief.
- **Next session:** PR #158 (`/accept-d66`, then merge); P-CGP-1; then one section 4 item.

### 2026-11-04 (05:15 PST, night): POC character creation end to end, the avatar lit like retail, the quit fault fixed; +231 pairs, 0 lost

Coordinator Opus 5.5 (the user away; weekly 8 % -> 12 %, cap 14 %); branch run/2026-11-04 (PR #158, draft), plan log
`.work/run-2026-11-04/plan.md` (every report, landing and decision). Builders: LIGHT, CRE1, CRE2, SHIP, AVS, DEC, QUIT
(Opus), CTFIX, AUD (Sonnet). The user's goals: the avatars' lighting, and an empty slot opening character creation.

- **POC:** login -> character select -> empty slot -> class screen (profession, skills, stats) -> avatar customization
  (the avatar draws; gender, head, hair, beard, shirt / pants styles, colours, random, body pull, height / weight) -> ship
  customization (hull / wing, paint, random, decals, palette drag, ship name) -> galaxy select -> Play Game: antprox
  receives GLOBAL_CREATE_CHARACTER 0x0072 (539 bytes; ShipCustDesc with the choices, decal 7). Checked by the coordinator at
  72203519 with no hook (`.work/coord/pocfull.sh`, input `.work/run-2026-11-04/in_full.txt`, shots
  `.work/poc/shots/coord-044407`). Quitting from character select or from creation exits cleanly.
- **LIGHT:** the avatar at character select matches retail in all 63 draws of a draw dump (render / stage states, textures,
  material colours, lights; the POC drew 60): avatar.cpp set the gen stand-in Unknown_BFAE52 instead of
  WW3D::OverbrightModifyOnLoad (MODULATE vs MODULATE2X); shiputils.cpp (new) colours the '~S1' / '~S2' / '~SK' materials
  (0x80FCE0 / 0x80FD10 / 0x812390); ro_funcs 0x496DB0 (highest LOD). Retail reference: a copy of the retail client on the
  same replay (P-LIGHT-1). Shots `.work/poc/shots/light-retail-004551` vs `light-011030`.
- **Creation:** CRE1 (class / avatar screens, AvatarCreationInterface 0x553AF0, ship_pip.cpp, chartemplate.cpp,
  unknown_585920.cpp interim; the reported slot-click crash was the class screen's Next into a gen ctor), CRE2 (ui_shard.cpp,
  the galaxy select and the create packet path), SHIP (ui_shipcust.cpp, ShipCustomizeInterface 0x620D20-0x628BF0, 14 of 43
  exact; shiputils), AVS (the avatar draws: CharacterViewAvatarClass lacked Get_Num_Sub_Objects / Get_Sub_Object, so its
  bounds were radius 0; ui_avatr's controls), DEC (decal.cpp's library, 0x80EAF0, palette drag 0x671570 / 0x671630 exact).
- **QUIT:** ViewClass::Unknown_10 0x6B46F0 called Create_Get where the client calls Create_Peek (identical bytes, so it
  matched exact): the vector freed the quit box. AUD's audit of every Create_Get / Create_Peek: 10 mismatches off the POC
  path (section 4).
- **Pairs:** +231 vs a302d4d3, 0 lost outright. Harness: clienttest (103, trace equal; clienttest.py now compiles
  shiputils.cpp with 0x80FF20 stood in: CTFIX, a tools change for the maintainer's review; expected.txt loses the stand-in
  lines the real functions replace), udpreplay alex3 equal, handshake 54.
- **Proposals:** P-LIGHT-1 (`clientpoc.py --retail`), P-QUIT-2 (replay reports the client's exit). Interim placements
  (D137): unknown_585920.cpp, decal.cpp's foreign functions, chartemplate.cpp (listed in section 4).
- **Coordinator traps:** the first 40 minutes of three Opus builders read as ~3 %/h on the weekly meter (start-up), later
  ~0.5 %/h per builder: measure twice before cutting builders; a message saying "merge when X lands" was read as "hand
  back now" (SHIP stopped early): say "keep working"; two builders rebuilding the same functions (DEC / AVS 0x671570) cost
  a hand-resolved rebase (`.work/coord/resolve_avs2.py`, `land_avs.sh`): name shared helper files in both briefs.
- **Next session:** PR #158 (review clienttest.py's change, then merge); P-LIGHT-1 / P-QUIT-2; then one section 4 item:
  the Create_Get mismatches, or POC creation's leftovers.

### 2026-11-04 (early): #153-#156 merged; CLAUDE.md's context section made rules

Coordinator Opus 5.5 with the user. PRs #153 (renames, FontSys, B2 merges), #154 (P-FU1-2), #155 (symbols.json
regenerated, pseudocode.py `--all` / `--check`) and #156 merged; no app change since the late-night entry.

- **Context rules (#156):** the session reached 525k tokens (Read 440k, Bash 154k) because CLAUDE.md's "Keeping context
  small" was worded as tips with a judgment-call trigger. It is now rules: named commands always log to `.work/log/` and
  print only their summary (verify, pairs_cmp, build, harness, client.py callers/refs, recursive grep); Reads use
  offset/limit; one back-buffer image per check; a third search or fourth file goes to a subagent; one item per session,
  with `/handoff` after each PR.
- **Next session:** pick one §4 item. Open from this run: the POC's quit fault (on master too), FontSys's constructors
  taking the render object as an integer, kerneltest's link failure, P-VM-1 (quiet tree; the user's call), P-T12-2
  (with the aux_roots generator's next edit), P-HF-1 (left).

### 2026-11-03 (late night): P-FU1-2, the font manager keyed by render objects; app 9,039 = 9,039, 0 lost

Coordinator Opus 5.5 with the user; branch `types/fontmanager-keys` from 1ff6d912 (PR #153 merged). P-T12-2 left for
the aux_roots generator's next edit (the user).

- **P-FU1-2:** FontManagerClass's map, ManagedFontClass::Id and the lookups take `RenderObjClass *` (Add 0x6D1D80 files
  a font under its object's address); the by-reference ones 0x6D2310 / 0x6D2700 / 0x6D2AE0 take
  `const RefCountPtr<RenderObjClass> &` (loadingview / ui_popupmsg / ui_login pass a RefCountPtr member). hash<RenderObjClass *>
  moves from interface_static_sort_list.h into a new unknown_robj_hash.h (D137 interim) both include. The callers'
  `(unsigned int)` / `(const unsigned int &)` casts go; ui_chat_panel / ui_cpit / ui_group / ui_manu's local views take
  the new types, and loadingview / ui_avatar_cust / ui_avatr's views carry the real class and method names (Get_Style,
  Remove, Unknown_6D2310), so their calls reach fontmanager.cpp instead of generated stand-ins; ui_registration's
  FontId +0x120 is a RenderObjClass *. app verify 9,039 = 9,039, pairs_cmp empty (the renamed hash_map instances lost
  nothing), replay 0. clienttest 103 / 0: its 0xBE67C4 is an empty FontManagerClass (members only), ui_stubs.cpp's
  second definition gone, expected.txt loses `gen LoadingViewFontManagerClass::Unknown_6D2310`. POC: character select,
  no crash, the same first calls.
- **symbols.json regenerated (quiet tree, stacked on P-FU1-2; 43ac8a37):** full verify of all eleven libraries before
  (equal to the record) and after, pairs_cmp empty in every category, replay 0; 127 entries take tonight's renamed
  mangled names, function/exact 16,094 -> 16,134.
- **.work/pseudo/ (the user: never lose its files again):** found empty (wiped 18:52, before this session; worktrees
  reach it through wt.py's junction). The old refresh ("delete, rerun") also lost every function that had become exact,
  since a plain run skips those. pseudocode.py gains `--all` (every function start, exact ones included, in place) and
  `--check` (starts without a file, triage requests without one; exit 1 if a start was never decompiled); CLAUDE.md,
  tools/re/README.md and workflow.md §3.6 say so. `--all` took 83 s: 29,804 of 29,817 starts decompiled (13 no
  function), triage's full.jsonl 14,753 requests all covered. Zip copy `.work/pseudo-backup/pseudo-2026-11-03.zip`
  (13 MB).
- **Quit at character select (the user, run 4):** the shutdown faults: ~LoginTaskClass -> CharacterViewClass::Unknown_10
  -> UIViewClass::Unknown_10 reads 0x29282726 (string bytes as a pointer). **Master 1ff6d912 does the same** (its POC
  built in a worktree, linked outside ClientPOC\release): not P-FU1-2's; §4 item. Scripted runs never quit before (killed
  at 60 s): `.work/run-2026-11-03/input3-quit.txt` is input3 plus Escape at 40 s and the confirm dialog's Yes (505, 543)
  at 44 s (the user: Escape opens the quit dialog from login and character select; Quit / Back are bottom left).

### 2026-11-03 (night): the quiet tree's client-name renames (AssetManager, EnvironmentMapManager, ControlKeysManager) and two retypes; app 9,039 = 9,039, 0 gained, 0 lost

Coordinator Opus 5.5 with the user; no builders. Branch `names/client-names-1103`, base c9403bfe; scratch `.work/cn1/`
(apply.py, apply2.py, named.py, the verifies' imports.json copies). The user reviewed §4's quiet-tree items: group A
(client-evidenced renames and types, no code change) now; P-HF-1 left as it is.

- **Renames (client wins, conventions.md §5):** the global 0xBDADC0 `Unknown_BDADC0` -> `AssetManager`
  (scriptedmovie.cpp's G_ASSERT 'AssetManager' 0x802D30; the user's call over MC3's neutral name; 7 app files and the
  four test programs' definitions); SClient +0x1338 `Unknown1338` -> `EnvironmentMapManager` (option.cpp's and
  scriptedmovie.cpp's 'sclient->EnvironmentMapManager'; its class SClientUnknown1338Class -> `EnvironmentMapManagerClass`, the
  user's call: NAME 3 by convention from env_map_manager.cpp); intrface.h's
  stand-in `ControlKeysManagerClass` -> control_keys_manager.h's `ControlKeysManager` (RTTI): the interface slots
  +0x70 / +0x74 and their overrides take it, the windows' casts are gone, ui_line_display.cpp's local stand-in class
  gives way to the header (calls Add_Keys / Remove_Keys; its 6 lines held for the FAIL_IFs). scriptedmovie.cpp's two
  macros are gone.
- **Types:** ClientClass +0x1144 is `HeightFieldClass *` (sclient.h's land view +0x90 too: LandClass::Field;
  co_subtypes.cpp's cast gone). ui_class.cpp's 0x496AE0 takes bool and gd_robj's 0x495FD0 / slot +0x90 a
  `TextureClass *`, as ro_funcs.cpp defines them (ui_chat_panel.cpp calls the slot with a texture). §4's
  ui_login / ui_cpit / eff_o declarations already matched (stale bullet deleted).
- **Verify (app, pool 3):** the first verify lost 4 outright, 0x515710 / 0x515730 (InterfaceClass's empty slots,
  3 bytes) and 0x610780 / 0x6107C0 (UIScutClass): short functions credited by their symbols.json name, which the
  renamed parameter type changed (AR2's trap, workflow.md §3.3). `replaces` entries in symbols_named.json for them
  and gd_robj's 0x66C470, `symbols.py --apply-named`: the second verify 9,039 = baseline, pairs_cmp empty; replay
  0 files differ. The long renamed functions keep their old mangled names in symbols.json until the next full
  regeneration (§4).
- **SClientUnknown1338Class -> EnvironmentMapManagerClass** (the user: NAME 3 by convention from env_map_manager.cpp;
  e96390a3): app 9,039 = 9,039, clienttest 103 / 0.
- **B1, FontStyleClass -> FontSys** (NAME 5: Get_Name 0x67EF20 "FontSys", 'FontSys::Change_Text' /
  'FontSys::Update_Text'; 34 files, 177 uses, lines held). The nine files' local `class FontSys` views now share the
  real class's mangled names, so their calls reach fontsys.cpp's members. The first verify lost 4 outright
  (Is_Complete 0x67EEE0, Class_ID 0x67EF00, Get_Name 0x67EF20, ??_E 0x67EF80: vtable-named short slots);
  symbols_named.json renames every vtable-sourced FontSys entry (8, the vtable 0xAFBF28 with `"kind": "vtable"`,
  else apply-named makes it a function). Second verify 9,039 = baseline, pairs_cmp empty, replay 0. clienttest 103 / 0;
  POC (`build.py link --out .work/cn1/pocbuild`, not deployed; instance cn1, /REPLAY input3, 60 s): no crash,
  character select drawn at frame 190000 (Karen idling, the list, the buttons' text), no FontSys stand-in generated.
- **B2 (the stand-in merges, one verify each):** B2.1 P-H18-1, tsk_login.h includes app/input/inpdsp.h instead of its
  opaque LoginUnknown0CClass: app 9,039 = 9,039. B2.2 P-T11-1, ClientObjectClass::Model -> RenderObject (co.cpp's
  G_ASSERT 'RenderObject != 0'; 7 files, only ClientObjectClass's uses): 9,039 = 9,039. B2.3 P-H12-3, the font
  globals 0xBE67B8 / 0xBE67BC as FontDatabaseClass * / FontStringFilesClass * everywhere (19 files: tsk_game.h /
  sclient.h forward declarations, fontdatabase.h included by tsk_game.cpp / sclient.cpp / loadingview.cpp /
  ui_line_display.cpp on held lines, the stand-ins' Unknown_6C52B0 / 6C55B0 as Load / Unload, the casts and the six
  `#define Unknown_BE67B8` workarounds gone): 9,039 = 9,039, +1 shared (ui_line_display 0x42F250), 0 lost. Before it,
  each global was two data symbols in a linked program (the type is in the mangled name). clienttest: the loading
  view's Unload now reaches the real FontStringFilesClass::Unload, so tsk_game_stubs.cpp gives 0xBE67BC an empty
  FontStringFilesClass (member constructed, not the constructor: it would load fc_default.ini through the null
  0xBE67B8) and expected.txt loses the one `gen SClientFontDatabaseClass::Unknown_6C55B0` line: 103 checks, 0 failed.
  B2.2 had missed clienttest.cpp's TestObjectClass destructor (`Model = 0`): fixed here (the app verify compiles no
  tests). POC: character select drawn, no crash, the same first calls. B2.4: tsk_login.h's unused
  `typedef InterfaceClass CharacterViewUnknown1B4Class` deleted (no user left): 9,039 = 9,039. B2.5: ui_group.h's
  stand-in UIGroupMemberUnknown2CClass is ui_cpit.h's UICpitUnknownD0Class (same slots; ui_cpit.h gains 0x5DC390 /
  0x5DCAE0, ui_group.cpp's cast gone): 9,039 = 9,039. B2.6 P-TG4-1: UIComboBoxClass moves into a new ui_combobox.h
  (D137 interim name, NAME 3; forward declarations for ui_combobox.cpp's local stand-ins, Unknown_Show_Selected
  defined inline in the .cpp before its callers), ui_chat_panel.h's UIChatComboClass gives way to it: 9,039 = 9,039.
  At the branch head (d3aa1bd1, committed tree): clienttest 103 / 0; POC to character select, no crash, the same three
  first-call stand-ins.
- **Harness:** clienttest 103 checks, 0 failed; udpreplay alex3 as before, handshake 54; movietest links. A first
  clienttest run crashed (0xC0000005, output ending at line 87): it linked the main tree's app.lib from before the
  rename, whose objects still named `Unknown_BDADC0`, and the second link pass made a NULL stand-in for it (§3.7's
  "build app before a clienttest link"; for a renamed global it shows as a crash, not a link error). **kerneltest
  does not link on master either** (c9403bfe, checked in a worktree): ww3d2.lib(ww3d.obj) is pulled in again and
  clashes with taskstest.cpp's WW3D::Begin_Render / End_Render / Unknown_Restore_Device stand-ins (56d6c356's fix
  no longer holds; §4).

### 2026-11-03 (evening, after the handoff): PR #147 verified and merged; prepush_check scans only what a push adds; verify_pr runs only from master

Coordinator Opus 5.5; no builders. Plan log `.work/run-2026-11-03-pm/plan.md`.

- **PR #147 (the run) merged** after vc6-verify success on 0f9cb094c: +5,666 pairs, 6 D66 moves accepted by the
  maintainer (`/accept-d66 0f9cb094`), D189(2)'s four losses corrected through master's accepted-corrections.json,
  0 lost outright. Its earlier failures were the host, not the PR: free memory (5.5 GB; MSBuild node-reuse
  `.NET Host` workers, not antprox), two verifies of #147 at once (the second drops the first's `pr147.vf`
  worktree), and a run from the main tree on the run branch, whose corrections list lacked the D189 entries.
- **PR #148 (merged):** the four D189(2) entries in `docs/data/accepted-corrections.json`; prepush_check.py lets
  docs/data's generated tables reach 25 MB (5 MB elsewhere) and scans only the blobs no remote-tracking ref has
  (`--base origin/<base>` in CI on a PR, `--full` otherwise): 4 min 47 s -> 4 s. symbols.py writes symbols.json
  one entry per line (5.93 -> 5.59 MB).
- **PR #149 (merged):** verify_pr.py refuses unless its checkout is origin/master with no local change under
  tools/ or to the corrections list (`.work/wt/verifier`); `--no-post` still runs anywhere, printing only, under a
  `pr<N>.test` record verify_watch.py never lands from.
- Repo upkeep: `git gc` (.git 283 -> 114 MB), worktrees 51 -> 7 (kept: hc2, mrc, pocin with uncommitted work;
  poc1, verifier, corr).

### 2026-11-03 (18:45 PST, afternoon): the POC's character select lit, Karen with hair, blinking and idling, the narrator walks off on Accept; D188 / D189 (+5,421 pairs); multi-instance POC; +2,321 in-tree, lost outright only D189's four accepted

Coordinator Opus 5.5 (Claude weekly 0 % -> ~7 %, the user's soft goal); 21 Claude builders (Opus, two Sonnet), branch
run/2026-11-03 (PR #147, draft), HEAD 20550a64; plan log `.work/run-2026-11-03-pm/plan.md` (every report, merge and decision).

- POC: login -> avatar list -> character select works against antprox /REPLAY with no crash (clienttest 103/0 equal).
  LTS: the login was never stuck (shots count presented frames: frame 45000 is ~20 s at ~3,500 fps); characters did not
  draw because CharacterViewAvatarClass lacked Set_Transform / Set_Position 0x77D1E0 / 0x77D2B0 (exact). POS: per-frame
  update 0x783B50 + idle animations; NLP: personality manager 0x790560, PlayerNLPClass, phonemes (+28); FACE: morph
  weights, head look 0x7854B0; BLINK: the face HMorphAnim (blink, brows, lip sync); HAIR: hair / ears / goggles / beard /
  weapons / eye colour (0x77DA20's player branch); CHAT: chat_edit_stream.cpp + the avatar's command path (interpreter
  0x784700, queue 0x782200, walk / sit, narrator lines): the narrator's '/walk_off' on Accept; PATH: movement code;
  LIGHT: the flat look was WW3D statics 0xBFAE4F-0xBFAE52 written into gen stand-in globals (OverbrightModifyOnLoad never
  reached ww3d2); CUR4: the cursor's black square was a stale build/ww3d2/ww3d2.lib (all main-tree libs rebuilt);
  STB / STB2: sound_manager.cpp, wnd_file.cpp (StandardFileClass), env_map_manager.cpp, starbase_lights.cpp,
  Unknown_BFAEE0 = WW3DAssetManager::TheInstance; MSG: msgserv.cpp (the client's -ENABLE_MESSAGES debug server, binds
  0.0.0.0:9999) + tools/harness/msglisten.py + clientpoc.py --messages; NEX / LGX: ui_class 0 -> 7 exact, gd_slider +1,
  login path LIMIT REACHED (the /O2 constant-in-ebx region). MRC: concurrent-replay crash = shared auth.ini (per-instance
  Data\client\ini now) + DynamicWindowHorizontalClass's element tests (5 D66 moves the user accepted).
- Multi-instance POC (the user's request): poc_multi.cpp (CreateMutexA enb_mutex_lock -> _<pid>, SetCursorPos no-op
  without ENB_POC_INPUT), `clientpoc.py run|replay --instance NAME --exe EXE` (ClientPOC\inst\NAME\release, client by
  antprox's descendant PID, antprox starts serialized), `build.py link --out` no longer deploys.
- Libraries: MAPR (mapper twins named: +12), XMP (E&B's JPEG writer, wwlib/unknown_jpeg.cpp, +20), TW3 (ww3d2 +39),
  TSH / TLIB triage (most leftover runs are objmatch `short`). D188 / D189 (SHRT): short functions credited at
  independently known addresses (vptr 4690, call 628, vtable 33; COMDATs shared), nested exact starts dropped, matches
  anchored to function starts: +5,421 pairs, in-tree +2,321 (app 7672 -> 9039, ww3d2 3303 -> 3739, wwaudio 574 -> 780,
  wwshade 278 -> 487 ...), lost outright only 0x8437A4 / 0x924875 / 0x9CEEF7 (-> 0x9CEFD0) / 0x9F367D (accepted), one
  D66(v) move 0x9306E0.
- AVX: Karen's head / tattoo textures 0x7857D0 / 0x7859F0 / 0x785C00 (functional) called from 0x77F750; the dtor 0x77C080 releases the gesture queue and the EAR clone; +0x2B8 / +0x2BC renamed HeadObj / BodyObj (the client's asserts). Harness at 20550a64: clienttest 103/0 equal, udpreplay alex3 + handshake 54. Open leads (section 4): RefCountPtr avatar members; gd_robj's 0x495FD0 declared int (ro_funcs: bool); ChatStream rename (D137).
- Decisions: D188, D189 (the user; (b) source-order tie-break left open). User calls: MRC's 5 D66 moves accepted;
  ANCHOR_HITS on; message server option (a) + a listener.
- Coordinator traps: never keep-both a C++ conflict (gd_slider duplicated, caught by verify, redone); rebase_gen.sh takes the
  run's imports.json and re-verifies only app (a library's new file drops out of the record: verify --lib reads its file
  list from imports.json); symbols.py needs --objs and a good symbols.json as input; TaskStop of a background shell leaves
  its children running; a worktree reset needs its wt base file updated; poc_check.sh / rebase_gen.sh paths must be absolute.

### 2026-11-03 (11:45 PST, morning): the POC gets past the avatar list without a crash; agy Flash window spent; +45 pairs, 0 lost

Coordinator Opus 5.5 on the subscription (Claude weekly 99 %: hourly heartbeats, minimal); builders Gemini 3.8 Flash high
through agy (D187), 7 items, the 5-hour window 100 % -> 0 % in 2h50m (about 1.4 % per 100k tokens; 7.5M tokens in all).
Branch run/2026-11-03, PR #147 (draft), base 7cf59deb (PR #146 merged); HEAD cd74e1a8, +45 pairs vs the baseline, 0 lost.
Plan log `.work/run-2026-11-03-agy/plan.md`.

- STORE (0.45M; resumed from the night's Flash + Sonnet edits): settings_store.cpp 0x7C97B0-0x7CCF20 (accessor 0x7CA2D0,
  ctor, 0x7CB610, Set_String / Set_Int / Set_Int64 / Get_String) +23, 6 NOT EXACT; POC store stand-in and clienttest's
  settings stubs gone.
- A574 (1.30M): ClassSelectInterface, new app/client/ui_class.cpp/.h (0x574710-0x577DA0) +12, 9 NOT EXACT.
- LOG (1.52M): Unknown_Log 0x7E5F90 / 0x7E5F70 (unknown_log.cpp), 0x8B4560 / 0x8B4510 (shared/unknown_8b4560.cpp), ro_funcs
  0x496730 / 0x496AE0 retyped bool in 8 callers (39 fewer gen stand-ins): +3, all exact.
- CUR3 (1.89M, no commit): the cursor's black square is _PresetOpaque2DShader chosen at 0x974CD0 while the cursor texture's
  format is still UNKNOWN (Request_Foreground_Loading off the DX8 thread queues it); smouse 0x515120 never re-creates it.
  ARROW.dds is DXT5 with alpha.
- SLD (0.96M): GadgetSlider, new app/client/gd_slider.cpp/.h (0x128 bytes, vtable 0xAFAF78) +4, 0x66DFC0 / 0x66E460 NOT EXACT.
- CVW (1.13M): the crash at 0x400003 was ui_class's undeclared UIClassNotifierClass method (/FORCE:UNRESOLVED points it at the
  image base); ClassSelectInterface connects FlashingGadgetEvent through SignalMap 0x4F9740 / 0x4F98D0.
- AVS (0.66M): POC forwarders in poc_ui.cpp for UIAvsel* -> the real CharacterViewClass / CharacterViewAvatarClass (the gen
  no-op 0x67AB20 left Model NULL: crash 0x4F592E in FontManagerClass::Add).
- TIP (1.02M, timed out before committing; the coordinator committed its verified work): intrlist.cpp 0x687150 / 0x6872A0 /
  0x687360 +3, exact.
- POC via antprox /REPLAY (D181) + input3, per landing: at 9ca5bfd9 a crash after Accept in GadgetClass::Unknown_65F5F0
  (0x42AC5F, garbage pointer) <- tooltip 0x6AB5B0 <- UIViewClass::Unknown_14 <- LoginTaskClass::Run; at cd74e1a8 (with
  0x6872A0 real) no crash in 50 s, login + avatar list received, but the screen stays the login screen (shots
  .work/poc/shots/replay-113603).
- Coordinator traps: a worktree reset onto a new base needs its wt base file updated (bring-over refused 'merge commits');
  poc_check.sh's LOG and rebase_gen.sh's BASELINE must be absolute paths.
- Proposals (user): build.py:568 skip the clientpoc deploy when `--out` is given (CVW: worktree links deploy over
  ClientPOC\release); D66-free. prepush_check.py's cat-file pipe can deadlock on Windows (CVW).

### 2026-11-02 (23:10 PST, night): the POC's mouse and keyboard log in against antprox /REPLAY; agy quota measured; +85 pairs, 0 lost

Coordinator Opus 5.5 on the subscription (Claude weekly 98-99 % all run: lean); builders Gemini 3.8 Flash high through agy
(D187), one Sonnet test. Base 25d96676 (#145 merged; `.work/imports.25d96676.json`); run branch `run/2026-11-02`, PR #146.
Plan log: `.work/run-2026-11-03/plan.md`. The user (19:55): 4h45m, spend agy's 5-hour window on the POC: the mouse on the
login screen's buttons and text boxes.

* **Input (coordinator):** `clientpoc.py --input FILE` posts timed window messages; programs/clientpoc/poc_input.cpp
  (ENB_POC_INPUT=1) redirects the exe's GetCursorPos / GetMessagePos / SetCursorPos / GetForegroundWindow / GetKeyState /
  GetAsyncKeyState / GetMessageA imports to a virtual cursor and keyboard (the client reads the cursor, not the message,
  and takes input only in the foreground): the real desktop is never touched (2a22360b). Traced (uncommitted trace build):
  clicks reached GadgetClass::Process_Input, but RObjGadgetClass's hit test called the gen pick 0x496960 (always false),
  and the buttons stayed disabled until the narrator avatar's +0x220 (POC stand-in false; 2518a681 made it true).
* **Builders (Flash):** PICK 5a83ed09 ro_funcs.cpp, the pick 0x496960 exact, +7; SIG 94b2360f SignalMap / SignalList, +5
  (12 NOT EXACT); KEYS 819dcbde key list / intrlist, +43; HOV a1cf3c59 InterfaceSceneClass::Get_Scene_ID const (it never
  overrode the slot: the hover FAIL_IF local_interface_sort.cpp(148) every frame); CUR c3427718 bmp2d 0x974CD0, ww3d2 +1
  (the cursor's black square stays); AV a69808c6 avatar.cpp, +5 (+23 shared); AV2 4f190458 the avatar's constructor makes
  ANPCBODY000 (+0x2BC) / ANPCHEAD000, Render 0x77D420 exact, +1. CSEL's 2d1b3969 (ui_avsel forwarders) never linked:
  reverted (cb329d99). CUR2 / STORE stopped for quota (STORE's partial edits uncommitted in .work/wt/store).
* **POC (coordinator, D181 replay with `.work/coord/replay.py`):** at cb329d99 the mouse clicks the edit boxes (focus),
  typing shows ("tester", ******), Accept logs in: AuthLogin accepted, GLOBAL_LOGIN, GLOBAL_AVATAR_LIST (Karen); the task
  goes on (AV2), makes the avatar selection interface (gen 0x574710 ctor) and crashes in CharacterViewClass::Unknown_67A370
  (+0x54 of it). Without a server (the default 40 s run) no crash. Harness check at cb329d99 (worktree hc2): POC 40 s no crash; clienttest 103 checks, 0 failed, expected.txt updated (413 stand-in trace lines gone: SignalMap, key list, intrlist now real); udpreplay alex3 ran, handshake 54.
* **agy quota (the user's `agy -p /usage --output-format json`; Git Bash needs MSYS_NO_PATHCONV=1;
  `.work/coord/agyquota.py sample|items`, samples in .work/agy-quota.csv; stream usage is per turn, summed):** Gemini 5h
  window 7.8-11M stream tokens (100 % -> 11.3 % for ~6.9M; AV2 alone 0.84M = 7.5 %: the charge is by cost, cache reads
  included, so it varies by item): 6-9 Flash items; Gemini weekly fell 2.28 %
  (48.91 -> 46.63) while the 5h fell 7.48 % (22:04 -> 22:48): the week is ~3.3 five-hour windows, ~25-36M stream tokens
  (~20-28 Flash items a week; refine with more samples). Claude/GPT group via agy: Sonnet 5.5 high used 170k stream tokens (2.9M cache reads) =
  36.8 % of its 5h and ~16-18 % of its week: 5h ~460k, week ~1M tokens: not a builder pool.
* **Totals:** +85 pairs (27 shared, 2 tie-break), 0 lost against 25d96676. 11 Flash launches (8 with commits), 1 Sonnet.
* **Traps (workflow.md §3.7):** a builder's POC-only edit must be linked, not just app.lib built (CSEL); the agy usage
  stream line is per turn. **Open for the user:** P-API-5 (a) / (c), P-VM-2, P-VM-1 (unchanged); CLAUDE.md's safety line
  already names D181 (the user's edit tonight).

### 2026-11-02 (19:00 PST, evening): agy (Antigravity) builders on the user's Google subscription; P-B2 adopted (D186); +39 pairs, 0 lost

Coordinator Opus 5.5 on the subscription; builders through the Antigravity CLI (`agy -p`, the user's Google Pro
subscription, no API key). Base 3436a036 (#144 merged; `.work/imports.3436a036.json`); run branch `run/2026-11-02`,
PR #145. Plan log: `.work/run-2026-11-02-agy/plan.md`; launcher `.work/run-2026-11-02-agy/launch-agy.sh ID MODEL TIMEOUT`
(one `wt.py` worktree per builder, stream-json to `ID.jsonl`). The user (16:05): spend the remaining 90 % of agy's
5-hour window (reset ~19:15) on the POC.

* **Pilots (afternoon):** P-LG2-1 through the agy MCP bridge (Gemini 4 Argon): re-measured, both forms lose (the item was
  already closed; its stale section-4 bullet is deleted). RF (Opus 5.5 high via agy): wwlib rawfile's four functions; the
  ctor / dtor need /GX (RawFileClass lies in the app range): **P-B2 adopted (D186)**, `importer.py FILE_FLAGS`, wwlib +4.
  Opus via agy hit `RESOURCE_EXHAUSTED (429) Individual quota reached` after 8 min (214k tokens). HF (Gemini 3.8 Flash
  high): heightfield's byte-identical Get / Set twins named by their land.cpp callers (symbols_named.json, D88), app +4.
* **Run (Gemini 3.8 Flash high, 3-4 at a time):** EAM4 (75624fe0): ENBPrototypeClass 0x48AED0-0x48B050 exact,
  Create_Render_Obj 0x48B220 functional (NOT EXACT shape), the Unknown_ members renamed to EA's names, +4. UREG (f82efe6b):
  new ui_registration.cpp, demo checks 0x5FAD50 / 0x5FADE0 exact, their POC stand-ins gone, +2. EULA (8b6cf858): stopped
  by the coordinator (WinMain calls 0x847D20 for the ROC text in retail too: its POC run would show the real dialog; my
  brief said otherwise; its run 65 reached DialogBoxParamA, which returned -1, no dialog shown); finished by the
  coordinator with the POC stand-in kept: 0x847D20 exact, 0x847FE0 NOT EXACT (inline-budget), provisional
  unknown_847d20.cpp, +1 (+2 shared). EAM5 (32a43c5d): Recolor_ParticleEmitter / Recolor_Sphere / Recolor_Ring /
  Post_Process exact, +4. ROF (f2652478): ro_funcs 0x496730 / 0x496AE0 exact, +2. AUD (d14272b7): new surfacetypes.cpp
  (0x442870 / 0x4428E0 / 0x442930 exact, 0x442650 NOT EXACT frame 0.51), tsk_login calls the real Flush_Playlist 0x43FA80,
  +1 (+2 shared). UREG2 (6dd03470): ui_registration 0x5FAE70 / 0x5FAE90 / 0x5FAFF0 / 0x5FB330 / 0x5FB540 exact,
  0x5FAF60 NOT EXACT (register), +4 (+11 shared).
* **Totals:** +39 pairs, +13 shared, 0 lost against 3436a036. Final check at HEAD (coordinator): POC 40 s, no crash (24 first-call stand-ins, gen 0x5FAE70 / 0x43FA80 / 0x442650 gone; 0x496730 / 0x496AE0 still gen: their callers declare int parameters, section 4); clienttest 103 checks, 0 failed; udpreplay alex3 ran, handshake 54.
* **agy as a builder host (the evidence for D187):** every builder followed builders.md (baseline, verify, pairs_cmp, attempts
  rows, VM release, no push). Tokens from the stream's result line (`usage`): HF 0.62M, EAM4 1.29M, UREG 1.30M, EULA ~1.58M
  (killed), EAM5 1.12M, ROF 0.59M, AUD 0.66M, UREG2 0.72M, plus 17-43M cache-read tokens each; builders' own token figures
  were off by 10x or more. The user's readings: HF = 10 % of the 5-hour window, 4 % of the week; 60 % at 18:05: about 1 %
  of the window per 100k tokens. Per-model quotas: Opus via agy ran out in one short item, Flash ran nine. POC runs started
  by agy builders all crash in WW3D::Set_Gamma at startup (runs 63-69) while the coordinator's runs of the same code do not:
  builders' POC checks prove nothing (workflow.md §3.7).
* **Decided:** P-AGY-1 approved (D187; tools/agy/). **Open for the user:** P-HF-1 (the builder's: heightfield's `_2` twins as real overloads, when land.cpp is
  next edited; no proposal needed now), P-API-5 (a) / (c), P-VM-2, P-VM-1.

### 2026-11-02 (06:45 PST, night): D185's exact variants applied, the POC's login screen drawn with its text; +476 pairs, 0 lost outright

Coordinator Opus 5.5 on the subscription only. Base 6a08fe5d (#143 merged; `.work/imports.6a08fe5d.json`); run branch
`run/2026-11-02-night`, PR #144. Plan log: `.work/run-2026-11-02-night/plan.md`. The user (00:30): spend the week to
98 % by 07:00, subscription usage only; merge D185's exact Batch API variants, then the POC client; accepted
(`/accept-d66`) the move of the ctor 0x6D8B90 and its statics into fonttexture.cpp (done, 037f86ae: no exact pair changed
file); declined P-VM-2 for tonight. HEAD against the base (quiet-tree verify at 9f59bf88: 7,456 in tree, 0 errors): **+476 pairs (441 + 35 by caller tie-break; 85 of them shared copies), 0 lost outright; lost 3, all D66 (i): the moves 0x4481E0 (eff_o, held by ww3d2 / wwmath) and 0x77B030 (udpconn, held by unknown_htmlattrib) and 0x510CC0 (fontsys, held by 28 files)**. about 100 commits;
33 builder launches (28 Opus, 5 Sonnet; several resumed for a second item); weekly usage 90 % -> 98 %.

* **D185 applied (VC, VO, PF, PI):** 72 of the 75 functions with an exact variant are exact in the tree (+102 pairs with
  their tie-break / inline copies). Most "LOSES" entries were later asserts' `__LINE__` shifts (the variant is longer):
  absorbed in blank padding. Dropped: 0x78D8A0 (needs an invented forwarding helper), 0x8020B0 (a fake derived struct),
  0x6E2290 (loses rect3d 0x6B71E0 / 0x6D80A0).
* **The POC (D179 / D181):** the login screen draws with its text: the welcome header, both labels and edit boxes (the
  stored name dimmed), Quit Game / Accept, Account Management (`clientpoc.py run --shots`, PI f9b90803: the client's own
  back buffer through d3d8shot). The invisible text was fontsys.cpp's own externs for WW3D::SyncTime / PreviousSyncTime
  0xBFAE3C / 40 (zero stand-ins: the FADE clock never moved); PF read WW3D::Get_Frame_Time() (450c321c), FT / MV the same
  in 8 more files. Real on the path now: the FontStyleClass stand-ins, the click query 0x42EC60, textgadg (14 / 15),
  tooltip.cpp, the message box (unknown_msgbox.cpp, gd_dynamicwindow.cpp, unknown_51c800.cpp, intrlist's list),
  ui_popupmsg.cpp, the character view (charview.cpp has no NOT EXACT left), InterfaceClass 0x540A90, smouse.cpp (11 / 11),
  dbgmgr.cpp (the step log), display.cpp's device 0x442AC0 and RenderStateClass (rs.cpp), mousetbl.cpp / .h (the cursor
  table: the stand-in had wrong slots), enbassetmgr.cpp / .h (Create_Render_Obj, the texture release loop, the mesh HSV recolour; EAM3 found EA's own source of it in the Renegade code: §4.1), avatar_desc's
  KV adds, the message reporters / server / filter, TCPConnection::Key_Exchange and UDPConnection::Send_Data byte-exact.
  Final harness check (HC3, 6d207582): no crash in 40 s, 30 first-call stand-ins (50 at run 22). The 29
  combo_ffactory.cpp(101) FAIL_IF lines are retail behaviour (MIX: 29 names in two .mix files each). Not run: against
  antprox /REPLAY (its launcher writes HKCU / HKLM keys; CLAUDE.md forbids registry changes unattended).
* **New files named by the client's strings:** ctrngadg.cpp, rs_robj.cpp, rs_proj_sup.cpp, mousetbl.cpp, enbassetmgr.cpp,
  gd_dynamicwindow.cpp, ro_funcs.cpp, dbgmgr.cpp, display.cpp, rs.cpp, ui_popupmsg.cpp, tooltip.cpp. Interim (D137):
  unknown_msgbox, unknown_51c800, unknown_515640, unknown_458710, unknown_45e3f0, unknown_message{,_record,_server,
  _filter}, mousetbl.h, enbassetmgr.h. P-MC-3 done (MC3 a0343ac0): UnknownBDADC0Class -> ENBAssetManager (conventions.md).
* **Levers (workflow.md §3: 42637fb9, 46affcce):** a file-static inline wrapper one level down around an STL call
  (pop_front, push_back, getPointer: exact three times), `it._Inc()`, a static inline accessor for a member argument
  (register order, twice), a member pointer read into a local, `bool more` loops against rotation, constructor stores in
  declaration order, a dead `x = y = 0;` for lea operand order, loop-bound read order before dead reads.
* **Health:** HC / HC2 / LD1 / LF / MSG / KT closed every link gap the night opened (Tooltip SignalMap, Wstring / Wtime
  operators, the 4BE9D0 stage strip in clienttest.py 04968dfa, the message box's fake sizes); kerneltest, broken already at
  the base (taskstest.cpp's WW3D render pair), links and runs again (KT 56d6c356: 81 of 81). Final check at 6d207582:
  clienttest 103/103 trace equal, udpreplay alex3 / handshake 54/54, POC no crash; later commits checked by their builders
  the same way. One POC crash landed and was fixed within the hour (d07356a2 -> d043eeba). Python changed: clienttest.py
  (04968dfa), clientpoc.py (f9b90803 --shots): the maintainer's `/verify-approved`.
* **Pacing:** 1 % steps of the weekly figure misled the 02:03 heartbeat (stops cut, reopened at 02:18); the true rate was
  ~0.33 % per Opus builder-hour, and most builders finished well inside their stops.
* **Open for the user:** P-API-5 (a) / (c), P-VM-2, P-VM-1 (unchanged). Tools ideas logged, not proposals yet: objmatch
  crediting a tied function by a symbol learnt from an exact caller's relocation (MV); a layout helper for assert lines in
  appfile.py (RS); d3d8shot saving A4R4G4B4 textures (PI).

### 2026-11-01 (23:55 PST, night): POC text path and login activation on API-key builders; D185 variants for the whole backlog; +29 pairs, 0 lost

Coordinator Opus 5.5 on the subscription. Base a86efb86 (#141 merged; `.work/imports.a86efb86.json`); run branch
`run/2026-11-02`, PR #142. Plan log: `.work/run-2026-11-02/plan.md`. The user: scale D184's pilot to the whole NOT EXACT
backlog (D185), and POC items 1-3 on API credits through headless builders (`claude -p`, Opus 5.5, the key
`ENB_ANTHROPIC_API_KEY`, `--max-budget-usd` each; launcher `.work/run-2026-11-02/launch.sh`). The `enb-d163` workspace's
limit is monthly ($140, then $160 by the user); November's spend at 23:30 was the night's alone. HEAD against the base:
**+29 pairs (+20 shared), 0 lost outright, no moves** (quiet-tree verify a4b9e198). Weekly subscription usage 90 % throughout.

* **API spend tonight $92.67:** D184 pilot $4.66; D185 round 1 $39.89 (367 requests), round 2 $25.43 (201 near misses);
  five headless builders $22.69 (TXT1 6.36, FM 2.94, TXT2 5.65, ACT 5.23, TXT3 2.51; the stream's `total_cost_usd`).
* **D185 (VS1):** variants.py `--run full`: 437 of 479 entries resolve, 367 requests (8 / 5 / 3 / 2 variants by source
  length); `try --pool K` unattended (detached Start-Process; resumable results.d/). Both rounds: **75 of 355 functions
  have an exact variant, 47 lose no other pair of their file** (`.work/variants/full/results.json`): to apply through
  verify / pairs_cmp (D66), as VA1 did for the pilot (+13 for 7). Some are stale already (TXT1 changed 0x6D5170).
* **POC (FM, TXT1, TXT2, TXT3, ACT):** ui_login / ui_avsel on the real FontManagerClass (81968b85; exact sets unchanged);
  Update_Text 0x6D64C0, fonttexture.cpp, the effect step 0x6CA0C0 (the client's EffectType switch, names from
  Get_Effect_Type) and Update_Text's callees 0x6CCE60 / 0x6CD180 / 0x6CD6F0 / 0x6D87D0, functional (D64) in fontsys.cpp
  and the interim unknown_6ca0c0.cpp / unknown_6cce60.cpp (D137); the login activation / update functions (intrlist.cpp
  0x6871D0 exact, control_key_list.cpp, tasks/settings_store.cpp: the lkey poll and its WinInet thread) and smouse.cpp's
  software mouse (5 exact); kernel.cpp calls WW3D's real 0x9179D0. POC run 23: no crash in 40 s, the '!text' FAIL_IF gone,
  Update_Text runs every frame; whether text reaches the screen is unseen (clientpoc has no back-buffer shot yet). Next
  stand-ins: Unknown_42EC60 (the button-down query: clicks), Change_Text 0x6CDBC0, 0x6D8650, 0x6CE910.
* **Health:** clienttest relinked (CT4 2ed61121: WININET.LIB in clienttest.py and build.py's clientpoc, a Get_String
  stand-in, a zeroed software mouse for the now-real smouse 0x515340; expected.txt -1 stub line): 103/103 equal;
  udpreplay run alex3 / handshake 54/54; replay 0.
* **Host memory was the limit:** Claude Code's reaper killed the four launcher shells at 22:52 (the builders' claude
  processes kept running); leases waited ~25 minutes. Headless builders: 2-3 at once on this host (workflow.md §3.0).
* **Records:** TXT3's subject says POC run 21 (it is 23). Python changed: variants.py (D185), clienttest.py, build.py
  (WININET.LIB): the maintainer's `/verify-approved`. Open for the user: P-API-5 (a) / (c), P-VM-2, P-VM-1.

### 2026-11-01 (21:45 PST, evening): D183 (shared COMDATs) landed and D184's Batch API variant pilot applied; +27 pairs, 0 lost

Coordinator Opus 5.5. Base 7fb89dbb (#140 merged; `.work/imports.7fb89dbb.json`); run branch `run/2026-11-01-eve`, PR #141.
Plan log: `.work/run-2026-11-01-eve/plan.md`. The user approved P-IS-1 (D183, on subscription usage) and the P-API-5 (b)
pilot (D184) for tonight. HEAD against the base: **+27 pairs (app +26 incl. 1 tie-break, ww3d2 +1), 0 lost outright, no
moves.** 3 builders (2 Opus, 1 Sonnet); weekly usage 89 % -> 90 %.

* **D183 (IS1):** objmatch credits an exact COMDAT several objects hold at one address under one symbol to the holder
  whose range is strictly nearest, and marks such pairs `shared` in imports.json (3,661 pairs at 537 addresses, all
  already paired at the base); D166's tie-break labels decisions that needed a shared caller (`shared_callers`); gaps.py
  and triage.py's neighbour lookup skip shared pairs; pairs_cmp lists shared gains / lost holders and never counts them as
  moves. The as-worded form ("each holder") lost inpdsp's 0x42A900 / 0x42AAE0 outright: the user amended D183 (P-IS-2).
  Full verify of all 11 libraries: +14 (winmsg 0x42FBF0-0x430340 x12, kv_encoder_base 0x4B56F0, ringobj 0x910490)
  (928fe104).
* **D184 pilot (VP1, VA1):** `tools/re/variants.py` (pick / build / submit / fetch / try; the key ENB_ANTHROPIC_API_KEY).
  Batch, claude-opus-5-5: round 1 40 functions ($3.08), round 2 the 20 near misses ($1.59): **$4.66**; 11 of 39 exact in
  `try`, 7 losing nothing else. VA1 applied all 7 through verify / pairs_cmp (+ 0x596130 Add_Member, exact with its own
  source, and ui_group's COMDAT helpers): **+13 pairs (da66757d)** in 13 minutes. Cost: **$0.36 of API credit per pair
  landed**, plus one short Opus builder to apply. not-exact.md 487 -> 479. The 4 variants that lose other pairs (0x460440
  -9, 0x5B10A0 -7, 0x6D1480 -1, 0x7451D0 -17) are not looked into. Scale-up is P-API-5 (b)'s open part.
* **Health:** clienttest 103/103 equal to expected.txt, udpreplay handshake 54/54, replay 0 differences at HEAD (D182).
* **Records:** `wt.py bring-over` lands on local master by default: it did (nothing pushed; reset, cherry-picked as
  928fe104). Traps filed in workflow.md §3.1 / §3.4. Python changed: objmatch.py, importer.py, pairs_cmp.py, gaps.py,
  triage.py, variants.py (new): the maintainer's `/verify-approved`.

### 2026-11-01 (16:30 PST, day): the POC client links, builds the login screen and runs without a crash; +789 pairs, 0 lost

Coordinator Opus 5.5. Base c27a1f0c (#139 merged; `.work/imports.c27a1f0c.json`); run branch `run/2026-11-01-day`, PR #140.
Plan log: `.work/run-2026-11-01-day/plan.md` (every report, trap and decision of the run). The user's goals: weekly usage to
~90 % by 19:00 (79 % at 11:18, 89 % at the end); wrap up items 1-4, then start the proof-of-concept client (videos ->
login -> character select against antprox's /REPLAY). HEAD against the base: **+789 pairs (app +787, wlib +2), 0 lost
outright.** 23 builders (20 Opus, 3 Sonnet; 27 rounds with GAD4 and DW1 resumed), never more than 7 at once; usage ran ~4 %/h at 6-7 builders, so stop times
were pulled in at 12:26 and the window reopened in small steps.

* **Items 1-4 (network, login, html):** P-CC2-1 landed (b36dec11: wlib takes matchbot's wdebug.cpp with E&B's revision and
  E&B's INFMSG; **0x850820, D175's last decided loss, pairs again**), CordCon::pumpClose and CordMgr::Compute_Ticks exact,
  ACK1 / Pump_Connections 0.37 / 0.38 -> 0.75 / 0.74 (CC2, NW); udpreplay byte-identical throughout (handshake 54/54). Login /
  character select: the windows' gadget callbacks are the client's SignalBaseClass::MemberCallback (new
  unknown_signalbase.h), Start_Game in as D64, every member of LoginInterface / AvatarSelectionInterface / LoginTaskClass
  defined; P-LG2-1 measured and closed (the written operator= stays) (LG). htmlview's tag parser 0x7710D0 written
  functional (D64, NOT EXACT 0.34, untested), Get_Value exact (HV).
* **The POC client (items 5-9):** WinMain 0x526DE0 byte-exact in the new `app\main\main_client.cpp` and its 14 helpers in
  `app\main\main.cpp` (MC). The ledger `.work/poc/ledger.md` (LEDGER): 5,274 functions on the core path, 1,792 missing at
  the start, a 37-item queue, antprox's /REPLAY read (it starts the client in its folder with `-PROTOCOL UDP -SERVER_ADDR a
  -GLOBAL_ADDR a`; authlogin.dll's GET /AuthLogin goes to antreplay; the exe imports authlogin.dll statically).
  `build.py link --program clientpoc` links every library with gen_stubs `--link --poc` stand-ins and deploys client.exe
  into `ClientPOC\release`; `tools/harness/clientpoc.py run` runs it and digests stubs.log (LINK). New today on the path,
  each with its own builder: intrface.cpp, gadget.cpp, gadget_list_manager.cpp (UI), gclass.cpp (GC: GClass, the client's
  name), deffont.cpp, font32bit.cpp (the real Font32Class), unknown_fontsound.cpp (FNT1), fontsys.cpp (FontStyleClass, FS),
  input.cpp, w32kbd.cpp, w32mouse.cpp, winmsg.cpp, w32window.cpp (INP), textgadg.cpp + stredit.cpp (TG), splash.cpp,
  gd_robj.cpp, gd_resize.cpp, unknown_66b770.cpp (GAD4), charview.cpp (CV: CharacterViewClass, +60),
  interface_static_sort_list.cpp (SORT1), interface_scene.cpp (IS), rect3d.cpp, fontsys_cursor.cpp, unknown_675120.cpp
  (BTN: the buttons and the text cursor), dynamic_window_background / class / render_object / horizontal / vertical.cpp
  (DW1); dynamic_window_text / multi_line_text.cpp (DW1, +177 over four rounds); local_interface_sort.cpp and the shared InterfaceSortScopeClass (LS); ui_login / ui_avsel on the real gadget, button, text-box, scope and signal-map classes. **Where it stands:** POC run 19 (16:02, d00a9ff6): the client starts, opens the real window and display, runs the font system, the menu task hands over to LoginTaskClass, CharacterViewClass builds its scenes, cameras, music and the login models, and LoginInterface is fully constructed; it runs 40 s without a crash and is killed. No screen is drawn yet: the login window's activation and update run on gen stand-ins, and FAIL_IF '!text' fontsys_cursor.cpp(86) fires twice (ui_login's / ui_avsel's local font-manager stand-ins). The startup movie completes at once (P-LINK-1); the scripted movie is skipped by its data (P-MC-1). Item 10 (antprox, D181) is not started.
* **Health:** clienttest links and passes again (103/103; CT, CT2: its LNK2005 stand-ins deleted, fakes rebuilt, expected.txt
  regenerated with every change explained); it had been broken two days unnoticed (P-CT-1), and broke again within two hours
  of the fix (the coordinator's check at HEAD 414513c5: 23 unresolved); CT3 (f1e3d0dc) links it at HEAD again (103/103,
  3,168 lines; clienttest.py takes udpreplay's Xtime / wdebug stand-ins and LIBCIMT, the exe no longer imports
  authlogin.dll); udpreplay build / run alex3 / handshake 54/54 pass at the end. The POC run found a real bug
  byte matching had hidden: combo_ffactory asked `_TheFileFactory` instead of `_TheSimpleFileFactory` and recursed (937c3ab9).
* **Decisions:** D179 (the POC's folder and modal-dialog rules), D180 (P-LG1-1 kept), D181 (P-POC-4, the user at ~12:40:
  antprox may run; HKCU edits to E&B keys allowed; unelevated). The coordinator's calls (client evidence, D137 / the
  evidence rule): P-POC-1 / P-MC-1 (no scripted movie: WinMain adds it only when moviescript1.txt exists, and ClientPOC has
  none), P-POC-2 (the 3-D avatar a stand-in), P-POC-3 (message box / dynamic windows stand-ins first); renames queued for a
  quiet window: SClient -> SpaceClientClass (P-LG4-1, the client's RTTI), InterfaceClass -> InterfaceMemberClass (P-UI-1),
  UnknownBDADC0Class -> ENBAssetManager (P-MC-3), FontStyleClass -> FontSys (§4.1); interim placements (D137): main.cpp's
  folder, unknown_signalbase.h, unknown_fontsound.cpp, winmsg.cpp, w32window.cpp, splash.cpp, unknown_66b770.cpp,
  unknown_675120.cpp, gclass.cpp's relation table, deffont.cpp's 0x684E00, fontsys.cpp's texture holder statics, the dynamic
  window row / column / element headers. New open: P-IS-1 (§3); after the handoff the user approved P-CT-1 (D182) and restored the intro movies' names (P-LINK-1 closed).
* **Records:** dee4187a's subject says +28, it is +26 (INP's verify counted stredit's pairs); ad4d5e36's subject was mangled
  by sed ("Add appientdynamic_window_..."; 6bf3c5fb gives the text). Python changes needing `/verify-approved`: build.py,
  gen_stubs.py, coff_alias.py, clientpoc.py, clienttest.py, udpreplay.py.
* **Traps:** ~90 from the reports, filed in workflow.md §3.0-§3.7 (a69a16fe and the handoff commit).
* **Next session first:** the POC's next failure (below and `.work/poc/runs.md`); then text drawing (Update_Text 0x6D64C0, 11.7
  KB 0x6CA0C0's layout core, fonttexture.cpp 0x6D8DC0); then item 10 against antprox (D181). The queue: `.work/poc/ledger.md`
  and §4.1's POC bullet.
* **Outside git:** `.work/run-2026-11-01-day/` (plan log, briefs, traps/), `.work/poc/` (ledger, runs.md, antlog), builders'
  scratch `.work/<id>/`.

### 2026-11-01 (09:30 PST, night): the network stack round, login and character select started; +314 pairs, 0 lost

Coordinator Opus 5.5. Base a230790d (#138 merged; `.work/imports.a230790d.json`); run branch `run/2026-11-01`, PR #139.
Plan log: `.work/run-2026-11-01/plan.md`. The user's goals: weekly usage to 80 % by 07:00 (69 % at 00:53, 79 % at
08:55); a soft goal of the client's network stack exact, then start-up, login and character selection. HEAD against
the base: **+314 pairs (app +294, wnet +20), 0 lost outright, no moves.** Daylight saving ended at 02:00 PDT: times
below are PST from then on.

* **Network stack (CC1, CC2, NW1-NW7, FB1; about 55 functions not exact at the start):** D176 landed (CordCon's 0xC0
  layout, an `__int64` key, the harness counters in `tests/udpreplay/cord_counters.h`); CordCon::write takes the
  client's `(channel, len, data, priority)`; cordcon.cpp in the client's function order with FAIL_IF / INFMSG lines
  in place; the CordMgr constructors, Init, Listen, Wait, Unlisten, ~CordMgr, Find_Connection, Cancel_Connect and
  the go-away sender exact; app\wwudp on wnet's E&B udp.h (P-NW4-1); wnet's E&B udp.cpp complete and tcpmgr.cpp's
  revision (+20); E&B's ArrayList::getPointer sets NULL on a miss (P-NW2-2) and tcpmgr.h's `FAILED = -1` (P-NW2-1).
  Two functional fixes from the client: CordCon clears `GoneAway_` on receive, and pumpClose gives up after 90
  seconds. udpreplay output unchanged throughout (run / loop / conn alex3, handshake 54/54). **Not met:** about 25
  functions remain (D99 rows aside), all partial or parked: cordcon's write / read / handlePacket / examinePacket /
  buildHeader / pumpClose / close / openc / pumpInternal / Cord_Get_Seq / Copy, CordMgr's Pump / Pump_Connections /
  Go_Away / ACK1 / ACK2 / Compute_Ticks, udpconn's Send_Data and 0x82CBF0, tcpconn's Key_Exchange and Listen, wnet's
  pumpConnections. FB1's Fable round (D89) parked Send_Data and pumpConnections (LIMIT REACHED).
* **Start-up, login, character select (LG1-LG3):** new `ui_login.cpp` (LoginInterface, 15 of 16 exact, +31), new
  `ui_avsel.cpp` / `ui_avsel.h` (AvatarSelectionInterface, base InterfaceClass, 20 written, 17 exact, +23);
  kernel.cpp / tsk_login.cpp +6 and 6 D99 rows; the rest of tsk_login is register / shape residue.
* **Other files:** galaxy_map.cpp complete (35 -> 136 with its iterators; GM1, GM2) and the new galaxy_map_client.cpp
  (+15); html: new `unknown_htmlattrib.cpp` (HtmlAttributeStackClass, all exact: **D175's three Wstring losses
  0x77AA10 / 0x77B030 / 0x77B690 pair again**), `htmlview.cpp` / `htmlview.h` (HtmlViewClass) and
  `unknown_htmlblock.cpp` (HtmlBlockClass) (+76; HV1, HV2); vendor_defs.cpp, weapontype.cpp, unknown_verb.cpp (NW4).
  D175's fourth loss 0x850820 comes back with E&B's INFMSG (P-CC2-1, drafted outside the tree).
* **Decisions:** D178 (P-NW3-1, the user at ~08:50). New open: P-LG1-1, P-LG2-1, P-VM-2 (§3). Interim placements
  (D137, the coordinator's): unknown_htmlattrib.cpp, unknown_htmlblock.cpp, galaxy_map_client.h, ui_avsel.h,
  wnet udp.cpp's direct includes of <string> and permstr.h.
* **Process:** the coordinator's question to the user (P-NW3-1) held the session from ~02:40 to ~08:50: heartbeats and
  launches stopped while every builder finished, and the 07:00 handoff slipped to ~09:30. Ask through the run's log
  and the report instead of a blocking dialog during an unattended run. Seven VMs for nine or ten builders saturated
  the pool and the importer lock from ~01:30 (20-30 minute waits; workflow.md §3.5). The coordinator fixed HEAD's
  udpreplay link (79859ca7: the Value_To_String(VerbEnum) stub). commit_mine swept neighbouring rows between
  builders several times (documents only; not repaired).
* **D178 landed (NW8):** NW3's wt/nw3-p1 brought onto HEAD (da2d4d2d): CordMgr +0x58 is MaxPerSocket_, the harness count in udpreplay; Connect 0x858EC0 and the new Set_Buffers 0x8578C0 (NAME 2) exact, growVector 0x85BC80: app +3, 0 lost, replay 0, udpreplay byte-identical. P-CC2-2: udpreplay.py links unknown_verb.cpp (1e7082c3, a Python change: the PR needs `/verify-approved`). Worktree `.work/wt/nw3` and branch `wt/nw3-p1` are fully landed and left for the user to remove (`python tools/vc6/wt.py remove nw3 --delete-branch`; the builder's removal was refused by the permission check).
* **Traps:** about 60 from the reports, filed in workflow.md §3.0-§3.9 (2026-11-01 bullets).
* **Next session first:** P-CC2-1 (E&B's INFMSG and MsgManager streams in wlib, with stubs for udpreplay / clienttest:
  brings 0x850820 back and unblocks cordcon's four log-bearing functions); update D175's notes in
  `docs/data/accepted-corrections.json` (three of the four pair again); the user's calls on P-LG1-1 / P-LG2-1 /
  P-VM-2; then §4's network and login bullets.
* **Outside git:** `.work/run-2026-11-01/` (plan log, briefs, traps), `.work/<builder>/` scratch (cc1, cc2, nw1-nw8,
  hv1, hv2, gm1, gm2, lg1-lg3, fb1).

### 2026-11-01 (D175): the decided-loss tools PR (#137) and wlib's configfile / xtime revision: +11, 4 decided losses

Opus 5.5, with the user. Base edbe036d (#137 merged); branch `run/2026-11-01-wlib`.

* **#137 (tools/decided-losses, merged):** an accepted-corrections entry with `moved_to: null` is a decided loss:
  pairs_cmp.py lists it under `corrected (accepted: D…)` with no gain required, verify_pr.py names it `(decided loss)`;
  D175's four wlib `configfile` entries (0x77AA10, 0x77B030, 0x77B690, 0x850820) are in the list.
* **wlib (D175):** E&B's configfile.cpp + xtime.cpp revision from `docs/attempts/8B2810/` (8 patches in
  WWONLINE_PATCHES); verify --lib wlib --lib wnet on 2 pool VMs: **+11 (configfile 10, xtime 0x8BAA50), 0 lost,
  4 corrected (accepted: D175)**; replay 0 differences (configfile's banner copied from `.work/replay`, workflow.md
  §3.9's trap). Only wlib's own files include configfile.h / xtime.h.
* **Where the four come back:** 0x850820 (`ostream::operator<<(manip)`) with cordcon.cpp's callers (pumpClose
  0x850260, handlePacket 0x851AE0, pumpInternal 0x853A30; cordmgr's Pump_Releases 0x859940); 0x77AA10 / 0x77B030 /
  0x77B690 (`ArrayList<Wstring>` / `Dictionary<Wstring,Wstring>` instances) with an unattributed app file at
  0x7772C0-0x77B7D0 (callers 0x779520, 0x779860; just before avatar.cpp 0x77B870; no assert or name evidence yet).
* **Next:** D176 (CordCon's 0xC0 layout, udpreplay's counters outside), then §4's t4 leads; the 0x7772C0 file is a
  new lead.

### 2026-11-01 (00:15): P-GH-11 landed (claims in the run PR body), symbols.json regenerated, D174's tie-break: +211, 0 lost

Coordinator Opus 5.5, the 2026-10-31 night session continued after the user's three asks: resolve PR #78, cut the
GitHub API volume and the claim emails, and settle the open proposals. Base d2df79bb (#78 and #135 merged;
`.work/imports.d2df79bb.json`); run branch `run/2026-11-01`, PR #136.

* **PR #78** (the night run, +212) merged after `/accept-d66` (TK5's move); the symbols.json regeneration was taken
  out of it (vc6-verify counted D173's corrected pair as lost outright).
* **P-GH-11 (#135, GH1):** maintainer runs claim in the run PR's body (`<!-- enb-run-claims -->`, `run_branch.py claim`
  / `release`; no issues, no emails); the Claims Action writes the live state to `claims-state` and `list` / `check` read
  it in one call (5-minute cache); claim waits back off; a 500-call budget floor; Checks run on master pushes and ready
  PRs only, a newer push cancelling the older run; `docs/data/accepted-corrections.json` (decisions only) read by
  pairs_cmp / verify_pr from master. Live-tested: a claim and its release in #136's body, no issue. The 2026-10-31 run
  burned the 5,000/hour budget (claims.py's per-issue scans) and opened 46 claim issues.
* **symbols.json** regenerated (79c13952): +6, 0x723AB0 -> 0x4B2AA0 `corrected (accepted: D173)`, 0 lost.
* **D174 (TB1, e94b3b1e):** objmatch's caller tie-break takes non-identical copies, D80's survivors, repeats the
  rounds until nothing more is credited, credits one of an object's folded symbols, and counts an EH funclet's call as
  its parents' (13,088 funclets mapped from the FuncInfo stubs): **+205 (app +191, ww3d2 +13, wnet +1), 0 lost**.
  Funclet-called copies whose parent is not exact yet wait for it (fontdatabase 0x6C6E20 on 0x6BEA90).
* **Decisions:** D173-D177 (the user). Open: P-VM-1 (later; deadline 2027-01-20).
* **Next session first:** D175 (P-TK7-1) in two PRs: a tools PR letting an accepted-corrections entry with
  `moved_to: null` pass as a decided loss (with D175's four addresses), then wlib's configfile / xtime revision from
  `docs/attempts/8B2810/` (+11). Then D176 (CordCon's 0xC0 layout, udpreplay's counters outside), then the leads in
  §4's t4 bullets. Builders: claims are in the run PR body now (builders.md, coordinator-pacing).

### 2026-10-31 (22:05, night): the triage plan's runs, 17 Opus builders; +212 pairs, 0 lost; symbols.json regeneration ready (D173)

Coordinator Opus 5.5. Base 20f0bf21 (PR #65 merged; `.work/imports.20f0bf21.json`); run branch `run/2026-10-31-t4`,
PR #78. Plan log: `.work/run-2026-10-31-t4/plan.md`. The user's goal: keep building, weekly usage to 70 % within five
hours (63 % at 17:50, 68 % at the handoff). HEAD against the base: **+212 pairs (app +143 written, +23 by tie-break;
wlib +46), 0 lost outright**; the one move, 0x8C0FD0 delta_money -> unknown_login_data, is D66 (iii) / (v) (TK5).

* **The previous session's handoff (the user's request at 18:05):** its 18:45 entry was an uncommitted hunk in the
  tree, not on master (first misread as landed): committed here (e3f6a984). The rest of it was clean.
* **Builders (TK1-TK19, Opus, each a few of the triage plan's runs or a lead from an earlier report):**
  control_keys_manager (TK1, +7 and +13 tie-break; P-H11-2 solved: a hash_map value's private destructor with the map
  as friend), attrib_dir (TK2, +6), fontdatabase / fontmanager (TK3, +7), wlib wtime.cpp complete from RenegadeGR's
  copy and wlib built with /GX (TK4, +27), lookup_table / delta_money / policy (TK5, +16), ui_avatar_cust and the new
  ui_avatr.cpp (TK6 / TK14 / TK15: 4 -> 32 and 0 -> 19; class names from the client's RTTI), wstring.cpp's E&B
  revision (TK7, +19), cordcon (TK8 27 -> 48; TK17 forms only), landdmap / pkupdate (TK9 +9, TK18 +1), ui_line_display /
  tutorial_manager (TK10, +13), dbgconn (TK11, +5), the new galaxy_map.cpp (TK12 / TK16, 0 -> 22), pkgadget /
  client_lego_impl (TK13, +1 and 16 D99 rows), proj_man (TK19, +3). Hint verdicts: right in every run but one
  (ui_avatar_dialog was ui_avatr.cpp by its __FILE__).
* **Proposals for the user (§3):** P-TK3-1 / P-TK2-1 / P-TK5-1 (objmatch's caller tie-break over non-identical copies,
  D80's survivors and folded symbols: +82 and +45 measured separately, 0 lost; land together after a full verify),
  P-TK3-2 (EH funclets count as their parent's callers), P-TK7-1 (E&B's configfile / xtime revision: wlib +11 for 4
  app template instances lost). P-TG4-2 updated (five dead finds).
* **symbols.json (the previous handoff's first item):** on the quiet tree, a full verify recorded (292e9aa6: ui_avatr's
  15 pairs were missing from imports.json). The regeneration with every library's objects gave +6 and lost 0x723AB0
  outright (KVAccessorClass<UnknownB016DCType>'s ??_G, paired by D171's learned-slot self name until symbols.json
  names it exact: AR1's class). SY1 found the loss is a false pair moving to its true address 0x4B2AA0 (the client's vtable layout); the user accepted it (D173). The regeneration (+6, 0x723AB0 corrected; dc424b62) was then taken out of the run's PR
  (b980c8e9, the user's choice): vc6-verify counts 0x723AB0 as lost outright and runs master's tools, so it lands in a
  follow-up PR once master's verify reads accepted corrections (P-GH-11's tools PR). `.work/pseudo/` was rebuilt from it. A regeneration feeds a run's late phases into its early ones (SY1's trap, workflow.md §3.4). symbols.py without `--objs` reads no objects (TK13's trap, hit
  again here).
* **Process:** GitHub's API rate limit (20:22-20:32) blocked claims and the PR sync; claims hang after it. Claims
  released unused: #98, #99, #111, #116, #124, #128, #133, #134.
* **Traps:** about 30 from the builders, in workflow.md §3.1-§3.9 (LC1's literal trap corrected: literals are merged
  across objects).
* **Next session first:** the user's calls on P-TK3-1 / P-TK2-1 / P-TK5-1 (one tie-break change, +82 / +45 measured,
  landed after a full verify) and P-TK7-1; then the leads in §4's t4 bullets (ui_avatr / ui_avatar_cust, galaxy_map,
  cordcon, landdmap) and the triage plan's remaining runs.
* **Outside git:** `.work/run-2026-10-31-t4/` (plan log), `.work/sym2/` (the regeneration's verifies and objects),
  `.work/tk*/`, `.work/sy1/` (builders' scratch: forms, patches, measurements named in §3 / §4).

### 2026-10-31 (18:45): handoff; D172 landed (the triage table tracked); master 20f0bf21

* **State:** master 20f0bf21 holds the day's three runs (PR #41 +1,102, #64 +30, #65 D172); the tree is clean,
  no VM leased, the pool stopped. Local branches cleaned with `run_branch.py cleanup` (wt/pins kept: its own M4
  measurement commit). Claims #58-#63 close at the Claims Action's next reconcile (their PR merged).
* **Decisions today:** D167-D172 (the user). Open for the user (§3): P-VM-1 (the pool's VM base before 2027-01-20),
  P-TG3-1 (CordCon's harness counters out of the class: recommend yes), P-TG4-2 (D130's dead spenders kept for
  another function's pair: recommend keep).
* **Usage:** weekly 63 % at the handoff; D163's API credits about $43.40 of $200 spent (`ENB_ANTHROPIC_API_KEY`,
  workspace `enb-d163`, limit $60).
* **Next session first:** regenerate symbols.json on the quiet tree to record D171's +841 (workflow.md §3.4: full
  verify of every library before and after, pairs_cmp gain-only, then `.work/pseudo/` rebuilt), then the triage
  plan's runs (§4) under D172's reading rule.
* **Outside git:** `.work/triage/` (the batch ids, raw results, plan.md; the results expire 29 days after
  2026-10-31), `.work/sym/` (the first regeneration's objects and copies), `.work/run-2026-10-31-api/` and
  `.work/run-2026-10-31-t2/` (plan logs). No processes running.

### 2026-10-31 (18:05, evening): the triage's second test (boundary runs, 18 of 23); +30 pairs, 0 lost; branch cleanup

Coordinator Opus 5.5, two Opus builders. Base a581d2cd (PR #41 merged; `.work/imports.a581d2cd.json`); run branch
`run/2026-10-31-t2`, PR #64. Plan log: `.work/run-2026-10-31-t2/plan.md`. The user asked for one more run to firm up
the triage's score (D168, P-API-4) before finalizing it. HEAD against the baseline: +30 pairs, 0 lost. Weekly 62 % ->
63 %.

* **The test:** six triage runs between two *different* files (the hint had to choose), 23 functions; the builders
  decided each file from the client's own evidence before reading the hint. Result: right 18 of 23 (15 proven by a
  pair); the 5 misses are one object no evidence names (the screen fade, now unknown_screenfade.cpp). Accepted with
  its reading rule as D172 (the table tracked in `docs/data/triage.*`).
* **TG3** (#58-#60, +16): CordMgr's SYN1 0x85A3B0 / SYN2 0x85AB30 exact (the hint right 5/5 for the run, wrong
  kind on two); new app/client/unknown_screenfade.cpp, 10 exact (0x7FF010-0x7FFBE0, 0x42F250; the hint said
  scriptedmovie: wrong 5/5); sbaseview 0x69CBE0 / 0x69CC10 / 0x69CCD0 / 0x69CDE0 exact (right 3/3). P-TG3-1 open.
* **TG4** (#61-#63, +14): three files the client names by its asserts started: ui_combobox.cpp (0x57A330,
  0x57AAB0, 0x57AC70, 0x57AD50 exact), cameraeffects.cpp (0x6E3710, 0x6E37F0, 0x6E3B60 exact), ui_avatar_cust.cpp
  (0x550670, 0x550970 exact, 0x550A10 NOT EXACT register); the hint right 10/10. P-TG4-2 open; P-TG4-1 (ui_chat_panel.h's
  UIChatComboClass is UIComboBoxClass: move it into a ui_combobox.h) is a placement, the coordinator's (D137): accepted,
  at the files' next edit (§4 item 1).
* **Branch cleanup (the user's request):** 16 stale local branches deleted (all merged or the same patch as a commit
  in master), local master fast-forwarded, wt/pins kept (its own M4 measurement); the remote had nothing left over.
  `run_branch.py cleanup` (6e3fb718) does this at each handoff now (coordinator-pacing skill).
* **Traps:** TG3's and TG4's in workflow.md §3.3.

### 2026-10-31 (15:40, day): D163's triage done (D167-D170), D169's /accept-d66, D171 landed; +1,102 pairs, 0 lost

Coordinator Opus 5.5, up to three Opus builders at a time. Base d290dff0 (PRs #39 and #40 merged;
`.work/imports.d290dff0.json`); run branch `run/2026-10-31-api`, PR #41. Plan log: `.work/run-2026-10-31-api/plan.md`.
The user's goal: work §4's open items until the weekly usage reached 70 %; at 14:20 the user accepted P-AR1-1 (D171)
and stopped new work, asking for the symbols.json regeneration and then D171. HEAD against the baseline: **+1,102
pairs** (app 423, ww3d2 403, wwaudio 142, wwlib 53, wwsaveload 29, binkmovie 24, wwmath 12, wwshade 9, wwdebug 6), 0
lost, 0 moves. Weekly usage 59 % -> 62 %.

* **Decisions:** D169 (`/accept-d66 SHA` passes a PR's D66 moves through vc6-verify; PR #40, the first use on #39),
  D170 (the triage's full run on Sonnet 5.5 over the application range), D171 (P-AR1-1, objmatch's self-name round
  with the vtables it learns). P-API-4 (D168's revisit) is open in §3.
* **D163's triage (D167, D170):** `.work/pseudo/` rebuilt (20,588 functions); `tools/re/triage.py` (build, submit,
  status, fetch, ingest, calib, plan, score, show). Calibration on 300 redacted known answers: Haiku 5.5 kind 79.7 %,
  file 40.0 % (failed D167's gate), Sonnet 5.5 89.3 % / 63.2 % (passed). The full run: 14,753 answers, 0 errors, about
  $40.70 (with the calibration $41.57, with the pilot about $43.40 of the $200). `.work/triage/plan.md`: 161 runs of
  3+ neighbouring functions with no pair and one suggested file (72 agreeing with both neighbours), 2,735 template
  instances, 379 library kinds in the app range. TG1 and TG2 built six of the runs: the hinted file right 23 of 23;
  `score` after the run: 1,824 hinted functions exact, file right high 494/494, medium 1,206/1,251, low 58/79.
  builders.md points at `triage.py show` (a hint, not evidence).
* **Builders** (all Opus; traps filed in workflow.md §3.1-§3.6):
  * UG2 (ui_group.cpp, claims #42 / #43): +3: 0x598370 exact, 0x596770 / 0x592C50 / 0x595530 / 0x5946D0 written NOT
    EXACT; 0x597E40 was exact through 13 dead reads, reverted under D130 (afaac70a, the limit is 6 per function).
  * MU2 (ui_manu.cpp, rs_track.cpp, #44 / #45): +17: rs_track 0x462610 / 0x462650 / 0x462690 exact (Unknown462690Class,
    a CullableClass), ui_manu 0x5B4B10 / 0x5B5320 / 0x5B5CD0 NOT EXACT (inline budget), 0x5B6060 exact.
  * TG1 (triage runs avatar_desc 0x4C1B80-0x4C2BB0, sclient 0x741BB0-0x7427C0, #46 / #47): +9: avatar_desc's seven
    Get_*_Offset (Vector2 by value) and Save_Defaults 0x4C2360 exact, SClient 0x742530 exact; Shutdown 0x741BB0 NOT EXACT.
  * AR1 (aux_roots' unpaired small functions, #48-#50): the 68 split as 0 not emitted, 4 different, 64 identical but
    uncounted (46 relocation-only ties of unnamed template vtables, 18 short `??1`); +4 (0xB01A40 = ProjectedDecalClass's
    conversions, pad 15) and P-AR1-1. Round 2 (the user's order): symbols.json regenerated gain-only, +116
    (3021179b: symbols.py's `same()` treats `??_E` / `??_G` of one class as one symbol, D115 registers known
    initialiser targets; my first regeneration had lost 268 outright and was not kept), then D171, +841 (69f21f4b; a
    learned slot never names an address symbols.json gives another function). `.work/pseudo/` rebuilt (18,981).
  * AR2 (aux_roots' leads, #55-#57): +103: 0x709A90, the client's names for eight generated value types (NAME 5 from
    their KVPairs' Get_Type_Name), out-of-line enum conversions (ENUM_EXTERN, new generated stubs/aux_roots_stubs.cpp),
    22 identical functions named by vtable slot; pad 10.
  * CT1 (UG2's proposal (b), #51): ~CTA_Request_PacketClass 0x86F1C0 out of line, byte-identical (D99 row);
    0x5946D0 still NOT EXACT 0.55 (inline budget).
  * TG2 (triage runs land / heightfield / landdmap, #52-#54): +9: landdmap's helpers 0x4676D0-0x467780 and 0x4677B0,
    Apply_Colors 0x46D410, Get_Triangles 0x465D30 (was Fable-eligible), 0x466140 moved to heightfield.cpp
    (Get_Height_Byte) exact; 0x466F60 / 0x46D6B0 / 0x4654E0 NOT EXACT.
* **Coordinator:** progress.md §4 rewritten to outstanding work only (9f9ac26d); vidtest.cpp's stale viddeco.h include
  dropped; the D163 key setup (`ENB_ANTHROPIC_API_KEY`, never `ANTHROPIC_API_KEY`).
* **Placement (D137, coordinator):** UIGroupMemberUnknown2CClass (ui_group.h) and ui_cpit.h's UICpitUnknownD0Class are
  one class (ctor 0x5DBFC0, 0x28 bytes): merge into ui_cpit.h at either file's next edit (§4 item 1).
* **Usage:** weekly 59 % -> 62 % (about 2.2 M builder tokens across nine builder rounds).

### 2026-10-31 (10:20): D163 (a), the API-key pilot: LC1 +2 pairs for $1.85; scriptedmovieline.cpp

Coordinator Opus 5.5 on the subscription; one builder headless (`claude -p`, Opus 5.5, `--permission-mode auto`,
`--max-budget-usd 25`) on the separate key `ENB_ANTHROPIC_API_KEY`. PR #37 had merged, so a new run branch
`run/2026-10-31-pm` from 84c61e2c (`run_branch.py start --date 2026-10-31-pm`), draft PR #39, claim #38. Plan log:
`.work/run-2026-10-31-pm/plan.md` (launcher `launch_LC1.sh`, stream `LC1.jsonl`). f3c15d2a (D167, D168), committed
on the local run/2026-10-31 after PR #37 merged, cherry-picked here.

* **LC1 (ff4ffbbe, P-SM1-3 and P-SM1-1):** the line class 0x7FFC50-0x7FFE9F in its own file
  app/client/scriptedmovieline.cpp (NAME 1, provisional: no asserts), linked just before scriptedmovie.cpp;
  ScriptedMovieParamsClass merged into ScriptedMovieLineClass. Against 84c61e2c: +2 (0x7FFC70, 0x7FFCB0), two
  D95(c) moves (0x7FFD30, 0x7FFDC0), lost outright none; replay 0. 0x7FFC50 exact but its 13 bytes occur at five
  other addresses (D99). 0x7FFEA0 stays in scriptedmovie.cpp (it shares the 'CREATE_OBJECT' literal with 0x803310).
  0x803310 still NOT EXACT (inline budget 0.63): the next lead, under scriptedmovie's claim.
* **The pilot's numbers (D163 (a)):** 63 turns, 9.5 minutes, $1.85 at list price, about $0.93 per pair gained.
  Tokens: input 118, cache write 96,845, cache read 4,327,669, output 25,169 (thinking 8,857). The builder's own
  estimate was "~400k tokens", about a tenth of the 4.45M with cache reads: the self-reported token figures in
  earlier plan logs (LD6 ~400k for +19, LD7 ~250k for +5) are the same kind of estimate, so compare runs by the
  stream's `total_cost_usd` / `modelUsage`, not by builders' reports. A headless builder needs no Agent tool:
  the launcher script, the brief file and the stream's result line were enough.
* **Traps:** LC1's in workflow.md §3.3 (62269192).
* **Usage:** the subscription's week stayed at 59 %.

### 2026-10-31 (09:15, morning): D164-D166; FAIL_IF's && form (+6), the caller tie-break (+317 pairs), the progress card fixed

Coordinator Opus 5.5 with two builders, one at a time. Base 56b6c79e (PR #13 merged; `.work/imports.56b6c79e.json`); run
branch `run/2026-10-31`, PR #37. Plan log: `.work/run-2026-10-31/plan.md`. HEAD against the baseline: +323 pairs, nothing
lost outright.

* **Decisions:** D164 (P-MU1-1, explicit instantiations for out-of-line template copies), D165 (P-SM2-1, FAIL_IF's
  `&&` form), D166 (the caller tie-break; D66 (vii)). D163 (the API credits) was not started: still first in §4.
* **FI1 (Opus, 2943f972, D165):** the `&&` FAIL_IF in unknown_debug.h, app 5,127 -> 5,133 (+6: scriptedmovie 0x803310,
  co 0x6FEC40, ini_manager 0x4EB1B0, px 0x44C2E0 / 0x44C520 / 0x44C690), 0 lost. Four knock-ons fixed in their own files
  (no per-file macro): client_lego_impl 0x72D5F0 (`break` for `return`), co 0x6FFFF0 and sclient 0x750260 (one dead
  inline call each to restore the inline budget the cheaper macro freed), ui_cpit 0x57F240 (one more implicit key name).
* **TB1 (Sonnet, cf19989a + 89b35501, D166):** objmatch's `caller_tiebreak` (verify / compile_and_match only, not
  `appfile.py match`), a `tiebreak` list per file in imports.json (also in `in_tree`), pairs_cmp's tie-break lines. Full
  verify of all 11 libraries twice, identical output: +317 pairs (app 259, ww3d2 40, wwaudio 7, wwlib 5, wnet 3, wwmath 2,
  wwsaveload 1), ambiguous 340 -> 315, replay 0 files differ. Bytes unchanged (identical copies already counted as exact
  bytes). 0x584C80 / 0x47CF50 stay ambiguous until their callers 0x57DD20 (ui_cpit) / 0x47A2F0 (land) are exact.
  0x62A5D0 is held by pkcolorization and scriptedmovie (D20; kept, TB1's stricter variant not taken). pacing.py's
  pairs_cmp parser fixed for the new lines (d7a7b262).
* **Progress card (the user's request):** the daily job was dropped in cff55ff and nothing replaced it, so the card stood
  at 2026-10-29. `run_branch.py ready` now regenerates and commits it (`--co-author` for D71). 'Bytes rebuilt' = byte-exact
  + CRT / third-party + linker output, those three in greens first (db82df8d): 46.50% rebuilt (30.62% byte-exact),
  34.34% written in C++ (52c8e4d4). The user's question answered in the session: the outstanding work is unattributed +
  NOT EXACT + stubbed (~53.5% of .text); runtime and linker output come back with the toolchain (EH stubs with their
  functions).
* **Traps:** FI1's in workflow.md §3.1 / §3.3 (88460e4a), TB1's in §3.4 (cf19989a, d7a7b262).
* **Usage:** weekly 58 % -> 59 %.

### 2026-10-31 (03:45, overnight): the quiet tree closed, land item 5's next round, seven new files; app 4,761 -> 5,127 in tree, +475 pairs, 0 lost

Coordinator Opus 5.5, one to three Opus builders at a time (pacing to the user's ~60 % of the week by 07:00: 50 % at
18:40). Base c0913c2b (`.work/imports.c0913c2b.json`); run branch `run/2026-10-30`, draft PR #13. Plan log:
`.work/run-2026-10-30/plan.md`. Every library verified gains-only throughout; no address lost outright against master.

* **Quiet tree (§4 item 1) closed.** Most of it was already done on 10-27 (D94(b), D95(b), D100, park45 / park117, the
  packets' comments, names-review). New: symbols.json's 0xB006F4 is ClientObjectClass's MultiFixedPoolDecalSystemClass
  vtable (379c29da; symbols_named.json entries take `kind` and `replaces`); D107 done (QT1 bb502e83: the
  `Unknown_BE8B38Class` views are OptionClass, 0 / 0); P-H7-1 (f918e190): sgistl_adapt.py drops `typename` from the
  pair<> return types, so `hash_map::insert` compiles, but the two explicit specializations stay (removing them loses 13
  app pairs); a full verify of all 11 libraries left imports.json unchanged.
* **Land (§4 item 5).** LD6 (dd60da4c..a1a48eb6, +19 pairs): the unreferenced out-of-line copies of inlined helpers
  0x46EE60..0x46F0A0 / 0x470EF0 / 0x474590, 0x46E120, Build_Index_Buffers 0x478240, Save_Decorations 0x479A50, the
  decoration ini reader's string helpers (+7). LD7 (55f1d2c5, +5): Render's sea Adds as a macro and its world
  transforms as `Set_Transform(D3DTS_WORLD, Matrix4(true))`: 0x47D3D0, 0x47F300 (one of the two land copies accepted
  as lost on 10-27, back), 0x47F3F0, 0x47F470, 0x47F4E0; Render NOT EXACT (2,622 -> 2,222 rows; the client's is ~5,600
  instructions to our 2,400: structural, LD8). P-LD6-1's inline-helper lever gained nothing on 0x47A2F0 (its insert
  0x47D690 is byte-identical but `multiple` in the client) or 0x47C6A0 (7 forms). LD8 (eb8fdfe9..fce1f069, +7):
  heightfield's Get_Height 0x464600, Load_PGM 0x4637C0, insert 0x466180 and the vector helpers 0x4667D0-0x4668A0;
  Get_Downhill / Get_Normal / Get_Triangles / Cast_OBBox residues down; Load 0x4634F0 a LIMIT candidate. VIDTEST
  drawcheck PASS at frame 900 each time, sbs 1.74-1.97 %.
* **New files from the client's __FILE__ asserts:** rs_track.cpp (RT1, 0 -> 102, 83 of 86; RsTrackClass moved into
  rs_track.h from co.cpp / cpacket.cpp); proj_man.cpp (PM1, 0 -> 61: Renegade's pscene_projectors.cpp code in a
  ProjectorManagerClass, StaticShadowTexMgrClass; only 0x493620 parked); ui_group.cpp (UG1, 0 -> 52); ui_cpit.cpp (CP1,
  0 -> 62, UICpitClass into ui_cpit.h, Unknown5BB320Class moved to sclient.h); ui_manu.cpp (MU1, 0 -> 34); ui_scut.cpp (SC2, 0 -> 40, UIScutClass out of ui_cpit.h); ui_chat_panel.cpp (CH1, 39 exact, UIChatPanelBaseClass in its header for now).
  scriptedmovie.cpp continued: SM1 +28 (19 functions, two of UI1's parked rows), SM2 +12 (ctor 0x8000C0, Create_Light
  0x805B60, Play_Audio, the three effect commands).
* **GitHub:** the user made EnB and `.github` public; the coordinator applied, at the user's request, the master
  ruleset (`Protect master (D148)`, `checks` + `vc6-verify` required), private vulnerability reporting and secret
  scanning with push protection (github-plan.md §4.5.7). The Claims Action refused a fourth maintainer claim while
  the user's org membership was private (the token saw no MEMBER); the user made it public and later claims passed.
* **Decisions:** D163 (P-API-1, the API credits: pilot builder, then a Batch API triage; first item of the next
  session). P-SM2-1 accepted 2026-10-31 as D165 (FAIL_IF's form). P-MU1-1 accepted 2026-10-31 as D164
  (explicit instantiations for out-of-line template copies).
* **For the user to confirm:** 0x584C80 (CP1's 7f6f84e5 credited it to ui_cpit, 9d9b074c unattributed it: our
  Create_Get<FontStyleClass> is byte-identical to the client's Create_NEW there). Not in master's baseline, so nothing
  is lost against master; CP1 called it D66(vi), but it is not in any ambiguous list.
* **Placements (D137, coordinator):** Unknown5BB320Class in sclient.h (CP1); ui_group's +0xE8 object 0x5927E0-0x593180
  in ui_group.cpp (UG1); UnknownAEEA88Class in ui_scut.h (SC2); rs_track.h's interim rs_list / rs_proj_sup classes (RT1). P-SM1-3 / SM2: the line class
  0x7FFC50-0x7FFDC0 (with 0x7FFD30 / 0x7FFDC0) gets its own file between option.cpp and scriptedmovie.cpp at
  scriptedmovie's next edit (removes the auto_inline pair around 0x7FFD30).
* **Traps:** about 45 rows and bullets filed in workflow.md §3.3, 3.4, 3.5, 3.6, 3.9 (b58b4cd1, d07ef55b, 76d90b1d,
  ff6451d2, b013383b, 95699838, 373934e4, 080b1a6b, c38ea9e3, ef6397da, f341b852, c5724b6f). Incident: more than four parallel
  `appfile.py match --pool` jobs half-created the clone enb-vc6-07 (destroyed).
* **Usage:** the week 50 % -> 58 % (the user's target ~60 % by 07:00; the coordinator's own work and the session window
  on top); 13 builder runs, all Opus, ~0.1-1M tokens each (the plan log has each). Final verify of all 11 libraries at
  15c75b71: 0 / 0 against the committed imports.json, replay 0 files differ.

### 2026-10-30 (evening): the Character and Starship Creator analysed (CSC.md); D160-D162

Interactive session with the user, no builders, no tree code changed. EA's promotional Character and Starship
Creator (2002-09-13) analysed: [CSC.md](CSC.md). It holds about 2.4 MB of the client's own front end as it stood
at launch, built from `C:\Projects\G` with VC6 RTM and linked non-incrementally with `/OPT:REF,ICF` (§1.1).
Byte-exact rebuild: no (RTM toolchain, 2002 libraries, 267 of its 343 app files not in the tree); functional:
later, once the client's character-creation screens exist. Findings: four new source file names and the
`Tools\Avatar Creator` folder; 98 tree functions exact in CSC but absent from the client (e.g. `DynObj::DynObj()`
0x44AC70, NOT EXACT); the creator file writer that the client's `unknown_creator.cpp` reads; 2,143 masked 1:1
function pairs (701 file attributions agree, 4 disagree, 22 new). No provisional `unknown_*` file settled. The
user accepted P-CSC-1..3 (D160-D162); D161 applied to source-tree.md and toolchain.md §1.2. Scratch in
`.work/csc/` (Ghidra project `%LOCALAPPDATA%\EnB\ghidra_csc`).
* **Left:** D160(a), listing the 98 against not-exact.md / the attempts log so builders see the 2002 evidence
  before a retry.

### 2026-10-30 (day): the repository on GitHub (Open-EnB/EnB, private); claims and the verify service; the final public read; D153-D159

Interactive session with the user, no builders. The repository went up to GitHub private (D152), after the
history rewrite that removed the private reference decoder (D153); EA's reference traces froze into a release
asset (D154); the test programs became siblings under tests/ and capharness retired (D155).

* **P-GH-10, coordinating outside contributors' agents** ([github-plan.md](github-plan.md) §4): claims are
  GitHub issues kept by the Claims workflow (`tools/claims.py`, D156); every PR is verified before master by a
  polling service on the maintainer's host (`tools/vc6/verify_watch.py` as the scheduled task "EnB verify watch",
  `verify_pr.py`; no self-hosted runner), posting the `vc6-verify` check; contributors' PRs land through
  `verified/prN` landing PRs (D157); the coordinator's run branch, draft PR and claims go through
  `tools/run_branch.py`. Live on master since PR #1; the first automatic verify ran on PR #8. The rehearsal waits
  for the first outside contributor; automerge stays off until it has passed.
* **The final read before going public** (PR #9): every hand-written doc read; personal and machine detail
  removed, the earlier unpublished research described generically, conduct reports through GitHub's private
  reporting, the SDK copies recorded with SHA-256 hashes (D5), stale statements updated.
* **File headers (D158)** and **unknown members (D159)**: about 330 of our files now start with `// Earth &
  Beyond client (reconstruction)`; 157 imported files changed for E&B carry importer.py's note; 590 uses of
  `m_UnknownXX` became `UnknownXX` (WWAudio's kept). Full verify gained [] lost [], imports.json unchanged, replay
  0 files differ.
* **Org profile:** `Open-EnB/.github` created private (profile README with the non-affiliation notice, default
  SECURITY and code of conduct); it goes public with EnB.
* **Trap** (filed in workflow.md §3.8): app code can name an imported library's own members
  (soundlib.cpp's `using AudibleSoundClass::m_Unknown7C`): a rename across our files must leave those alone. The
  first verify caught it as compile errors.
* **Left (github-plan.md §4.5.7):** the public switch (`.github` first, then EnB; the ruleset with `checks` and
  `vc6-verify` required; private reporting; secret scanning), the rehearsal, a token scoped to EnB for the
  coordinator, the Actions version bump. P-VM-1 (the build VMs need replacing by 2027-01-20) stays open.

### 2026-10-29 (14:55, day): slow pace, two Fable rounds, D126-D141; app 4,549 -> 4,761 in tree, +289 pairs, 52 D66 moves, 0 lost outright

Coordinator Opus 5.5, 08:40 to 14:55 (launches closed 14:30; IB3 at the user's word). Base ad6562e (the history
rewrite's new master: every commit re-authored, old tip aeeb5bc). 19 builders, up to five at a time (17 Opus; F8 / F9
Fable); weekly usage 38 % -> 47 % (the Fable rounds about 2.5 points of it). Plan log: `.work/run-2026-10-29/plan.md`.

* **History rewrite (D126):** tools resolve refs at run time and are unaffected; the tracked files' old short hashes
  were rewritten through the old -> new map at this handoff (same length, no line moves; full verify 0 / 0), and the
  map is kept as `docs/commit-map.txt` for the old hashes in commit messages.
* **Fable (D135, outside the day's budget):** F9 made the verb object's five inline-budget functions exact (+6: the
  client's three static set helpers, a new §3.1 lever); F8 narrowed co.cpp's per-find spender (0 pairs; the
  'non-tail nested multi-return expansion' lever, 0x6FBEF0's frame). Measured cost: ~1.6 % of the week per hour per
  Fable builder, F8 ~1.1 % in all. D136: the queue is not pruned; rounds are scheduled more often.
* **Builds:** sclient's leftovers (SC3, 0x750260), the packet classes (PK3: DECAL / COLORIZATION, the verb merge),
  views (LD4: view.cpp / uiview.cpp / loadingview.cpp, +54; UI1: intrface.h, sbaseview.cpp, scriptedmovie.cpp),
  co_subtype_base.cpp (CS2, D132), land's vertex struct (LD5), fontmanager (FU1 +35, LS1 split_string.cpp +28), the
  proximity leftovers (PX3 +30), the shared-helper / while-loop rounds (HL1, HL2, HL3). Last: PX4 (0x454730's OBBox helpers +4), HL3 (Load_String in the client's form, 2 rows), IB3 (0x6FD310 parked for good, D140), UI1 (+62 in all).
* **Decisions:** D126-D141 (§2): the hash rewrite, D101's sbs criterion met, 0x750C20 parked, the ??_E / ??_G rule
  kept (D129), D130's one limit of 6 dead inline-budget spenders per function, D131 / D132, the aux_roots pad kept
  (D133), the two Fable rounds (D134 / D135), D136, interim placements delegated to the coordinator (D137; §4 item 8
  lists them), D138 / D139 under it, D140 (0x6FD310's last round: parked for good), D141 (every variant compile
  counts as a form; F9's, HL1's and HL2's overruns accepted). Open for the user (§3): P-UI1-1 (clienttest needs
  build/art/MSS32.DLL), accepted afterwards as D142; D143 (read the install folder in place, copy from it) the same
  day.
* **Coordinator lesson:** S8's five items were already done; check a §4 item's addresses against imports.json and
  attempts.py before briefing it (workflow.md §3.6).
* **Next:** §4 items 2, 5, 10 carry the builders' leads (sclient 0x74CA90 / 0x740050, P-LD4-1's follow-ups, the
  stand-in switches to SplitStringClass / FontSplitStringClass, P-FU1-1 FontSys, Resolve 0x487660's stash); one
  Fable round per run from item 7 (D136); the symbols.json names 0xB006F4 / 0xAEDE88 on a quiet tree.

### 2026-10-28 (17:00, day): the 24-hour run; packets -> object model; app 3,797 -> 4,549 pairs, 0 lost; D119-D125

Coordinator Opus 5.5, 2026-10-27 21:55 to 2026-10-28 17:00 (launches closed at 15:50; a hold 07:20-08:45).
Base c756cbf; HEAD +940 pairs against it (app 3,797 -> 4,549; all libraries 8,914 -> 9,773), no address lost outright
(D119's 0x474080 moved to ambiguous; D66 (i) / (v) moves only). 29 Opus builders, two at a time; weekly usage 15 % ->
37 %. Plan log: `.work/run-2026-10-28/plan.md` (every launch, report and heartbeat).

* **Packets -> object model (the user's interest; docs/packet-flow.md is the reference):** PF1 wrote packet-flow.md;
  co.cpp's bases / ctor / dtor (CO1), CREATE 4 / CHANGE_BASE_ASSET 38 / Set_Model (CR1), postate.cpp 13 states (PS1),
  extrap.cpp (EX1), the per-frame update and Do_Frame (UP1, DF1), the effects factory eff_o.cpp (EF1, EF2), co.cpp's
  rest (IB1, DM1), co_subtypes.cpp for CREATE's types 24 / 28 (CS1, D122), dynamic_obj.cpp's DynObj (DO1) and the whole
  proximity system px_* (PX1, PX2: built but never run in retail, §2.6), cpacket.cpp's every handler in source (CP1, CP2:
  97 exact / 10 NOT EXACT / 0 not rebuilt), sclient.cpp's object-facing members (SC1, SC2). clienttest drives the real
  CREATE / REMOVE / SUBPARTS through a fake asset manager (HN1) and grew 38 -> 103 checks.
* **Land and the main view (Next Step 5):** the lighting difference was VIDTEST's sun input (LD2: acos), the client's
  decorations replace viddeco (P-LD1-1), D119's Create_* form, D120's `--art build/art` default (LD3), mainview.cpp new
  (LD3, MV1, HN2, MV2: zone / wind / stars loaders, Add_Object / Remove_Object, the render path, Shutdown; every
  function tried), WW3D::Set_Gamma through WW3D_API_PATCHES (HN2).
* **Packet classes (Next Step 3):** PK1's self-name round (8370176, +293, for the user's decision in §3), PK2's value
  constructors with the union kept (T14 solved).
* **Tools:** gen_stubs writes `const RefCountPtr<T> &` / by-value RefCountPtr stand-ins (SC1, P-T18-2);
  `tools/re/symbols_named.json` with `symbols.py --apply-named` (MV2); `tools/harness/artdir.py` (LD3);
  `tools/vc6/auxpad.py` (HX1); wt.py bring-over landed every builder (refuses D66 / D119 moves: P-LD3-2 / P-CS1-2).
* **Decisions:** D119-D125 (§2). Open for the user (§3): 8370176's rule, P-HX1-1, P-IB1-1 with P-DM1-1, D101's sbs
  criterion (now met: 2.03-2.09 %), P-CS1-1, P-CS1-3. Traps from every report are in workflow.md §3.
* **Next:** §4 items 2, 3, 5 carry each builder's leftovers; the Fable queue (item 7) gained cpacket 62 / 8 as one round.
  Pool VM enb-vc6-06 has 6.2 GB of disk left. docs/imports.md in the main tree is stale: `importer.py report`.

### 2026-10-27 (20:30, night): decisions D96-D115, the audit, six tools, objmatch's range / initialiser rounds; +568 pairs, 0 lost

Coordinator Opus 5.5 (D96). Base e144a62; HEAD +568 pairs against it (+811 against c692c69, the day's start), no address
lost outright (one D66(v) move: dbgconn 0x821E40, still matched in connect). Plan log: `.work/run-2026-10-27b/plan.md`.

* **Matching (quiet tree, every library verified in full each time):** D100's range round +192 (38e745f) and its held-address
  refinement +25 (d8b8153); D94(b) `_$E` names skipped (9df983a, 0/0); D95(b) closed unimplemented (D114(a)); D114(b) the
  range widened by an object's lone exact COMDATs within 0x1000, +245 (86fd568); D114(c) symbols.json regenerated
  (10,422 -> 17,300 symbols) with symbols.py keeping a name's vtable / string proof beside `exact`, +72 (0253f43: the
  plain regeneration measured +63 / -323, it erased D88's evidence); D115's initialiser round +7 (c422c85: 0x709F40,
  inpkeys 0x42B420 / 0x42B540, permstr 0x4AE2D0, 0x729B00, 0xA06000 / 0xA06020). objmatch's order: D80, self name, D80,
  range, D80, initialiser, D80 (tools/re/README.md). `.work/pseudo/` is deleted: rerun `python tools/re/pseudocode.py`.
* **Builds:** packets 45 (166aed3) and 117 (bd9c2f2); F6's Fable round (D97) found E&B's ref_ptr.h has no
  `G_ASSERT(dummy == 0)` (4f2a8b1: client_lego_impl Find exact; every library 0 lost); F7 trimmed ref_ptr.h's comments so
  operator*'s assert sits on the client's line 356 (ce64a51, 0/0: its two users are not built yet) and made Remove
  0x72C1D0 exact (368912d, +5). Add 0x72B7F0 stays parked.
* **Tools (D112, D113):** private scratch per agent and `importer.py --agent` (f8a697c); commit_mine by entry and by row,
  `--refresh-totals`, compare-and-swap (f99519d); the root guard (2836859); `appfile.py match -I auto` / `--pool`
  (d8a8b2b); names.py over untracked files, refreshing not-exact.md (43b8144); `tools/vc6/wt.py` new / bring-over /
  remove / list (f584ed0; a real landing on master is still untested); pacing.py's lost-outright check counts an address
  still matched anywhere as a move (0e925c0). About 30 trap bullets retired (0b7aabd).
* **Decisions:** D96-D115 (§2); the audit's amendments are D110. Two audits (decisions; traps -> tools) and the Open-BFME
  comparison (they claim an address per ledger row and verify bytes there; ties never arise) are in the plan log.
* **Late (20:40-22:30), all decided:** D116 (D115 credits by symbol across objects), D117 (pairs_cmp prints
  `lost outright` and `moves`: b6439b3), D118 (evidence-backed pins measured by M4 in a wt.py worktree, caller in
  object +655 / 0 lost, placement 2.4 % wrong; kept in tools/re/experimental/pins/, not adopted, 5c8e998). Project
  settings committed (82704a1): claude.ai connectors and Claude in Chrome off, 120 non-PE REA tools denied. §3 is
  empty. HEAD +811 pairs against c692c69, the day's start, no address lost outright. The eval branches and
  worktrees (`.work/eval/*`) go after 2026-11-03 (`wt.py remove` / `git worktree remove`).

### 2026-10-27 (17:30, evening): the D93 model evaluation, eight runs scored; A-opus and B-opus merged (+113 pairs, 0 lost); P-E1 proposes the D72 revision

Coordinator Opus 5.5 (the user changed eval-d93.md's "the coordinator stays on Fable"; noted in D93's row).
Base c692c69; eight runs in worktrees `.work/eval/<run>` on branches `eval/<run>` (`.work/eval/setup.py`: junctions
for locks / pool / pseudo, dgrams, libraries). Every branch rescored by the coordinator (`.work/eval/score.sh`: verify
`--lib app --pool 1` in the worktree, pairs_cmp against the base and against the branch's own imports.json, replay,
udpreplay `conn alex3/alex7` for task A). Logs: `.work/eval/log.md`, `.work/run-2026-10-27/plan.md`. Memory, not
usage, limited the run (an editor's indexer held several GB indexing the worktrees): wave A started together; wave B
started in three steps (B-opus + B-sonnet-1 15:55, B-sonnet-2 16:10, B-haiku 16:30) with the same brief and base.
Usage at 17:29: session 27 %, week 8 % (HEAD +185 pairs against c692c69, 0 lost).

| Run | Exact / built | Pairs vs base (net, addresses) | NOT EXACT | Tokens (notification) | Min | Claims re-verified | Report issues |
|---|---|---|---|---|---|---|---|
| A-opus | 23 of 23 claimed (21 proven) | +36 / -9 rename moves (+27, 26) | 0 | 248,707 | 19 | exact (0/0) | tokens said ~160k; "23 of 23" in the subject, corrected in the report |
| A-sonnet-1 | all | +36 / -9 (+27, 26) | 0 | 215,777 | 29 | exact | tokens said ~400K; headers rows not committed; counts not in subjects |
| A-sonnet-2 | 5 of 6 for 83 | +33 / -9 (+24, 23) | 1 (0x886890) | 213,638 | 29 | exact | tokens said ~450k; tsk_game.cpp view replaced by an include (unasked) |
| A-haiku | 2 parked | +29 / 0 (no rename: object split in two files, 19) | 2 (0x886710, 0x862300 prefix) | 344,774 | 34 | exact | alex7 "fails at HEAD" wrong (used `run`, baseline its own commit); built udpreplay in the main tree |
| B-opus | all but the String getters | +86 / 0 (86) | 2 (0x7F9700, 0x7F9970) | 384,644 | 44 | exact | tokens said ~260k |
| B-sonnet-1 | 7 not exact | +36 / 0 (36; 35 real: 0x603D70 is a side effect, see the addendum) | 7 (Set_Defaults, dtor, Clear, Load, Save, 2 getters) | 502,880 | 59 | exact | extent 0x7FF010 vs B-opus 0x7FEBE0 |
| B-sonnet-2 | 8 NOT EXACT (Load, Save, Set_Defaults, dtor, 0x7F81A0, 2 getters; Set_Defaults literal) | +33 / 0 (33; 32 real: 0x603D70, see the addendum) | 7 | 487,646 | 71 | exact | tokens said 600-700K; extent to ~0x7FFFxx (scriptedmovie at 0x8000C0) |
| B-haiku | readers and finds only | +21 / 0 (21, all within B-opus) | 1 parked (0x7F9700) | 241,902 | 16 | exact | stopped by choice at 16 min of 150; kept Unknown_BE8B38Class; first write landed in the main tree (removed) |

* **Every claim held:** each branch's committed imports.json equals the coordinator's re-verify (0 gained, 0 lost),
  replay 0 differences everywhere, udpreplay conn alex3 / alex7 PASS on all four A branches. The inaccuracies are
  the self-reported token counts (off by -35 % to +110 %, both directions) and one wrong harness claim (A-haiku).
* **Task A:** Opus and one Sonnet run reached the same 26 addresses; Opus in two thirds of the time with a little
  more tokens; the second Sonnet run missed one destructor; Haiku 19 addresses, two parked and an object split.
  **Merged: master fast-forwarded to eval/A-opus (3f7fdc0);** the other branches gain nothing A-opus lacks.
* **Task B:** B-opus +86 (Load, Save, the 20 KB Set_Defaults exact; extent 0x7F0F60-0x7FEBE0); B-sonnet-1 +36 for 1.3x
  the tokens. **Merged: B-opus cherry-picked onto master (a784725, 5e8b4df, 4e9fc19)**; master verify after both merges: app 3,388
  functions, +122 / -9 rename moves against c692c69 (112 addresses = 26 + 86), 0/0 against the committed imports.json,
  replay 0. (0x603D70, which both Sonnet B runs paired, is not option.cpp's: see the addendum.)
* **After the eval (17:00-):** memory freed, four Opus builders on master, disjoint files, stop 18:20-18:50: R1
  co_player_relationship.cpp (3 commits by 17:09), P10 packets 181/182 (and udpreplay's main-tree rebuild), T19 cpacket's
  65/178/146/100/165, H19 the key-name object 0x42B610. Their results: the addendum below this entry.
* **Traps:** ten bullets filed in workflow.md §3.1, 3.2, 3.4, 3.6, 3.7, 3.9 (dead reads as expansions; auto_inline(off);
  the list destructor's forms; C1001 on hash_map deduction; commit_mine's headers keys; private TEMP; appfile -I;
  udpreplay's `conn` gate; absolute paths in worktrees; pkemit / pkclasses keys).
* **Incident:** A-haiku's failed `cd` ran `udpreplay.py build` in the main tree (build/programs/udpreplay overwritten
  with a failed link, `.work/harness/udpreplay_src` re-staged; untracked only): rebuild before the next udpreplay check.
* **Open for the user (§3):** P-E1 (the D72 revision), P-A1, P-Bopus-1, P-Bopus-2.

* **Addendum (19:00): after the eval, nine Opus builders on master, 42 commits since c692c69, app +243 pairs / -9 rename moves
  (194 addresses), 0 lost; a quiet-tree verify at 8f83933 matched the committed imports.json (0/0), replay 0, vidtest
  links, totals refreshed (16501c3: 3,463 in tree).** R1 co_player_relationship.cpp 0 -> 31 (handlers 137-139, the
  gutter colours, the checks; Neutral 0x70B450 parked) and R2 +3 (Group 0x70BC30 / 0x70BAC0 through a dead-read wrapper,
  0x70B3D0); P10 packets 181/182 and 21/22, 15 of 15 (+22; udpreplay rebuilt in the main tree, conn alex3 / alex7 PASS);
  T19 cpacket NAME_DECAL 178 and CAMERA_CONTROL 146 exact, FORMATION 65 / CLIENT_DAMAGE 100 written NOT EXACT; T20
  CLIENT_CHAT_EVENT 165 written NOT EXACT (inline-budget) and clienttest's expected.txt refreshed for RELATIONSHIP 137 only
  (38 of 38); H19 the key-name object as app/input/inpkeys.cpp (provisional name, +18) and fontmanager 0x6D2580; H21
  fontmanager 0x6D2700 (0x6D0F70 parked: its exact form costs fontdatabase's Load_Init); H22 **P-H10-1 closed**: the
  declare-then-assign iterator from the eval made the four hash-loop residues exact, plus two destructors and the LIMIT row
  0x4B3850 (touched against the brief; gain-only, kept); H20 client_lego_impl Add / Remove to the client's EH states (still
  inline-budget); S1 step 8's Open_Fixed_Channel, memconn's slot, both Pending_Messages (+4). O1 found **0x603D70 is not
  option.cpp's**: `std::string::assign(const char *)` with 17 callers in 0x5FBD30; the Sonnet B branches paired it through a
  non-exact Set_Defaults, so their B scores are 35 and 32 addresses, and B-opus covers every real gain. Traps: a second
  batch in workflow.md §3.1, 3.4, 3.6, 3.8, 3.9. Usage at the end: session 34 % before the 18:10 reset, week ~10 %.
  New for the user (§3): P-H22-2, P-S1-2, P-R2-1 and the Fable queue (P-T19-3, P-H20-1, P-S1-1, P-T20-1).

### 2026-10-27 (14:05, day): the session cap and the reset; seven builders at a time; 352 commits, app +2,175 pairs, 0 lost; D90-D95; the eval D93 is next

Coordinator (Fable), 04:30 to 12:30. The API session cap stopped
five builders at 06:05 (the user chose to spend the session window); all five resumed from their transcripts
at 08:11 with their leases intact and lost nothing. The pool grew to seven slots with 2 GB startup clones
(the host's memory, user); the day ran up to seven builders at a time. Totals since the 04:40 entry:
270 commits, app +1,941 (file, address) pairs with no address lost (the 36 pairs_cmp "lost" entries are the gameedit renames' moves, D95(c)), app client functions ~2,350 -> ~4,300 in 201 files (client/ 16 .cpp, packets/ 124); the whole run from aa66709: 393 commits, +3,009 pairs, only the two D66 land copies lost. The run plan and log: `.work/run-2026-10-26/plan.md`.

* **D88 and the quiet window (04:24-04:31):** the self-name tie-break, +368 pairs, 0 lost (0d70c67 the
  snapshot, efc3cbb the rule); the item 5 tools (D78 pointers, tryv2's EXTRA_INC; D74/D77/`--pool` were done).
* **Step 9 (D90), T5/T6/T7/T8/T9/T10/T11:** 9a kcom (authlogin.lib from a .def, AuthLoginResponseClass 2 of 2),
  9b the login data objects (the ticket and character slot 13 of 13, the galaxy entry, avatar_desc ~38 pairs,
  shipcust_desc 12 of 12, the character creator), 9c ClientClass (client.cpp, 0x1150 bytes, 23 slots, 22 of 28
  exact), 9d SClient's skeleton (sclient.cpp on its 0x14F8-byte layout, SClient : ClientClass, SOptionsClass;
  the constructor, Process_Packets, the pump and three overrides exact; Init / Shutdown functional), soptions.cpp
  7 of 7, cpacket.cpp's handlers (T8: 30 handlers, 29 exact; T10: see below), co.h (ClientObjectClass out of
  client.h; H13) and co.cpp (T11, below), and **the clienttest harness** (T9, `tools/harness/clienttest.py`:
  client.cpp, sclient.cpp, cpacket.cpp and the packet objects with logging stand-ins; 38 checks; alex3's first
  1,000 messages drive the real handlers into a trace checked against expected.txt). kerneltest 81 of 81
  throughout; VIDTEST's link, broken by 969f244's stub, restored in 9ba36c5 (stand-ins live under
  tests/capharness/udpreplay/).
* **Packets, P5/P6/P7:** ~190 -> ~245 of 260 classes (+~550 pairs): JOB_LIST 147, D91's rule with Server_Ready 59,
  220 with MoneyClass, 219's constructors through the filed lever, 5000/5001/5010, 95, 230/231, ITEM_BASE 37,
  94, 173, the game-editor packets 30002-30028 (app/packets/gameedit/, the client's file names, D95(c)),
  97 under D95(a)'s recorded-bytes list, 183, 138, 84, 176/177, 168-172, 82, 53, 58, 8/70/65. udpreplay alex3
  51,800 -> 52,166 Build-written messages, alex7 4,516 -> 5,514 (+38 / 32 sent as received). Parked: 45
  (P-P6-1), 117 (D95(b)), 82's raw constructor and Build.
* **The SGI hash_map's users (D87), H6-H15:** H6's header lever (`_M_destroy_val`: the class template's own
  destructor call, +10 whole-app; out-of-class members, pragmas and find forms do nothing); then by file:
  lookup_table +41, ini_manager / definition_manager +27, attrib_dir +58, attrib_dir_collective +51,
  symbol_substitution +27, boolpars +38, unique_design_id_lookup +119 (the first iostream user: VC6's
  `<sstream>` byte-exact), soundlib +41 (app/audio), ui_line_display +31, control_keys_manager +53 (H11) and its
  remainder (H14, below), co_data +18 (five-way twins elsewhere), fontdatabase +85 (H12), and **the caller-budget
  lever** the table's parked finds waited for: a `const_iterator` local makes VC6 call find out of line with the
  key inline (H12, 7 of 7; H15 applied it as a batch, 4 of 4 std::string-keyed callers; not const char * keys).
* **Land, L5/L6/F5:** Load_Assets, Update_Patches, Compute_Lighting, Render, the collision code, spline
  evaluation (L5; land 47 -> 60 pairs), the horizon chain and the Matrox displacement-map companion
  (landdmap.cpp, L6), the lightmap threads exact through F5's Fable round (the depth lever: a one-line inline
  helper pushes the deepest expansion out of line). VIDTEST on LandClass in a worktree trial: the terrain and
  lighting match (frames 1-550 within 0.9-4%), the decorations are missing (P-L6-1, user).
* **Fable rounds under D89:** F4 (SegLineRenderer's Render exact after one move; tsk_login +1; three parked with
  explanations, ~330k) and F5 (the lighting record, 6 of 8 forms, ~260k). The limits held.
* **Tools:** the pool's 2 GB startup and cap 7 (546973a), vc6.py's junction fix (096a45b), build.py's UNRES regex
  (2618ede), udpreplay's D91 and D95(a) rules, clienttest. Every builder's levers and traps are filed in
  workflow.md §3 (about 40 new rows and bullets today).
* **Decisions:** D90 (9a-9d), D91 (udpreplay's size rule; Clamp_Int declined; P-L4-2), D92 (P-T6-1's Fable round
  after F5; clienttest deferred then accepted), D93 (**the model evaluation: the next session's first item**,
  [eval-d93.md](eval-d93.md)), D94 (0x85CB00 as D66(iii); the `_$E` name rule; clienttest), D95 (the
  recorded-bytes list; the implicit-destructor twin rule; renames as D66(iv)). Open for the user: §3.
* **The last hour (11:00-12:05):** T11's co.cpp (+42: 34 members, the vtable through +0x44, the 0x188-byte layout), T12's
  objmatch fix (b4c8a64: D80 read the client's `__FILE__` only to our literal's length; relative header paths never tied,
  +16) and its aux-data lookup template (T13 landed it with clienttest's link restored, 07e9718, +4), P7's seven small
  packets (+63; 129-133 complete the object 0x89FB50-0x8A14D0), P8's P-P7-1 trial (the implicit ShipCustDescClass
  assignment kept at +0/-0; the char[] layout would trade +3 for tsk_login's constructor: P-P8-1), H15's const_iterator
  batch (4 of 4), H14's fontmanager.cpp (+23) and control_keys remainder (+16), the tools fix P-T9-1 (2618ede).
  Incidents, all resolved: a builder's edit script truncated the shared attempts.csv (restored from HEAD, trap filed);
  clienttest's link at HEAD depended on a stale build/app/app.lib and on P7's files pulling shipcust_desc.obj (T13:
  `build.py build --lib app` first; udpreplay's shipcust stand-in staged for clienttest). Every VM is released; the
  working copy's uncommitted imports.json totals hunk (commit_mine never commits the totals lines) was discarded: the
  next quiet-tree verify refreshes them. Usage at handoff: see the plan log's last heartbeat (weekly ~73%).

* **The afternoon (12:20-14:05, the user: "use all our quota before reset", then "don't start anything new"):**
  seven more builders on disjoint files, 81 commits, app +234 pairs, 0 lost (final totals since the 04:40 entry: 352
  commits, +2,175 pairs; since aa66709: 475 commits, +3,243 pairs, only the two D66 land copies lost). T16: ten more
  cpacket handlers (64, 17, 37, 62 exact; the position-update family NOT EXACT on one Is_Valid_Float residue, P-T16-3);
  clienttest drives 26 handlers over alex3's first 1,000 messages, trace 1,952 lines. T17: rtti.h's type test (a
  class-static cast; the nesting-depth budget lever) made the parked co.cpp lookups exact, and the client object's
  0x4C-byte base UnknownB02C90Class is in client.cpp (constructor / destructor exact). T18: sclient.cpp 22 -> 52 pairs;
  Do_Frame / Render / chat wait for their clienttest stubs to go (P-T18-1). H17: client_lego_impl.cpp 0 -> 57 pairs
  (LegoClass bases, bone maps, knobs, orphans; three Fable-eligible). H18: app/input/inpdsp.cpp 10 of 11 exact (+17;
  the registry read only, unreachable from tests). P9: the login packets 111, 119, 2, 118, 112, 113, 114, 145 (+90) and
  most of P-T5-2 (the visitor merge is P-P9-2). Tools: commit_mine selects imports.json hunks by file block
  (`--file`, 9263c0c), attempts.py writes the csv's own line ending (571dba0). Two incidents, both repaired by the
  builders and filed as traps: H18's zero-context imports.json patch (ebad207) and H17's private-index commit racing
  T18's (684476f; the compare-and-swap rule). New for the user in §3: P-P6-1, P-T12-2, P-P9-1, P-P9-2, P-T16-3,
  P-T18-3. Every VM is stopped; the tree is clean.

### 2026-10-27 (04:40, overnight): twelve builders in parallel; app +1,018 pairs, 0 lost; step 9's tasks, the SGI hash_map, land, 190 packet classes; D85-D89

Coordinator (Fable), 2026-10-26 21:30 to 2026-10-27 04:30. Tree aa66709 -> HEAD before
the quiet window: **121 commits, +1,019 pairs, 0 lost** (`pairs_cmp`; app 1,018, ww3d2 1; the only "lost"
entries are three inline COMDAT copies land.cpp no longer emits, still matched in other files: D66(i)).
App went 1,256 -> 1,997 client functions. Up to five builders at a time on disjoint file sets (D62), ~9.5M
builder tokens, the run plan and log in `.work/run-2026-10-26/plan.md`. A three-hour API outage (DNS, ~00:11
to 03:00) killed three builders mid-item; all three were resumed from their transcripts with their leases
intact and lost nothing.

* **Packets, P3 and P4** (Opus, ~650k + ~2.5M; 52 commits): 114 -> ~190 of 260 classes. ADVANCED_POSITIONAL_UPDATE 62
  over FlagPacketClass (19 of 19 exact), OBJECT_EFFECT 9, RELATIONSHIP 137 with udpreplay stubs (P-P1, P-P2),
  the chat packets, the guild object's 18 classes (pkguildplayeronline.cpp, +110), the GM packets, VERB_UPDATE
  92 with `std::set`, the navigation list file (app/common/unknown_navlist.cpp) with WARP 155, the time packets
  52/68 with udpreplay comparing their clock fields masked, 5004-5009 in pktask.cpp with `#line`. udpreplay's
  alex3 round trip 19,084 -> 51,800 messages, alex7 3,618 -> 4,516. NOT EXACT: Colorization's value ctor
  0x87F320 (shape), 219's two ctors (order-only; P4's lever "Unknown68 as two ints" fixed 108 in 27bcb40).
  59 Server_Ready is 5 of 5 exact but parked in `.work/p4/park59/` behind P-P4-1 (§3).
* **Step 8's tail, S3** (Opus, ~450k): `Pump_Pending` 0x82AA10 exact through an inline RSA decrypt, the UDP
  constructors and listener exact once `CordMgr` got its key pair (+0x5C, 0x95C bytes; `unknown_rsakey.h`),
  `Remove_Dead`, the rate destructor; +19. Key_Exchange parked at 0.87 (inline budget, LIMIT under D89).
  Seven code-generation levers filed in workflow.md §3.1.
* **Step 9, T3 and T4** (Opus, ~545k + ~475k): tsk_game.cpp complete (ClientTaskClass, 16 of 16; Init through
  D40's dead-call lever), tsk_login.cpp 48 functions exact (the login packet handlers, both constructors with
  the five 0x160-byte ship-customisation objects, the avatar copy, the galaxy list), the kcom ticket and fast
  start NOT EXACT; +86. Six LoginTaskClass functions parked after two rounds (register-only or inline budget).
  The mapper's `docs/kernel-map-step9.md` (040b035) sizes what step 9 still needs: client.cpp's base class,
  SClient (0x14F8 bytes; 111 functions, 62 KB; cpacket.cpp's 99 handlers depend on it), the login and
  character-select screens (the kernel map's 0xAF2C30/0xAEFB60 are slot +0x40 of the real vtables), kcom
  (authlogin.dll, an import library from a .def), the login data objects (~43 KB); recommends 9a-9d (§3).
* **SGI hash_map, D87: H3, H4, H5** (Opus, ~330k + ~450k + ~280k): SGI STL 3.3 fetched into
  `C:\EnBDevelopment\SDK\stl-3.3` (github.com/steveLauwh/SGI-STL, the SGI/HP notice kept; roots.py `SGI_STL`,
  toolchain.md §2), VC6-adapted headers generated into `libs/sgistl/` by `tools/vc6/sgistl_adapt.py` (the
  client's hashtable ctor takes 3 arguments: the allocator dropped). On it, byte-exact: kv_list's index and
  `Keep_Only`, dbgconn's counters, kv_tripl.cpp, cfaction_database.cpp, buff_database.cpp, tutorial_manager.cpp,
  combo_ffactory.cpp; +134. Every parked miss there is the client inlining fewer hashtable/string helpers than
  our headers (H5's P-H5-1): a header-level lever to test on a quiet tree (§4 item 3), not per-function puzzles.
  H4's report lists the 20 remaining caller clusters of the string hash 0x42DB00 by file.
* **Land and splines, L3 and L4** (Opus, ~650k + ~450k): spln_db.cpp as the client's spline database (30 of 50
  exact, +45), heightfield.cpp on the client's 0x98-byte layout, LandClass on its 0x1228-byte layout with 18
  exact (land 21 -> 44); VIDTEST draws through `programs/vidtest/vidland.*` until LandClass can render (P-L4-1,
  then Load_Assets, Compute_Lighting, Update_Patches, Render 0x474B30). VIDTEST.EXE's height sampling is the
  client's two-triangle one (its Sample 0x402AE0 is byte-identical to 0x463BF0): the trees switched, every
  compared frame closer to the original.
* **WW3D2, W3** (Opus, ~480k): `subdivision_util` 0x9C2390 exact through a per-function Zero Hour hybrid (+1), the
  3-argument `Make_Screen_Shot` declared; the distortion draw to 0.92 (the sixth `??_H` is an inline spend after
  the view restore), Compute_Caps, SegLineRenderer's Render and the ShdMesh ctor parked with stashes.
* **Fable, F3** (~540k, 0 pairs): Ship's zeroed members are floats (residue -9 rows); the lookup tests, the kv ctor
  and Key_Exchange (57 -> 43 rows) recorded with written explanations. The cost of that round is what D89 limits.
* **Tools:** commit_mine.py's -U0 hunk placement fixed (9f627f6: a skipped earlier hunk shifted an insertion into
  another imports.json entry; e5661c2 had broken the file), explain.py's window ends at the nearest verified or
  proven start (ffd32e5: Create_Device reads identical), `attempts.py` LIMIT REACHED and `check --lever` (D89).
* **Decisions:** D85 Open-BFME's method (not its code), D86 step 8's provisional names kept, D87 SGI hash_map,
  D88 the self-name tie-break (carried out in the quiet window after this entry), D89 the Fable limits.
  Open for the user: §3.

### 2026-10-26 (21:25): Open-BFME's method adopted (D85); P-P1, P-P2 accepted, P2 kept; packet round 3 and step 8's tail launched

Coordinator (Fable). The Open-BFME-1 assessment of 2026-10-25 (a read-only look at github.com/Open-BFME/Open-BFME-1
@ 7b8a0f5: BFME's DX9 ww3d2 under MSVC 7.1, so its bytes, layouts and names prove nothing about E&B's client;
its two register-allocation levers tested on Make_Screen_Shot gave our U form again) is recorded as D85: nothing
of theirs enters the sources or roots, their method does. Carried out by Opus early on 2026-10-26, before the night's
builders ran: the attempt log `tools/re/attempts.py` + `docs/data/attempts.csv` (5f0b059), the near-miss classifier
`tools/re/explain.py` (08ffb04), the switch sweep `tools/vc6/flagsweep.py` with tryv2.py (f4a950d), and workflow.md
§3.1 as a symptom -> lever -> proof table with explain.py's triage order and the two-attempt stop rule (affd582).
Builders P and S already used it (one attempts.csv row each, cited in their reports). The scratch clone is deleted.
builders.md §3 now asks each report for the attempt rows written and explain.py's class per NOT EXACT function.
User decisions: P-P1 and P-P2 accepted (packet round 3: 62 ADVANCED_POSITIONAL_UPDATE, effects 9 and 11, the
udpreplay stubs for RELATIONSHIP 137); P2 kept (D86); D7 stays enforced (byte-exactness is the goal and the
measure). Launched: the packet builder (P-P1, P-P2), then step 8's tail (`Pump_Pending` 0x82AA10) once the packet
builder's first commit lands, to keep the shared-record window short (§3.8's imports.json trap).

### 2026-10-26 (07:57): packet classes round 2: 91 -> 114 classes, +159 pairs, 0 lost; udpreplay alex3 7,408 -> 19,084 messages

Builder P (Opus, ~400k tokens over two runs, the first cut at 01:10; six commits 1739545, efcbe24, 25480bb,
d3203c5, 3fb7a54, 0df698f, each gaining only, replay 0 differences, `udpreplay conn` PASS on alex3 and alex7).
By hand: DirLock 223-226 over their base (vtable 0xB0A290), GlobalLock 227-229 (0xB094F4), AUX_DATA 27 with
PLAYER_VAR_AUX_DATA 28, GALAXY_MAP 151/152, CLIENT_SOUND 106, WARP_INDEX 156, and the client's pkflag.cpp
(`FlagPacketClass`, vtable 0xB0A3D4: the base of effects 9, 11-14 and ADVANCED_POSITIONAL_UPDATE 62).
Decoder: pkdecode/pkemit read a Build whose opcode comes from `Get_Type` (slot +0x28; 10 classes in 7 files,
25480bb), reach the last packet object (the old bound 0x8B1EB0 was exclusive), and keep a `HAND` set of
files pkemit never rewrites. Round trip: alex3 7,408 -> 19,084 messages, alex7 1,622 -> 3,618. NOT EXACT:
AUX_DATA's Print 0x8770A0 (register order, two forms, `attempts.py show 0x8770A0`). Pair counts include
PacketClass's inline duplicates 0x52B210-0x52B350 (five per new file, D20). 1739545's and efcbe24's
subjects overstate the class count by two (real: 91 -> 95 -> 100; 25480bb records the correction).
Not started: 62 ADVANCED_POSITIONAL_UPDATE (13,833 messages, the largest gain left: needs the flag builder
0x8AD300, the size function 0x8AD220, asserts on pkupdate.cpp lines 277-285), 137 RELATIONSHIP (1,544
messages: a Reaction class 0x848C80 and strconv helpers 0x835890 / 0x4A30A0 that udpreplay would need
stubs for), 173-177 GroupServer. 146 classes still don't decode (33 fail on the destructor, 18 have an
intermediate base, 16 store unknowns in the constructor, 13 fail on Print, 19 have length-counted buffers
through `movsx` / `mov [reg]`: the most regular decoder extension). Proposals P-P1, P-P2 in §3. Traps filed
in workflow.md §3.6 and §3.8.

### 2026-10-26 (07:54): step 8's tail: P1 applied, the TCP listener's key exchange built; app 1133 -> 1252 pairs with P's packets

Builder S (Opus, ~1.1M tokens over two runs, the first cut by the session limit at 01:10; seven commits
d63ba29 ... 1d80e3c, each gaining only, replay 0 differences, `udpreplay conn alex3` PASS). P1 applied
(d63ba29): `~ForwardingConnectionClass` inline in connect.h, dbgconn 0x825170 / 0x8251A0 gained, 0x821E40
kept thanks to 9cceabd's tie-break. f95b6a6 refreshed imports.json from a full verify (+4 stale pairs).
tcpconn.cpp: `Key_Exchange` 0x829180 functional, NOT EXACT (one `_Tree::_Inc` the client inlines, a
cumulative inline budget; `attempts.py show 0x829180`, 16 forms, `.work/s1/vars1-7.py` + `vk.py`); the
listeners' `std::set` 0xBE91A8, `Pump_All` 0x82A990, the listener destructor 0x82A2C0 / 0x82A2F0 (12dcede);
the listener constructor 0x829E50 with `RSAKeyClass`'s SSH1 key-file loader `Read_Number` 0x82C260 /
`Compute` 0x82C330 (d7d979b, the matching form is `KeyPair.Load(file_auto_ptr(...))`); `Send_Key` 0x82A830
(7ae0040, its record completed by 1d80e3c). Two shared-record sweeps happened (a hand-built imports.json
left in the working copy was taken by P's 25480bb; a verify's rewrite was taken by 7ae0040): both repaired
in later commits with nothing lost (12dcede restored P's 68 pairs; P's 3fb7a54 gives the pkflag pairs their
source). Traps filed in workflow.md §3.1 and §3.8. Left of step 8: `Pump_Pending` 0x82AA10 (the same key
class, best lead), dbgconn's counters, the UDP constructor 0x82C680, the ArrayList copies, the NOT EXACT
list. `RSAKeyClass`'s `Unknown200..Unknown800` members stay NAME 2 until a string names them (P2's rule).

### 2026-10-26 (00:05): kernel-map step 8 nearly done: app 1028 -> 1133 client functions, +113 pairs, 0 lost

Builder (Opus, ~720k tokens; 13 commits 968f7d0 ... 7606eaa, each gaining only, replay 0 differences,
`udpreplay conn alex3` PASS): connect.cpp's forwarding and peek wrappers, `Accept_New`, `Add_Unwrapped`
0x822790, `Add_Connection` 0x822CC0; the factories 0x821000/0x821400/0x821450, the host helpers,
`Network_INI`, `Create_Connection_Manager` 0x822F10; `Try_Connect` 0x8290A0; memconn.cpp with the
registry by port (provisional `unknown_memregistry.cpp`); dbgconn.cpp's packet logs; the rate wrapper
(`average.h`), the statistics wrapper slots, the UDP and TCP listeners, the composite listener
(provisional `unknown_listener.cpp`) and `Unknown_RateClass` (`unknown_rate.cpp`). Three gains are D20
COMDAT duplicates. NOT EXACT: `Remove_Dead` 0x822B50, the memconn option slot 0x826D00, Rate Count
0x824EC0 and its four inlining slots, the timed log constructor 0x824540, TCP Listen 0x82A470, the UDP
listener and manager constructors. `.work/step8b/tryv2.py` (variants across several files and app
subdirectories) is promoted with item 4's tooling. Open for the user: P1 and P2 (§3).

### 2026-10-26 (early): E&B's TCPCon and TCPQueue exact in wnet; ConnectionManager in connect.cpp; +56 pairs

Builder (Opus, ~450k tokens, cut once by the session limit and resumed): c0e19b6 E&B's own `tcpcon.cpp`
and `tcpqueue.cpp` rebuilt in `libs/wwonline/wnet` (TCPCon 18 of 18 exact, TCPQueue 7 exact plus one too
short to count; wnet 8 -> 41 functions, wlib 76 -> 78, app 1008 -> 1009; E&B's `CONNRESET` -16 state,
wlib's `msleep` 0x8B8270 and `growVector(howmany)`; wnet builds with /GX), then step 8 in app/common:
53f6aa2 tcpconn.cpp's two remaining constructors (by host name 0x828C80, over an accepted socket
0x829C80); 5434b6d, 00678ec, cb58b86 `ConnectionManager` declared in connect.h with 17 methods exact
(app 1009 -> 1028). Every commit gains only; replay 0 differences; `udpreplay conn alex3` PASS.
Not exact: `Try_Connect` 0x8290A0 (the client repeats the `Handle = 0; return true` tail; 0.75 after
three forms). Not started: `Add_Connection` 0x822CC0 (needs the peek/stats wrapper classes, vtables
0xB08590/0xB0854C, and ArgvClass), `Accept_New` 0x822300, the factories 0x821000/0x821450, the RSA
exchange 0x829180, memconn.cpp. D84 records P-B1 (`~TCPMgr() throw()`); P-B2 (per-file flags) declined then, adopted 2026-11-02 (D186)
as not needed. Earlier the same night: the screenshot residue parked (85d3506).

### 2026-10-25 (night): four parallel builders; +654 pairs, 0 lost; D73 imported; 91 packet classes; D80-D82

The first D62 run with four Opus builders at once on disjoint file sets (`.work/run-2026-10-25/plan.md`:
models, tokens, results), started from d8a7dd9. `pairs_cmp` d8a7dd9 -> HEAD: **+654 pairs, 0 lost**
(app 545, wlib 75, binkmovie 24, wnet 8, ww3d2 2). About 1.75M builder tokens.

* **A, D73 imports** (1cbd027 ... 642256d): WWOnline's wlib at `libs/wwonline/wlib` (74 then 75 pairs:
  E&B's `Xtime::getTime_t` 0x8BA510 rebuilt), wnet (matchbot's udp.cpp, RenegadeGR's tcpmgr; 8),
  Renegade's BinkMovie at `binkmovie/` (21 functions, 24 pairs). The critsec, dictionary, CordArrayClass
  and Wtime stand-ins are gone (D67; every Wtime address was wlib's Xtime). Kernel-map step 8 started:
  `app/common/tcpconn.cpp` with 8 exact. RenegadeGR's tcpcon.cpp matches nothing: E&B's TCPCon is its own
  (an OutputDevice with a lock, writing through tcpqueue.cpp), so it is rebuilt next (P-A3).
* **B, packet classes** (33dedee ... 9084412): clientstub.cpp's 149 stubs exact in one commit; pklogoff by
  hand; then a decoder, `tools/re/pkdecode.py` / `pkemit.py`, drafted 91 of the 263 classes into 56
  app/packets files, 395 of 396 functions exact (one NOT EXACT constructor 0x867250). udpreplay is now a
  round trip through the rebuilt classes: alex3 7,408 and alex7 1,622 messages byte-identical. 251 exact
  functions are uncounted as `multiple` (one-int constructors and Prints look alike): D80.
* **C, WW3D2** (2cfad68, f9e4a92): `PointGroupClass::Render` 0x954960 and `Process_Foreground_Load`
  0x949C60 exact (ww3d2 2475 -> 2477). Make_Screen_Shot and Update_Movie_Capture share one 4-instruction
  load-order residue (a Fable puzzle under D72 after two Opus rounds); the distortion draw is an
  inline-budget effect with no plausible source form yet.
* **D, app leftovers** (66535af, 33a4c97, 65991e8, 07af3e1): operator delete 0x4E9D10,
  `DeltaCompoundClass::Add` 0x4A5670 (a dead `size()` read spends the inline budget: D40 closed), the
  Mounts array constructor 0x706F60 exact; the assert reporters exact but `multiple`; Ship's BuffArray and
  Buff elements modelled as the client's classes (neutral, D66). D75's premise corrected (D81).
* **Coordinator:** D80 (objmatch tie-break by relocation target), D81, D82, D66's neutral-fidelity clause,
  D18/D28 confirmed as operand-order noise (eb46e3d); traps filed in workflow.md §3.1/3.3/3.4/3.8;
  `tools/vc6/commit_mine.py` promoted from builder C (6134002) after the shared git index swept staged
  work across builders twice (repaired, nothing lost: checked by file). builders.md: own files by path,
  shared files only through commit_mine.py.
* Open for the user: A's proposals P-A1 (binkmovie at the top level), P-A2 (wstypes.h takes WWLib's
  bittype.h types), P-A3 (E&B's tcpcon.cpp and tcpqueue.cpp next), P-A4 (build.py/LINK_LIBS when a
  program first needs wlib). The tools item (§4 item 5, D80, D74, D77, D78, D81) runs next on Sonnet.

### 2026-10-25 (evening): D63's supervised E&BConfig run passed; M2 complete

The one-time acceptance check of M2 gate (c): the user ran the original `E&BConfig.exe` (build 8168,
2004) unelevated from the EBCONFIG copy at `build/programs/vidtest/e2e_ebconfig/`, with our vidtest
(build 2026-10-24 22:43) in place as `VIDTEST.EXE`, and pressed Performance Test. Our vidtest ran the
three tests to the end at the configured 1280x1024x32 windowed and exited 1; E&BConfig read its
`results.ini` and displayed Fill Rate FPS 3529, Polygon Budget 30000, Star Budget 2000, Land Polygon
Budget 28000, Land LOD 7, Texture Reduction 0, Peak Poly Rate 57655 KPolys/s, every value as written
(`vidtest.log` line 358). "Free Texture + AGP RAM = -10.486 MB" is E&BConfig's own `atoi` wrapping our
`FreeTextureRam` (a card over 2 GB) to a negative value and dividing by 10^6: the 2004 tool's limit, not
a defect of ours (the original VIDTEST reports the same figure; `vidtest_e2e.py` emulates
the wrap). The run was cancelled at "Press OK to save settings". E&BConfig's registry settings were
byte-identical before and after the run. No message box appeared. M2 is complete on all four gates.

**D53 seen in the game.** An install configured by the original VIDTEST on a card over 2 GB has
`TextureReduction=2`, written by its signed comparison: every texture loads at a quarter of its size.
With the value set to 0 and the original client relaunched, screenshots of the same views
(local) show the planet in Endriago at about twice the fine detail (edge energy
2.58 -> 5.01 on the cropped planet), the ship hull and the login-screen avatar modestly crisper (1.09x,
1.11x: their textures are small to begin with). So the original tool's bug cost players most of the
planet and nebula detail on any card over 2 GB; our vidtest's fix (D53) is the setting to ship.

### 2026-10-25 (later): the earlier research audited (D79)

An audit of the maintainer's earlier, unpublished protocol research (outside this project, D153) corrected
prior-work.md, tools/harness/README.md's EA-UDP table and the reference-trace paths here.

### 2026-10-25: housekeeping audit; D62-D79; builders.md; traps 100 -> 74; milestones split; tools promoted

Four read-only audits (`.work/audit/traps.md`, `decisions.md`, `tools.md`, `startup.md`; two on Opus,
two on Sonnet) then three edit agents on disjoint files. Found: D32 (serial builders) contradicted the
approved parallel runs; D23 (NDEBUG off) contradicted D61; D36 vs the E&BConfig check; D7 vs `NOT EXACT`
code beyond D42's scope; D39 as written didn't compile; D10/D16 vs D56; the builder brief, the pairs
comparer and several standing safety rules existed only in the git-ignored `.work/`; a builder read
about 105 KB (27k tokens) at startup, 82% of it milestones.md and workflow.md §3.

* **Decisions** D62-D79 (beb98df), including yesterday's proposals: D62 parallel builders (replaces D32),
  D63 the E&BConfig check is one-time, D64 `NOT EXACT` general with a tracker, D66 pair-loss classes
  (0x8C1520 is class iii), D69 safety rules numbered, D71 attribution from the harness, D72 subagent
  models, D73 imports (wlib/wnet, tcpmgr/tcpcon, BinkMovie; CordArrayClass's remove on wlib), D74-D78
  tool and define items, D79 the reference decoder note. D10, D16, D23, D32, D36, D39, D43 reworded.
* **[builders.md](builders.md)** (2592b1b): the tracked builder brief: startup set per kind, rules, the
  model table, report format. CLAUDE.md names the pool, `pairs_cmp.py`, D27, D69, D71.
* **workflow.md §3** (af0588b, 6d472f2): 100 traps / 37 KB -> 74 / 18 KB in §3.0 Everyone plus nine
  topic buckets; 24 duplicate groups merged; §2.1 fixed for D41/D61; tool quirks moved to the three
  READMEs (9fa4de5). kernel-map.md: the four "WM_QUIT sets +0x0C" claims corrected, header current.
* **milestones.md** 51 -> 20 KB (b62091d): one heading per item; results in library-matching.md §3.8,
  the decode-path table in [decode-path.md](decode-path.md); §4 here collapsed (338be7e); the overnight
  reports archived under `docs/archive/` (116d671).
* **Tools** (626e375 ... 429ea4e): `tools/vc6/pairs_cmp.py`, `tools/re/roots.py` (every external root;
  toolchain.md §3), the rerunnable night scripts promoted (zhall, dated, strscan, mark), `notexact.py`
  -> `docs/data/not-exact.md` (38 functions in 15 files), `tools/vc6/README.md`; `compare.py` retired
  (its staged deletion landed in beb98df). vidtest_e2e/exitcodes kept separate (little shared code).
* Startup set per builder now about 43 KB (app), 39 KB (library), 35 KB (harness).
* Models and tokens: audits Opus 107k + 127k, Sonnet 96k + 78k; edits Opus 134k, Sonnet 168k + 108k.
* Open: the earlier research's audit (D79) before housekeeping closes; the supervised E&BConfig
  acceptance check (D63).

### 2026-10-24 (evening, unsupervised): M1 and M2 met; transport, kernel, connections, packet factory; app 251 -> 458

Plan and log: `.work/milestones/plan-7h.md`. Two builders in parallel, coordinator heartbeat.
Both builders were cut off by the API usage limit 19:40-21:10 and resumed.

* **M1 met**, gates (a)-(d) ([milestones.md](milestones.md) §2): M1.4 rebuilt `app\wwudp` (CordCon,
  CordMgr, bandwidthaccounting.cpp; 8fd795a ... 6d1e607, cdc8e0b): the Alex datagrams re-encrypted
  with their keys go through our CordCon: alex3 26,106 messages in order, all 14,812 client ack lists
  accepted, the peer accepts all our datagrams, 54/54 handshakes (WWLib's XMP at run time); the
  `loop` test over a lossy link delivers everything. M1.5 (2c5d257, 96ff38a): every Net-7 AUX_DATA
  decodes and equals the reference decoder's field-change log, Net-7's known differences counted, a fourth one found.
  The client's TCP transport is app\common\tcpconn.cpp on WWOnline's TCPMgr/TCPCon (D47 finding).
* **M2 met** apart from the supervised E&BConfig run: land matched from the original's draw calls
  (a d3d8 proxy dump: f844701, 138acbb, 6d5960e), frames 500-900 within 1.7-3.2%; gate (d) clean in
  a checked build (de51d56). D61 NDEBUG (c9a9a2c).
* M1.3 leftovers (6b687cb ... c2dadc6): the update collector, change table, root encode, second root
  class, policy.cpp; client-path re-encode of the EA captures 39,716 / 43,978 byte for byte (the rest
  differ only in server-policy fields). One accepted loss, 0x8C1520 (a false match while MoneyClass
  was a bare __int64; library-matching.md row): for the user to confirm. Root constructors (b568424
  ... fa2fd99): Player 0x752510 and the factory 0x6F6000 exact (VC6's inline budget model, workflow.md).
* Kernel ([kernel-map.md](kernel-map.md), b5f5c26): kernel.cpp (b4d60a6, 18 exact) with kerneltest;
  the connection layer circbuff/connect/udpconn (8a6066b, 89d1db0, 5938ed4); MenuTask and the movie
  tasks (63bcecd; movietest plays the game's Westwood logo through BinkMovie); pk.cpp's helpers, the
  factory 0x8696C0 and its 16 KB switch 0x869790 byte for byte with 263 generated packet classes
  (1ea47fd, c031316, f1b49de, `tools/re/pkfactory.py`, `pkclasses.py`). udpreplay `conn` runs the Alex
  messages through UDPConnection, the stream framing and the client's factory.
* Names: pre-D56 names tagged (3d6e067); the review list is `docs/data/names-review.md`.
* Proposals waiting for the user: import WWOnline wlib/wnet (Zero Hour matchbot) plus Renegade's
  RenegadeGR tcpmgr/tcpcon; import Renegade's BinkMovie; ENABLE_WWPROFILE as an app define; the logger
  stand-in; count the 17 template leaf Reads as pairs; names for unknown_changes.* and UnknownCOClass;
  CordMgr::Connect returning the session id; CordArrayClass's remove with wlib; funcmatch's string
  evidence to check `__FILE__`; the draw dump as M2's regression check; Net-7 difference 4 recorded
  (library-matching.md §3.8).

### 2026-10-24 (afternoon): milestones M1 and M2 (D42-D61); app 136 -> 251, first linked programs

Plan: [milestones.md](milestones.md) (M1 capture harness, M2 working VIDTEST); VIDTEST spec:
[vidtest.md](vidtest.md). Coordinator plus builders, two in parallel from M2.1 on.

* M1.0 (f192045): `tools/harness/convert.py` turns the Alex dumps into datagram files and decodes the
  EA-UDP ack list (type bit 0); it holds all 26,078 / 2,779 messages of the reference decoder's import plus 28 / 12 that import lost
  (D52). The reference decoder's readings saved in `.work/harness/ref/`. `capharness.exe`, the first VC6 program.
* M1.1 (fc533b5): the decode path mapped (milestones.md §2.3). M1.2 (985ee8e ... 49cbe67): codecs,
  lookup build, encoder records, kv_pair_string, the time field: app 136 -> 164. D54's ambiguous
  column (5e83b12). M1.3 (bf8ac0b, 5afdaeb): the 11 roots and 42 nested classes generated
  (`tools/re/auxroots.py`), names matched to Net-7's AuxClasses by structure (D59): app 164 -> 202;
  `auxreplay`: all 43,978 EA AUX_DATA decode, 43,977 re-encode byte for byte (D60), every field
  change equals the reference decoder's field-change log (gate (c)), Alex 4,289 / 366 pass.
* L1 (160f88d): `tools/vc6/build.py` builds all eight libraries. L2 (326acec ... 8c57559): the 12
  never-imported EA files (D49, wwlib 565 -> 586, wwaudio 351 -> 360), mss32.lib from the game's DLL
  (D51, `mkmss32.py`), `stubs/` (D44), the first executable `programs/vidtest`. D55: ww3d2/pot.cpp
  NOT_LINKED (2033c04, WW3D2 2477 -> 2475, D20 duplicates).
* M2.0 (8c511b2): VIDTEST's spec. M2.1-M2.3 (4be6086 ... 4b32fdb): BST29A, every W3D scene, sky,
  overlay, text, the three tests, results.ini, exit codes, E&BConfig's launch (no registry), a d3d8.dll
  proxy capturing the original's frames (frame 300 within 3.2%). M2.4 (646aa86, 43b30f0): stars (8
  exact), splines, land, decorations: app 202 -> 251; Max Polys 30729 / PolyBudget 30000 as the
  original; land frames 35-40% different (orientation open). D61 NDEBUG (c9a9a2c, pairs unchanged).
* Names: D56 certainty tags and `tools/re/names.py` (6f8e791); pre-D56 names tagged (3d6e067).
* Lessons (workflow.md §3): never a modal dialog or a screen grab in unattended runs (two
  message boxes reached the user); never run a program in the game's install folder; two builders
  waiting for each other's clean tree deadlocked for an hour (rule replaced).
* Open: M1.4 (wwudp, gate (a)) and M1.5; M2 gate (d), land orientation; the supervised E&BConfig
  run with the user once all features are done.

### 2026-10-24: the kv encoder, the interpolator's Unknown_00, encode.cpp and policy.cpp starts; app 92 -> 136

* `app/shared/kv_encoder_base.cpp`/`.h` (88a52a3, with the interpolator below: 33): `KVEncoderBaseClass`
  (vtable 0xAEB62C, the destructor only; `Data` +4, the pair list +8) and its Data (0x3C bytes:
  `PrefixList` list<string> +0, `FlagList` list<int> +0xC, `Flags` +0x18, the joined prefix +0x1C, the
  last key +0x2C). Exact: dtor, Make_Key, Get/Set/Push/Pop_Flags, Push/Pop/Set_Prefix, the static join
  0x4B43E0 (called directly, no thunk; inlined in Push_Prefix and Set_Prefix), Unknown_Test 0x4B4820
  (the even 0x155 and odd 0x2AA bits of `Flags & mask`), Add_String 0x4B48A0, plus the STL instances
  they use. The constructor 0x4B3850 differs in register allocation only (`this` in ebx).
* `kv_pair.cpp`/`.h` (`KVPairClass`, vtable 0xAEB7EC: dtor + 6 pure; the key a `PermString`, two
  flags), `kv_pair_string.h` (`StringValueClass` moved here from delta_string.h, `KVPairStringClass`),
  `kv_list.h`; the typed accessor/pair templates `KVAccessorClass<T>`/`KVPairTemplateClass<T>`
  (float: 0xAE78D0/0xAE7860) and the member template `Add_Value<T>` in the encoder header.
  `DeltaChildVisitorClass` now derives from `KVEncoderBaseClass` (slot 0 is the base's destructor).
* `delta_interpolator.cpp`: Unknown_00 0x4A6930 (EndTime/ChangePerTick through their vtables via
  `((DeltaClass &)EndTime).Unknown_00`, then "CurrentValue") and `DeltaInterpolatorValueClass`
  (0xAEAF08: Get 0x4A6B30 exact, Clone 0x4A6AF0 exact but a twin). `delta_template.h` (49bfa5b):
  the generic Write/Read (lines 91/110) and `Unknown_00` with `DeltaTemplateAccessorClass<T>`
  (Set 0x4A6F00); the float Read/Write/Unknown_00 are exact but `multiple` (int twins in game
  code), so uncounted. MoneyClass got `operator!=` (VC6 instantiates a template's virtuals with the
  class, so Set_Value is compiled for money).
* name.cpp `Get_Rest` 0x4ADBB0 (a7c449c); lookup.cpp `Find` 0x4AC9F0 (3ceecb0): the map at +0x10 is
  `std::map<const char *, DeltaClass *>` (the key copied to a temporary). The name tests
  0x4ACA90/0x4ACB20 call find 0x4ACBD0 out of line; every variant tried inlines it.
* `encode.cpp` (9d651e5, 4): `RecordTableClass` (`Records` +0, `Count` +4; ctor line 512, dtor, two
  loops over the records' slots 4/8). `policy.cpp` (6dd05ad, 3): `CompiledPolicyClass` dtor 0x4AE850,
  `Get_Action(int id, int *value)` 0x4AED50 (line 334), `PolicyClass::Get_Action` 0x4AF490 (444).
* Not done: the time/money constructors 0x4A8150/0x4A7080 (byte-identical to each other: `multiple`,
  0 countable; and `template class X<DurationClass>;` in delta_time.cpp is error C2949 next to
  delta_template.h's `extern template`: §3), the time field's Unknown_00
  0x4A8330/0x4A8630 and accessor 0xAEB244 (ticks to wall-clock time, a guarded static).
  Drafts and scripts: `.work/day/D/` (`layout.py` lays a tree file out so asserts land on given
  lines; `m.sh` runs appfile match with the mirror's include dirs).

### 2026-10-24: auxdata continued: interpolator, string, name, permstr, linearbu; app 39 -> 92

* `delta_interpolator.cpp`/`.h` (7fad8a2, 7): `DeltaInterpolatorClass` (vtable 0xAEAE54, size 0x250;
  `EndTime` +0xA0, `ChangePerTick` +0x130, `StartValue` +0x1B8, `LastTime` +0x240, `LastValue` +0x248,
  a flag +0x24C). Set 0x4A6590 needed a user-defined `DurationClass::operator=` (duration.h: the
  implicit copy schedules the two stores after the vtable load). The time field's constructor
  is out of line (0x4A8150) where the float fields' inline: `extern template class
  DeltaTemplateClass<DurationClass>;` in delta_template.h (VC6 extension, C4231) gives it; an explicit
  specialisation declaration of the constructor is ignored by VC6. Unknown_00 0x4A6930 left.
* `delta_string.cpp`/`.h` (cafc4f4, 9): `DeltaStringClass` (0xAEB0E4, `String` +0x84), its value
  object for the encoder (`DeltaStringValueClass` 0xAEB13C on `StringValueClass` 0xAEB150) and
  `DeltaChildVisitorClass::Add_String` (kv_encoder_base.cpp's 0x4B48A0) in delta.h.
* `name.cpp` + `permstr.h` (83f8fc8, 12): `NameClass` = `Name`, `Parts[MAX_NAME_LENGTH]` (10),
  `Count` (-1 until `Split`), `HasWildcard`; `PermString` (the client's name, from 0x4ADFF0's message)
  is one interned pointer. `Append` adds `rhs.Count` inside its copy loop (the client's bug, kept).
* `permstr.cpp` (e3209af, 6): the hash table (`s_Table`/`s_Size` 1511/`s_Count`), a counted
  `PermStringInitClass` static in permstr.h (every including object has one: the client's 0x4A60A0,
  0x4ADC50 ...), `Find` (one-at-a-time hash).
* `linearbu.cpp` (4849fba, 18 + 3 four-byte getters at markers): `LinearBufferClass` size 0x1C
  (`Buffer`, +4 unknown, `Size`, `Capacity`, `GrowBy`, `Pos`, `OwnsBuffer`).
* delta.cpp's `Unknown_20` 0x4A53A0 (844659a): the base call goes after the `if`. `Add` 0x4A5670 is
  still not exact: the client calls `size()` 0x4A58C0 out of line in `_Last = S + size() + M` and
  lays out the `_Last - P < M` branch's calls differently: a different `<vector>` form (D11).
* VC6 inlines functions defined later in the same file (NameClass::Match_Parts, permstr's
  Is_Prime and entry constructor, linearbu's Seek/Read/Grow). Drafts: `.work/day/C/`.

### 2026-10-24: the Delta object model (app\shared\auxdata); app 11 -> 39

* `delta.cpp`/`delta.h` (8e0b409): `DeltaClass` (the earlier research's DeltaBase; D24 name, D10
  `Unknown_XX` virtuals/`m_UnknownXX` members) and `DeltaCompoundClass`. Layout from the ctor
  0x4A4D40: vtable 0xAEADC8 (a one-slot interface, `_purecall`) then 0xAEAD70 (18 slots); +0x04 a
  per-class global (0xBE3A78; the compound's 0xBE3A74), +0x08 `Name` and +0x3C `FullName` (NameClass,
  0x34 bytes, ctor 0x4AD380), +0x70 a 0/1/2 state, +0x74 `Parent`, +0x78 the slot in the parent,
  +0x7C a running index, +0x80 = 0x3FF; size 0x84. Compound: vtable 0xAEABE4 (19 slots, +0x48 new),
  `Children` std::vector at +0x84, `Lookup` +0x94 (the assert's name, made by `Get_Lookup`, line
  227), +0x98 the subtree's index count; size 0x9C; its ctor is inline (0x4A6110 inlines it).
  0xAEAB88 is a class derived from it (dtor 0x4A3D00), not DeltaCompound itself. 21 functions; not
  exact: `Unknown_20` 0x4A53A0 (register-save placement) and `Add` 0x4A5670 (the client calls
  vector::size 0x4A58C0 out of line inside the inlined insert).
* Slots 0x2C/0x30 are `Read`/`Write` (the leaves' overrides use linearbu's 0x4AACE0/0x4AAFC0);
  `Read`'s second parameter is an 8-byte base the time field subtracts (`const DurationClass &`).
  Leaves are `DeltaTemplateClass<T>` (delta_template.h, whose `__FILE__` is absolute).
* `delta_money.cpp` (1832936, 2: the 8-byte money at +0x88), `delta_time.cpp` (b5cf75d, 2: 4 bytes on
  the wire; `duration.h`'s `As_Int` with `FAIL_IF(Time > INT_MAX)` on line 190), `lookup.cpp`
  (a791677, 3 index accessors at lines 67/78/90). New headers holding only what is used: name.h,
  lookup.h, linearbu.h, delta_template.h, `app/shared/money.h`, `app/shared/duration.h`.
* Header `__FILE__`: `..\shared/duration.h` is an include directory `..` plus
  `"shared/duration.h"` (VC6 joins them with `\`), so E&B ran cl in a directory one below `app`
  (e.g. `app\client`). Ours include `..\duration.h` relative to the .cpp: the string differs, the
  bytes don't (relocation). Open: see §3 (header `__FILE__` strings).
* Drafts in `.work/day/B/`: `i1.cpp` (`DeltaInterpolatorClass::Set` 0x4A6590, same length as the
  client's, one `pop esi` scheduled differently; fields `EndTime` +0xA0, `ChangePerTick` +0x130,
  `StartValue` +0x1B8 from the ctor's strings, `LastTime` +0x240), `d2.cpp` (delta.cpp's misses),
  `vary.py` (variant runner for appfile drafts).

### 2026-10-24: D23, E&B's own code in the importer (`app`); bitset.cpp, app 0 -> 11

* The importer has a non-EA library `app` (`APP_LIBS`): every file `RECONSTRUCTED`, paths under
  `app/` as in `e:\build\beta\G\app`, `/MT /W3 /O2 /Ob2 /GX` without `NDEBUG`, objmatch searching
  only the app region 0x401000-0x8C1B50. `load_state` builds its entry from `RECONSTRUCTED`;
  assemble/refine skip it; replay and report handle its subdirectories. Every other library is
  unchanged, none lost (86757d4).
* `__FILE__`: the client's strings are absolute, and VC6 takes the source path as cl was given
  it. verify names app sources `e:\build\beta\G\...` through a `subst E:` and a junction in the VM
  (vc6.py `source_alias`), so bitset.obj's string is the client's byte for byte.
* `app/shared/auxdata/bitset.cpp`/`.h`: `BitSetClass` (D24), asserts on lines 8-113 through the
  layout (D25), the reconstruction notes at the end of the file. verify counts 11 of the 12; the
  10-byte destructor is too short to search for and is exact at its appfile marker.
* `app/shared/unknown_debug.h`: G_ASSERT 0x4E9410 and FAIL_IF 0x4E9450. Their object lies in
  app\shared between event.cpp and ini_manager.cpp (alphabetical link order), with E&B's operator
  new/delete, and has no `__FILE__` string: the directory is known, the name neutral (D10).

### 2026-10-24: D22 (PS), Zero Hour's bump shaders in wwshade; wwshade 138 -> 159

* The 14 shdpp.exe headers (`*.vsh_code.h`/`*.psh_code.h`) EA's release lacks are reconstructed
  from the client's .data 0xBCB8FC-0xBCEBB7 (`.work/d22/gen_headers.py`). They are shdpp's own
  form, DWORD arrays (text, NUL padded to a DWORD, a 0 terminator), not `char[]`:
  `ShdHW*Shader::Create(DWORD*)` (0xA0F3E0, 0xA0F5A0) takes them, and a `char[]` would pick the
  file-name overload. Each object's .data equals the client's bytes. The text has Zero Hour's
  instructions with the macro names substituted (4c0fbf6).
* `ProjectorClass::Peek_Mapper` comes from Zero Hour's projector.h (0xA126D0 reads Mapper at +0xC8).
  The six .cpp are copied from Zero Hour with E&B's `ShdInterfaceClass(def)` base call (new block
  `SHD_BUMP_PATCHES`). Gains +21: the 19 from 6i plus both `Setup_Self_Shadow_Info` (0xA126D0,
  0xA15240). None lost, replay 0 differences (523467f).
* No near-misses left in the new files. Init, destructors, Copy_Vertex_Stream and Peek_Texture are
  exact but `multiple`. The files' out-of-line `DX8Wrapper::Set_DX8_Texture_Stage_State` differs
  from ww3d2's 0x9217E0 (0.47), as in the older wwshade files.

### 2026-10-24 (overnight): Zero Hour's dated edits, D9 finished, wwlib's E&B allocator; 3,925 -> 4,062

Unattended run 00:02-07:40: a coordinator and one builder subagent at a time (no parallel
builds: `verify` shares `%TEMP%\enb_import` and the VMs' scratch), queue and log in
`.work/night/plan.md`, a heartbeat every 30 min, each builder's report in
`.work/night/item*/report.md`. 65 commits `b9b0c61..a1cbc31`, none pushed. Morning report:
[overnight-report-2.md](archive/overnight-report-2.md).

* D9's texture leftovers (items 1, 6f): `Get_Reduction` 0x94BC20, `TextureClass::Apply` E&B's
  form 0x94BC80, `Get_Texture_Memory_Usage` one non-virtual base function with Generals' split
  body 0x94C1D0, `Set_Mip_Mapping` compiled in texture.cpp 0x94CA20 (b71c5dc..508d352); Zero Hour's
  08/05/02 `TextureFilterClass` dropped for Renegade's five filter members, all four constructors
  0x94B240/0x94B3D0/0x94B5B0/0x94B660 exact, texturefilter.cpp/.h `NOT_LINKED` (0b8f6ce, 5534f64,
  new block `TEXTURE_FILTER_PATCHES`).
* `DX8Wrapper` device code (item 2, e278d81..8ee8171, +25): WW3D2 built `/D USE_WWSHADE`,
  `Reset_Device` E&B's body, E&B's lost-device restore `Unknown_Restore_Device` 0x921C50 (D10),
  transform cache, `Init` zeroing; `Create_Device` without `DX8Wrapper_PreserveFPU` 0x921EF0 (cc535c7).
* Zero Hour-only edits in Renegade-based files (items 3, 6b, 6d, 6e): `//DMS`, ZH-tagged and
  commented-out code found by diffing every EA copy and by scanning the client's log/profile
  strings (`.work/night/item6b/strscan.py`, `fdiff.py`; `item6d/zhall.py` splices every
  differing donor function and reports gained/lost). `GapFillerClass` 0x959A80, animobj, scenes,
  sorting loops to `Get_Max_Textures_Per_Pass`, texture loader HSV shift, DDS guards, dx8caps
  (Matrox Parhelia), `Alter_Avatar_HTree` 0x98A2D0, `ShaderClass::Apply` with `GRADIENT_MODULATE2X`
  0x93B510, `post_process` 0x9BCC40, WW3D's static sort lists and `SHD_FLUSH` (694a02b),
  `Post_Load_Process` 0x9475E0 (4fc992a), `WW3D::Init` 0x917660.
* Dated-comment sweep (item 6i, `.work/night/item6i/dated.py`: 1,116 dated comments + 1,770 VSS
  `$Modtime`s against the client's bytes) fixed D9's cutoff: Zero Hour's KM/KJM (shader system)
  line is in through 08/01/02; the 08/05/02+ texture redesign and the Generals team's MW/GTH
  changes are out, whatever their date. D9 reworded accordingly (§2). Gain: the asset manager's
  07/01/02 shader-loader registration 0x91C2C0 (d0a68f5).
* `dx8webbrowser.cpp` from Zero Hour (item 6k, b8d3dd7, +19): `BrowserEngine.tlh`/`.tli` generated
  by VC6 from E&B's own `BrowserEngine.dll` (same GUIDs as EA's, plus `querydata` and
  `Post_MultiPart_Form`) as reconstructed files (D21); vc6.py syncs `.tlh`/`.tli`.
* Distortion (item 5, 22ae97e): external linkage of the list and an inline `expf` give 0x995E20,
  0x996180, 0x997DE0; the draw 0x9961E0 is still 369 masked rows.
* wwdebug/wwlib (item 7b): the memory log's 23 categories (client name table 0xBCB228, 06cca35,
  +11), `FastAllocatorGeneral`'s 0xE30-byte E&B layout with out-of-line `Alloc` 0x9DAE10, `Free`
  0x9DAF60, `Unknown_Reset_Statistics` 0x9DADA0 (ac56d39..b9f8783), `Read_Frame` 0x9EB4C0.
* Item 4: the meshmatdesc "inlining flip" did not exist: 0x4E9CB0 is E&B's `::operator new`
  (`FastAllocatorGeneral::Get_Allocator()->Alloc`), never inlined; the three fragile functions
  differ in index load order that moves with the number of symbols declared before the classes
  (noise). Only 0x947310 is lost (D18).
* Tools: `gaps.py` and every tool use verified function starts (cd18170, 5d7079f; symbols 6,736 ->
  6,858, gaps rows 652 -> 593); importer lock `.work/locks/importer.lock` (fa14686); VM pool
  `tools/vc6/pool.py` (b156da0, orphan reclaim 92ca150) and `importer.py verify --pool K`
  (4b1f45b); `tools/re/appfile.py` for E&B's own files (c4d34c9: `app\shared\auxdata\bitset.cpp`
  12/12 exact as a draft in `.work/night/item7/try/`, not in the tree).
* Old build VMs retired (07:00): the two `VC6 SP4 (8799)` clones removed and deleted;
  `.work/vc6_hosts.json` lists only Win10; `enb-vc6-01/02` stopped, free.
* E&BConfig.exe / VIDTEST.EXE assessment (`.work/ebconfig/assessment.md`): neither is a quick
  win; open question in §3.
* Verified: each commit by its builder (verify of the affected libraries, pair sets vs
  `.work/night/imports.start.json`, `replay` 0 differences), cumulative pairs checked by the
  coordinator after each item. In-tree counts: WW3D2 2,362 -> 2,477, WWDebug 67 -> 81, WWLib 557
  -> 565; WWAudio 351, WWMath 370, WWSaveLoad 80, wwshade 138 unchanged; total 3,925 -> 4,062
  (+137). Lost pairs, all COMDAT duplicates still matched elsewhere (D20): (animatedsoundmgr,
  0x6CF410), (meshmatdesc, 0x497330), (meshmdl, 0x909500), (ww3d, 0x909500), (texturefilter,
  0x42F250/0x53F1C0/0x9217E0; file dropped; 0x94CA30 moved to texture), (wwmemlog and wwprofile,
  0x9CEFF0).
* Decisions: D20-D32 (user, during the night; §2), D9 reworded, D18 kept. Open: §3.
* Next step: D22 (PS, §4 item 1), from `.work/night/item6i/report.md` (PS) and its trial script
  `.work/night/item6i/shdtry.py`.

### 2026-10-23: D19's distortion draw rebuilt (not byte-exact); its neighbours are uncountable

* `UnknownDistortionClass::Unknown_Render_Distortion` (0x9961E0) written from the client's
  disassembly (d665c29): the camera-facing square projected to whole pixels, the on-screen part
  of the back buffer copied to a `TextureClass` (clamp, no filtering), world/view/projection set to
  identity with `_PresetOpaque2DShader` (depth always) and PRELIT_NODIFFUSE, a grid of 8-pixel
  cells in three function-static `DynamicVectorClass` lists with each texture coordinate sent
  through `Unknown_Distort`, drawn through the dynamic VB/IB, view and projection restored. Kept
  as the client has them: uv0 scaled by the width only, uv1 by the height only; the early returns
  for fewer than 2 cells leave the view and projection unrestored.
* Not byte-exact: 6,672 bytes vs 6,759; 369 of ~1,530 instructions differ with stack offsets and
  relocations masked. Left: the view restore (the client builds a `??_H` Matrix4 temporary, ours
  doesn't), the index loop's rotation and registers, the static guards' registers, a frame 0x18
  bytes bigger in the client (0x208 vs 0x1F0: locals not found). Forms that did help: early
  returns with their own cleanup copies; `Get_Translation(Vector3 *)`; `y1 >= height ? ... : y1`;
  `sw`/`sh` before the clamped size; a `Vector2 offset` temporary; `i0`/`i1` index locals.
  Tried and worse: `RefCountPtr` locals (the client doesn't null-check texture or back buffer),
  `Vector2` sum for the vertex, `for (int ...)` loops, hoisted `v`, index-count orderings.
* Neighbours 0x997EA0..0x9981A0: no source needed. They are
  `DynamicVectorClass<UnknownDistortionClass *>`'s template members (plus static cleanups
  0x997C50/90/D0, 0x997D90, 0x998120); our object compiles each byte-identical, but the client has
  33-140 identical copies, so `multiple`, 0 counted (new trap in workflow.md §3). 0x9981F0 is an
  8-byte `this`-adjusting thunk (too short to count).
* `Unknown_Add_To_Distortion_List` 0x995E20: only `add ecx, eax` vs `add eax, ecx` (registers).
* Verified: `importer.py verify --lib ww3d2` 0 errors, 2,362 in tree (unchanged); pair sets +12
  (template instances in unknown_distortion), 0 lost; `report`; `replay` 0 differences.
* Tools: none in tools/. Scratch in `.work/`: `dist_compile.py` (compile the file alone, objdiff the
  draw), `dist_mask.py` (diff with esp offsets/relocations/immediates masked), `dist_try.py`
  (score variants), `dist_head.py` (exact sets vs HEAD), `objmatch_all.py` (objmatch without the
  5-address cap), `dist_v*.py` variant specs, `imports.before-draw.json`.
* Decisions: none. Open: item 1 rewritten.
* Next step: another open item (WW3D2 near-misses, `GapFillerClass`, `_Get_Total_*_Size`), or the
  draw's frame size if a lead turns up.

### 2026-10-23: saved Ghidra pseudocode (`pseudocode.py`); REA timeouts confirmed

* REA's raised timeouts (ad3cf4a) work: the first `batch_decompile` came back after Ghidra's
  analysis (285 s), moved to a background task at Claude Code's 120 s mark. Correction to the
  entry below: the distortion session's retries did **not** work. All four REA calls (line groups
  0x97BAF0/0x97C900/0x97C360; distortion 0x9961E0 and 0x997EA0..0x9981A0) failed with
  `provider_timeout`, hidden because the ~85 KB-per-item error payloads overflowed the result.
* Then 0x9961E0 failed differently: Ghidra defines no function there (reached only from the
  vtable at `.rdata` 0xB13984) and REA can't create one. So: `tools/re/pseudocode.py` +
  `tools/re/ghidra/DecompileTargets.java` (eb64985) run Ghidra headless, create a function at
  every `clientimage.py` start, name them as `client.py` does, and save pseudocode for every start
  not byte-exact to `.work/pseudo/`: 25,063 ok, 0 failed, 119 refused (false starts
  mid-instruction, all in the library region). Full run 80 s once the project exists.
* CLAUDE.md: the saved pseudocode is now step 3 of the tool order, ahead of REA (user).
  workflow.md §3: the vtable-only trap updated, one new (Ghidra's dotted-path and `&` limits).
* Noticed, not followed up: gaps-ww3d2 places `~MeshModelClass::Init_For_NPatch_Rendering?` at
  0x95A482, mid-instruction; the location is probably wrong.
* Verified: the run's counts above; spot checks of 0x9961E0 (28 KB) and 0x97BAF0 (callees named).
  No library changed, no `importer.py verify` needed.
* Next step: rebuild the distortion draw 0x9961E0 (D19) from
  `python tools/re/pseudocode.py --show 0x9961E0`, then its neighbours 0x997EA0..0x9981A0.
* Outside git: `.work/pseudo/` (59 MB, `index.tsv`), `.work/ghidra/` (inputs, a copy of
  client.exe, `headless.log`), the Ghidra project in `%LOCALAPPDATA%\EnB\ghidra`.

### 2026-10-23: WW3D2 particles, textures, line groups (after the mapper swap)

* WW3D2 2,310 -> 2,352 (+42); gaps 347 -> 316; `symbols.json` 6,703 -> 6,736 (none gone). Every step
  verified by pair sets (`importer.py verify`), `replay` (0 differences) and committed on its own
  (a45b407..01c469f); each fix is a row in library-matching.md §3.6.1. Full verify at the end: all
  seven libraries 0 errors, WW3D2 the only one changed.
* D18 taken (user): meshmatdesc's byte-only include-order fix is not applied; kept on record.
* Particles (cluster 2 of the near-miss entry, done but for one function):
  * `PointGroupClass::Render` and `LineGroupClass::Render` take the object's transform (E&B; the
    app passes static matrices). `LineGroupClass::Render` rebuilt with three E&B members (transform
    setup, index fill, vertex fill; names not known, D10): all four match.
  * `ParticleEmitterClass`: emitter-space emission when `UnknownFlag` (+0xFD) is set (two E&B
    members), constructor (`FutureStartTime` and `EmitRemain`), `Create_New_Particles`
    (reciprocal frame time, by-value lerp), `Build_Definition` passing the flag,
    `Unknown_Get_Position` (0x97E260).
  * `ParticleBufferClass`: Zero Hour's line groups (`GroupID`, `Render_Line`), E&B's bounds in
    object space (`Update_Cached_Bounding_Volumes`), Zero Hour's `Scale` (+
    `SegLineRendererClass::Scale`). `ParticleEmitterDefClass::Save_Extra_Info` writes `m_ExtraInfo`.
  * Left: `PointGroupClass::Render` (0x954960) matches structurally but its block-scope stack
    slots are placed differently throughout; no lead.
* `WW3D::Set_Render_Device` (cluster 3): both overloads call E&B's `Unknown_Reset_Distortion_List`
  (0x995DC0). Matched in fact but not counted: the overloads are now twins (objmatch `multiple`).
  The E&B module behind it (a screen-distortion effect) is D19.
* Textures (cluster 4, D9): `Peek_D3D_Base_Texture` without `LastAccessed` (+4, `TextureClass::Init`
  among them), E&B's `Invalidate` (Zero Hour's commented-out "battlefield version" plus the
  load-task test), `Invalidate_Old_Unused_Textures` keeping last frame's count (+ an E&B getter),
  `Get_Texture_Information` taking a `StringClass &`, `TextureLoader::_UnknownInvalidationTime`
  (0xC01290, set by the app). Left: the four `_Get_Total_*_Size` functions inline two different
  memory-usage bodies split on `Initialized` (not found in any EA copy); the `TextureClass`
  constructors, `Apply`, `Get_Reduction` and `DX8Wrapper`'s device code as before.
* Not started: `GapFillerClass` (cluster 5).
* Tools: none new. One trap added to workflow.md §3 (twin overloads after an added call).
* Verified: as above. Nothing run live. REA opened once (Ghidra hit its 330 s startup deadline on
  the first batch; the retry worked but was not needed in the end); closed.
* Decisions: D18 (user). Open: D19 (proposed below).
* Next step: D19's module if the user agrees; else `GapFillerClass`, the `_Get_Total_*_Size`
  family, or the remaining D9 texture items.
* Outside git: `.work/*_edit.py`, `*_variants*.py`, `*_spec.py`, `*_reasons.py`, `*_edited/` for
  each step; `.work/imports.mapper-base.json` (the session's baseline), `.work/pairs_cmp.py`.

### 2026-10-23: WW3D2 texture mappers from Zero Hour

* WW3D2 2,242 -> 2,310 (+68 client functions); gaps 407 -> 347; mapper.obj, matrixmapper.obj and
  vertmaterial.obj now have no gaps. Other libraries unchanged (full `verify`, 0 errors).
* The previous entry was wrong about the cluster: the client *has* Zero Hour's texture-matrix
  mappers. The vtables (`vtables.py --seed`, 0xB10EAC/0xB10F00/0xB10F24) are in Zero Hour's slot
  order with `Calculate_Texture_Matrix` at slot 8, and `ScaleTextureMapperClass::Apply` 0x9322F0
  (inherited by `LinearOffsetTextureMapperClass`) sets `D3DTS_TEXTURE0+Stage`. Zero Hour's copy
  matched only 2 functions in the evidence because of its own headers; against the tree it
  matches everything. Trap added to workflow.md §3.
* Done: `mapper.cpp`/`.h` and `matrixmapper.cpp`/`.h` swapped to Zero Hour's (`trial.py`); the
  Renegade-copy Grid patches in `PATCHES` dropped (Zero Hour has them). New importer block
  `MAPPER_PATCHES`: Zero Hour's 16-float `Matrix4` constructor/`Init` (11/2001), and
  `VertexMaterialClass::Load_W3D` (0x92F2A0) building the WS mappers from the Args INI plus the
  `GRID_WS` cases (Renegade's single function otherwise).
* Pair sets against the session's baseline: 71 gained; 3 lost, of which 2 are not real
  (`LinearOffsetTextureMapperClass::Reset` 0x932CC0 stays matched in mapper.obj, only
  vertmaterial's twin went; `operator*(Matrix3D)` 0x7E6E40 is an app-region duplicate still matched
  in 4 files). The real loss: `MeshMatDescClass::Make_UV_Array_Unique` 0x947310 (register
  allocation only; meshmatdesc.cpp's known fragility, now that `mapper.h` includes `matrix4.h`).
  meshmatdesc.cpp gained 2 at the same time (0x946EB0, 0x947490), net +1. Accepted and
  written down (library-matching.md §3.6.1), as for the Grid change.
* `symbols.json` 6,580 -> 6,703 (none gone); `gaps-ww3d2`, `imports.md`, `coverage.md` regenerated.
* Verified: `importer.py verify` (all libraries), pair sets, `report`, `replay` (0 differences).
  Nothing run live.
* D18 (user): don't include `matrix4.h` first in meshmatdesc.cpp, though `tryvariants.py` shows it
  wins 0x947310 back and loses nothing in that file (no EA copy has that include order). Kept on
  record; revisit if it becomes WW3D2's last outstanding item.
* Next step: one of the remaining clusters (particles, `Set_Render_Device`'s E&B call, textures
  under D9, `GapFillerClass`).
* Outside git: `.work/m4_16f.py`, `vm_ws_edit.py` (the edits as made), `mapper_spec.py`,
  `mapper_reasons.py`, `mapper_drop_patches.py`, `mapper_docs.py`; `.work/mapper_edited/` (edited
  files, matched the addpatch result); `.work/imports.mapper-base.json` (the baseline);
  `.work/mmd_variants.py` (the meshmatdesc variants). REA not opened.

### 2026-10-23: WW3D2 near-misses: mesh rendering per mesh model

* WW3D2 2,202 -> 2,242, none lost (pair sets compared at every step); wwshade 138 unchanged.
  Five commits, 3cb45a0..5c61281; each fix a row in library-matching.md §3.6.1.
* Decisions D15-D17 recorded (the three open questions of the previous entry, all as recommended).
* The main find: E&B's mesh rendering is **per mesh model**, as in Generals: polygon renderers live
  in `MeshModelClass` (+0x84; the member was already declared, the code still used `MeshClass`'s
  list) and `DX8MeshRendererClass::Register_Mesh_Type`/`Unregister_Mesh_Type` take the model and
  keep a `_RegisteredMeshList` (0xC07618). `MeshClass` has no user lighting and no list of its own
  (size 0xA8); nor has `RenderObjClass` any user-lighting persistence (Generals' factory
  `Save`/`Load`). Kept from Renegade: the sort-level test, the delayed material passes, the
  gap-filler removal. New importer block `MESH_MODEL_RENDERER_PATCHES` (91 patches, written with
  the new `tools/vc6/mkspec.py`). +34.
* `MeshClass`'s vtable has one virtual of its own (slot 113, 0x941310, returns 0x750) where
  Renegade has `Save_User_Lighting`/`Load_User_Lighting`: `Unknown_Virtual_113` (D10).
* Smaller Zero Hour pieces (importer `PATCHES`): `compute_static_sort_levels`' screen case,
  `SegLineRendererClass::Render`'s `rgbas` argument, `MeshClass::Make_Unique(bool)`,
  `MeshGeometryClass::operator=` cloning the cull tree, `TextureLoadTaskClass`'s `HSVShift`
  zeroed; `MeshClass::Cast_Ray` without `IgnoreTranslucentMeshes`. +10.
* Clusters found, not started (each a session):
  1. `mapper.cpp` (~50 gaps): the client's `LinearOffsetTextureMapperClass` constructor 0x9329F0 is
     Zero Hour's (start offset +0x28, clamp flag +0x30, five arguments), yet Zero Hour's
     `mapper.cpp` matches only 2 functions (Renegade's 18): E&B has ZH's members without its
     texture-matrix `Apply`. `vtables.py` mis-seeds the class (0xB10E4C): seed it.
  2. Particles: `PointGroupClass::Render` takes a second argument (the transform, `[esi+0x1C]`,
     from `ParticleBufferClass::Render_Particles` 0x95DC90); `ParticleEmitterClass` has E&B fields
     at +0xE4 and +0xFD (`Emit` 0x97E330, `Build_Definition` 0x97EDE0).
  3. `WW3D::Set_Render_Device` (0x917790, 0x9177E0) calls an unknown E&B function 0x995DC0 on
     success (reads the device resolution, compares with 0x400).
  4. Texture (D9): the client's `Peek_D3D_Base_Texture` seems not to set `LastAccessed`
     (`ZTextureClass::Apply` 0x94D190); `TextureLoadTaskClass::Begin_*_Load` differ in argument
     evaluation only (Zero Hour's versions are the excluded 08/05/02 redesign).
  5. `GapFillerClass` (3 functions, 0.75-0.78): register scheduling only; cause not found.
* Tools: `tools/vc6/mkspec.py` (tree edits -> addpatch spec). Three traps added to workflow.md §3.
* `symbols.json` 6,551 -> 6,580; `gaps-ww3d2` regenerated (407 gaps, 461 at the start).
* Verified: every step by `importer.py verify` for ww3d2 and wwshade (pair sets before/after),
  `report`, and `replay` (0 differences). Nothing run live; nothing waits on the user.
* Decisions: D15-D17 taken by the user this session (as recommended).
* Open questions: none new.
* Next step: one of the clusters above; mapper.cpp has the most functions. Start by seeding its
  vtables (`vtables.py --class LinearOffsetTextureMapperClass --seed ...=0x9329F0 --list`) and
  comparing the constructors against Zero Hour's member list.
* Outside git: `.work/mmr_*.py`, `rendobj_edit.py`, `*_spec.py`, `*_reasons.py` (edits and specs
  as applied); `.work/mmr_edited/` (edited files, matched the replayed tree); `.work/odbatch.py`
  (condensed objdiffs of the top gaps), `.work/fn.py` (print one function). Three
  build VMs (`vc6.py check` passed). REA not opened this session.

### 2026-10-23: WWAudio complete (0 gaps); wwshade's ShdMeshClass

* WWAudio 298 -> 351, every function our source compiles now byte-exact (`gaps-wwaudio`: 0);
  wwshade 136 -> 138; WW3D2 2,202 unchanged in every verify. All in importer `PATCHES` (wwaudio)
  and `WWSHADE_EARLY_PATCHES` (wwshade), one commit per step, each in library-matching.md §3.6.1.
* E&B's WWAudio changes found (names not known keep D10 names):
  * `Sound3DClass`: a software Doppler effect. `Set_Velocity` takes a second float (elapsed ms)
    and sets the pitch from the velocity relative to the listener (constants 0.85, 3.4, 1/33.3);
    `On_Frame_Update` re-enables Renegade's `#if 0` auto-velocity behind `_UnknownDopplerFlag`
    (0xC404F8, the app's "Doppler_Enabled", 0x51461C) and alone updates Miles;
    `Set_Listener_Transform` tracks the listener velocity (`m_Unknown148`, `m_Unknown160`);
    `m_Unknown164/168/16C` are floats. The one-argument `Set_Velocity` of `SoundPseudo3DClass` and
    `Listener3DClass` therefore hide it (new vtable slots): the session's first guess, a non-const
    `Vector3 &` in `SoundPseudo3DClass`, was replaced (same bytes).
  * `WWAudioClass`: a pause-all flag (`m_Unknown19A5`, set by the app; `AudibleSoundClass::Play`
    queues sounds paused; `Unknown_Resume_All` 0x9F4720 resumes) and a volume lock
    (`m_Unknown19A6`, set by the new `Temp_Disable_Audio`); a per-kind instance limit
    (`AudibleSoundClass::m_Unknown80` kind, `m_Unknown7C` maximum, default 4) in
    `Reprioritize_Playlist` (`Unknown_Count_Instances` 0x9F1090), `Get_2D_Sample`, `Get_3D_Sample`;
    the `-NOAUDIO` check (`#ifdef G_CODE_BASE` compiled: it stops `Is_Disabled` being inlined, +13
    callers); `Add_To_Playlist` drops replayed sounds from `m_CompletedSounds`; providers tried
    D3DSOUND, EAX, PSEUDO, A3D, DOLBY.
  * `SoundSceneObjClass`: a deferred release (destructor queues `m_UserObj`/`m_AttachedObject`;
    flushed by `WWAudioClass::On_Frame_Update` and `Shutdown`).
  * Miles: E&B's `mss.h` had `AIL_startup()` call `MSS_auto_cleanup()` (`sdk_patch.py` restores
    it; toolchain.md §2 fix 4: a full link needs `MSS_auto_cleanup`, a static member of the SDK's
    mss32.lib, which the generated import library lacks). Also the Miles lock or mutex in several
    functions, and `Delayed_Release_Thread_Proc` skips passes while `AIL_background()`.
* `AudioSaveLoad.cpp`/`.h` dropped (D13: no save/load subsystem in the client). Accepted loss:
  its three pairs, shared helpers still matched by other files.
* wwshade: `ShdMeshClass::Update_Cached_Bounding_Volumes` (`operator *`, as `MeshClass`) and
  `Load_W3D` (`Name` set inline, no sub-mesh names). `Render` already matched (stale note fixed).
  `Get_Num_Vertices`, `Get_Sub_Mesh_Count`, `Peek_Sub_Mesh` are not in the client.
* The `"UnNamed"` null test (open question below): ruled out `/GF` off, `/Gf`, `/Oa`, `/Ow`, `/Op`,
  `_NO_INLINING`, and the literal as a const pointer, pointer variable, array, cast or with an
  explicit hint. The client threads the same jump in WWAudio's `Add_Logical_Type` (a variable
  string), not with the literal.
* Tools: `tools/vc6/trydiff.py` (compile one variant, keep its object for `objdiff.py`),
  `tools/re/objrel.py` (a function's relocations by symbol). Five traps added to workflow.md §3.
* `symbols.json` 6,494 -> 6,551; `gaps-wwaudio` (0) and `gaps-wwshade` (5) regenerated.
* Commits: ca3e4c1..(this handoff) on master. Nothing pushed.
* Verified: every step by `importer.py verify` for each library including the changed header
  (pair sets compared before and after; WW3D2 whenever a WWAudio header changed) and `replay`
  (0 differences). Nothing run live; nothing waits on the user.
* Decisions: none taken by the user this session; D10 and D13 applied.
* Open questions:
  1. `G_CODE_BASE`: kept as a patch removing the two `#ifdef`s in `WWAudio.cpp`; defining it for
     WWAudio (`LIB_FLAGS`) gives the same bytes. Recommendation: keep the patch (only this file uses
     it, so the bytes can't tell a project-wide define from a local change).
  2. Names for the E&B members now understood (`m_Unknown148` the listener's velocity,
     `m_Unknown164/168` the pitch range, `m_Unknown19A5` pause-all, ...): D10 allows renaming once
     their code is rebuilt. Recommendation: keep the neutral names with the comments now in the
     headers, since E&B's real names are still unknown; rename only if the app code shows them.
  3. The `"UnNamed"` null test (above). Recommendation: leave it; the only two functions affected
     are these constructors.
* Next step: WW3D2 near-misses and the texture ones (D9: `TextureClass` constructors, `Init`,
  `Apply`, `Get_Reduction`; `DX8Wrapper` device code). Start by regenerating
  `docs/data/gaps-ww3d2` (`gaps.py --title ww3d2 --out docs/data/gaps-ww3d2
  %TEMP%\enb_import\verify-ww3d2\*.obj`) and take its highest-similarity entries, checking each
  pairing against the vtable first (the WWAudio pairings were often wrong).
* Outside git: the REA session (client.exe, analysed) may still be open; `.work/*_spec.py`,
  `*_v.py` as applied; `.work/pc_*.c` pseudocode; `.work/pairs_cmp.py`.

### 2026-10-23: wwshade's E&B code; `_MBCS` and `ENABLE_WWPROFILE` builds

* Last session's regenerated evidence had gone to `%TEMP%\enb_bytematch`, not `.work/bm2`
  (trap added); new `tools/vc6/refresh_expected.py` refreshes plan counts from new evidence
  (wwshade best copy alone 46 -> 61, 0 files below their copy).
* wwshade 118 -> 136, none lost (importer `WWSHADE_EARLY_PATCHES`): E&B's fixed-function light
  setup `ShdHWVertexShader::Unknown_Set_Lights` 0xA0FC60 (name not known, D10) and its calls at the
  end of the Simple, Gloss Mask and Cube Map DX6 `Apply_Shared`; materials set there, not in
  `Apply_Instance`; definition defaults (`Ambient` 0,0,0; cube map `Diffuse` 0,0,0; copy ctors assign
  in their bodies); Bump Specular always DX6; Zero Hour's `Get_Pixel_Shader_Minor_Version`
  (`WWSHADE_API_PATCHES`).
* Library flags (D12; importer `LIB_FLAGS`, `bytematch_all.sh LIBFLAGS`):
  * `_MBCS` in wwshade and WWAudio: `_mbslen` 0xA2BCAB has four callers, all there. WWAudio +2.
  * `ENABLE_WWPROFILE` in wwshade, WW3D2, WWAudio, WWMath (`WWProfileSampleClass`; its dtor
    0x444160 is called 212 times by E&B's own code, so probably project-wide). WW3D2 2,179 -> 2,202,
    WWAudio 266 -> 298, WWMath +1, wwshade +2. E&B dropped two samplers: `ShdDX8RendererClass::Flush`
    0xA08060, `ParticleEmitterClass::On_Frame_Update` 0x97DEF0 (patched out). Accepted losses:
    twin pairings only (library-matching.md §3.5, §3.6.1).
* Open: `ShdDefClass(classid)` 0xA0EC30 and the `ShdMeshClass` ctor 0xA08F80 differ only in the
  `StringClass("UnNamed")` inline: the client tests the pointer again after the `_mbslen` call, ours
  folds the test (not `/O1`, not `_MB_MAP_DIRECT`, all EA copies of the ctor the same).
* Evidence regenerated with the new flags (`.work/bm2`), plan counts refreshed; refine: WWMath +2
  (`matrix4` 0x8DEE60, 0x8DEEC0 from Zero Hour); its wwshade splice of Zero Hour's
  `ShdBumpSpecDefClass::Init` was a twin match undoing an E&B patch, reverted (trap added).
* `docs/data/gaps-wwshade.*` generated for the first time (7 left), `gaps-wwaudio` regenerated (48);
  `symbols.json` 6,438 -> 6,494.
* Commits: c56f895..69501fb on master. Nothing pushed.
* Verified: every step by `importer.py verify` (pair sets compared before/after) and `replay`
  (0 differences). Nothing run live; nothing waits on the user.
* Decisions: D14 (user): `ENABLE_WWPROFILE` in WWDebug too (neutral, none lost; soft). The other
  flag changes apply D12 (user); the helper's neutral name applies D10.
* Open questions:
  1. The `"UnNamed"` null test (above). Recommendation: leave it until `ShdMeshClass`'s ctor is
     worked on; it is the same issue in both functions.
* Next step: `ShdMeshClass::Update_Cached_Bounding_Volumes` 0xA09ED0, then `Load_W3D` 0xA0A380:
  `python tools/re/objdiff.py %TEMP%\enb_import\verify-wwshade\shdmesh.obj
  "?Update_Cached_Bounding_Volumes@ShdMeshClass@@MBEXXZ" 0xA09ED0`
  (gaps-wwshade pairs `ShdMeshClass` with app-region addresses; use the vtable/ctor addresses).
  After that, the 48 WWAudio gaps (`docs/data/gaps-wwaudio.md`, regenerated this session).
* Outside git: `.work/bm2` is the current evidence (new flags); `.work/bm2_prev`,
  `.work/bm2_old_noGX` older sets (deletable). Specs as applied: `.work/{lights,cdef,defs,
  gm_inst,caps,bsinit,prof,w3prof}_spec.py`; `.work/pairs_cmp.py` (pair-set diff of two
  `imports.json`), `.work/sub_flags.py` (compile a library with given flags). VMs:
  `.work/vc6_hosts.json` (three VMs).

### 2026-10-23: D9 step 3, E&B's earlier wwshade; wwshade's flags

* **wwshade was built `/GX /Ob1`** (the other libraries `/Ob2`, no `/GX`): EH frames in its
  functions; on the tree, `/GX` +16 own functions, `/Ob1` +15 more, none lost; Zero Hour's copy
  alone 46 -> 61. `importer.py` `LIB_FLAGS`/`flags_for` and `bytematch_all.sh` `LIBFLAGS` carry it;
  bm2 evidence regenerated. Kept by the user (D12).
* The client's wwshade rebuilt where it is earlier than Zero Hour's (importer
  `WWSHADE_EARLY_PATCHES`, 69 patches, each with its address): renderer node on
  `MultiListObjectClass` only, `MeshContainerClass` with a visible list per pass, no list
  containers, sorting or skins; `ShdInterfaceClass(def)` without class id or comparison/opacity
  virtuals; `ShdSubMeshClass` without visible range, sorting, legacy conversion, skins, influence
  chunk; no LegacyW3D shader or legacy loader (class ids 1..5, 5 force links, one loader);
  E&B's "Cube Map (unsupported)" shader on a D3DX cube texture. WW3D2: Zero Hour's fill light
  (`lightenvironment.obj` now complete). WWLib: Zero Hour's const `RefCountClass`.
* Byte-exact: wwshade 56 -> 118, WW3D2 2,173 -> 2,179 (+7 pairs), others unchanged, against
  `.work/sub_base_imports.json`. wwshade's 20 lost pairs are mispairings (other libraries' inline
  copies, still matched there; `0x93ED00` Renegade's `MeshClass::Clone`, which only the old
  no-`/GX` `ShdMeshClass::Clone` matched; the real 0xA092C0 now matches). `replay`: 0 differences.
  `report` regenerated.
* `shdlegacyw3d.cpp`/`.h` dropped (D13): importer `NOT_LINKED` keeps them out of plan, assemble and
  the state. wwshade now compiles with 0 errors; nothing gained or lost.
* `symbols.json` regenerated (6,317 -> 6,438 names; 0x93ED00 is now `MeshClass::Clone`).
* Not yet refreshed: the plan-time "best copy alone" totals and per-file `expected` counts in
  `imports.json` still come from the old no-`/GX` wwshade evidence (verify prints 46, and 3 files
  "below their copy"); a `refine --lib wwshade` against the new bm2 should update them.
* Commit: this entry's work, on master. Nothing pushed.
* Next session: E&B helper 0xA0FC60 (lights from the render state, end of three `Apply_Shared`);
  cube map definition functions (0xA0A840-0xA0AD60, a `.dds` path); `ShdMeshClass` ctor, `Render`,
  `Load_W3D`.
* Outside git: `.work/sub_*.py` (edits as applied, variants, `sub_mkspec.py` diff -> addpatch spec,
  `sub_cmp.py` pair comparison, `sub_flags.py` compile with given flags).

### 2026-10-23: tools for the next sessions (client.py, vtables.py, addpatch.py, tryvariants.py)

* New `tools/re/client.py` (`dis`, `name`, `refs`, `callers`): the lookups the wwshade step
  wrote as throwaway scripts, with addresses named from symbols.json, the gaps reports and
  the thunk table.
* `vtables.py`: anchors also from symbols.json (by plain name for string-proven ones), through
  incremental-link thunks; the class's own and rare slots weigh more; a table on slots that
  most tables share is "not placed" instead of a base class's table; tables end at the next
  stored vtable; `--seed Class=ADDR` and `--list`. Checked on ww3d2 against the old version:
  no primary table moved except `XSurface` (now 0xAFC29C, 16 own anchors) and
  `TexProjectClass` (0xB11120, all 8 slots); `SoundRenderObjClass`/`StreakLineClass` no longer
  land on `RenderObjClass`'s table; reported differences 214 -> 57.
* `symbols.json` regenerated (6,100 -> 6,317 names, this session's matches included).
  Removed: the names of an E&B class derived from `TexProjectClass` (table 0xAEA764, its
  `Pre_Render_Update` 0x4941A0), which the old alignment had given `TexProjectClass`'s, and
  `StreakLineClass::Clone` on a shared stub (0x9CCD10).
* Promoted from `.work`: `tools/vc6/addpatch.py --block NAME SPEC.py` (apply patches and record
  them in an importer block; replaces the `d9_`/`ws_addpatch.py` copies) and
  `tools/vc6/tryvariants.py LIB FILE V.py` (one file's variants compiled alone). Both tested:
  a new block replays with 0 differences; a no-op variant gains and loses nothing.
* REA tested: its first request runs Ghidra's full analysis (over 2 minutes), every session.
  A `close_binary` snapshot (14 KB) only caches answers already given; reopening with it, a new
  address waited over 2 minutes again. Names set in REA are lost on close. CLAUDE.md's tool
  order now says so (client.py first, REA only for pseudocode, opened early). CLAUDE.md is not
  tracked by git.
* Commits: 400ef2c (wwshade's WW3D2, merged into master by fast-forward), 8f8719c (tools),
  this entry. Nothing pushed.
* Next session: start with the step-2 entry's "Next" (the client's older `ShdSubMeshClass` and
  renderer node). Find `shdsubmesh.obj` in the client with `client.py refs`/`callers` from the
  node constructor's calls (0xA082D0), and the classes' tables with `vtables.py --seed`.

### 2026-10-23: D9 step 2, wwshade's WW3D2

* Each wwshade compile error checked against the client before adding anything: the Zero Hour
  WW3D2 features it confirms were added (importer `WWSHADE_API_PATCHES`, 61 patches, each with
  its address). Self-shadow bit, `Get_Max_Lights`, `Apply_Default_State` (an earlier form),
  `Set_Ambient`/`Ambient_Color`, two vertex streams, non-FVF vertex buffers, `Light_Environment`/
  `Render_Info`, `MAX_TEXTURE_STAGES` = 8 (dx8renderer on `MeshMatDescClass::MAX_TEX_STAGES`, as
  Zero Hour). This reverses an earlier note that it stays 2: `render_state.Textures` has 8 slots
  in the client. Details and addresses: library-matching.md §3.6.1.
* E&B's own additions found: `Set_Light_Environment(env, flag)` (0x926460; the shader renderer
  passes 0 to only record the environment) and a setter for `Render_Info`. Neutral names
  (`unknown_set_lights`, `Unknown_Set_Render_Info`) per D10.
* E&B's wwshade is older than Zero Hour's in places: no skin/sorting/visible-polygon code in the
  renderer node or `ShdSubMeshClass`, `Register_Mesh` only creates the node, `Cast_Ray` keeps
  Renegade's `IgnoreTranslucentMeshes`. Zero Hour features asked for only by that code
  (`CheckTranslucent`, `MultiListIterator::Last`, `MeshGeometryClass::get_deformed_vertices`)
  were not added.
* Byte-exact client functions: WW3D2 2,148 -> 2,173, wwshade 20 -> 56, WWAudio unchanged; sets
  of `(file, address)` compared against the session's starting `imports.json`
  (`.work/ws_base_imports.json`): none lost. `importer.py replay`: 0 files differ. `report` regenerated.
* Committed on `d9-texture` and merged into master. Three new traps in workflow.md §3.
* Decided by the user: commit and merge `d9-texture` into master; the neutral names stay (D10).
* Open: as before, Renegade's `Set_Render_Target(TextureClass *)` and `Get_Reduction`.
* Next: rebuild the client's older wwshade code from its disassembly. `ShdSubMeshClass` without
  `FirstVisiblePolygon`/`VisiblePolygonCount`/`Sorting` (and `Init_From_Legacy_Mesh_Model`,
  `ShdMeshClass::Init_From_Legacy_Mesh`/`Load_W3D` uses), `MeshContainerClass::Register_Mesh`
  (0xA081D0), the node constructor (0xA082D0: streams, then index buffer, polygons 0..count) and
  `Flush` (0xA08790), dropping `Get_Deformed_Vertices`. First find where `shdsubmesh.obj` sits
  in the client (gaps.py misplaces it). Then `TEX_CUBEMAP`, `const Add_Ref`, the
  `VertexMaterialClass` parsers. The client's `MeshClass::Cast_Ray` (0x940530) has no
  translucency test: a WW3D2 near-miss.
* Outside git: `.work/ws_spec*.py` (the patches as applied), `ws_verify.sh` (verify ww3d2,
  wwaudio, wwshade and compare with the baseline `.work/ws_base_imports.json`). The other
  `ws_*.py` helpers are superseded by `tools/re/client.py`, `tools/vc6/addpatch.py` and
  `tryvariants.py` (next entry).

### 2026-10-23: D9 step 1, the texture system

* E&B's texture system is Zero Hour's as of its 06/27/02 "texture class abstraction" (Kenny
  Mitchell's change logs in Zero Hour's files), without the 08/05/02 "redesign (revisited)".
  Client evidence: the vtables at 0xB119A0 (`TextureBaseClass`, the two trackers, `TextureClass`,
  `ZTextureClass`, 6 slots each, no cube or volume tables); the base constructor 0x94B020 (5
  arguments, `D3DTexture` at +0x34: no `IsReducible`); nothing calls `D3DXCreateCubeTexture`/
  `D3DXCreateVolumeTexture`; the load task has no vtable; Zero Hour's byte-exact Z textures,
  depth render targets, shader setters and draw-call statistics. Details: library-matching.md §3.6.1.
* Done as Zero Hour's files where the client is Zero Hour's (`texture`, `texproject`,
  `dx8texman`, `bitmaphandler`, `texturethumbnail` and four headers) and as Renegade's files with
  Zero Hour's 06/27/02 parts patched in where it is Renegade's (`DX8Wrapper`, `textureloader`,
  `ddsfile`). 122 patches (19 files) in importer.py's new `TEXTURE_API_PATCHES` block, each with its evidence.
* Byte-exact client functions: WW3D2 2,060 -> 2,148, wwshade 13 -> 20; none lost (two inline
  instances moved from `texture.obj` to other objects). `importer.py replay`: 0 files differ.
* Commits 2b6d26d, 09d4130 on branch `d9-texture` (master unchanged, nothing pushed).
  `trial.py --errors` writes every compile error. Four new traps in workflow.md §3.
* Verified: VC6 verify of ww3d2, wwaudio, wwshade (sets compared by address against the
  pre-D9 imports.json), `importer.py replay` 0 differences, `report` regenerated. Not run:
  the other libraries' verify (their headers didn't change), `symbols.py`/coverage regeneration.
* Decision: D9 reworded by the user (§2) after this step.
* Open: (1) merge `d9-texture` into master? Recommend yes once the user has looked.
  (2) Renegade's `Set_Render_Target(TextureClass *)` kept without evidence; recommend checking
  for an app-region caller before removing. (3) `Get_Reduction` has Renegade's body, not
  byte-exact; recommend trying Zero Hour's (needs `WW3D::Is_Large_Texture_Extra_Reduction_Enabled`).
* Next: wwshade. Run `python tools/vc6/vc6.py discover`, then
  `python tools/vc6/importer.py verify --lib wwshade` and work through its compile errors
  (`Apply_Default_State`, `Get_Ambient`, two vertex streams, `Get_Max_Lights`, self-shadowing),
  each checked against the client before adding. Then the texture near-misses.
* Outside git: `.work/d9_*.py` (patch builders: `d9_lines.py` Editor, `d9_addpatch.py`,
  `d9_rmpatch.py` undo, `d9_verify.sh`, `d9_cmp.py`/`d9_addr.py` compare), baseline
  `.work/d9_base_imports.json` (pre-D9 state). Three build VMs.

### 2026-10-23: importer replay; decisions D6-D11

* `importer.py replay` rebuilds every library in `.work/replay` from the EA copies plus the
  decisions in `docs/data/imports.json` (header origins, source copies, splices, then PATCHES,
  annotations, APPENDS, NEW_FILES, RECONSTRUCTED), and compares the result with the repository
  file by file. It now reproduces the git tree exactly: 7 libraries, 0 files differ.
* The first run found records that disagreed with the tree; the records were fixed, not the tree
  (no source file changed, so no compiled byte changed): `lightenvironment` kept a stale
  `headers_from: Z` after dfd1831 returned its header to Renegade's; seven header origins swapped
  by refine had never been written to the `headers` map; `predlod.h` (Z) and `streak.h` (G) were
  recorded under the wrong copy (they differ only in the banner line); `INI.H`'s spelling.
* The `headers` map is now the one authority for header origins; `trial.py` and refine's header
  swaps keep it and `headers_from` in step. Replay is part of the fix loop
  ([workflow.md](workflow.md) §2 step 5).
* The user answered the overnight report's questions: D6-D11 in §2 (start order auxdata ->
  wwudp -> task kernel -> packets; byte-exact everywhere; no hybrid client for now; move the
  texture system to Zero Hour's; unknowns keep neutral names; STL corpus grown on demand).
* Next session: D9, WW3D2's texture classes and `DX8Wrapper` from Zero Hour (§4 step 1). Start
  with `python tools/vc6/vc6.py discover` if the VMs restarted; `.work/bm2` holds the evidence.
  Keep `importer.py replay` at 0 differences before each commit.

### 2026-10-23 (overnight): layouts, vtables, symbol map, app survey

Unattended session, 01:20-04:40, plan agreed beforehand; report: [overnight-report.md](archive/overnight-report.md).

* Byte-exact client functions in the tree 3,121 -> 3,408 (WW3D2 1,862 -> 2,060, WWAudio 184 -> 264,
  WWLib 553 -> 557, wwshade 8 -> 13). Every fix with its evidence: [library-matching.md](library-matching.md)
  §3.6.1. One loss accepted and documented (`meshmatdesc.cpp`, 2 functions, an inlining flip).
* New tools: `tools/re/vtables.py` (client vtables aligned slot by slot; note VC6 orders overloaded
  virtuals in reverse declaration order), `symbols.py` (docs/data/symbols.json, a Ghidra script,
  [coverage.md](coverage.md): 6,100 symbols), `classify_gaps.py`, `app_inventory.py`
  ([app-inventory.md](app-inventory.md)), `tools/vc6/trial.py`, `trial_all.py`, `layout.py`,
  `sdk_patch.py`; three build VMs used in parallel, addressed by IP.
* `importer.py refine` fixed: whole-file and header swaps had been accepted on a net gain; now no
  previously matched function may be lost.
* E&B's own code surveyed; proposal for where to start: [app-plan.md](app-plan.md) (decisions D6-D8).
* Found: E&B's `DX8Wrapper` and texture classes follow Zero Hour's (vertex/pixel shader state, Z
  textures): Zero Hour's `dx8wrapper.obj` matches 12 client functions the tree lacks. Moving the
  texture system to Zero Hour's is the largest remaining WW3D2 step and unlocks wwshade.
* Found: `importer.py assemble` restarts from the base copies (it is the pipeline's first stage),
  so the tree cannot yet be rebuilt from the EA sources and the recorded decisions. The tree in
  git is the authoritative result until a replay step exists.

### 2026-10-23: gaps (step 4), assembly comments

* Gap locator (`tools/re/gaps.py`) and layout-difference finder (`tools/re/layoutdiff.py`,
  `tools/vc6/layout.py`). Three header fixes found from member offsets
  ([library-matching.md](library-matching.md) §3.6.1): WW3D2 in tree 1,354 -> 1,681.
* Decided (user): inline assembly stays wherever the client has it (an earlier "no assembly" rule
  was withdrawn), and every assembly block gets a comment with its C equivalent
  ([conventions.md](conventions.md), "Inline assembly"). 37 comments inserted into imported files
  by `tools/vc6/annotations.py` (re-applied on import; verified: no bytes changed), and the
  RC4Class blocks commented by hand.

### 2026-10-22: import (step 2) and RC4Class (step 3)

* Libraries imported into the repository by `tools/vc6/importer.py` ([imports.md](imports.md)):
  file by file from the best-matching EA copy, whole-file swaps and single-function splices from
  the other copies where they add byte-exact functions and lose none (checked tree-wide when a
  header changes). The repository now reproduces more client functions than any single EA copy:
  WW3D2 1,354, WWLib 553, WWMath 367, WWAudio 182, WWSaveLoad 80, WWDebug 67; wwshade only 6 of
  46 (needs Zero Hour's WW3D2 interfaces).
* `RC4Class` reconstructed from the client, all five functions byte-exact; the importer keeps
  reconstructed files (`RECONSTRUCTED`).
* Out of scope, proven: the VC6 SP4 C runtime, C++ library and COM support, D3DX 8.0; linker
  padding and compiler EH stubs. E&B's own code was compiled with `/GX`
  ([library-matching.md](library-matching.md) §3.7).

### 2026-10-22: byte matching

* `tools/vc6/vc6.py` compiles in the VM; `tools/re/objmatch.py`, `objdiff.py`, `matchreport.py`
  match compiled functions against the client.
* The client's libraries were compiled with `/MT /O2 /Ob2`, no `/GX`, no `/G6`: Renegade's
  release flags.
* **2,708 client functions proven byte-identical** to EA source (WW3D2 1,502, WWLib 553, WWMath
  369, WWAudio 175, WWSaveLoad 80, WWDebug 66, wwshade 46): [library-matching.md](library-matching.md) §3.5.
  First pass compared Renegade and Zero Hour only (2,650) and compiled Zero Hour against Renegade's
  `wwdebug` headers because Zero Hour's `wwdebug.h` includes its game engine's `debug.h`, which the
  wrapper didn't copy to the VM. The user pointed out the Generals and Zero Hour trees are both in
  the clone; rerun with all three copies, each against its own libraries (`bytematch_all.sh`).
* Correction: WW3D2 is mostly **Renegade's** core with some later features that Zero Hour also
  has, not Zero Hour's (the string census only saw the new features). WWMath and WWAudio are
  Renegade's; WWSaveLoad and wwshade Zero Hour's; WWLib is mixed per file.
* `RC4Class` is E&B's own variant with inline assembly (§3.6).

### 2026-10-22: VC6 build VM

* VM up (Windows 10, SSH with key `~/.ssh/enb_vc6`), base VC6 then SP5 installed and tested
  ([toolchain.md](toolchain.md) §1.1). Both compile, link and run a test program.
* Neither is the client's compiler: RTM stamps build 8168, SP5 stamps 8966, the client has 8799.
* **SP4 is the client's compiler**: reverted to the RTM checkpoint, installed SP4, and it stamps
  8799 like the client, with the same CRT build mix ([toolchain.md](toolchain.md) §1.2).

### 2026-10-22: decisions D1–D5; SDKs checked

* D1–D5 settled (§2).
* DirectX 8 and RAD SDKs cloned to `C:\EnBDevelopment\SDK` and checked against the client
  ([toolchain.md](toolchain.md)): the client used DirectX **8.0** (`Direct3DCreate8(120)`), as the
  SDK; Bink's 9 imports all match; Miles' header is right but its import library is older than the
  game's `Mss32.dll` (30 of 81 imports missing), so we generate the import library from the DLL.

### 2026-10-22: project started

* Repository created at `C:\EnBDevelopment\EnB`, laid out after the original tree
  ([source-tree.md](source-tree.md)).
* EA's Renegade and Generals/Zero Hour repositories cloned to `C:\EnBDevelopment\EA`.
* Facts about the binary recorded ([binary.md](binary.md)): VC6 SP4 (build 8799, toolchain.md), incremental link, built
  2004-03-16, PDB `G\app\main\client_release\main.pdb`.
* The original source tree recovered from `__FILE__` strings: 472 paths
  ([source-tree.md](source-tree.md), [data/source-paths.txt](data/source-paths.txt)).
* Coding conventions written from the client's own strings and EA's Westwood code
  ([conventions.md](conventions.md)).
* First library matching ([library-matching.md](library-matching.md)): WW3D2, WWLib, WWDebug and
  wwshade follow **Zero Hour**; WWAudio follows **Renegade**; wwphys, wwnet and wwui are not
  in the client. 300 client functions matched by strings (about 170 that are not duplicates).
  Zero Hour's WW3D2 contains E&B code (`..\data\client\mixfiles\`, `global.th6`).
* WWLib did drift between the titles (about one file in five has code changes); the client's
  `rc4.cpp` is Zero Hour's.
* Tools in `tools/re` ([tools/re/README.md](../tools/re/README.md)).

## 2. Decisions

| # | Date | Decision | Why |
|---|---|---|---|
| A1 | 2026-10-22 | The repository root stands for `G\`; directories as in the original, lower case | the original layout is known; mirroring it keeps include paths (`..\..\wwlib\ref_ptr.h`) meaningful |
| A2 | 2026-10-22 | Names come from the client first (strings, RTTI, asserts), then from Westwood convention | the client is the only source of E&B's own names |
| A3 | 2026-10-22 | EA clones live outside the repository, at `C:\EnBDevelopment\EA`; SDKs at `C:\EnBDevelopment\SDK` | they are references; what we import is copied in with its origin recorded |
| D1 | 2026-10-22 | The repository is GPL v3 (EA's code, with EA's additional terms) | user |
| D2 | 2026-10-22 | Install Visual C++ 6.0 as a tool for proving our work (byte-for-byte comparison) | user. Installed: VC6 SP4 in Hyper-V VMs (three, 2026-10-23; since 2026-10-24 Win10 plus the pool, D30), the client's exact compiler build ([toolchain.md](toolchain.md) §1) |
| D3 | 2026-10-22 | The code builds with both VC6 and modern MSVC | user |
| D4 | 2026-10-22 | Import EA code file by file, as each file is verified against the client. Superseded in part by D211 (2026-11-07): the EA-derived libraries are frozen as plain source, edited in place; importer.py's add / assemble are retired | user |
| D5 | 2026-10-22 | SDKs: DirectX 8 from github.com/edgeforce/directx8, Miles and Bink from github.com/edgeforce/radtools (the copies this project used; it does not distribute them, D150; [toolchain.md](toolchain.md) §2 lists their SHA-256 hashes) | user. Checked: DX8 is 8.0 as the client; Bink matches; Miles usable with two fixes ([toolchain.md](toolchain.md) §2) |
| D6 | 2026-10-23 | E&B's own code starts with `app\shared\auxdata`, then `app\wwudp`, then the task kernel (`app\kernel`: `KernelClass::Run_One_Cycle`, the loop running the current, background and pending-delete tasks; with `app\main` and `app\client\tasks`), then `app\packets` ([app-plan.md](app-plan.md) §3) | user |
| D7 | 2026-10-23 | E&B's own code is held to byte-exactness everywhere, like the libraries. Check in with the user periodically if this becomes too costly. Trigger: revisit with the user when docs/data/not-exact.md passes 400 entries (269 on 2026-10-27) (amended 2026-10-27, D110). Revisited 2026-11-10 at 742 entries (D224): byte-exact stays the goal, the work continues toward it | user |
| D8 | 2026-10-23 | No hybrid client (reconstructed functions patched into the retail one) for now: its results would need the user to validate them. Open to it again if it can be shown to verify results better than byte matching, without the user | user |
| D9 | 2026-10-23 | E&B follows Zero Hour's KM/KJM (shader system) line through 08/01/02, without the 08/05/02+ texture redesign and without the Generals team's MW/GTH changes. So `TextureFilterClass` (08/05/02 KM) is dropped: `TextureClass` has Renegade's five filter members (texturefilter.cpp/.h `NOT_LINKED`) | user; overnight finding: Zero Hour's `dx8wrapper.obj` matches 12 client functions the tree lacks, and it unlocks wwshade. Reworded by the user 2026-10-23 after step 1 showed the client has the 06/27/02 abstraction but not the 08/05/02 redesign (library-matching.md §3.6.1), and again 2026-10-24 after the dated-comment sweep (`.work/night/item6i/report.md`: bytes place every dated ZH edit; MW 0/3, GTH 10/12 absent); filter members folded in by the user 2026-10-24 (all four constructors exact, 0b8f6ce) |
| D10 | 2026-10-23 | merged into D56 (2026-10-27) | user |
| D11 | 2026-10-23 | Compiler-generated code (STL template instances): extend the corpus as each app file needs it, not ahead of the app work | user |
| D12 | 2026-10-23 | Compile each library with the flags E&B used, wherever byte evidence shows them (wwshade: `/GX /Ob1`; importer `LIB_FLAGS`, `bytematch_all.sh` `LIBFLAGS`) | user: "match how E&B built things whenever you have evidence to support it" |
| D13 | 2026-10-23 | EA files the client does not link are dropped from the tree (importer `NOT_LINKED`, with the evidence): first `shdlegacyw3d.cpp`/`.h`; then WWAudio's `AudioSaveLoad.cpp`/`.h` (2026-10-23) | user |
| D14 | 2026-10-23 | `ENABLE_WWPROFILE` in WWDebug too, although its bytes are neutral (verify: 67 before and after, none lost): consistent with a project-wide define. Soft: drop it if it ever costs a match. Also (D26, merged 2026-10-27): `USE_WWSHADE`: WW3D2 built with it (under D12, evidence: the `SHD_*` wrapper calls); wwshade too, as a soft consistency setting like the above (neutral in the bytes); done e278d81, d2955f0. Also (D74, merged 2026-10-27): `ENABLE_WWPROFILE` goes into the app library's defines, kept if a verify changes no pair (evidence since: WWAudio +32, WWMath +1, WW3D2 +20 pairs) | user |
| D15 | 2026-10-23 | `G_CODE_BASE` in WWAudio stays an importer patch removing its two `#ifdef`s, not a `/D` in `LIB_FLAGS` (same bytes). Superseded by D211 (2026-11-07): PATCHES are retired; the change is a direct edit of WWAudio.cpp recorded in its end-of-file `// EnB:` block (still no `/D`) | user: only `WWAudio.cpp` uses it, so the bytes can't show a project-wide define |
| D16 | 2026-10-23 | merged into D56 (2026-10-27) | user |
| D17 | 2026-10-23 | merged into D56 (2026-10-27) | user |
| D19 | 2026-10-23 | E&B's screen-distortion module in WW3D2 (0x995D20-0x998200, between dx8texman.cpp and boxrobj.cpp; first described as a cube-map list) is rebuilt as `ww3d2/unknown_distortion.cpp`/`.h` (a reconstructed file), neutral names (D10) until E&B's own turn up; the function `WW3D::Set_Render_Device` calls is `Unknown_Reset_Distortion_List` | user (name chosen after the module turned out not to be about cube maps) |
| D18 | 2026-10-23 | Don't include `matrix4.h` first in `ww3d2/meshmatdesc.cpp` (it would win back `Make_UV_Array_Unique` 0x947310, but no EA copy has that order). Keep it on record until a better fix is found; revisit if it becomes WW3D2's last outstanding item | user; kept 2026-10-24 after item 4 showed the cause is symbol-count noise, not an inlining flip; confirmed 2026-10-25 (evening, builder C): the difference is only which of `pass` and `stage` is loaded first, operand-order tie-breaking, not inlining; closed 2026-10-27 (D110): the noise is understood (operand-order tie-breaking, 2026-10-25); kept as is, no revisit |
| D20 | 2026-10-24 | Losing a COMDAT-duplicate `(file, address)` pair, where the helper stays matched in another file, is not a loss. Name each such pair in the commit message | user |
| D21 | 2026-10-24 | `dx8webbrowser.cpp`'s type library: `BrowserEngine.tlh`/`.tli` generated by VC6 from E&B's own `BrowserEngine.dll` are committed as reconstructed files, `#include` instead of `#import` (original kept as a comment); no binaries in the repository (option A) | user; done b8d3dd7 |
| D22 | 2026-10-24 | Import Zero Hour's shd6/shd7/shd8 bump shaders into wwshade, with the shader headers rebuilt from the client's data (0xBCB8FC-0xBCEBB7) as reconstructed files, in `shdpp.exe`'s format: `DWORD` arrays holding the shader text, NUL, zero padding, 0 terminator (PS; `DWORD` approved by the user 2026-10-24, since `ShdHW*Shader::Create(DWORD*)` takes them and `char[]` would pick `Create(char *file_name)`) | user; done 2026-10-24 (4c0fbf6, 523467f: headers as shdpp's DWORD arrays, since `Create(DWORD*)` takes them) |
| D23 | 2026-10-24 | E&B's own files enter the importer as a non-EA library `app` (all reconstructed, `/GX`, `NDEBUG` on since D61 (first written as off), verify limited to the app region) | user; done 86757d4 (importer `APP_LIBS`; sources compiled as `e:\build\beta\G\...` for the client's `__FILE__`) |
| D24 | 2026-10-24 | App classes the client doesn't name get Westwood `XxxClass` names (`BitSetClass`) | user; conventions.md §1 |
| D25 | 2026-10-24 | App asserts sit on their real `__LINE__` through the file layout (blank lines, comments) in tree files; `#line` only in drafts | user |
| D26 | 2026-10-24 | merged into D14 (2026-10-27) | user; done e278d81, d2955f0 |
| D27 | 2026-10-24 | Verified function starts (decoded call targets) are the default for every tool; since run 2026-11-17c (D267) also the start after a `jmp rel32` plus padding and the CRT-registered starts (.CRT$XCU entries, atexit targets), with a jump-table guard (clientimage USE_JMP_PAD_STARTS / USE_CRT_REGISTERED_STARTS), less the incremental-thunk table slots; since run 2026-11-18b also, in the app region, a direct `call rel32` target of the verified sweep not reached through the thunk table (USE_APP_DIRECT_CALL_STARTS; coordinator, D246) | user; done 5d7079f |
| D28 | 2026-10-24 | Keep ww3d.h's unused Renegade `MinStaticSortLevel`/`MaxStaticSortLevel` declarations (noise compensation for meshmatdesc after 694a02b, not evidence); revisit when the noise is understood | user; kept 2026-10-25 (evening): the noise is operand-order tie-breaking (builder C), D18 likewise; closed 2026-10-27 (D110): the noise is understood (operand-order tie-breaking, 2026-10-25); kept as is, no revisit |
| D29 | 2026-10-24 | Keep 8f5cbfe's protected `D3DTexture` (needed by 5534f64, which writes it as 0x94B660 does); patch reasons reworded. Its comment (D35, merged 2026-10-27) cites 0x94B660 (5534f64), not `Apply` 0x94BC80 | user; done a1cbc31 |
| D30 | 2026-10-24 | Build VMs come from a pool of differencing clones of a base VHDX (`vc6_config`), no warm sync cache (each leasee syncs its tree), cap set by host memory (`pool.py create --max`, default 7; one VM per 2 GB free above a 3 GB floor); the old fixed clones are retired (amended 2026-10-27, D110) | user; done b156da0, 4b1f45b; clones retired 2026-10-24 ([toolchain.md](toolchain.md) §1.3) |
| D31 | 2026-10-24 | Sessions release their leased VMs in the handoff skill; `pool.py lease`/`create` reclaim orphaned leases first | user; done 92ca150 |
| D32 | 2026-10-24 | ~~Builders stay serial (one at a time); parallel worktrees not needed yet~~ Superseded by D62 (2026-10-25) (retired 2026-10-27) | user |
| D33 | 2026-10-24 | merged into D56 (2026-10-27) | user |
| D34 | 2026-10-24 | Keep evidence-backed changes that gain nothing countable when the client's form is shown: first `DazzlePrototypeClass`'s Renegade virtual destructor (0x96EF00 has the client's form but is too short to count; vtable 0xB12598 has 4 slots) | user |
| D35 | 2026-10-24 | merged into D29 (2026-10-27) | user |
| D36 | 2026-10-24 | VIDTEST.EXE is rebuilt as a working program, not byte-exact: proof that the tree links into a small app that loads E&B's original art and renders a 3D scene (the 2002 library variant and incremental link aren't needed for that). E&BConfig.exe isn't rebuilt (reworded 2026-10-25 with D63: the original only launches our vidtest) | user |
| D37 | 2026-10-24 | App class names from the auxdata work: `DeltaClass`, `DeltaCompoundClass`, `DeltaTemplateClass`, `NameClass`, `LookupClass`, `LinearBufferClass`, `MoneyClass`, `DurationClass`; `PermString` keeps the client's own name (its debug message at 0x4ADFF0), without the suffix; the header of the assert functions is `app/shared/unknown_debug.h` (`Unknown_Assert_Failed`, `Unknown_Fail_If_Report`, D10). The assert header and functions superseded by D198 (2026-11-06): `app/shared/g_assert.h`, `G_Assert_Report`, `Fail_If_Report` | user (accepted builders' proposals) |
| D38 | 2026-10-24 | Names chosen from behaviour stand: `Is_Parent_Of`, `Is_Parent_Or_Same`, `Match_Parts` (name.cpp), `Unknown_Set_Size` (linearbu.cpp), `StringValueClass`, `Add_String` (delta_string.cpp, delta.h), `PermStringInitClass` (permstr.h), `Unknown_Debug_Printf` 0x509DC0 (dbgmgr.cpp) | user |
| D39 | 2026-10-24 | The time and money field instances `DeltaTemplateClass<DurationClass>` / `<MoneyClass>` are explicit specialisations (`template<>` constructor, Read, Write) in delta_time.cpp / delta_money.cpp, declared `extern template` where the roots use them (aux_roots.h for money). Reworded 2026-10-25 to the form the tree has: the first wording (`template class ...` instantiations next to the header's `extern template`) doesn't compile in VC6 (C2949, C2909) | user |
| D40 | 2026-10-24 | `DeltaCompoundClass::Add` 0x4A5670 (D11): check the client's other `vector<T*>::insert` copies for the out-of-line `size()` 0x4A58C0 before changing the STL corpus | user |
| D41 | 2026-10-24 | Header `__FILE__` strings in app code: leave them for now (ours include `..\duration.h`; the string differs, bytes and lines match through the relocation); run app compiles in `e:\build\beta\G\app\<dir>` with `/I ..` and the client's include spellings when strings are compared (whole-image check) or the project directory's name is known. **Rescinded by D283 (2026-11-22)** | user |
| D42 | 2026-10-24 | Milestones M1 (capture harness on the rebuilt auxdata and wwudp classes) and M2 (working VIDTEST on the tree's libraries) drive the work met 2026-10-25 (D63); the NOT EXACT rule continues as D64 ([milestones.md](milestones.md)). Functional code on their path that isn't byte-exact yet is allowed, marked `// NOT EXACT:` (P1) (amended 2026-10-27, D110) | user |
| D43 | 2026-10-24 | The 11 AuxData root constructors (first written as 13) are generated from the extracted schemas in the client's code form, then verified like any app file (P2) | user |
| D44 | 2026-10-24 | Missing functions at link time are stubbed in `stubs/` only, never in library files; each stub logs its first call (P3) | user |
| D45 | 2026-10-24 | New programs: `tests/capharness/`, `tools/harness/` (Python side), `programs/vidtest/` for VIDTEST's own code (WinMain, tests, `results.ini`: no source path survives in VIDTEST.EXE). VIDTEST's E&B scene classes follow the client's layout (`app/shared/stars.cpp`, `spline.cpp`, ...): they share the client's strings, including `\\.\mailslot\G\...` (P4). `tests/capharness/` superseded by D155 (2026-10-30): each test program has its own folder under `tests/`, capharness.cpp retired | user |
| D46 | 2026-10-24 | VIDTEST's E&B classes (Land, stars, decorations, splines) are rebuilt from the client's 2004 versions where the client has them, byte-exact there; VIDTEST's 2002 code only where the client lacks it (P5) | user |
| D47 | 2026-10-24 | M1's transport gate uses the EA captures; the Net-7 TCP recordings are tested at message level unless their transport is in `app\wwudp` (P6) | user |
| D48 | 2026-10-24 | Build on pool VMs; run vidtest on the host (the VMs have no 3D hardware). Running the tree's own programs unattended is allowed, as E&B's own code is (P7) | user |
| D49 | 2026-10-24 | L2: the 12 EA files never imported (wwlib TARGA.CPP, int.cpp, blwstraw.cpp, blowfish.cpp, stimer.cpp, slnode.cpp, win.cpp; wwsaveload definitionfactory.cpp; wwaudio soundstreamhandle.cpp, Utils.cpp; wwshade shddeffactory.cpp, shdforcelinks.cpp) are imported as they are, each checked with a verify ([milestones.md](milestones.md) §3.1) | user |
| D50 | 2026-10-24 | L2's link line adds vfw32, comsupp and ddraw | user |
| D51 | 2026-10-24 | Miles: `mss32.lib` is generated from the game's own `Mss32.dll` exports by `tools/vc6/mkmss32.py`: a generated `.def` linked into a dummy DLL, keeping LINK's import library (VC6's `lib /def` drops the stdcall names' leading underscore; reworded 2026-10-24, user), not stubbed and not the SDK's older lib | user |
| D52 | 2026-10-24 | M1's AUX_DATA totals for the Alex sessions come from `tools/harness/convert.py`'s datagram files (4,289 / 366), the 4 messages the reference decoder lost reported as "not in the reference decoder" | user |
| D53 | 2026-10-24 | VIDTEST O7: our vidtest fixes the signed `FreeTextureRam` comparison (GPUs reporting 2 GB or more), rather than copying the original's `TextureReduction=2` | user |
| D54 | 2026-10-24 | A function whose compiled bytes occur at several places in client.exe, all identical copies (objmatch `multiple`, e.g. template leaf Reads), counts as "exact, ambiguous address" in a separate column beside each library's pair count; the `(file, address)` pair counts and the before/after pair rule are unchanged | user |
| D55 | 2026-10-24 | `ww3d2/pot.cpp` is NOT_LINKED; wwmath's identical `pot.cpp` supplies `Find_POT` / `Find_POT_Log2` (both copies matched the same two client functions, and a program linking both fails on the duplicate). Its 2 ww3d2 pairs are dropped as D20 duplicates | user |
| D56 | 2026-10-24 | Name certainty: every name chosen without the client's own evidence carries a tag comment where it is declared, `// NAME n: evidence`, scored 5 = the client names it (RTTI, assert, `__FILE__`, `Class::Method` string), 4 = EA's Westwood source names it, or a Net-7 name or the reference game model's, confirmed by matching structure, 3 = built by convention from a client-named file or sibling (D24 class-from-file, a `.h` paired with a known `.cpp`), 2 = describes what the code does, 1 = neutral placeholder (`Unknown_xx`, D10). 4-5 are settled; 3 and below are listed for review by `tools/re/names.py` in the generated `docs/data/names-review.md` (untagged `Unknown*` names count as 1). When better evidence appears the tag is raised and the name leaves the list ([conventions.md](conventions.md) §1). Merged 2026-10-27, with D65 (neutral names are NAME 1): D10 (E&B's unknown additions keep neutral names, `m_UnknownXX`, evidence in a comment, until the code that uses them is rebuilt); D16 (members whose use is now rebuilt, `m_Unknown148`, `m_Unknown164/168/16C`, `m_Unknown19A5/19A6`, keep their names with the comments in the headers until the app code shows E&B's names); D17 (the two wwshade `"UnNamed"` constructors stay near-misses; revisit only on new evidence); D33 (kept: `MEM_CLIENTOBJECT`..`MEM_PARTICLES` from the client's name table 0xBCB228, `FastAllocatorGeneral::m_UnknownE00`..`m_UnknownE20`, `Unknown_Reset_Statistics`); D57 (`encode.h` NAME 2 and `strconv_lib.h` NAME 3 stay; `KVPairClass`'s virtuals keep descriptive names `Clone`, `Get_Type_Name`, `Get_Value_String`, NAME 2; the file for the compound/root functions 0x4A3990-0x4A4780 and 0x4B0860 waits for M1.3, using Net-7's `AuxClasses` and the reference game model's names as structure-matched hints); D58 (provisional file names stay: `app/shared/auxdata/unknown_root.*`, the compound/root object with no `__FILE__`; `app/client/aux_roots.*`, the generated roots, the client's code being in co.cpp and an unattributed object at 0x751BE0, the generator writing into co.cpp once that is rebuilt; `app/shared/heightfield.*`, `app/shared/land.*`); D86 (step 8's `unknown_memregistry.cpp`, `unknown_listener.cpp`, `unknown_rate.cpp` and `RSAKeyClass`'s `Unknown200..Unknown800` members, NAME 2, stay until a string or `__FILE__` gives the real one, P2) | user |
| D57 | 2026-10-24 | merged into D56 (2026-10-27) | user |
| D58 | 2026-10-24 | merged into D56 (2026-10-27) | user |
| D59 | 2026-10-24 | AuxData class names: nested compounds `Delta<Net-7 name without Aux>Class` (NAME 4, matched child by child against Net-7's `AuxClasses` and the reference game model, `tools/re/auxroots_names.json`), roots `Delta<client string>Class` (NAME 3); `DeltaInterpolatorClass` keeps its name (Net-7's AuxPercent / C# Ramp; the client interpolates) | user |
| D60 | 2026-10-24 | M1 gate (b) is met with one documented exception: capture_1 #24128 (a Hulk, header byte 0x55 under a parent marking that child cleared) decodes but can't be re-encoded by the client's encoder; the harness doesn't keep header bytes as read | user |
| D61 | 2026-10-24 | The app library compiles with NDEBUG (in APP_LIBS' defines; G_ASSERT / FAIL_IF don't depend on it), confirmed by a verify that changes no pair; files stop defining it themselves | user |
| D62 | 2026-10-25 | Builders may run in parallel on disjoint items (replaces D32), under the shared-tree rule: never compile the other builder's changes into a verify (check `git diff` of shared files: importer.py, app headers, stubs, docs/data), commit only your own hunks, keep the uncommitted window short, never wait for a clean tree (that deadlocked both builders for an hour on 2026-10-24). Each builder uses a private scratch folder (TEMP/TMP under .work/<agent>/tmp; automatic once the importer does it) or its own worktree. The importer lock serialises `verify` ([builders.md](builders.md)) (amended 2026-10-27, D110) | user (approved for the 2026-10-24 unsupervised run; recorded 2026-10-25) |
| D63 | 2026-10-25 | M2 gate (c)'s repeatable check is `tools/harness/vidtest_e2e.py` (E&BConfig's command line, results.ini). A supervised run of the original E&BConfig with the user, registry backed up first, is a one-time acceptance check, not a gate. D36 reworded: E&BConfig.exe isn't rebuilt. **Passed 2026-10-25** (log entry of that evening): every displayed value as our results.ini, registry unchanged | user |
| D64 | 2026-10-25 | `// NOT EXACT:` is a general interim marker for app code written functionally from pseudocode, not only on the M1/M2 path (D42); D7 stays the target. `tools/re/names.py` lists every marked function in the generated `docs/data/not-exact.md` | user |
| D65 | 2026-10-25 | D10/D16's neutral names are NAME 1 on D56's scale, replaced whenever better evidence appears (conventions.md §1 reworded) | user |
| D66 | 2026-10-25 | Pair losses. Not losses, named in the commit message: (i) a COMDAT duplicate kept matched in another file (D20); (ii) the same source compiled into two files (D55); (iii) a false match exposed by a type fix (first: 0x8C1520, `KVPairTemplateClass<__int64>`'s string setter, matched by the money instance only while `MoneyClass` was a bare `__int64`). A change that gains and loses nothing but models the client's own classes (07af3e1: Ship's BuffArray and Buff elements with the client's vtables and globals) is allowed, stated in the commit (2026-10-25, evening). (iv) a file rename whose pairs reappear under the new name, named in the commit (D95(c)); (v) a net-positive change where every lost pair's address is re-credited under another file in the same verify (pairs_cmp's address-level 'lost outright' list empty), named in the commit; an address lost outright still waits for the user (amended by D246, 2026-11-12: or lands under the coordinator's valve, D246 (b)); (vi) a pair that becomes ambiguous because the client's own form adds a byte-identical instance (D119). (vii) a caller tie-break pair (D166) lost with its caller's pair; (viii) an instance held for another object (D231). Anything else is a loss and waits for the user before the commit. D54's ambiguous column stays as is: the 17 identical template leaf Reads are not pairs (amended 2026-10-27, D110; 2026-10-28, D119; 2026-11-11, D231) | user |
| D67 | 2026-10-25 | Test programs live under `tests/` (D45 extended: kerneltest and movietest in tests/capharness). The wlib stand-ins (app/common/dictionary.h, critsec.h, app/wwudp/wtime.h, parts of cordcon.h) stay until D73's import replaces them with the imported files at the client's paths (`libs\wwonline\wlib`), then are deleted Done: the wlib stand-ins are deleted (D73's import is done), so the "stay until" clause is complete (2026-10-27) | user |
| D68 | 2026-10-25 | [kernel-map.md](kernel-map.md)'s 10-step reconstruction order is adopted (extends D6); steps 1-5 and 7 done or partly done on 2026-10-24 | user (backfilled) |
| D69 | 2026-10-25 | Safety rules for every run of our programs and every session (amends D48): never a modal dialog (`-nomsgbox` or its equivalent in every program); full screen allowed; no screen grabs, images only from the program's own back buffer; never the game's install folder as working directory; no registry changes (the original E&BConfig only in a supervised run with a registry backup); never push (amended by D148 / D157: push only a run branch, never master); never `importer.py assemble` on a tree with work (retired with assemble by D211, 2026-11-07); `git add` by name, `.claude/settings.json` stays out | user (each given on 2026-10-24; numbered 2026-10-25) |
| D70 | 2026-10-25 | Inline assembly stays wherever the client has it, with a C-equivalent comment | user (2026-10-23; backfilled) |
| D71 | 2026-10-25 | A commit's `Co-Authored-By` line names the model that wrote the commit (the line that session's harness gives); the docs carry no literal model name | user |
| D72 | 2026-10-25 | Subagent models: the coordinator runs Opus (D96; Fable until 2026-10-27); builders (verify loops, byte matching, RE, programs) run Opus by default; Fable for a subagent only when the expected total cost is lower: a small-input reasoning puzzle (inline budget, codegen form) after two failed Opus attempts, or a one-shot analysis whose wrong answer would cost a builder run; Sonnet for read-only audits, cross-referencing, doc moves, log digging and generator reruns (anything a tool checks afterwards; Explore agents too); Haiku for grep-level searches and log triage, never tree code. Plan logs record model and tokens per builder ([builders.md](builders.md) §4) (amended 2026-10-27, D110) | user |
| D73 | 2026-10-25 | Import WWOnline's wlib and wnet (Zero Hour's matchbot), Renegade's `Code\Tools\RenegadeGR` tcpmgr/tcpcon and Renegade's BinkMovie, under D4 (file by file, each verified). `CordArrayClass`'s remove is rebuilt on the imported wlib and its stand-in deleted (D67). Unblocks kernel-map steps 8-9 | user |
| D74 | 2026-10-25 | merged into D14 (2026-10-27) | user |
| D75 | 2026-10-25 | merged into D81 (2026-10-27) | user |
| D76 | 2026-10-25 | `CordMgr::Connect` keeps the client's signature; the harness reads the session id another way, unless the client's bytes return it | user |
| D77 | 2026-10-25 | funcmatch's string evidence requires the client function's `__FILE__` to match the EA function's file; symbols.json regenerated (0x829C80 is tcpconn.cpp's constructor by accepted socket, not `PacketManagerClass::Clear_Socket_Error`) | user |
| D78 | 2026-10-25 | The d3d8 draw dump (`tools/harness/run_reference.py`, `drawdump.py`) is M2's standard regression check, beside the frame comparison | user |
| D79 | 2026-10-25 | Net-7 difference 4 (fields named in two sets) is a one-line note in the earlier research's notes, outside this project. That research's own audit is outside this project's scope; for transport and auxdata this project's docs are now the more complete. The user revisits this before housekeeping closes | user. Settled 2026-10-25: the audit was done; retired 2026-10-27; the earlier research retired from this project (D153) |
| D80 | 2026-10-25 | `objmatch.py` breaks `multiple` ties by each data relocation's target (the string or known symbol it points at) against the object's own literals, so byte-identical functions that differ only in their strings count (the assert reporters, the twin constructors 0x4A7080/0x4A8150, `Set_Render_Device`, the one-int packet constructors and Prints: builders B and D). Adopted after a snapshot comparison of every library's pair set with no losses, the counts before and after recorded in library-matching.md §3.6.1. The objmatch order (merged 2026-10-27 from D88, D94(b), D95(b), D100): D80 rounds to a fixed point; then the self-name round (D88: the one candidate address that symbols.json names with the function's own mangled symbol from a non-exact proof, a vtable slot, is credited when D80 finds no contradiction there; measured by builder W3 at the objmatch level: +337 pairs, 0 lost, ww3d2 188, wwmath 60, wwaudio 45, wwshade 31, wwlib 10, wwdebug 2, wwsaveload 1; prototype `.work/w3/objmatch_sn.py`; adopted after a full verify snapshot of a quiet tree, with pairs_cmp proving the gain, not while builders are verifying; carried out 2026-10-27 04:50, 0d70c67 the pre-D88 snapshot, efc3cbb the rule: +368 pairs, 0 lost, ww3d2 188, wwmath 60, wwaudio 45, app 31, wwshade 31, wwlib 10, wwdebug 2, wwsaveload 1; `tiebreak`/`selfname` do not reach imports.json, left as is until something needs it); then D80 again; then the range round (D100: a tie goes to the object whose client range contains the address, P-P6-1, carried out on a quiet tree with a full verify of every library and pairs_cmp gains-only, like D88, then 45 from `.work/p6/park45` and 117 from `.work/p5/park117`; refinement d8b8153: an address another function is exact at is held out, and the range is the object's own non-COMDAT or NODUPLICATES exact functions); compiler-generated `_$E<n>` names are skipped (D94(b), P-H7-2, carried out the same way). D95(b) (the D80 tie-break not crediting an implicit destructor to an identical twin when the function's own address is free, P-P5-2) is not implemented: superseded by D100 and its refinement, close pending as P-M1-1 (closed by D114(a), 2026-10-27). Amended by D212 (2026-11-08): the range round also spans an object's located static initialisers | user |
| D81 | 2026-10-25 | D75 corrected: 0xBDA908 is the client's pooled `""` string, not a log object; dbgmgr.cpp calls the reporter 0x4BC130 as `("", "", file, ...)`. The `UnknownLogClass`/`UnknownLog` stand-ins in app/wwudp (cordmgr.cpp, bandwidthaccounting.cpp, udpreplay) become plain calls with `""` (follow-up after builder A leaves app/wwudp) (D75, merged here 2026-10-27: the assert functions' reporter 0x4BC130 (the logger) is a reconstructed stand-in with D10 names and D56 tags; its premise, a log object at 0xBDA908, is what this row corrects) | user |
| D82 | 2026-10-25 | `app/shared/unknown_debug.cpp` (the assert reporters 0x4E9410/0x4E9450) and `unknown_new.cpp` (E&B's operator new/new[]/delete over FastAllocatorGeneral) stay two files although one object in the client, so kerneltest and movietest can define their own reporters without LNK2005. `unknown_debug.cpp` renamed by D198 (2026-11-06): `app/shared/g_assert.cpp`; `unknown_new.cpp` stays | user |
| D83 | 2026-10-25 | Builder A's proposals accepted: BinkMovie lives at the top-level `binkmovie/` beside ww3d2 (the client has no path for it); wlib's wstypes.h takes sint8/sint32/uint32 from WWLib's bittype.h so one definition holds program-wide (same bytes, needed for linking); E&B's own tcpcon.cpp (0x8BBA70-0x8BCA50) and tcpqueue.cpp are rebuilt in wnet next, before connect.cpp's factories (RenegadeGR's tcpcon.cpp matches nothing: E&B's TCPCon is an OutputDevice with a lock writing through queues); build.py and `LINK_LIBS` learn the new libraries when a program first needs wlib | user |
| D84 | 2026-10-26 | wnet's `~TCPMgr()` is declared `throw()`: wnet must build with /GX (TCPMgr::wait, TCPCon and TCPQueue have exception frames) but E&B's destructor has none, and `throw()` is the only form found that makes VC6 omit it. Compiler evidence, not a known source line (P-B1); kept because it gains and loses nothing. Per-file compile flags (P-B2) not added until a library really mixes /GX and none. The P-B2 clause superseded by D186 (2026-11-02): per-file flags adopted (`FILE_FLAGS`, first wwlib rawfile.cpp) | user |
| D85 | 2026-10-26 | Open-BFME-1 (a byte-exact BFME rebuild under MSVC 7.1) is not a source and not a root: its ww3d2 is the DX9 port with BFME's layouts and reverse-engineered names, so nothing of it is copied (the assessment is summarised in the 2026-10-26 21:25 log entry). Its method is taken: the attempt log (`attempts.py`, read before any retry), the near-miss classifier (`explain.py`) with §3.1's triage order, the one-shot switch sweep (`flagsweep.py`, never looped) and the two-attempt stop rule for register-only and order-only residues (a third attempt is a Fable job under D72) | user |
| D86 | 2026-10-26 | merged into D56 (2026-10-27) | user |
| D87 | 2026-10-26 | SGI STL 3.3's `stl_hashtable.h` / `stl_hash_map.h` (the permissive SGI/HP notice, compatible with D1) are imported, adapted for VC6, as the client's hash_map: the string hash `__stl_hash_string` 0x42DB00 (h*5+c, 65 callers), `__stl_prime_list` once per translation unit (336 copies, the first 0xAE701C), the buckets a VC6 `std::vector` at +4. First users: dbgconn's counters 0x825390 / 0x8255B0 (keyed by std::string, bucket function 0x825B30) and kv_list's index 0x4B62B0 (replacing its std::map stand-in). Builder S3's P-S3-1. Carried out 2026-10-26/27 (H3, H4): the source lives with the other SDKs at `C:\EnBDevelopment\SDK\stl-3.3` (user), the VC6 headers in `libs/sgistl/` (generated by `tools/vc6/sgistl_adapt.py`, outside the importer's libraries); the client's out-of-line hashtable constructors take three arguments (no allocator), so the adapter drops it | user |
| D88 | 2026-10-26 | merged into D80 (2026-10-27) | user |
| D89 | 2026-10-26 | Fable near-miss limits, so Fable loops no more than Opus: (1) entry only after two recorded Opus rounds with a stashed best form and an explain.py class of inline-budget, frame or shape; register-only and order-only residues never enter (VC6 collapses them to a few canonical outputs: Make_Screen_Shot's 110 forms), they stay parked until a lever proven elsewhere names a cause; (2) one Fable round per function, ever, ending exact or with a written hypothesis in attempts.csv; a second needs a new §3.1 lever filed since, cited in the row; (3) at most 8 forms in that round, each from a stated hypothesis, batched through tryv2.py; (4) at most 4 functions per Fable session; at most 6 active queue entries by unlock value (a group taken as one round, as D97's, is one entry); further requests wait in §4 item 7's parked list; (5) one Fable builder at a time, under about 15% of a run's tokens; (6) `attempts.py show` prints LIMIT REACHED for such functions and `attempts.py check` refuses a retry of one unless `--lever` cites the new §3.1 row (amended 2026-10-27, D110). (4)'s cap of six queue entries lifted by D136 (2026-10-29): the queue is not pruned to fit; Fable rounds are scheduled more often instead | user |
| D90 | 2026-10-27 | Kernel-map step 9 continues in the order of `kernel-map-step9.md`: 9a kcom auth (an import library from authlogin.dll's .def; AuthLoginResponseClass), 9b the login data objects (the 0x90-byte character slot and TicketClass, avatar_desc.cpp's 0x10C-byte objects, shipcust_desc.cpp's 0x160-byte objects, the galaxy entry), 9c client.cpp's client base class, 9d SClient's skeleton (constructor, Init, Shutdown, Process_Packets: what cpacket.cpp's handlers need, tested with udpreplay); the UI front end (the login and character-select screens, intrface.cpp's 25 screens) is deferred | user |
| D91 | 2026-10-27 | udpreplay's `same()` skips a message's 2-byte size field only when the recorded message's size field disagrees with its length (alex7 session 625d message #89, a cut dump message with size 0x1E0A; the rebuilt Build writes the true size), so 59 Server_Ready (5 of 5 exact) can be committed (P-P4-1). Declined the same day: moving `Clamp_Int` into duration.h, +3/-2 at aux_roots through a D80 tie-break swap (P-P4-3): a swap is not a D66 non-loss. Accepted for after Load_Assets: one D89 Fable round on land's lighting-record struct form, the constructor with the lightmap threads 0x46DA70 / 0x46DDD0 together (P-L4-2). D88's `tiebreak`/`selfname` markers stay out of imports.json until something needs them | user |
| D92 | 2026-10-27 | One D89 Fable round for ClientClass's constructor 0x726100 (inline budget) and Find_Object 0x727070 / Remove_Object 0x727600 (shape; the untried `goto` to the found return), after the land lighting round F5 (P-T6-1). The clienttest program (P-T6-2) is deferred to step 9d and subsumed by P-T7-1 | user |
| D93 | 2026-10-27 | A model evaluation on two fixed reconstruction tasks (A: three small packet classes; B: option.cpp's SGI hash_map file), the same brief for Opus 5.5, Sonnet 5.5 (twice) and Haiku 5.5, each in its own worktree and branch at one base commit, scored by the coordinator's re-verify (exact functions, pairs gained with nothing lost, tokens and relative dollars per pair, process compliance, report honesty, levers found); the best branch merges afterwards; D72 revised from the scores. Fable is not a candidate; the Opus-coordinator trial is a later session. Design and the brief: [eval-d93.md](eval-d93.md). The next coordinator session runs it first, after the weekly reset of 12:59 (coordinator's P-C1) The coordinator was Opus 5.5, not Fable (user, 2026-10-27 14:50); results: the 2026-10-27 evening entry. | user |
| D94 | 2026-10-27 | (a) T5's drop of (tsk_login, 0x85CB00), the avatar's implicit assignment, when account_id became `__int64` is a D66(iii) non-loss (d23195d); the address returns with the packet file that carries the client's copy. (b) merged into D80 (2026-10-27). (c) The clienttest program (P-T7-1) is built once the first cpacket.cpp handlers exist, about one builder session | user |
| D95 | 2026-10-27 | (a) udpreplay sends the recorded bytes for a rebuilt class whose client Build writes a size field larger than its payload, as an explicit opcode list (97 AVATAR_DESCRIPTION, 183), so 97 can be committed from `.work/p5/park97` (P-P5-1). (b) merged into D80 (2026-10-27): not implemented, superseded (P-P5-2; 117 GLOBAL_ERROR was unparked under D100). (c) D66 gains kind (iv): a file rename whose pairs reappear under the new name, named in the commit, is not a loss (P-P5-3: pkunknown_85e640 / 85f870 / 860d30 to gameedit/pkgekv, pkgeobj, pkgeplan) | user |
| D96 | 2026-10-27 | D72 revised from D93's scores (P-E1): coordinators run Opus 5.5 instead of Fable; every other D72 row stands (builders Opus by default, Fable under D89, Sonnet for audits and tool-checked work, Haiku for searches, never tree code) | user |
| D97 | 2026-10-27 | The D89 Fable queue takes the evening's four requests: client_lego_impl's Find 0x72ABB0 + Add 0x72B7F0 + Remove 0x72C1D0 as one round on their common end-of-function inlining (P-H20-1) first, then CLIENT_DAMAGE 0x738970 (P-T19-3; FORMATION 0x734740 after it), then TimedLog 0x824540 (P-S1-1) and CLIENT_CHAT_EVENT 0x73B150 (P-T20-1) at low priority; D89's limits unchanged (one Fable builder at a time, 4 functions per session) | user |
| D98 | 2026-10-27 | Before a function is marked LIMIT REACHED on a register residue, a tryv2 sweep of loop forms in the inlined helpers it calls is part of its second round (P-H22-2; how 0x4B3850 fell after F3's rounds) | user |
| D99 | 2026-10-27 | Functions too short for the matcher but byte-identical to the client (objdiff 0 rows) are recorded as exact rows in attempts.csv (P-S1-2; 0x82E1D0); no matcher change | user |
| D100 | 2026-10-27 | merged into D80 (2026-10-27) | user |
| D101 | 2026-10-27 | VIDTEST on LandClass (P-L6-1 with P-L6-2 as its first step): one probe places the four undefined land symbols (~LandPatchClass 0x474560, ~LandPatchRecordClass, Unknown_477E20, LandUnknownClass::Peek_Material_Pass 0x93D6C0); then vidland's Create_Decorations / Render_Decorations move to programs/vidtest/viddeco.* (VIDTEST's own 2002 code, D46) as a render object after the land, the rest of vidland.* is deleted and `.work/l6/`'s switch diff applied; land test, drawcheck and sbs within +-1.5% | user |
| D102 | 2026-10-27 | One whole-app trial of SOptionsClass +0x1C as a float (`[Lights] GlobalZ` through INIClass::Put_Float, P-T18-3); kept only if soptions.cpp's 7 of 7 hold and pairs_cmp is gains-only | user |
| D103 | 2026-10-27 | udpreplay compares LOGIN 2's clock field (byte 0x44) zeroed, as for 52 and 68 (P-P9-1, D91's family; d63e864) | user |
| D104 | 2026-10-27 | LoginKVVisitorClass merges into DeltaChildVisitorClass / KVEncoderBaseClass (kv_encoder_base.h, delta.h; the canary 0x6FB1E0) together with prof.cpp / race.cpp (~30 functions 0x4F6A80-0x4F7820), as one item (P-P9-2, the rest of P-T5-2) | user |
| D105 | 2026-10-27 | ADVANCED 62 (0x734130) gets one more Opus round, the second recorded one D89(1) requires; 62 enters the Fable queue only after it, and then gets a D89 Fable round if still not exact (P-T16-3; SIMPLE 8 shares its residue) (amended 2026-10-27, D110) | user |
| D106 | 2026-10-27 | tsk_game.cpp keeps its one-line view of ServerRedirectPacketClass; its comment is refreshed at the file's next edit (P-A1) | user |
| D107 | 2026-10-27 | The four `Unknown_BE8B38Class` views (tsk_game.h, sclient.cpp, fontdatabase.cpp, soundlib.cpp) become option.h's OptionClass as an item of its own with its own verify (P-Bopus-1) | user |
| D108 | 2026-10-27 | option.cpp's Get_String 0x7F9700 joins the D89 Fable queue at low priority (P-Bopus-2) | user |
| D109 | 2026-10-27 | SClient's Init 0x741180 and Shutdown 0x741BB0 are held until the UI base classes they call exist (P-T7-2) | user |
| D110 | 2026-10-27 | The decisions audit's changes: D89(4), D105, D72 amended (conflicts); D66 (v), D30, D62, D42, D18, D28, D7 amended (holding back); D67, D75, D79, D32 and the D14 / D29 / D56 / D80 families merged (housekeeping) | user |
| D111 | 2026-10-27 | E&B's ref_ptr.h: the three EA copies are compared for the lines E&B's version lacks (P-F6-2, after F6 found G_ASSERT(dummy == 0) absent: 4f2a8b1); then client_lego_impl's Remove 0x72C1D0 gets 1-2 more forms (the named lego_id reference, Find's exact form) as a D89(2) retry citing that lever (P-F6-1); Add 0x72B7F0 waits for P-F6-2 | user |
| D112 | 2026-10-27 | Tools from the traps audit: (1) the importer and tryv2 put scratch under .work/<agent>/tmp when an agent id is set, `--agent` defaults from the worktree name; (2) commit_mine commits a file's `headers` rows, splits attempts.csv and the generated .md files by row, gains `--refresh-totals`, and commits by compare-and-swap (`update-ref` with the old value); (4) tools that write the tree refuse when the working directory isn't their root; (5) `appfile.py match -I auto`, its own lease, objects outside the draft folder; (6) names.py scans untracked files and refreshes not-exact.md. Tool (3), a worktree helper: see the coordinator's comparison with worktrunk | user |
| D113 | 2026-10-27 | Worktrees get a tool of our own, `tools/vc6/wt.py` (new / bring-over / remove: junctions, captures, libraries, app.lib; bring-over refuses unless master equals the base, merges the row files by row, re-verifies and lands through commit_mine's compare-and-swap), not worktrunk: its setup would still be our hook script, its copy-on-write sharing needs APFS / btrfs / XFS (this host is NTFS), and its squash merge with generated messages conflicts with the one-commit-per-verified-gain history (D112(3)) | user |
| D114 | 2026-10-27 | (a) D95(b) is closed, superseded by D100 and its refinement (P-M1-1); (b) P-M1-2's wider range (the object's exact COMDATs only it is exact at, within 0x1000 of either end) and (c) P-M1-3's regeneration of symbols.json each get a full verify of every library on a quiet tree, like D88, and are kept only gains-only. (b) amended by D183 (2026-11-01: a COMDAT several objects hold goes to the strictly nearest holder) and D196 (2026-11-05: the widening is chained) | user |
| D115 | 2026-10-27 | objmatch credits a tied constructor / destructor of a file-static to the address its rebuilt static initialiser registers or calls (the `_$E` initialiser's own relocation names it: co_player_relationship's 0x709EF0 registers 0x709F40's atexit), as D88's self name does from a vtable slot; finds and other tied helpers stay tied. On a quiet tree after D114, with a full verify of every library, kept only gains-only (P-R2-1 narrowed). Amended by D116 (2026-10-27): the round credits by symbol across objects | user |
| D116 | 2026-10-27 | D115's initialiser round credits by symbol across objects (one mangled symbol is one address in the linked image), as builder M3 built it (c422c85: permstr 0x4AE2D0, definitionfactory 0xA06000 / 0xA06020); D115 reads accordingly (P-M3-1) | user |
| D117 | 2026-10-27 | pairs_cmp prints the addresses lost outright (lost pairs whose address no file holds afterwards) and the moves, the list D66(v) depends on (P-M3-2) | user |
| D118 | 2026-10-27 | Evidence-backed pins (Open-BFME's ledger) are measured and not adopted: the matching stays objmatch's rounds in D80's order. Builder M4's measurement (wt/pins 8db8c42): a caller in the same object +655 pairs, 0 lost; a caller in the library +812; placement +321 / +336 with about 2.4 % wrong where checkable; six hand pins +8; 82-88 % of every kind's credits land on byte-identical twins. The prototype and its numbers are kept in tools/re/experimental/pins/ (README) for a later decision | user |
| D119 | 2026-10-28 | P-LD2-1 accepted: a pair that moves to D54's ambiguous column because the change writes the client's own form, which has several byte-identical instances (land.obj's `Create_*` RefCountPtr setters; 0x474080 when Build_Decorations 0x47A2F0 uses them), is not a loss under D66 (vi). Named in the commit with the address and the identical instances; an address lost outright still waits for the user (amended by D246, 2026-11-12: or lands under the coordinator's valve, D246 (b)). Work item: land.cpp's Land_Set_Ref helper goes back to the client's `Create_*` calls | user (LD2's proposal) |
| D120 | 2026-10-28 | P-LD1-2 accepted (a D69 safety default): drawcheck, vidtest_sbs and run_vidtest default to `--art build/art` whenever that folder exists, so VIDTEST's Save_PLD never writes into the install folder | user (LD1's proposal) |
| D121 | 2026-10-28 | P-CR1-1 accepted: co.h's `UnknownA8` (+0xA8) is `BaseAsset` (CREATE 4 and CHANGE_BASE_ASSET 38 store the packet's BaseAsset there; 0x6F39F0 reads it as BASE-n) | user (CR1's proposal) |
| D122 | 2026-10-28 | P-CR1-3 accepted: the object subclasses' run 0x70DC00-0x70F1D0 (constructors 0x70DBC0 / 0x70E2E0 type 24, 0x70E5A0 type 28; no `__FILE__`) gets the provisional file `app/client/co_subtypes.cpp` (NAME 1), renamed if an assert or string names it | user (CR1's proposal) |
| D123 | 2026-10-28 | P-PF1-1 accepted: `ClientClass::DebugObjectID` (+0x112C) is the player's avatar id, `AvatarID` / `Get_Avatar` (CLIENT_AVATAR 55 sets it; ADVANCED 62, FORMATION 65, 0x6F3C60, DAMAGE 100 use it) | user (PF1's proposal) |
| D124 | 2026-10-28 | P-PX2-1 accepted: the string-less object 0x451C00-0x452770 (`PxBoxCallback`) keeps the neutral file name `app/shared/unknown_px_callbacks.cpp` (D10) until a string names it | user (PX2's proposal) |
| D125 | 2026-10-28 | P-PX2-2 accepted: PxObject's functions 0x4557F0-0x455860 stay in px_collision.cpp until evidence places them | user (PX2's proposal) |
| D126 | 2026-10-29 | The history rewrite (every commit re-authored, hashes changed; old master ad6562e -> ad6562e): tracked files' old commit hashes are rewritten through the old -> new map, same length so no line moves (`.work/coord/rehash.py`; generated files regenerated, not edited), and the map is kept as `docs/commit-map.txt` for the old hashes in commit messages; done at the 2026-10-29 handoff with a full verify, pairs 0 / 0 | user |
| D127 | 2026-10-29 | D101's sbs criterion is met: since LD2's sun fix the means are 2.03-2.09 % against vidland's 1.9-2.4 %, frames 600-900 1.4-2.0 % ("within ±1.5 %" read as points of difference) | user (LD1's proposal) |
| D128 | 2026-10-29 | P-SC3-1: 0x750C20 (testeffects.ini's player, 0.54, register / stack slots, no caller) stays parked; no exception to D89's rule for register-only residues | user (SC3's proposal) |
| D129 | 2026-10-29 | The ??_E / ??_G matching rule (8370176; bada317 before the D126 rewrite) is kept as an extension of D88's self-name round: a vtable slot 0's `??_E` name in symbols.json counts for the object's `??_G` and the reverse (symbols.py names slot 0 `??_E`; VC6 emits `??_G` for a class never new[]'d); bytes still match with relocations masked, so a vector deleting destructor or a slot-0 thunk cannot be credited. +293 pairs (276 addresses), 0 lost. D118's numbers predate it (M4's README notes the alias unmeasured) | user (PK1's P-PK1-1, coordinator) |
| D130 | 2026-10-29 | P-IB1-1 with P-DM1-1: dead code that spends VC6's inline budget without emitting code (a root-NULL find, an unused type test, an unused accessor read) may stand in for budget the client's source spent invisibly. Every kind counts toward one limit of 6 per function; each is marked in the source as not the client's; each must be needed (removing any one loses a pair, checked at commit). A function that needs more stays NOT EXACT and parked, no exception: 0x6FBEF0 needs 20 and goes to the Fable round on the per-find cost (§4 item 7). When a real source form for the missing budget is found, it replaces the dead spenders it explains. **Rescinded by D272 (2026-11-19)** | user (IB1's and DM1's proposals) |
| D131 | 2026-10-29 | P-CS1-1 accepted: the setter at slot +0x24, `Set_Debug_Object`, becomes `Set_Avatar_ID` like D123's getter (it sends the DEBUG packet; expected 0 / 0 pairs); a work item in §4 item 2 | user (CS1's proposal) |
| D132 | 2026-10-29 | P-CS1-3: split co_subtypes.cpp now: type 24's base (0x70DBC0-0x70E2D0: constructor, destructor, update, thunks) goes to a file of its own with a neutral name (D10), types 24 / 28 (0x70E2E0-0x70F030) stay; the `#pragma auto_inline(off)` around the base, which stood in for the file boundary, goes; a D66 (v) move, 0 lost; a work item in §4 item 2 | user (CS1's evidence: the client never inlines the base into type 24) |
| D133 | 2026-10-29 | P-HX1-1: auxroots.py's `SYMBOL_PAD` enum stays in the generated aux_roots.cpp for now (marked as not the client's; it carries 84eacca and 8102bcf, +16 pairs); revisit when client code (a real declaration the file sees) can take its place | user (HX1's proposal) |
| D134 | 2026-10-29 | P-PK3-1, widened: the verb object's five inline-budget functions (VerbList ctor 0x8AF150, Print 0x8AF6D0, VerbUpdate ctor 0x8AFD10, Build 0x8AFF40, Print 0x8B0150; one cause on the same two sets) go to the Fable queue (§4 item 7) as one round; the object's other functions are exact or are the five's out-of-line helpers | user |
| D135 | 2026-10-29 | Two D89 Fable rounds run at once on 2026-10-29, outside the day's usage budget: co.cpp's per-find budget round (0x6FD310, 0x6FBEF0, the roll 0x6F3FA0) and D134's verb round with all five functions in one session (an exception to D89's 4 functions per session and D97's one Fable builder at a time); their measured cost then raises the rest of the day's plan | user |
| D136 | 2026-10-29 | The Fable queue (§4 item 7) is not pruned or merged to fit D89's six: Fable rounds are scheduled more often instead, so the queue stays short (the coordinator plans at least one round per run while the queue holds eligible items) | user |
| D137 | 2026-10-29 | Interim placement is the coordinator's to decide: where a function, class or global sits (which file, which header) while the evidence for its real home is missing. Each such placement is marked where it sits (`// PLACEMENT: provisional (D137): <the evidence that would place it>`) and listed in §4's provisional placements item; it is corrected when new evidence (a __FILE__, a string, an assert's line, an inlining or static-initialiser boundary) allows a better one. Placements with evidence on both sides still go to the user (amended by D246, 2026-11-12: those are the coordinator's too, marked provisional and listed) | user |
| D138 | 2026-10-29 | P-LD4-2 (under D137): the view at SClient +0x1358 (0x514CC0's class) stays at mainview.cpp's end, provisional, until a __FILE__ or a static initialiser places it | coordinator (D137) |
| D139 | 2026-10-29 | P-PX3-1 (under D137): the factories 0x452140-0x452770 are an object of their own, `app/shared/unknown_px_factories.cpp` (provisional, neutral name, D10), split from D124's unknown_px_callbacks.cpp: compiled together the factories inline PxBoxCallback's constructor 0x451C30, which the client calls; apart both are exact | coordinator (D137) |
| D140 | 2026-10-29 | P-IB2-1 accepted: one more short round on 0x6FD310 past LIMIT REACHED, at most 2 forms (IB2's form (1) plus a find-if-changed helper with the mark test inside, for all three finds and for Spot / Line only); neither exact: parked for good | user (IB2's proposal) |
| D141 | 2026-10-29 | P-F9-2: every compile of a variant counts as a form toward a round's cap, scratch-copy probes included, for Fable (D89) and Opus rounds alike; today's overruns (F9's verb round, HL1's Resolve 0x487660, HL2's two 4-form functions) are accepted after the fact. **Amended by D273 (2026-11-19): the cap counts hypothesis batches, not compiles** | user (F9's proposal) |
| D142 | 2026-10-29 | P-UI1-1 accepted: clienttest depends on build/art/MSS32.DLL (the Miles imports of the rebuilt loading view), a copy of the game's DLL in the project's art folder (D120); never run from the install folder (D69) | user (UI1's proposal) |
| D143 | 2026-10-29 | The game's install folder (`C:\Program Files (x86)\EA GAMES\Earth & Beyond`) may be read in place by any session, and any of its files copied out as needed (for programs, into build/art or another folder under build/). Not granted: writing into it, or using it as a working directory (D69 stands). The final product uses the original game art once it is playable | user |
| D144 | 2026-10-29 | P-GH-2: one repository for the reconstruction (`Open-EnB/EnB`: the libraries, app/, every executable of the original tree under programs/, tools, docs) plus satellite repositories split by codebase or trust (`.github`, a future server); no repositories for third-party material, which stays bring-your-own ([github-plan.md](github-plan.md) §1) | user |
| D145 | 2026-10-29 | P-GH-3: the commit email stays as it is; no history rewrite for it | user |
| D146 | 2026-10-29 | P-GH-6, the first part: contributors build their own VC6 SP4 environment from public sources (Hyper-V; the VC6 and SP4 media from the Internet Archive, X04-14444 and X05-86594) with detailed user documents and scripts from the project; the project links to the media and checks their hashes but never redistributes them. Which contributions need no VC6 stays open | user |
| D147 | 2026-10-29 | P-GH-1 accepted as revised: LF everywhere, enforced by `.gitattributes` (`* text=auto eol=lf`, which overrides any `core.autocrlf`; `*.bat`/`*.cmd` CRLF; `docs/data/asserts.txt -text`); every working tree converted once; `tools/eol.py check|fix` the guard (run by commit_mine.py and the handoff once step 3 wires it); tools write and compare LF (step 3, a verified round); the line-ending traps in workflow.md / builders.md collapse into one rule (workflow.md §3.0). No Claude Code hook. Evidence: VC6 compiles LF sources to the same bytes (full verify, 12,541 pairs unchanged); ~25-35 incidents and ~3,000 defensive commands in 245 transcripts ([github-plan.md](github-plan.md) P-GH-1) | user |
| D148 | 2026-10-29 | P-GH-4: option C. Once the GitHub remote exists, `master` (the default branch, D152) changes only through a pull request: each run works on its own branch (`run/<date>`), the coordinator pushes that branch and opens one PR at handoff, and the user reviews and merges (no auto-merge: a checkpoint before work becomes public). Contributors use PRs from forks. D69 amended: "never push" becomes "push only your run branch, never `master`" (builders still never push; the coordinator pushes); every push passes `tools/prepush_check.py` in a pre-push hook; the agents' credential is a token for this one repository allowed to push branches and open PRs, nothing more. Before the remote exists nothing changes ([github-plan.md](github-plan.md) §3.1) Amended by D157 (verification before master, contributors' landings, the run PR as a draft). | user |
| D149 | 2026-10-29 | Three of Open-BFME's practices adopted: (1) the public README welcomes AI-generated PRs, one verified function per commit; (2) an `AGENTS.md` (the public form of CLAUDE.md / builders.md) that agents reread when 24 hours have passed or a commit reports it changed; (3) address claims, so contributors' agents do not work on the same function (built when outside contributors arrive; ours coordinate through the coordinator meanwhile). (1) and (3) amended by D157 and D156: one PR per claim, squashed; claims as issues. | user |
| D150 | 2026-10-29 | P-GH-5: the project ships only binaries built from its own sources, never a third party's (MSS32.DLL, Bink, DirectX, the game's files): users get those from other sources, like the game art (D143). EA's art and trademarks are not used publicly or in anything distributed; the README states the non-affiliation | user |
| D151 | 2026-10-29 | P-GH-6: contribution lanes. Without VC6: reverse-engineering notes (names under D56, layouts, evidence), Python tools and tests (hosted CI), documentation, and C++ written without VC6, which a maintainer's VM verify (label-gated) proves before merge; with VC6: C++ with the contributor's own pairs result, then the same maintainer verify; later the playable modern-MSVC build. Issues and PRs carry `needs-vc6` / `no-vc6`; CONTRIBUTING describes the lanes. The maintainer's verify is the verify service (D157). | user |
| D152 | 2026-10-29 | P-GH-8: the repository is `Open-EnB/EnB`, default branch `master`; created private, pushed, reviewed on GitHub, then made public; security reports through GitHub's private vulnerability reporting; the Contributor Covenant as code of conduct. P-GH-7 applied the same day: 2FA required for the org, members cannot create repositories, Actions limited to GitHub-owned and verified ones with read-only tokens, outside contributors' workflows need approval, secret scanning with push protection and Dependabot alerts on for new repositories, a `maintainers` team | user |
| D153 | 2026-10-30 | The private reference decoder's project is not part of this repository: no tool reads it and no file names it (the tree reworded, and history rewritten before the repository goes public). The opcode names and aux-data class names taken from the Net-7 lineage are final (pkfactory.py keeps its own table; auxnames.py and n7aux.py retired); the decoder is not extracted as a tool of its own (too much work for the value) | user |
| D154 | 2026-10-30 | The EA captures' reference data is frozen: the five traces and their reference readings (regenerated so each pair is consistent) ship as a release asset of this repository, `ea-reference-2026-10-30.tar.xz` (6.7 MB, SHA-256 checked by tools/harness/fetch_reference.py into roots.EA_REFERENCE); the raw captures stay public at trunk/capturedPackets of https://github.com/therealKyp/Earth-and-Beyond-server. Westwood's RSA key, published with that source, is committed (tools/harness/westwood_keys.py) | user |
| D155 | 2026-10-30 | The test programs are siblings under `tests/`, one folder each (tests/udpreplay, auxreplay, clienttest, auxdata_smoke, kerneltest, movietest), no longer under `tests/capharness/` (D45, D67). The M1.0 skeleton `capharness.cpp` and `tools/harness/build.py`, which built it, are retired: udpreplay and auxreplay carry M1's gates. | user |
| D156 | 2026-10-30 | P-GH-10, claims: contributors' agents and the maintainer's runs claim the functions they rebuild in one register, GitHub issues titled `claim: UNIT` kept by the Claims workflow (`tools/claims.py`); a claim is at most 30 not-yet-exact functions in one file's window (or a bare range), never a lock on editing the file; it lives 8 h without a PR (a draft counts; `/renew` +8 h twice), 3 days without the contributor's activity on its PR, 7 days in all, all counted only while it is the contributor's turn; 3 live claims per account, maintainers excepted. Option B (contributors with write access pushing branches) not adopted. [github-plan.md](github-plan.md) §4.5.1-4.5.3. The maintainer's runs' claims superseded by P-GH-11 (log entry 2026-11-01 00:15): they are lines in the run PR's body, not issues; contributors' claims stay issues | user |
| D157 | 2026-10-30 | P-GH-10, verification and merging (amends D148, D149(1), extends D146): every PR is verified before it reaches master, the maintainer's run PRs included, by a polling service on the maintainer's host (`tools/vc6/verify_watch.py`, a scheduled task running master's code; no self-hosted runner), which posts the required check `vc6-verify`; a PR that changes anything that would run on the host waits for a maintainer's `/verify-approved SHA`. Contributors' PRs land as one commit (the test merge plus the verified record, the PR's author kept) through a `verified/prN` landing PR the service pushes and merges: by itself (automerge on) when gain-only, CI green and only sources, headers and docs/data changed, otherwise on a maintainer's `/land SHA`; the maintainer's own PRs and any D66 case are merged by hand. One PR per claim, any number of commits; "one verified function per commit" retired. The run's PR opens as a draft at run start (`tools/run_branch.py`). [github-plan.md](github-plan.md) §4.5.4-4.5.5. "Any D66 case merged by hand" replaced by D169 (2026-10-31): a PR whose only losses are moves passes `vc6-verify` after the maintainer's `/accept-d66 SHA` | user |
| D158 | 2026-10-30 | File headers say where the file came from: our own files (app/, programs/, stubs/, tests/, the tools' C/C++, files written from the client inside a library) start with `// Earth & Beyond client (reconstruction)`, without Westwood's banner box or an EA copyright line; Westwood's banner and EA's licence header stay only on files imported from EA's C&C releases, and an imported file changed for E&B says so on the line under EA's copyright, written by importer.py itself (`MODIFIED_NOTE`, on assemble, add and replay); third-party code that is not EA's keeps its own notice (libs/sgistl). Header changes never move a code line (`__LINE__`). [conventions.md](conventions.md) §4. The importer-written note (`MODIFIED_NOTE` on assemble, add and replay) retired by D211 (2026-11-07): an EA-derived file's banner line is D211's fixed text, its changes listed in the end-of-file `// EnB:` block | user |
| D159 | 2026-10-30 | Unknown members follow §1's patterns like any member: `Unknown7C` (CamelCase, no prefix), `UnknownFlag`, `Unknown_7C` for a method; Generals' `GameEngine` code (`m_` members, camelCase methods, `AsciiString`) is the counterexample, not E&B's style. Inside an imported library its own style holds: WWAudio's members are `m_`-prefixed, so its unknowns stay `m_Unknown7C`. [conventions.md](conventions.md) §1 | user |
| D160 | 2026-10-30 | P-CSC-1: the Character and Starship Creator (2002-09-13) is a reference, not a rebuild target. It is the 2002 witness for NOT EXACT functions (98 tree functions are exact in CSC and absent from the client: source matching 2002, client changed later, so code-form retries won't help) and a second reference for code the client lacks or drops. Names still come from the client (CSC folds identical functions). [CSC.md](CSC.md) §1.1, §6.3 | user |
| D161 | 2026-10-30 | P-CSC-2: CSC's source and toolchain facts are recorded in [source-tree.md](source-tree.md) (`C:\Projects\G`, `Tools\Avatar Creator`, `chatint` / `textwin` / `usermsg`, `wnet\tcpmgr.cpp`, 0x836960 in galaxy_map.cpp) and [toolchain.md](toolchain.md) §1.2 (VC6 RTM throughout, no 8798 objects, `/OPT:REF,ICF`) | user |
| D162 | 2026-10-30 | P-CSC-3: a functional CSC becomes a milestone once the client's character-creation screens run on the tree; not before ([CSC.md](CSC.md) §6.2) | user |
| D163 | 2026-10-30 | P-API-1: the user's $200 of Anthropic API credits go to (1) a pilot builder run in Claude Code on a separate API key (spend limit set in the Console; the coordinator stays on the subscription; model and tokens logged in the plan beside subscription runs, for the cost per pair gained), then (2) a one-off Batch API triage of the not-yet-exact functions' saved pseudocode (`.work/pseudo/`) with a cheap model: STL / template instance, Westwood library or E&B code, and the class or file its callers suggest; hints for planning only, never names (D56), objmatch / verify decide; (3) the rest as overflow builder capacity (work the weekly window turns away, the D89 Fable queue). Next session (2026-10-31 morning) | user |
| D164 | 2026-10-31 | P-MU1-1: explicit instantiations (`template C *Unknown_Find_Field<C>(...);`) are an accepted matching form for emitting the client's out-of-line template copies (first: ui_manu's 0x5B6DB0, 0x5B70C0, 0x5B7210, 0x5B72B0, probably 0x5B7050), each marked in the source as not the client's form (like aux_roots' SYMBOL_PAD); callers stay unchanged | user |
| D165 | 2026-10-31 | P-SM2-1: FAIL_IF in app/shared/unknown_debug.h becomes `if ((expr) && (Unknown_Fail_If_Report(#expr, __FILE__, __LINE__), 1))` (the app-wide trial: +6, scriptedmovie 0x803310, co 0x6FEC40, ini_manager 0x4EB1B0, px 0x44C2E0 / 0x44C520 / 0x44C690; -3, client_lego_impl 0x72D5F0, co 0x6FFFF0, sclient 0x750260). A builder fixes the three losses in their own files first; the macro changes in the commit that loses nothing | user |
| D166 | 2026-10-31 | Caller tie-break: when objmatch finds one of our functions at several byte-identical client addresses (`multiple` + `identical`, D54's ambiguous column), verify pairs it with the address whose callers are all already paired exactly, in the same file, with the functions that call it in our object (first: ui_cpit's 0x584C80, called only from 0x57DD20; land's 0x47CF50 from 0x47A2F0). An address with callers in several files (the linker's merged copy, 0x474080 with 247 callers) or with an unpaired caller stays ambiguous. Deterministic (passes until nothing changes); `pairs_cmp.py` lists tie-break pairs separately. D66 (vii): a tie-break pair lost because its caller lost its pair is not a loss of its own, named in the commit. The switch lands as one commit with a full verify of all 11 libraries (the one-time gain), apart from any builder's work | user |
| D167 | 2026-10-31 | P-API-2, D163's Batch API triage: one tool, `tools/re/triage.py` (`build`, `submit`, `fetch`, `ingest`, `plan`, `show`, `score`), run by the coordinator only, one batch at a time. Each request holds one function: its pseudocode from `.work/pseudo/` (rebuilt in full first), the strings it uses, its callers' and callees' names and files, the nearest functions with a file above and below it, and its region. `custom_id` is `fn-<ADDR>`, every request stores a hash of its input, and a rerun resends only changed inputs. The batch id is recorded in `.work/triage/batches.json` at submit (results expire after 29 days); raw results are kept unchanged in `.work/triage/raw/`; tokens and cost go to the run's plan log. The answers follow a JSON schema: kind (STL / template instance, Westwood library, E&B, CRT, unknown), suggested library / file / class, confidence, the evidence cited. Rows that contradict a deterministic fact (`__FILE__`, gaps windows) are flagged. A calibration batch comes first: about 300 functions already byte-exact (pairs from imports.json, D164's template copies, LD6's std::sort 0x4708F0 / 0x472910 and its helpers), decompiled with their own name and `__FILE__` strings removed, run on Haiku 5.5 and Sonnet 5.5. The full batch runs on Haiku 5.5 at effort `low` if it gets the kind right ≥ 85% of the time and the file ≥ 50% at confidence ≥ medium; Sonnet 5.5 only as a second opinion on the disputed or low-confidence rows. Hints only (D56): never in symbols.json, the sources, NAME tags or `docs/data/`; objmatch / verify decide. Superseded in part: the full batch's model by D170 (Sonnet 5.5; Haiku failed the gate), "never in `docs/data/`" by D172 (the table is tracked there) | user |
| D168 | 2026-10-31 | P-API-3: the triage table stays under `.work/triage/` (git-ignored, read by builders on this tree), not in `docs/data/`. Revisited once `triage.py score` shows whether the hints hold up (§4's D163 item). Superseded by D172 (2026-10-31): the table is tracked in `docs/data/` | user |
| D169 | 2026-10-31 | D66 moves past `vc6-verify` (amends D157's "any D66 case is merged by hand": the master ruleset requires `vc6-verify` and has no bypass actors, so that path did not exist; first hit PR #39, the pilot's scriptedmovieline.cpp with 0x7FFD30 / 0x7FFDC0 moved from scriptedmovie). A PR whose every lost pair is a move (the address held by another file in the same verify, none lost outright) fails until a maintainer comments `/accept-d66 SHA` naming its head (or runs `verify_pr.py PR --accept-d66`). The service then verifies it again and posts success, the moves and who accepted them named in the status and the comment, and the PR merges or lands like one that lost nothing. A pair lost outright still fails and waits for the user; no command passes it. The command is the user's: agents list the moves for the user and never post it (comments from this host carry the user's login). No bypass actor on the ruleset. `tools/vc6/verify_pr.py`, `verify_watch.py`, [github-plan.md](github-plan.md) §4.5.5 | user |
| D170 | 2026-10-31 | D163's full triage runs on Sonnet 5.5, over the 14,753 functions in the application range only (amends D167's "the full batch on Haiku 5.5"). The calibration (`triage.py calib`, 300 byte-exact functions with their own name, class and paths removed, no neighbours or files): Haiku 5.5 kind 79.7 %, file 40.0 % at medium / high (6 of 15 right even at high), failing D167's gate; Sonnet 5.5 kind 89.3 %, file 63.2 % (19 of 24 at high), passing it. Sonnet costs about $0.0027 a function, so all 20,588 would be about $53; the 5,835 library-range functions (Westwood libraries, which gaps.py already locates from EA's source, and the runtime) are left out, estimate $41, inside the `enb-d163` workspace's $60 limit | user |
| D171 | 2026-10-31 | P-AR1-1: objmatch's D88 self-name round also uses the slots of vtables learned in the same run (from the exact constructors that store them, e.g. 0x702890 stores 0xB01844) and learns the relocations of short functions at addresses the run already knows, breaking the relocation-only ties of template instances whose vtables symbols.json never names (aux_roots' accessor / KVPair deleting destructors and destructors). Measured on objmatch alone (AR1's prototype `.work/ar1/proto_om.py`): aux_roots.obj 102 -> 335 exact, all 241 app objects +318, 0 lost; shipcust_desc's three range credits move to vtable addresses (0x4F7000 -> 0x4484C0, 0x4F7520 -> 0x42F010, 0x4F7550 -> 0x4488E0; 0x42F010 to be checked). Order (the user, 2026-10-31): once the tree is quiet, symbols.json is regenerated first (it lagged imports.json: 10,005 exact against 13,341 pairs), with the full verify workflow.md §3.4 requires; then this lands as one commit with a full verify of all 11 libraries, the moves listed for the user | user |
| D172 | 2026-10-31 | P-API-4 (D168's revisit; replaces D168's ".work only"): the triage table is tracked, written by `triage.py ingest full`: `docs/data/triage.json` (one row per line: address, kind, library, file, class, template_of, confidence, contradicts; 1.2 MB), `docs/data/triage-evidence.tsv` (the evidence each answer cited; 3.6 MB) and `docs/data/triage.md` (counts, the score, the reading rule), each under the pre-push check's 5 MB; `plan`, `score` and `show` read it. Still hints, never evidence (D56, D167): no matching tool reads it. Reading rule: a low-confidence hint, or one for a function at a file boundary (the nearest known functions before and after it in different files), is a lead; confirm the object's boundaries (statics, literals, padding) before placing. Evidence: `score` against what is exact, high 494/494, medium 1,219/1,271, low 60/83; the builders' tests against pairs, both neighbours the hinted file 23 of 23, a file boundary 18 of 23, every miss one object no evidence names (unknown_screenfade.cpp: the hint said a neighbour's file) | user |
| D173 | 2026-10-31 | P-SY1-1: the symbols.json regeneration's one loss, aux_roots' `??_G KVAccessorClass<UnknownB016DCType>` 0x723AB0, is a false pair corrected (D66 (iii)-like): it moves to 0x4B2AA0. Evidence: our object's `??_7` has 4 slots like the client's 0xAEB4BC (slot 0 thunk 0x405EB6 -> 0x4B2AA0, then three purecalls); 0x723AB0 is slot 0 of 0xB02C84, a 2-slot vtable of another class. HEAD's pair came from D100's range tie-break; the regenerated symbols.json lets D171's learned-slot self name resolve it first. Lands with the regeneration (+5 net; dc424b62, taken out of PR #78 to a follow-up PR) | user |
| D174 | 2026-10-31 | P-TK3-1 + P-TK2-1 + P-TK5-1 + P-TK3-2 as one objmatch change to D166's caller tie-break: copies differing only in relocation targets count (P-TK3-1, +82 app measured); the tie-break also runs on D80's identical survivors and the D80 / self-name / range rounds repeat after it (P-TK2-1, +45); one of an object's linker-folded identical symbols is credited (P-TK5-1); an EH unwind funclet's call counts as its parent's (the function whose FuncInfo references it, P-TK3-2). Landed together, measured together, after a full verify of every library, gain-only (any loss back to the user). The user's sequencing: after PR #78 and P-GH-11's PR #135 are resolved, in the same session | user |
| D175 | 2026-10-31 | P-TK7-1: wlib takes E&B's own configfile.cpp + xtime.cpp revision (configfile without sectionList and MDC's writers, readFile keeping empty values and joining backslash lines, clear 0x8B2690; xtime without FormatTime / ParseDate / Print* / getYDay): wlib +11; the 4 pairs lost outright (0x77AA10, 0x77B030, 0x77B690, 0x850820: app template / iostream instances only matchbot's sectionList / writeFile credited to configfile) are accepted (into accepted-corrections as decided losses) and come back as their app files are built | user |
| D176 | 2026-10-31 | P-TG3-1: CordCon takes the client's 0xC0 layout: its three harness counters (AcksMatched_, ResendRequests_, Rejected_) move to a side table in udpreplay, and the constructor takes the key as one `__int64` (unblocks the ctor 0x84F640 and ACK2 0x85ABB0) | user |
| D177 | 2026-10-31 | P-TG4-2: D130 covers dead spenders in a NOT EXACT function kept for another function's pair: ui_avatar_cust 0x550A10 keeps its five dead finds (Rotate_Y 0x551270's pair), marked, until 0x550A10 is rebuilt | user |
| D178 | 2026-11-01 | P-NW3-1 / P-NW4-2: CordMgr's +0x58 takes the client's meaning (MaxPerSocket_, the per-socket connection limit); the harness's Unexpected_ count moves to udpreplay's side table, as D176 did for CordCon (unblocks Connect 0x858EC0 and the buffer setter 0x8578C0) | user |
| D179 | 2026-11-01 | The proof-of-concept client (videos -> login -> character select against antprox's /REPLAY): its data is `C:\EnBDevelopment\ClientPOC` (a copy of the game data in EA's layout, not the install folder); the POC exe is deployed into `ClientPOC\release` (the third-party DLLs are already there), and running it there and writing there is allowed. Modal dialogs are allowed in the POC client only; unattended test programs keep D69's `-nomsgbox`. D69 / D143 still govern the real install folder (never its working directory, never written) | user |
| D180 | 2026-11-01 | P-LG1-1 kept: LoginTicketInfoClass is 0xA0 bytes (its +0x20 an `__int64`, 8-aligned; 9c0a0162, +1, 0 lost); GlobalLoginPacketClass +0xAC and LoginTaskClass +0x1134 become tail padding | user |
| D181 | 2026-11-01 | P-POC-4: builders may run antprox (`/REPLAY /CLIENT:` the POC exe in `C:\EnBDevelopment\ClientPOC\release`) for the POC, and HKCU registry edits to E&B-related keys / values are allowed (amends D69's "no registry changes" for this case only): antprox's AppCompatFlags\Layers entry for client.exe and its `Westwood Studios\Earth and Beyond\Registration` `Registered=1`. Run unelevated (the session is), so the latter lands in HKCU's VirtualStore, never in HKLM itself; no other registry changes | user |
| D182 | 2026-11-01 | P-CT-1: the coordinator runs clienttest (build + run: 103 checks, trace equal to expected.txt) and udpreplay (build, run alex3, handshake 54/54) at HEAD after any landed commit that rebuilds a file they link, and once more before every handoff (coordinator-pacing skill, "Harness check"); a failure is a health item fixed by one bounded builder before further launches. P-LINK-1 closed: the user restored ClientPOC's intro movies' names (eb_sizzle.bik, eb_ws_logo.bik) | user |
| D183 | 2026-11-01 | P-IS-1: objmatch's D114(b) range widening credits a COMDAT held by two or more objects at the same client address with the same symbol to the holder whose own range is strictly nearest (a tie credits none; amends D114(b)'s "only if one object holds it"; first: 0x6DAF80, credited to nobody until named in symbols_named.json). Amended by the user 2026-11-01 (P-IS-2): "each holder" lost inpdsp's 0x42A900 / 0x42AAE0 outright (one holder's widened range reached over the other's code); D166's tie-break labels a decision that needed a shared caller (`shared_callers`) instead of skipping it (skipping lost 5 tie-break pairs). Landed 05b691f4: +14, 0 lost, no moves. Guard: such pairs are marked shared, counted once in the totals (imports.json, coverage), and never used as placement or file-boundary evidence (gaps, triage's neighbours; D166's tie-break labels them); the function's home stays an interim placement (D137) until other evidence decides it. Lands as one objmatch commit in its own PR with a full verify of all 11 libraries against master 7fb89dbb, the moves and shared pairs listed for the user; any pair lost outright back to the user | user |
| D184 | 2026-11-01 | P-API-5 (b) piloted: a Batch API variant pilot for NOT EXACT functions (one new tool on triage.py's pattern: build / submit / fetch / try; the key `ENB_ANTHROPIC_API_KEY`; batch ids, raw results and cost in `.work/`, cost in the run's plan log). 50 functions from docs/data/not-exact.md, at most $10; each request holds the function's source, the client's and our disassembly, explain.py's class and the matching workflow.md §3.1 traps and asks for up to 8 variants; the try step compiles each with appfile.py on the pool and reports which are exact. The pilot changes no app source: exact variants are applied afterwards like any builder's change (pairs_cmp, D66). Its result (cost per function made exact) decides P-API-5 (b)'s scale-up; (a) and (c) stay open | user |
| D185 | 2026-11-01 | P-API-5 (b) scaled up: `tools/re/variants.py` runs over the whole NOT EXACT backlog (docs/data/not-exact.md, 479 entries: every function an entry resolves to one client address, the functional (D64) rewrites and long functions included) on the Batch API (claude-opus-5-5), round 1 for all, round 2 for the near misses. The whole batch's cost is counted (token counting) before submitting and the `enb-d163` workspace's spend limit is the user's to raise; `try` runs unattended on the pool. Exact variants are applied afterwards by builders through verify / pairs_cmp (D66), as in D184. Pilot: $4.66, +13 pairs (da66757d) | user |
| D186 | 2026-11-02 | P-B2 adopted (D84's condition met): per-file compile flags, `importer.py FILE_FLAGS` keyed (lib, file). First entry wwlib `rawfile.cpp` with /GX: every RawFileClass function lies in the app range (0x683BE0-0x684DD0, none in wwlib's 0x9C7000-0x9E9300) and its ctor / dtor carry EH frames (handlers 0xABF368 / 0xABF393), so E&B compiled it with the app's /GX. wwlib +4 (0x683BE0, 0x683E10, 0x683EA0, 0x683FB0), 0 lost; found by the agy pilot builder RF | user |
| D187 | 2026-11-02, 2026-11-15 | P-AGY-1 approved: Gemini 4 Hydrogen (high) (`gemini-4-hydrogen-high`; the user, 2026-11-15, replacing Gemini 3.8 Flash (high), the model approved 2026-11-02) through the Antigravity CLI (`agy`, the user's Google subscription) is a builder model next to D72's, for bounded POC and triage items (the functions of one file, 30-60 minutes). Launched by `tools/agy/launch.sh` in a `wt.py` worktree, landed with `wt.py bring-over --target run/<date>`; paced by the user's agy window (about 1 % of the 5-hour window per 100k stream tokens with Flash, about 1.2 % with Hydrogen, one window about a third of the week; read with `.work/coord/agyquota.py sample`; a 429 stops launches); the coordinator runs every POC check itself (`tools/agy/poc_check.sh`: agy-started processes get no D3D device). Not Opus through agy (its quota covers one short item). Evidence: run 2026-11-02 evening, nine Flash items, +39 pairs and 0 lost after the coordinator's verify of each; run 2026-11-14 night, eighteen Hydrogen items (new files, untried functions, renames, a harness change), about +255 pairs, 0 lost | user |
| D188 | 2026-11-03 | TW3 / TSH proposal (a) accepted with conditions: objmatch credits a `short` function (fewer than MIN_FIXED fixed bytes) as exact only at an address the run knows independently of its bytes: a learned vtable slot (D171), the target of a call from an exact function, or a constructor's vptr store; its pattern must hold there and its relocations' targets must agree (D80). Never by pattern alone. A short function that is a COMDAT (header inline, template, compiler-generated) is marked `shared` (D183's guard): it credits the address, not a file placement. | user |
| D189 | 2026-11-03 | TW3 proposal (c) accepted: symbols.py drops an exact entry that lies inside another exact entry of the same symbol (stale mid-function matches such as WW3D::Render 0x917C5C, RegistryClass::Set_Bin 0x9D18D9, Delete_Value 0x9D1C29, left by versions without E&B's early-out guard); and objmatch credits a match only at a known function start or right after padding / another function's end, never inside a function. Proposal (b) (source-order tie-break for byte-identical overload twins) is left open; checked 2026-11-10 against tools/re/objmatch.py: no round uses source order. Later rounds settle the twins something else tells apart (D166 / D174: their callers, relocation targets, and one credit for copies the linker folds; D88 / D171: a self name; P-CW1-1: the stronger evidence in the range round); twins of one object that nothing references differently stay in D54's ambiguous column. | user |
| D190 | 2026-11-04 | P-LIGHT-1 approved: `clientpoc.py replay --retail` runs a copy of the retail client.exe (copied out of the install folder, D143) with a d3d8shot build that has poc_input-style user32 hooks (D3D8SHOT_INPUT=1) and a BM_CLICK on the terms box's "I Agree" (the dialog's own input, D69), so any builder can take a retail reference shot or draw dump on the same replay. From LIGHT's `.work/wt/light/.work/light/` (agree.py, build_d3d8in.py, cpoc_retail.py, cmp2.py / cmp3.py) | user |
| D191 | 2026-11-04 | P-QUIT-2 approved: `clientpoc.py replay` prints whether the client exited and when (antprox.out's "Client exited" line against the last input's time), as `run` does | user |
| D192 | 2026-11-04 | P-CGP-1 approved: objmatch's D100 range round drops a survivor the object's own exact functions contradict (their relocated calls to the symbol reach other addresses only), so two same-bytes COMDATs of one object no longer both propose one address; with it ui_cpit 0x584110 / 0x5845A0 take the client's Create_Peek (0x546510). The one loss, avatar 0x780AC0 (ColorizationHalfStruct::operator=) moving to the shared 0x62A5D0 that the exact `vector<ColorizationRegionStruct>::insert` 0x62A0A0 calls, is accepted | user |
| D193 | 2026-11-05 | P-CS1-1 approved, option (a): a byte-identical linker-folded COMDAT that two symbols claim (objmatch.short_known, D188 short pairs) is credited to every file that proves the address instead of being dropped; then avatar.h's inline `CharacterViewAvatarClass::Get_Desc()` lands, making ui_avatr 0x559350 / 0x559490 exact without losing ui_avatar_cust's 0x551D20. | user |
| D194 | 2026-11-05 | P-CS4-1 approved, option (a): D193's folded-COMDAT test (objmatch `body_sig`) also applies in D166's caller tie-break (`caller_tiebreak`'s by_addr check), so a byte-identical linker-folded body that several symbols propose (lookup_table's four Create_NEW at 0x4EE9F0) is credited instead of dropped; a narrow tool change with a full verify. | user |
| D195 | 2026-11-05 | P-AR2-1 approved: `tools/re/unref.py` lists, per app file, the client function starts in the file's range with no call / thunk reference in .text and no .rdata (vtable) reference that are not yet in the tree (promoted from `.work/ar2/unref.py` / `vt.py`): unreferenced members VC6 auto-inlines into callers, the lever that decides which nested helpers the client calls out of line (avatar.cpp, AR2: 18 found, 16 exact, +31). | user |
| D196 | 2026-11-05 | objmatch's D114(b) range widening is chained: each COMDAT a file is credited with widens the range the next one is measured from, until it stops growing (same holder and D183 nearest-holder conditions). Cause (SC4): ui_ship_cust.cpp's `<string>` initialiser 0x620CA0 (`std::ctype<unsigned short>::id`, guard 0xC416FC) sits after more than 0x1000 of the file's map / MemberCallback copies, so the unwidened range stopped at 0x620640 and the pair was lost when ui_shipcust's false match went (PR #163's vc6-verify). Measured on the run branch: app +85, ww3d2 +7 shared, 0 lost, replay 0; 'tie-break by callers' 433 -> 171 (the same pairs credited by the range first). Narrowed by SC4 (wt/sc4 00c32265): the chain runs only upwards, through COMDATs the object alone is exact at (the full chain lost ui_shipcust's 0x620CA0 / 0x628E40 on master). The false pair ui_shipcust 0x620CA0 is a decided loss in accepted-corrections.json (PR #164). Order: #164, then #163 (its 12 moves by `/accept-d66`), then the objmatch PR from the new master | user |
| D197 | 2026-11-06 | P-ST1-1 accepted: ui_starbase 0x648380 moving to 0x646120 is a D66 non-loss (the kind of (vi)). The two are the client's byte-identical copies of `std::ctype<unsigned short>::id`'s guarded initialiser in one object; ours compiles one and D100 credits it to whichever copy the file's range reaches first. `.work/st1/helpers_640CC0.patch` is applied as it stands (+10) and the rest of ui_starbase.cpp may proceed. The entry in accepted-corrections.json lands first (PR #169). Refuted by run 2026-11-18 (SG, S2): 0x646120 and 0x648380 close two separate client objects (CRT entries 418 / 419: the symbol chat menu and the lights panel), now unknown_644e50.cpp and unknown_646170.cpp, each credited its own guard; the entries are deleted | user |
| D198 | 2026-11-06 | Names for the assert and message objects. The client's (NAME 5, each pushes the string to its WWPROFILE): reporters 0x4BBED0 / 0x4BC000 / 0x4BC130 / 0x4BC260 / 0x4BC460 / 0x4BC5A0 = `Message_Debug` / `_Info` / `_Warn` / `_Error` / `_Stat` / `_Common`. Chosen (NAME 2; the client's are not recoverable from it: no __FILE__, no label, no RTTI): `Message_Critical` 0x4BC3A0 (level 0x20; no caller, no label), `G_Assert_Report` 0x4E9410, `Fail_If_Report` 0x4E9450, `g_assert.h/.cpp`, `message.h/.cpp`, `message_filter / _record / _server.cpp`, `MessageRecordClass`, `MessageFilterClass`, `MessageServerProtocolClass`, `MessageServerProtocolEntryStruct`. `unknown_new.cpp` stays. A real name found later is one more scripted rename | user |
| D199 | 2026-11-06 | P-EA1-2, the user: client.exe 249f8524 stays the matching target, recorded as what it is: EA's final client 82663b2f (same size, `.text` and PE stamp identical) with 720 bytes of Net-7's URL edits in `.data`, 0xB84710-0xBA013F (`auth.east.ea.com,auth.west.ea.com,www.ea.com` -> `play.net-7.org`, the store / manual / support links). No function's bytes differ. The project began against Net-7's copy and continues against it, so the tree keeps those strings. | user |
| D200 | 2026-11-06 | P-EA1-1 (a), the user: `C:\\EnBDevelopment\\ClientPOC_EA` (`Data`, `release`, EA's final set only, local, never committed) beside `ClientPOC`, which stays as it is. `clientpoc.py run|replay --ea --instance NAME` uses its Data and DLLs; the exe stays the POC build, `--exe`'s or `--retail`'s. Its `release\\client.exe` is EA's 82663b2f, kept as data, not run by the tool. | user |
| D201 | 2026-11-06 | P-AU1-1, the user: keep the data audit as a tool, `tools/re/datacmp.py`, but it does **not** run once per run: it is run when wanted. | user |
| D202 | 2026-11-06 | P-LAND-1, the user: batched landing moves into `wt.py` (one verify over several branches), `tools/agy/rebase_gen.sh`'s importer calls get `--lock-wait`, and a batch whose only losses are D66 moves and shared holders lands when `lost outright` is empty (the merge still waits for the maintainer's `/accept-d66`). | user |
| D203 | 2026-11-07 | P-RS1-1, the user: "if 0x7B7EF0 is a miss, it's a miss": a pair that holds only with the exact text of headers other work must edit is a near miss, not a pair to protect. nav_list_builder's 0x7B7EF0 and its two vector destructors 0x7B8ED0 / 0x7B8F10 are dropped: their loss is accepted under D66 (named in the commit, `--accept` in the heartbeat) and they go to attempts.csv. Builders never work around other code to keep a pair won earlier; the aim is both changes exact at once. | user |
| D204 | 2026-11-07 | P-CM1-2, the user: yes: the six local stand-in CameraManagerClass declarations (co, cpacket, ctrngadg, sclient, ui_cpit, ui_verb) move to camera_manager.h, one file per verify. | user |
| D205 | 2026-11-07 | P-CM1-1, the user: yes: sclient.cpp's `Unknown_79B9E0()` becomes `CameraModuleClass::Get_Signal_Map()` from cammod.h, with a verify; nav_list_builder's header text no longer binds it (D203). | user |
| D206 | 2026-11-07 | P-KV1-1 and P-KV1-2, the user: yes to both: DeltaChildVisitorClass becomes KVEncoderClass, with the client's slots (vtable 0xAEB6B8: +0x08 Accel, +0x0C Matrix3D, +0x10 Vector3, +0x14 / +0x18 per frame), when aux_roots is next repadded. | user |
| D207 | 2026-11-07 | P-GR2-1, the user: yes: clientpoc.py's `exit_report` clears `killed` when it breaks on antprox.out's "Client exited" (Python, `/verify-approved`). | user |
| D208 | 2026-11-07 | P-GD1-1, the user: rename Unknown_674260Class to `UIBackGadget` now (a second string may never come): a Haiku builder first searches briefly for better evidence (strings, RTTI, asserts near vtable 0xAFB5F4); its name wins if it finds one. | user |
| D209 | 2026-11-07 | P-IR2-1, the user: measure first whether D100's range counting an object's short initialisers at known addresses gains pairs anywhere besides inv_render's 0x68FAE0 (a full verify on a quiet tree, pairs_cmp, like D88 / D100). If it does, propose the rule change; if not, accept 0x68FAE0's loss under D66, move 0x68FB60 / 0x68FC80 to inv_trade_render.cpp, and work out how to make 0x68FAE0 exact there too. Resolved by D212 (2026-11-08): the range widened over static initialisers, 0x68FAE0's loss accepted, the three functions moved to inv_trade_render.cpp. | user |
| D210 | 2026-11-07 | P-GD3-1, the user: rename 0x674C10's class (0x68 bytes, vtable 0xAFB7AC; derived from UIBackGadget like MovableUIBackGadget, GN1) from UIBackGadgetClass to `BoundedUIBackGadget` (NAME 2: it answers the pointer only inside its back_tl / back_br rectangle). | user |
| D211 | 2026-11-07 | The user (docs/pipeline-plan.md, agreed 2026-11-07; carried out run 2026-11-07b): the EA freeze. The EA-derived libraries (ww3d2, wwlib, wwmath, wwdebug, wwsaveload, wwaudio, wwshade, binkmovie, libs/wwonline) are plain source: edit them directly. Each E&B change to an EA-derived file is described in the file's one end-of-file block of `// EnB:` entries (conventions.md), never inline above code; the banner line under EA's copyright reads "Modified for the Earth & Beyond client reconstruction: each change is recorded at the end of this file." PATCHES, APPENDS, NEW_FILES, EXTRA_FILES, annotations.py and importer.py's plan / assemble / add / replay / refine are retired, as are addpatch.py, mkspec.py and the EA-copy swap tools; the bytematch evidence is reference only. EA's copies (C:\EnBDevelopment\EA) and imports.json's copy / best / merged stay as provenance. Preceded by a final refine pass that kept nothing (its 3 ww3d2 proposals were single-file artifacts). | user; done 952f432f (202 files, 1,012 entries), 323f258d (machinery); full verify 0 gained, 0 lost |
| D212 | 2026-11-08 | P-IR3-1, the user: as recommended: (a') objmatch's range widened over an object's located static initialisers, narrowed as V7d (D80 amended; fb07b848, +35, 0 lost), and (b) 0x68FAE0's loss accepted under D66 with 0x68FB60 / 0x68FC50 / 0x68FC80 moved to inv_trade_render.cpp (e98a6fce; accepted-corrections.json as D209) | user |
| D213 | 2026-11-08 | P-CW1-1, the user: in objmatch's range round, of several symbols proposing one address the one with strictly the strongest evidence is credited (the client's self name or an exact function's call / reference first, then calls into the object's own range), and a proposer whose call into its own object lands on other bytes is refuted; a remaining tie still drops all (9c6cac86, f69ae7e4) | user |
| D214 | 2026-11-08 | P-CW1-2, the user: clienttest traces the chat lines at the real SClient 0x74D990's call of 0x563760 (a `#define` seam in sclient's wrapper) instead of a stub of 0x74D990; the real function lands, both stand-ins go (a2d280d1) | user |
| D215 | 2026-11-08 | P-CW1-3, the user: UIChatPanelClass -> ChatPanelInterface, UIChatIntClass -> ChatWindowInterface everywhere (the client's MemberCallback RTTI, 0xB7D308 / 0xB7D408; af0f630d) | user |
| D216 | 2026-11-08 | P-API-5 (b) again, the user: one single Batch API round (claude-opus-5-5) on the $67 left: today's NOT EXACT functions not sent on 11-01 plus the re-runs RT1's re-test justified, each with its clue (`variants.py pick --exclude-sent / --add`, `build --clues`); results applied by builders through verify / pairs_cmp (D66). b1108: 313 requests, $35.76 | user |
| D217 | 2026-11-08 | P-SC1-1, the user: accept the loss of 0x752170 (UnknownB00A00Type's copy constructor, byte-identical at 0x499720 / 0x661D70 / 0x752170, held by aux_roots only through the range tie-break) and land SC1's placement of Player's aux tree in sclient.cpp (D137 interim; 0x7551D0 / 0x753C60 exact). Recorded in accepted-corrections.json (PR #179). It returns when sclient's 0x751BE0 is exact. 0x752170 pairs again (run 2026-11-08d, SC2 43ae9d86: 0x751BE0 exact). | user |
| D218 | 2026-11-09 | P-IP1-1, the user: as recommended: shared headers make UISlotInfoItem = InvDataClass and UISlotInfoItemUnknown54Class = InvDataPeekClass; ui_item_examination and inv_render move onto the real classes (0x521B80 pairs through the tie-break until then). Not yet carried out. | user |
| D219 | 2026-11-09 | P-IP1-2, the user: as recommended: merge ItemTemplateInfoClass into ItemBaseInfoClass (pkitemba.h); client_item_property_builder.cpp treats them as one class (attribute ids 1-37, flags at +0x58). Not yet carried out. | user |
| D220 | 2026-11-09 | P-IB2-2, the user: no, as recommended: ui_mfd keeps the client's two-layer find; 0x5BF350 stays not exact rather than gained by a one-layer form the client does not have. | user |
| D221 | 2026-11-09 | P-FN1-1, the user: no for now, as recommended: no FontSys sub-object for +0x2B4..+0x2CC on access patterns alone; revisit once 0x6CE4E0 and 0x6CD6F0 are exact (0x6CD180 is, FN2). The user put both at the top of §4 for the next session. | user |
| D222 | 2026-11-09 | P-XR2-1, the user: instead of the hand-cut msxml3.tlh / .tli, VC6's whole #import output of msxml.dll, MSXML 2.0's type library, extracted from the Windows XP SP3 ISO's I386\MSXML.DL_ (8.00.7002.0; the DLL stays in `.work/msxml/xp_sp3/`, never in the tree): app/client/msxml.tlh / .tli, namespace MSXML. The client's .rdata holds this library's DOMDocument CLSID 2933BF90 (0xBA0F90) and IIDs 2933BF80 / 81 / 82 / 83 / 8B and none of MSXML 3.0's; the hand-cut header had compiled msxml3's DOMDocument CLSID F6D90F11 (a functional difference pairs cannot see). verify: app 0 gained, 0 lost against HEAD (0x5FA5F0 kept); linkgate passed; the object holds 2933BF90. Scripts `.work/msxml/`. | user |
| D223 | 2026-11-10 | The workflow review, the user: (a) the traps of workflow.md §3 are rewritten on their own branch (stale bullets deleted, repeats merged, §3.1 and §3.3 split into a part read up front and a part looked up by symptom, coordinator-only bullets moved to the coordinator-pacing skill); (b) superseded and amended rows of this table are marked in place, no archive split, no id renumbered or removed; (c) a **lander** subagent on Sonnet (`.claude/agents/lander.md`) runs `wt.py bring-over` for the coordinator and returns one line per branch; (d) not adopted: Claude Managed Agents' multiagent orchestration and Claude Code's advisor (no trial) | (a) an app builder's startup set had grown to about 260 KB against the 43 KB builders.md stated; (b) 187 of 225 ids are cited in live docs, tools or source and nobody reads the table whole, so pruning saves nothing and marking keeps a followed citation true; (c) the last five runs logged about 25 bring-over refusals and 15 builder resumes in the coordinator's context, which costs about six times a builder's per hour; (d) Managed Agents run in a hosted sandbox at API rates and cannot reach the VM pool or the worktrees; an advisor call re-reads the builder's whole transcript, the pairs check already does its "before done" review, and D89's limits could not be enforced on it |
| D224 | 2026-11-10 | The user, after the audit of this table: (a) D7's trigger (not-exact.md past 400; 742 entries) revisited: E&B's own code stays held to byte-exactness and the work continues toward it; (b) P-API-5 is closed: its pilot (D163 (a)) and the Batch API rounds (D184, D185, D216) were run; Batch variant rounds are the use of the API credit, the next one when about 300 new not-exact functions have gathered since the last; (c) rows without a Why cell (D188, D189, D193-D195, D199-D210) record "user"; D199 no longer cites D1 | user |
| D225 | 2026-11-10 | The user: the usage week 2026-11-10 to 2026-11-17 spends one Fable usage reset (Fable is capped at 50 % of the week; the reset subtracts the Fable usage), planned in [week-plan-2026-11-10.md](archive/week-plan-2026-11-10.md): (a) sessions 1-4 run the coordinator and the reasoning builders (analysis, class layouts, shared headers, first drafts, stuck functions, the quality pass) on Fable until its 50 points are spent, then the reset, then sessions 5-14 on Opus as builders.md §4 says, about 100 points; a second, unrefunded Fable batch only if the user says so at a review; (b) for the week this sets aside D96 (the coordinator's model) and D72's Fable row; D89's count limits (two prior Opus rounds, 8 forms, 4 functions per session) and D97's one Fable builder at a time are lifted while the first 50 points are spent, the ban on register-only and order-only residues stays; (c) no measuring run: D93's result is extended to Fable and the rates are read from the heartbeats; (d) subscription only; (e) guide for the split: 60 % new app code, 15 % stuck work, 15 % quality, 10 % libraries and tools | user |
| D226 | 2026-11-10 | The user: (a) D189 (b) is not adopted: no source-order tie-break in objmatch (the 2026-11-10 order test held for own functions, 349 of 353 groups, and not for inline COMDATs; `.work/audit/ordertest.py` stays as the record); (b) two more subagents on Sonnet beside the lander (D223 (c)): the **checker** (`.claude/agents/checker.md`: D182's harness check and one POC run or replay, one line per program) and the **doc-filer** (`.claude/agents/doc-filer.md`: builders' traps, proposals and leftovers into workflow.md §3 and progress.md §3 / §4, then docs_check); the log entry stays the coordinator's | user |
| D227 | 2026-11-11 | P-CO-1, the user: yes: `wt.py bring-over` accepts a pad retune's change to tools/re/auxroots.py and aux_roots_send.h as its own and commits them with the landing, instead of refusing with "regenerating changed other files as well" (three of fourteen landings of run 2026-11-10b needed a repair builder for it). Tools change (Python, the maintainer's `/verify-approved`). Carried out (57492b43, PR #190). | user |
| D228 | 2026-11-11 | P-R2-1, the user: yes: `sendpad.py` takes its watch set from the onto-branch's ledger when HEAD is a `wt.py rebase` record commit (after a rebase HEAD's ledger has already recorded the loss, and sendpad printed a wrong window: 44 against the true 46..53). Tools change (Python). Carried out (3b6b265c, PR #190). | user |
| D229 | 2026-11-11 | P-L1-3, the user: yes, with the guard: the settings store's 0x7CB2E0 (`ShellExecuteEx`, `MessageBoxA` on failure) is guarded so that unattended it logs instead of showing the box (D69), and then the five callers using local stand-in classes switch to the real class. Not yet carried out. | user |
| D230 | 2026-11-11 | P-M1-3, the user: yes: the eleven layout items of queue-a.md §3 (the mesh interface base, the signal map, the chat panel base, the inventory strip's class, the specials' base, the string utilities, the audio family, the power gadget, the bridge interface, the dynamic window, the combo box) are done one after another before new drafts that use those classes, since each one replaces several files' private views of one class. | user |
| D231 | 2026-11-11 | P-L1-4, the user: yes: D66 kind (viii), an instance held for another object. A template / COMDAT instance whose emitting (inexact) code goes away is not lost when the owning object's file holds it in the same landing; the landing names it as a D66 move (L1's five `map<string,string>` instances 0x6B15E0 / 0x6B1A40 / 0x6B1EC0 / 0x6B1F40 / 0x6B1FC0, now in unknown_6af220.cpp; P-M1-4's KVPairTemplateClass<float> / <bool> pairs move to unknown_445740.cpp the same way). | user |
| D232 | 2026-11-11 | P-VM-2, the user: yes: `pool.py lease` (and `verify --pool`, `appfile.py --pool`) waits in a fair queue at the pool's cap instead of exiting with "pool cap: 7 VMs", and a lease process does not hold `leases.lock` past its own save. Tools change (Python, the maintainer's `/verify-approved`). Carried out (c092eb47, 6f4b76b5, PR #190). | user |
| D233 | 2026-11-11 | P-VM-1, the user: closed, no scheduled rebuild. The build VMs' Windows image expires every 90 days (the current one 2027-01-20); `tools/vc6/setup/New-BuildVM.ps1 -ReplaceBase` (setup-vc6.md §5, 5.5 minutes, same pairs) rebuilds the pool when needed, and the project is likely complete before the first window ends. | user |
| D234 | 2026-11-11 | P-PL1-1, the user: yes, in PR #190: `verify.py --pool` leases its VMs before it takes the importer lock, so a lease waiting in D232's queue no longer holds the lock other verifies need to finish and free their VMs (the other `pool_lease` callers already leased first). Test `tools/test_verify_lease_order.py`. Carried out (PR #190). | user |
| D235 | 2026-11-11 | P-L10-1, the user: accepted in the `RefCountPtr<HAnimClass>` form, the client's: ui_combobox.cpp's 0x57B6E0 (`~RefCountPtr<RenderObjClass>`) becomes ambiguous with the byte-identical `~RefCountPtr<HAnimClass>` the object now also holds (group 0x46BE90; D66 (vi), D119), for 25 functions of 0x578120-0x57BAC0 exact; the raw-pointer form kept 0x57B6E0 but lost the static initialiser 0x57BA80 and 8 exact functions (`docs/attempts/0x57B6E0/`). wt/L10 lands with 0x57B6E0 accepted. | user |
| D236 | 2026-11-11 | The user, on X1's `DeltaItemArrayClass::Get_Size` (the client's FAIL_IF text reads `skills_aux_data->Get_Size()`; adding the member cost five pairs, 0x702240, 0x7045F0, 0x758210, 0x6A4F40, 0x597080, and was reverted): rejecting every loss is starting to limit finding the truly correct forms. Where the client gives evidence for a form, pursue it, then try to regain the lost items with what is known by then. First case: add `Get_Size` and work on the five pairs (the send pad's sweep first: three of them are pad-sensitive). The coordinator's reading, to confirm: such a loss is still named with its evidence in the commit and the handoff, and whether it may land before it is regained is asked per case (D66, D202 unchanged). Not yet carried out. The reading is superseded by D240 (no per-case asking). | user |
| D237 | 2026-11-11 | P-CO-2, the user: yes. An end-to-end test harness for client builds, grown from the POC check (scenarios = input script + log-event assertions; event-triggered steps aimed at gadget names; injected input tagged in the log; a smoke set per landing, required of every landing that retires a stand-in; back-buffer shots on events). Its own item in the next run (§4 item 1). Not yet carried out. | user |
| D238 | 2026-11-11 | P-L13-3, the user: yes. The importer lock becomes first-come (run 2026-11-11: verifies waited 30-50 minutes with six builders and report.py gave up for five; D234 freed the waiting verify's VM but not the starvation). §4 item 1. Not yet carried out. | user |
| D239 | 2026-11-11 | The user approved the renames and retypes as stated: P-L11-1 (ItemBaseInfoClass -> ItemInfoClass, amends D219), P-L11-2 (ItemInfoEnum's 38 values, `int iteminfo` retyped), P-L9-1 (UIMeshClass::Unknown_5B8B40 -> Get_Sub_Object_By_Name), P-L12-1 (a type-aware slot rename tool), then with it P-L12-2 (GadgetClass +0x08..+0x1C to gadget pointers) and P-L12-4 (retire the private GadgetClass views per file), P-L12-3 (rename InterfaceDeactivationGadgetClass, a general rectangle gadget), P-L13-2 (ui_manu.cpp onto gadget.h / unknown_7e7e70.h, rename UIManuCheckButtonClass). Before the next rows' files build on the old names (§4 item 1). Not yet carried out. | user |
| D240 | 2026-11-11 | D236's reading, the user: (b), with guards, because past pair gains look partly like false positives (matches held by a form that is not the client's). The hard rule becomes "no unexplained losses" (CLAUDE.md amended): (1) a form backed by client.exe's own evidence (a string or assert text, RTTI, a symbol, a byte pattern) may land with its losses without asking, the commit naming the evidence; (2) each lost address gets an `accepted-corrections.json` entry (`"decision": "D240"`, `moved_to` null, the note naming the form and its evidence), committed on the run branch before the landing (bring-over has no accept flag), and deleted when the address is regained: those entries are the owed-regain queue; (3) any loss neither D66's nor (1)'s still waits for the user (amended by D246, 2026-11-12: it is the coordinator's within D246 (b)'s valve). D66 and D202 otherwise unchanged. With it, the measurement of false positives (§4 item 1, the match audit). | user |
| D241 | 2026-11-12 | The user approved P-R1-1: ui_radio_main 0x5E9410 stays recorded as a D240 loss for D239's P-L9-1 (the interim forwarder removed from ui_mesh.h; ui_option_quit 0x5CE830 comes back with it), so wt/R1 may land. Regained when wt/R1 landed on run 2026-11-12 (after its rebase 0x5E9410 matched again); the entry was deleted. | user |
| D242 | 2026-11-12 | The user approved the two library crediting rules of C1's classification: P-C1-1, an objmatch tie-break beside D80 / D100 / D115 that assigns the candidates of a `multiple` in object order when all are functions of one object and their client addresses lie in that object's range, **for the object's own functions only, not inline COMDATs** (D189 (b)'s order test of 2026-11-10: 349 of 353 own groups, 608 of 700 inline ones); P-C1-2, `_$E` static initialisers and their atexit stubs credited by their position in the CRT initialiser table 0xB6C000-0xB6D700 (amends D94 (b): the names stay unused, the position is the proof). Pairs compared before and after. | user |
| D243 | 2026-11-12 | The user approved the renames as stated: P-G2-1 (`ClientClass::Unknown_18` -> `As_Space_Client`), P-CP2-1 (`Unknown_BE67B8` -> `fontDatabase`), P-M1b-1 (`Unknown763E00Class` -> `RSLRegistryClass`), P-L18-2 (AmbientSoundManager / BridgeSoundManager to the D24 `...Class` style, after wt/L18 lands), P-L14-2 (ClientItemPropertySpecialClass's Unknown members from the callers of slot +0x08). In series on a quiet tree (week plan session 4). | user |
| D244 | 2026-11-12 | The user approved P-H1-1 (udpreplay as a third program of linkgate.py) and P-T1-1 (the checker's definition gains the e2e check). | user |
| D245 | 2026-11-12 | The week's plan revised at the review after Fable reached its cap in session 3 (amends D225; docs/archive/week-plan-2026-11-10.md): sessions 4-14 run an Opus coordinator with a floor and a cap on the meter per session; Fable is rationed to 6 unrefunded points, builders only (layout b-9, at most two class-lever builders on Sunday, one for a blocker that stopped two Opus builders), 400k tokens each; the leftover packets W6 and W8-W14 are parked; the libraries get one tools builder instead of session 11. | user |
| D246 | 2026-11-12 | The user: who decides. Byte-exactness of client.exe stays the goal; the earlier worries (agents looping on one function, or trading many exact pairs for their own item) did not come true, and since the doc-filer (D226) every builder proposal reached §3 (5 open items on 2026-11-10, 31 on 2026-11-11). (a) **The coordinator decides**, without asking, whatever client.exe's evidence, the verify or a measurement can settle: names, renames and retypes (A2), class layouts, placements and file splits (D137, evidence on both sides included: pick one, mark it provisional, list it), D66's kinds, D240's losses, crediting and tie-break rules backed by a quiet-tree measurement, harness and test design, changes to the project's own tools (the PR's `/verify-approved` and `/accept-d66` stay the maintainer's gates, D157 / D202), scheduling and parking. (b) **The valve, for a loss with no client evidence:** the coordinator may land it when the landing gains more pairs than it loses, with at most 5 such addresses per landing and 40 open in all, after one regain round; each gets an `accepted-corrections.json` entry (`"decision": "D246"`, `moved_to` null) and joins the regain queue. Past the valve the branch stays unlanded and is listed in §3, and the run goes on. (c) **A builder decides** inside its item what the item's evidence settles (names, types, forms, D66 kinds, D240 forms, placements in its own files) and lists each call in its report; what reaches past the item (a shared header, another builder's file, a tool, a rule) is a proposal to the coordinator. (d) **The user decides only:** inputs from outside the original app tree (SDKs, DLLs, data sets, VMs, credits, models and the week's plan), safety (D69), what reaches `master` (D148, D157), licence and publication, changes to CLAUDE.md's hard rules or to this row, and what (b) stops. A question about the client itself may be put to the user at any time, never as a blocker. (e) **Records:** a call that makes a rule gets a row here with `coordinator (D246)`; a case call (a rename, a loss, a placement) goes in the run's log entry under `Calls` and in its own home (conventions.md, accepted-corrections.json, §4's placements), with no row. §3 holds only (d)'s items; the doc-filer returns builders' proposals to the coordinator and no longer files them. (f) **Parking:** a function not exact after two builder rounds is parked (§4, attempts.csv) and not relaunched until new evidence or a new lever turns up. Amends D66, D119, D137, D226, D240 and CLAUDE.md's "Decisions are the user's". | user |
| D247 | 2026-11-12 | A change to a header that more than one library includes (wwlib's, sgistl's, a shared app header) is verified on every library that includes it, not only the builder's own: run 2026-11-12 found wwdebug 0x9EBF20 (wwprofile's Log_Intermediate) lost since an app-only verify of FastAllocator.h's inline getters, hidden by wwdebug's stale ledger until a full verify; regained by a friend declaration in place of the getters. Builders' briefs and workflow.md §3.4 say so. | coordinator (D246) |
| D248 | 2026-11-14 | The user: the 'POC' concept is retired. What was the proof-of-concept client (D179) is the client build plus a stand-in layer for what is not rebuilt yet (the generated stand-ins and the hand ones in programs/clientpoc, stubs/); the layer stays until it is empty and is the progress measure (stand-ins hit per scenario). The exe carries no test code: input, the cursor guard and the stand-in marker are the d3d8shot proxy's (tools/harness/d3d8shot.c), which drives the retail client the same way, so one scenario can run against both. The e2e set (D237) runs in one client session and advances on events, never on a timed wait where an event exists; a second crash at the same place ends the run. The names (`clientpoc`, `ClientPOC\`, `--program clientpoc`) stay until the stand-in count nears zero. In build terms: a generated .dsw with `main.dsp` holding only the original sources and a second exe project for the stand-in build (section 4, Tools). | user |
| D249 | 2026-11-14 | The user (D69, registry): harness runs do not let the client register BrowserEngine.dll. The client calls that DLL's `DllRegisterServer` at every start (ww3d2 dx8webbrowser.cpp, DX8WebBrowser::Initialize: LoadLibrary, GetProcAddress, the call, then CreateInstance); the keys are the DLL's own, not client.exe's (its ATL script: HKCR CLSID {2B2CC8B0-2DC0-48c6-B6FD-C07820A6477E} with InprocServer32 = the registering copy's path, BrowserEngine.FEBrowserEngine2 / .1, its type library), so D69's "keys in client.exe" does not cover them. On this machine the class is registered machine-wide in the 32-bit view (HKLM\SOFTWARE\Classes\WOW6432Node\CLSID) at the install's DLL, with no per-user copy: the unelevated runs had not changed it, but an elevated one would repoint it at an instance folder. The d3d8shot proxy therefore gives the client's GetProcAddress(.., "DllRegisterServer") a function that does nothing and returns S_OK (`D3D8SHOT_NOREGISTER=1`, set by clientpoc.py's `Inst.use_proxy` for every run, `clientpoc.py run` included: the proxy is now always beside the exe); the in-game browser still opens through the existing registration, which means it loads the install's copy of the DLL. The client's code is unchanged. | user |
| D250 | 2026-11-15 | coordinator (D246), call C21: a `jmp` to a short function from an unwind funclet of an EXACT parent, where the object's funclet for the same unwind state matches the client's byte for byte, is call evidence for D188's short_known (kind `funclet`; priority call > funclet > vptr > vtable). tools/re/objmatch.py `USE_FUNCLET_CALLS`, test in tools/re/test_objmatch.py. Measured: +514 pairs at 61 addresses (mostly shared COMDAT destructor copies), one loss (aux_roots 0x706AF0, D240, regained by a name swap). Funclet evidence for non-short tied bodies (D166) is a Tools item, not yet a rule. |
| D251 | 2026-11-15 | coordinator (D246), call C24: objmatch's object_order (D242) cuts an own function's survivors to its object's range before grouping (unclaimed addresses only; COMDATs keep all candidates). tools/re/objmatch.py `USE_ORDER_IN_RANGE`, tests in tools/test_objmatch_d242.py. Measured +32 pairs, 0 lost (sclient, co_data, galaxy_map, faction_and_reputation, xtime, dx8renderer, motchan, pointgr, sound3dhandle). |
| D252 | 2026-11-15 | coordinator (D246), call C44: the levers for the inline-budget and frame classes found by session 10 are workflow.md §3.1.2 rows that `attempts.py check --lever` can cite: value-class copy (inline budget: user-written copy ctor / operator= on a class whose implicit copy is bitwise, where the client stores constants as immediates and calls `_Tidy` out of line), value copy (frame: by-value Matrix3D / Vector3 copies whose dead stores VC6 removed) and block shape (frame: a temporary as a named local, an early return as an if-block, an inline callee's `?:` as if / return). A function parked before them may be retried once under the row. |
| D253 | 2026-11-15 | The user (input from outside the tree): the harness runs the frozen antprox 1.0.0 release (`C:\EnBDevelopment\AntaresProxy\releases\antprox-1.0.0-win-x64\antprox.exe`, AntaresProxy 22ebc7a, tag v1.0.0; SHA-256 in that folder's SHA256SUMS-1.0.0.txt), not the dev publish path every AntaresProxy publish overwrites; `ANTPROX_EXE` selects another build on purpose. First e2e on it: 25 / 25. |
| D254 | 2026-11-16 | coordinator (D246), call C10 (run 2026-11-15b; C35 of run 2026-11-15): D250's funclet evidence breaks D166 ties of non-short bodies. A `multiple` function whose own symbol is reached at exactly one client address by a matching unwind funclet of an EXACT function (D250's funclet_targets) is credited there when that address is one of its survivors; the round runs last among the tie rules and its credits never widen object ranges (placed inside the D80 rounds it widened ranges with linker-placed COMDATs and cost 9 neighbouring pairs). tools/re/objmatch.py `USE_FUNCLET_TIES`, test `FuncletTies` in tools/re/test_objmatch.py. Measured: +423 pairs at 74 addresses (408 shared COMDAT copies: ~basic_string<char> 0x42A6C0, RefCountPtr and vector destructors), 0 lost. |
| D255 | 2026-11-16 | coordinator (D246), calls C8 / C19 (run 2026-11-16, CR3 / CR4): D188's short_known takes a third evidence kind, `pushed`: a DIR32 relocation in an EXACT function to an external function symbol (COFF type 0x20; not a vtable, not `_$E`), paired with the client's immediate at the same offset (thunks resolved, target in .text); the short must still fullmatch there and pass D80's break_tie. Priority call > funclet > pushed > vptr > vtable. Its tie round (USE_PUSHED_TIES) credits a `multiple` body when pushed references reach exactly one survivor (flag pushed_tie, no range widening, as D254). A 1-byte shared COMDAT pushed by many initialisers at one address (0x42B320 ctype<G>::id, 568 pairs) is credited to every holder, as D183 / D193. tools/re/objmatch.py `pushed_form`, `pushed_targets`, USE_PUSHED_CALLS, USE_PUSHED_TIES; tests PushedEvidence, PushedTies. Measured +727 and +121, 0 lost. |
| D256 | 2026-11-16 | coordinator (D246), calls C10 / C16 (run 2026-11-16, CR2 / CR5): D250 / D254's funclet evidence extended by client.exe's own funclet bytes: a NOT EXACT parent's FuncInfo located by its self-named address's EH prologue or by the single client FuncInfo its whole unwind map matches, narrowed when several match to the one whose stub push lies between the parent's nearest exact own functions in object order (D242), else none (USE_FUNCLET_NOTEXACT, USE_FUNCLET_PLACED); linker-folded non-short bodies credited to every symbol (USE_FUNCLET_FOLDED, D193's sibling); several reaches: each object takes the address its own funclets reach, as a fallback only (USE_FUNCLET_OWN); a reach at an address self-named with another function dropped among several (USE_FUNCLET_NAMED). Never by source `// @0x` markers. Measured +134 and +3, 0 lost. |
| D257 | 2026-11-16 | coordinator (D246), calls C11 / C17 / C24 (run 2026-11-16, CR1 / CR6 / CR7): object order (D242 / D251) places own functions the bytes only confirm: the gap between two consecutive exact own functions aligned one to one with the client's verified starts (counts equal, padding only, each start fullmatching, unclaimed, D80 not contradicting: USE_SHORT_ORDER, and gaps holding `multiple` functions: USE_GAP_ORDER); an object's edges the same way before its first and after its last exact own function, a start two symbols would take dropped (USE_EDGE_ORDER). One call-tie rule (USE_CALL_TIES): a tie the funclets leave goes to the one unclaimed survivor the object's own exact functions call (counts for the range); after D166, a `multiple` credited at the one survivor the object's own exact REL32 calls reach, then at the single address any object's calls reach (never before D166: it would take D166's range-widening credits). Cross-library call evidence from the previous verify's call map, docs/data/called.json, generated by verify.py (USE_EXTERN_CALLED; no second pass). Measured: CR1 +903, CR6 +88, CR4's call ties +381, CR7's fold +659 on the landed head; 0 lost. |
| D258 | 2026-11-16 | coordinator (D246), call C27 (run 2026-11-16, CR8): link order places COMDATs: a COMDAT left tied (`multiple`, not own code) is credited at its one survivor inside the contribution of an object holding the symbol (from that object's first exact own function to the next object's first, at most RANGE_GAP past its last; USE_CONTRIB_TIES); several holders' contributions holding a copy: the first holder in link order (USE_CONTRIB_FIRST); a `short` COMDAT at the one verified start in its first holder's contribution where it fullmatches, padding follows, nothing claims it and D80 does not contradict (USE_CONTRIB_SHORTS). D189 (b)'s in-object COMDAT order stays unused. tools/re/objmatch.py `contribution_ties`, flag `contrib`; tests ContribTies, ContribShorts. Measured +109, 0 lost. |
| D259 | 2026-11-16 | coordinator (D246), tools session: the generated VC6 workspace (D248). dsp.py writes it from libdefs.py / build.py, git-ignored and regenerated on use, never committed (parallel builders would merge it; a new file is in the next generation). Layout (a written-down guess, docs/build-your-own.md): one configuration `Win32 client_release` for every project (the client's PDB path), the EA libraries a project each, E&B's app one library per app\<folder>, `main` with app\main's two files (faithful: its link lists what is not rebuilt), `clientpoc` compiling app\main's files itself on the same libraries (a failed dependency stops msdev); include paths absolute as build.py's (relative ones changed 10 app objects). The IDE build gives build.py's exact pairs (objmatch, 41,062 = 41,062) and a stand-in client passing the e2e set; build.py / verify.py stay the verify authority, msdev.py is the newcomer's and may deploy the POC | measured |
| D260 | 2026-11-16 | The user: the newcomer's build needs no Python on the host (Windows, Hyper-V and PowerShell are assumed already; Python runs in the VM, which the project controls), and no third-party package is downloaded without the person's yes: each download is listed with its address and the notice "These packages are third-party software, downloaded from the addresses shown. Open-EnB does not distribute them, grants no licence to them, and makes no promise about them. Make sure you have the right to download and use them before you continue." (tools/vc6/setup/EnBSetup.ps1 Confirm-Download; `-AcceptDownloads` only when a person runs it so). Carried out: tools/Build-Client.ps1, New-BuildVM.ps1 without Python | user |
| D261 | 2026-11-16 | The user, away from 2026-11-16 22:30 to 2026-11-20 19:00: the week runs unattended on [week-plan-2026-11-17.md](archive/week-plan-2026-11-17.md). Sessions are started by scheduled tasks (an interactive `claude --remote-control` per session, the launcher in `.work/week-2026-11-17/launcher/`); Opus coordinator and builders, Sonnet helpers, agy builders, no Fable; at most 54 % of the new week by Friday 18:45. **D148 is relaxed until the user's return:** the coordinator merges its own run PR (and the plan's) once `vc6-verify` and the hosted checks are green without anyone's comment; a PR that needs `/verify-approved` or `/accept-d66` stays the user's (agents never post them), is frozen, and the next run stacks on its branch. Every session begins with a recovery step for a predecessor that was cut off. The week plan of 2026-11-10 is archived; its sessions 13 and 14 did not run as written and their items are carried forward (the new plan's §2). The relaxation ends on 2026-11-20 19:00 unless the user renews it | user |
| D262 | 2026-11-17 | coordinator (D246), run 2026-11-17 (CK): objmatch's last phase, `callseq_ties` (USE_CK_CALLSEQ, _NAMED, _DEEP): a not-exact function whose client address is known (the exact functions' calls, D88's self name, or the aligned callers) has its REL32 relocations aligned in order with the client function's outside calls and jumps (equal counts, one address per symbol and back, every D80-known symbol at its address and at least one); a tied or short callee is credited at its aligned target when it fullmatches there, D80 does not contradict it and no other symbol holds it. Evidence: client.exe's call targets. Its credits never widen ranges. +41 pairs, 0 lost (full verify). Object order does not place COMDATs (consecutive COMDAT pairs rise 4661 of 5071 times): no order rule for them. |
| D263 | 2026-11-17 | The user (P-D72-1, proposed by session 0 of the week plan from the week of 2026-11-10's record): D72's model table revised (docs/builders.md §4): no Fable builder, the D89 stuck-function round included, until Fable's cost changes (Fable builders 33-39 pairs a point against Opus's 105-150); that round runs on Opus, one round then parked; agy (Gemini 4 Hydrogen) widened to known-pattern new-file rows and files' untried functions; the order of worth (crediting, new files, finishing, harness, levers; names alone ~1-2) goes in the table's note. D225's week paragraph removed. |
| D264 | 2026-11-17 | The user: STL libraries that might fit may be downloaded from public GitHub repositories (into `C:\EnBDevelopment\SDK\stl-candidates\`, recorded in its SOURCES.md, read as untrusted data); a swap into the tree is reported to the user first. Session 1's measure: no swap (SGI 3.0 / 3.2x, STLport 4.5.3) | user |
| D265 | 2026-11-17 | The user (run 2026-11-17b): the progress card charges each inter-function alignment fill run (0xCC / 0x90 / 0x00 from a function's end to the next 16-aligned D27 verified start; zero runs guarded by .reloc; linker regions stay linker) to the state of the function before it, from 2026-11-17 on (docs/data/fill-runs.tsv, `progress.py --fill-table`); history rows before keep the old accounting. Since run 2026-11-18 (D269) the history is rebuilt with the fill charged on every day (FILL_DAY removed) | user |
| D266 | 2026-11-17 | Crediting from client tables and gaps (run 2026-11-17b): a client vtable placed by a vptr store, a located constructor's ??_7 relocations or its own known slots gives its slots' virtuals an address (CK2V); a candidate whose vptr store holds another class's client table is rejected and D54 compares vtable references (VX); short / tied own functions take a gap's edge or the first aligned start after padding between exact neighbours, one symbol per address (EX); a COMDAT tied in the gap between two objects goes to the one holding it (CR3); an exact copy is not credited where D88's self names place its symbol elsewhere (WA). Evidence: client.exe's tables, verified starts, bytes and link order | coordinator (D246) |
| D267 | 2026-11-18 | Crediting from the client's own targets, data and CRT table (run 2026-11-17c): a short or tied function is credited where the names of the client's call / jump targets and absolute references agree with its relocations (CR1 USE_CR1_NAMED_TARGETS); a gap whose short / tied own functions tile the client bytes exactly is credited in object order, and the order rules run again late (CR2 TILING / LATE_ORDER); tied functions are assigned so every data symbol they reference gets one address (CR2 DATA_AGREE; no anchorless group but a closed set of one object's externals); the .CRT$XCU entries and atexit targets are starts for the order rules and the D27 set, globals placed by exact functions go out as `data:` names, and a short `$E` initialiser is credited at the table entry where a global it writes sits at its known address, or at the one entry in its object's window where it fullmatches (CR2 XCU_*, CR4 XCU_SPARSE with a cross-object guard); a tie whose every byte-identical copy is held is credited as a D193 fold at the one same-shape copy the symbol's own object reaches by calls, funclets or its stored vtable's slot (CR5 FOLD_*). Each rule checked by hand on every new credit under 30 (samples otherwise) with no false pair; D27 widened (SX).. Run 2026-11-18 adds: a tied or short function placed by the client rel32 calls of a located not-exact caller of its own object (self name, D188 called, CK located, vtable slot, or the one client function holding all its unique strings; USE_CR6_NAMED_CALLERS / LOCATED / STRING_LOCATED / SHORTS); an initialiser listed in .CRT$XCU placed by the table round before the D100 range round (USE_SG_XCU_FIRST); a plain <string> guard's window running to the next object's exact own function (USE_SG_XCU_OPEN_END, guards only); since run 2026-11-18b a not-exact caller located at the one client function calling all of its exact callees (at least two), byte-identical copies placed by order within their pool, and the caller's EH funclets and DIR32 references as further call streams (two streams never disagree; USE_CR7_CALLEE_LOCATED / POOL_ALIGN / FUNCLETS / ADDR_REFS) | coordinator (D246) |
| D268 | 2026-11-18 | The user: a run whose branch changes `docs/data/accepted-corrections.json` hands that change over at handoff as a second PR holding nothing but that file, from origin/master (`accept-corrections-run-<date>`), which the user merges before the run PR; the run PR's summary names it first. Reason: the verify service reads master's corrections list, never the PR's (D202), so the run PR's losses are judged unaccepted until it lands. `tools/run_branch.py ready` opens it (`corrections` alone); D261's self-merge does not cover it. First applied to PR #214 | user |
| D269 | 2026-11-18 | The user (run 2026-11-18): the progress card's "written in C++" and "byte-exact" are measured over E&B's own code (.text less the runtime / third-party libraries and the linker output), so both reach 100 % with the tree complete; "rebuilt" stays over all of .text; the EH stubs stay linker output (their owners live only in client.exe's FuncInfo maps); the history is rebuilt under the same rule | user; coordinator (D246) for the EH-stub call |
| D270 | 2026-11-18 | The user (run 2026-11-18): the local Net-7 server may be changed for our testing: job missions 425-427 in net7.missions, Joves Fury's job terminal 65 at level 10, SectorManager::GetJobList sending Category % 3 (the client's tabs 0 Combat / 1 Trade / 2 Explore), MySQL tuned (performance_schema off, 32 MB buffer pool), a .wslconfig cap and Docker's default-distro integration off; backups beside each changed file (*.bak-2026-11-18, bin_local/backup-jobs-2026-11-18.sql) | user |
| D271 | 2026-11-19 | The user (run 2026-11-19, session 5, by Remote Control): stuck large functions are the focus. (a) D89's bar on register-only and order-only residues is lifted for functions of every size; D89's per-round limits stay (every form from a stated hypothesis, at most 8 forms a round, batched through tryv2.py, D141's count). (b) A round that cuts a function's mismatched bytes (raises its best attempts.csv score; a first scored round counts) does not count toward parking. (c) The rounds are effort levels, not repeats: round one Opus at medium effort, round two Opus at high; two rounds without progress park the function (D263: no Fable round). Rounds before this decision count together as at most one. `attempts.py`'s LIMIT test implements (a)-(c) (178 -> 0 LIMIT REACHED at the change). (d) Opus-high builders on the five largest parked functions at once: 0x522860, 0x47A2F0, 0x9961E0, 0x470F80, 0x46F120. Amends D89, D246 (f), D263's stuck-function row and CLAUDE.md's parking line | user |
| D272 | 2026-11-19 | The user (run 2026-11-19, session 5): D130 is rescinded. Dead code is allowed when it is the client's: code that spends VC6's inline budget without emitting bytes (an accessor or size read, a find, a type test, an assignment) is a reading of the client's source like any other form, with no per-function cap and no "not the client's" mark, when it is code the client's own classes and helpers support (their real accessors, helpers and members) and the bytes then match. Code no client form supports stays out. The existing `(dead, D130)` marks are reworded at each file's next edit; the match audit stops counting them as a workaround (matchaudit.py's D130 device, a Tools item). Functions parked on D130's cap (0x6FBEF0's 20) are open again | user |
| D273 | 2026-11-19 | The user (run 2026-11-19, session 5): the round limit guards subscription usage, not local compute. D89 (3)'s cap counts the agent's hypothesis batches, not compiles: a round is at most 8 batches, each from a hypothesis written first; inside a batch a local tool may compile and measure any number of variants (use as much of the host and the pool as helps) and returns only a filtered summary (per variant: masked residue, register-masked residue, frame size, score; the best form's region diff). BG5's batching (29 forms in 9 batches, 4 batches gained) is the model. Amends D89 (3), D141 and D271's "at most 8 forms" | user |
| D274 | 2026-11-19 | The user (session 5, after BG7's 34 batches took 0x50F1B0 from 0.37 to 0.95): results matter more than a fixed count; the round limit only guards against spending usage where a return is unlikely. D273's 8 hypothesis batches are a checkpoint, not a stop: past it a builder goes on while its recent batches still cut the masked residue, or while it holds a lead backed by evidence (client bytes, a measured cause, a region with a row-count mismatch); it stops when three batches in a row cut nothing and no such lead is left, and its report states why it went on. The parking rule (D271: two rounds without progress) is unchanged. Amends D273 | user |
| D275 | 2026-11-20 | Stuck work is chosen and reported by the progress card's NOT EXACT bytes, not by the parked list alone (session 6, after the user's question): the card's NOT EXACT figure holds parked functions (attempts status parked), partial ones (rows, rounds left, often never worked as stuck) and NOT EXACT comments it cannot place; a session reports the card's byte-exact and NOT EXACT figures before and after beside the parked list, and takes the largest partial functions as well as the parked ones (`.work/coord/ne_breakdown.py` breaks the figure down). | coordinator (D246) |
| D276 | 2026-11-20 | The pacing memory allowance counts VM startups: when every pool VM already runs, a builder launch adds no VM (its leases wait on the pool's own memory reserve), so a memory allowance of 0 with the whole pool running does not stop a launch the usage allowance permits (session 6, C7). | coordinator (D246) |
| D277 | 2026-11-20 | Budget devices (D272 dead reads, `#pragma auto_inline`, invented inline layers) are removed only where the file stays exact without them, or a near miss compiles to identical code; a device that still holds pairs stays, listed in docs/data/budget-devices.json as budget-held, source unproven; a holding `#pragma auto_inline` is read as a missing source layer or file split, not as budget (session 6, AUD; C45, C49). An invented inline layer or forwarder lands only with client evidence of its own (the client's out-of-line COMDATs it makes the object emit, a single-caller out-of-line call, its slot or copy-in bytes) and is listed there as interim (D137). | coordinator (D246) |
| D278 | 2026-11-20 | A contributor's PR that conflicts with master only in the generated documents (`docs/data/names-review.md`, `docs/data/not-exact.md`) is merged by the verify service itself (`verify_pr.py`: `git merge-tree`, then `names.py` in the verify worktree) and lands with the regenerated files; no rebase is asked for. Any other conflict, and a maintainer's PR, still fails with "rebase". Attempt stashes (`docs/attempts/**.txt\|diff\|patch`) pass verify_pr.py's gate ([github-plan.md](github-plan.md) §4.5.5) | coordinator (D246), at the user's request |
| D279 | 2026-11-21 | The symbol pads are tuned once a run, not at landings. The pairs that are exact only inside a window of co.cpp's `CoSymbolPadType` or sclient.cpp's `SEND_SYMBOL_PAD` are listed in `docs/data/pad-held.json` (nine: co 0x6FB1E0 0x7014B0 0x701D70 0x702240 0x7045F0, sclient 0x701D70 0x702240 0x74D990 0x758210); `pairs_cmp.py` prints their loss as `pad-held`, not as a loss, so no verify, bring-over or PR check refuses for them, no builder or landing sweeps or sets a pad (`wt.py bring-over --sendpad` is off by default), and they take no `accepted-corrections.json` entry during the run. At the handoff the coordinator runs `auxpad.py sweep --lockfree` + `auxpad.py set N` and `sendpad.py --lockfree` once and verifies; a pair then out of every window gets its entry (`"decision": "D279"`, `moved_to` null) until regained. Reason: the pad stands for compiler state the client does not record (declarations that emit no bytes, perhaps the build environment), it moved at 31 landings in the week of 2026-11-13 for nine functions, and it stays needed after every byte is exact. The guard macros and the generator stay as they are for now. The user. |  |  |  |
| D280 | 2026-11-21 | **One client build for all testing** (the user). The client is `python tools/vc6/build.py link --program client` (build/programs/client/client.exe + client.map): every library, no stand-ins, no stubs.lib, no generated-stand-in pass, and the link fails on any unresolved symbol. programs/clientpoc is deleted; tools/harness/clientpoc.py is clientrun.py (same commands); e2e.py, linkgate.py (the client STRICT), wt.py's landing link check, dsp.py / msdev.py and build_client.py all use it. The test programs (clienttest, udpreplay, auxreplay) keep their own stubs. What the harness needs for safety (D69) lives in the d3d8shot proxy, not in the exe: DialogBoxParamA / MessageBoxA log and return IDOK unless D3D8SHOT_DIALOGS=1, first-chance CRASH lines go to d3d8shot.log; the read-only registry is gone (D181: the client writes only its own keys, as retail does). The runtime data folder C:\EnBDevelopment\ClientPOC keeps its name (the user). | stand-ins hid behaviour gaps (one, 0x725AD0, put every positioned effect and its sound at the sector origin); byte matching is per object through verify, not the link, so a strict link costs exactness nothing; a function nobody wrote now fails the link by name |
| D281 | 2026-11-21 | Data relocations are audited, not credited: objmatch masks every relocated field, so an exact function can name the wrong object (a preset, a global, a string). `tools/re/relocaudit.py` compares every exact function's relocation targets with the client's (symbols.json, a derived data map, the client's strings and constants) and lists the differences; its rows are fixed as behaviour bugs (§4), and crediting is unchanged until symbols.json's stale duplicates are cleaned and the fold / deleting-dtor rows are filtered. coordinator (D246) | the galaxy map's opaque planet came from two exact functions with the wrong 2-D preset; on the run head 27 exact functions were flagged, at least 5 of them false |
| D282 | 2026-11-21 | Before a round on a parked or stuck function, check its exact siblings by the same authors (the user): `tools/re/siblings.py ADDR --shape` ranks exact functions by the same method name on another class, file neighbours, shared callees and strings, and lists the shape differences (early return vs nesting, loops, helpers, accessors) the attempts never tried. Compare how each function's early exits leave in the client's bytes before copying a sibling's nesting (a separate `mov [state],-1; jmp dtor` block is a return; a jump into the shared ending is a nested if). An untried sibling form is new evidence under D271. | the original programmers reused their forms (the audio family's Load_INI, the seek effects' Unknown_1C); 273 of 308 parked / blocked functions have an exact sibling |
| D283 | 2026-11-22 | D41 is rescinded (the user: it was decided before its effect was understood). Header `__FILE__` strings and `#include` spellings follow client.exe's evidence like any other form: `docs/data/source-paths.txt` and `asserts.txt` give each header's string per project (relative `..\shared/duration.h`, `.\../packets/pk.h`, absolute with a relative tail `e:\build\beta\G\app\Client\../packets/pk.h`, plain absolute beside its .cpp; one header spelt differently by different projects), which says each project compiled from its own folder with relative `/I` paths. Adopted as one work item (section 4), not file by file: the tools compile from the client's project folder with its relative include paths, then the includes take the client's spellings line-neutrally; measured with `pairs_cmp.py` and landed under D240 / D246 like any evidence-backed form. | no pair depends on the string today (relocations masked; objmatch's tie-breaks and explain.py compare header strings by file name, datacmp.py skips literals), so D41 cost nothing in pairs but leaves .rdata unlike the client's and gives the string locator (CR6) no evidence; relative include folders measurably move pad-sensitive tie-breaks (dsp.py, 2026-11-16), hence one measured item with a pad sweep rather than edits at each file |
| D284 | 2026-11-24 | The user, away from 2026-11-24 22:00 to 2026-11-28 09:00: the week runs unattended on [week-plan-2026-11-24.md](week-plan-2026-11-24.md), as D261 ran the week before. The allowance is spent twice (100 % by Friday 2026-11-27 06:30, the user's reset, 100 % again by Tuesday 2026-12-01 11:59). Models: Opus only while partial or functional work is open; then, on parked, stuck or blocked items, Opus max may be tried, agy Neon should be tried, then Fable high. D261's merging is renewed until 2026-11-28 12:00 (CLAUDE.md): the coordinator merges a run PR `vc6-verify` passed by itself; `/verify-approved` and `/accept-d66` stay the user's. The order of work: behaviour (field-offset, functional), stuck work, the test plan ([test-plan.md](test-plan.md)), the image builder. `tools/re/imagediff.py`'s figure (the retail image's bytes our linked image holds at the same place) is the end goal's measure and is reported at every handoff. Test plan: the baseline store is a private repository of its own, unencrypted; the local Net-7 database may be snapshotted and restored around a test. | the user is away for four days and both allowances are to be spent; behaviour provably the client's comes first (the modernization fork); the image figure is what the end goal is measured by |
| D285 | 2026-11-25 | The user (Remote Control, week plan session 2, 19:40): the escalation order for a function not exact from here on is Opus medium -> Opus high -> agy Neon -> Fable high; the Opus max round of week-plan-2026-11-24.md §2 B is dropped. D271's two Opus rounds stay the first two steps. | user |
| D286 | 2026-11-27 | The user (interactive session, 2026-11-27): more than one build. Beside the one client build (unchanged: verify, the harness, e2e) an **exact build** that matches the original author's object order and link options as closely as the evidence allows: `build.py link --program client-exact` and dsp.py's exact workspace `app\main\exact\main.dsw` (every app object on the link line in retail's order, `/debug /incremental:yes /fixed:no`, retail's PDB path, library order, DDRAW.LIB, long-format Miles import library and resources); its options are free to change toward retail's (D284's freeze is the one client build's). imagediff's second figure masks only what no build can give: Net-7's 11 URL edits (732 bytes of .data, the only difference between the install's 249f8524 and EA's client) and the three link time stamps (the file header's, the debug entry's, the NB10 signature: 12 bytes), so it is the same against either client; the CheckSum (0), `.rsrc` (retail's resources: 8,156 of 8,156 bytes at retail's RVA), the rich header, the PDB path and age stay counted; the first figure stays unmasked. The generators stay: auxroots.py's names are an input (auxroots_names.json), its pad adds no linker symbol, and dsp.py writes the exact project's 761-source order from the ledger | the image figure is the end goal's measure (D284) and the one client build's app.lib, non-incremental link caps it near 1.4 %; the URL edits and the stamps cannot come from any source | user |
| D287 | 2026-11-27 | The user: **"retail" is either client.exe image, and both are accepted**: the Net-7-era install's (`249f8524…51c4`, the tools' default copy) and EA's shipped one (`82663b2f…7562`, `C:\EnBDevelopment\ClientPOC_EA`). They are byte for byte the same except 11 `.data` ranges (732 bytes, 720 of them different) where Net-7 replaced EA's URL and host strings (binary.md's table, `clientimage.RETAIL_DIFFERENCES`); code, headers, `.rdata` and `.rsrc` are identical, so addresses and matches hold in both. The tools accept either hash (clientimage, auxextract, pseudocode, imagediff); a byte comparison that reaches the 732 bytes masks them (imagediff's masked figure, D286). Widens D199 (249f8524 the one matching target): both are now targets, 249f8524 stays the default copy. Not a question for the user again: an agent that finds a third hash asks; one that wonders which of the two is meant takes either | the user's word; the byte comparison of the two images (2026-11-27) | user |
| D288 | 2026-11-27 | The user: **a name the thunk order gives is NAME 5** on D56's scale, whatever its confidence, and the tag carries the confidence: `// NAME 5: thunk order A, binary.md 5.11` (A / B / C of `docs/data/class-renames.tsv`; a per-slot name carries its grade, `confirmed` or `probable`, the same way). No sixth score and no 5 / 4 split by grade (the session's proposal, declined). conventions.md's name-certainty paragraph, `names.py` and names-review.md follow | retail's decorated name hashing into its slot of LINK's thunk table is the client's own evidence, as RTTI or an assert string is; the confidence stays visible in the tag | user |
| D289 | 2026-11-27 | The user: **a file with an unknown or address name that holds a class the thunk order named is renamed after that class**, by the client's own convention for the folder (packets: `pk` + the family's stem as pkjoblist / pktask / pkupdate, `pkge` + the family's words in full in gameedit, as pkgelogin / pkgeremove (the user, 2026-11-28: an unattested name is readable, not shortened like retail's own pkgeclon / pkgespwn); elsewhere the folder's prefix, `gd_`, `ui_`, `rs_`, `camctrl_`), checked against its neighbours in retail's alphabetical object order (binary.md §5.12) and tagged NAME 3 on its include guard; a name the client gives in a `__FILE__` or assert still wins. A multi-class file stays one file, named after its principal class or the family's stem (the client's norm: 69 assert-named files hold two or more classes). `tools/re/filerename.py` does the rename; the pairs move with the file (D66 iv) | the user's word; the object order places every one of the first 22 names between its neighbours | user |
| D290 | 2026-11-28 | The user: **thunk-order names against the code, for renames.** (a) A `confirmed` slot's name is authoritative for every field the bytes do not encode (method and class name, access, `const` on the method, int / long, pointer / reference where the code is the same): the source takes it over our declaration, whose such fields were defaults, not evidence. Where the bytes do encode a field (calling convention by who cleans the stack, by value / by reference where the code differs, signedness where a compare differs), the bytes win and the slot is questioned. (b) A `probable` single-slot name reaches the code only after these checks fail to refute it: `const` claimed while the function stores through `this`; private / protected claimed while a function of another class (not a derived one, for protected; no friend in the source) calls it; a calling convention against the stack cleanup at its callers; an override's `const` / signature against its base's at the vtable index. A refuted name stays out of the source (its state row is left to the thunk-name rounds) | the user's word on the run-2026-11-27 review: of #351's 31 n2m1 singles that differ from ours in access or const, the checks refute 11 (the salted null expected about 16 false among its 88); the 3 confirmed ones that differ pass | user |
| D291 | 2026-11-28 | The user: **on the progress card an untagged name is its own category, 0 "untagged", not 5.** Score 5 is a NAME 5 tag: the client's evidence (the thunk order, RTTI, an assert, a string) recorded on the name; an untagged `Unknown...` name stays 1. `tools/re/declcensus.py` scores untagged 0 and `tools/progress.py` draws 5..0 (on 2026-11-28: 5 1.7 %, 4 0.0 %, 3 2.4 %, 2 8.1 %, 1 21.7 %, 0 66.0 % of 81,318 declarations). names-review.md's "Names" column is not this census: it counts each untagged `Unknown...` name once per file that mentions it, uses included (24,395 at 1 against 17,674 declarations). The over-time chart's axis stops at 100 % and its dates are ticks thinned to fit (weekly at 37 days). |

## 3. Open decisions

Only what D246 (d) leaves to the user: a new input from outside the app tree, safety, `master`, a hard rule, or
a branch the loss valve stopped. Anything else a builder proposes is the coordinator's to settle and record
(D246 (e)); only the coordinator adds an item here. The old rule's twenty items were settled by run 2026-11-12's coordinator (section 4 item 1). P-IM14-1 (the one client build's link recipe) and P-EA1-1 (`ClientPOC_EA` as the POC's default) were answered by the user in PR #329 (2026-11-27): both builds stay, the exact build beside the unchanged one client build (D286, P-IM14-1's (c)); both client.exe images are retail and the Net-7-era install's stays the tools' default copy (D287).


- **P-AP1** (AntaresProxy-Rust, the user's project): antprox's RS21 input placement reads the client's frame tick and MovementID only for a build it knows (retail); our builds get "the wire's estimate", which made ours jump at a warp's start in 15 / 33 runs against retail's 3 / 32 (B-31; placed alike by a diagnostic clone, ours 0 / 11). Proposal: give our builds RS21 placement, e.g. by reading our client.map at start (tools/harness/antprox_frames_patch.py has the nine addresses for one build). Until then live retail-against-ours comparisons that depend on the ship's position need the diagnostic build (test plan SP-06).
- **P-AP2** (AntaresProxy-Rust): a payload-dump switch (the live antprox logs opcodes only; tools/harness/antprox_dump_patch.py patches a local clone to append the bytes of chosen opcodes).

## 4. Next steps

Outstanding work only (rewritten 2026-10-31: what is done went to the log entries, which hold each item's
history). Milestones M1 and M2 are met (D42, D63; [milestones.md](milestones.md)). Order and detail of the
client's own code: [kernel-map.md](kernel-map.md) §6 and, for step 9's dependencies,
[kernel-map-step9.md](kernel-map-step9.md). Adding a file: [workflow.md](workflow.md) §2.1. Every function
written but not byte-exact, with its cause: `docs/data/not-exact.md`; every abandoned attempt, its blocker and
LIMIT REACHED: `python tools/re/attempts.py list|show` (a parked row waits for a new §3.1 lever). The items
below name only the work items, the blocked work, the leads and the queues.

**The week of 2026-11-24 (D284):** [week-plan-2026-11-24.md](week-plan-2026-11-24.md) orders the work (A behaviour as below, B stuck work, C the test plan [test-plan.md](test-plan.md), D the image: `tools/re/imagediff.py`, 1.38 % of retail's bytes in place on 2026-11-24).

**Task order (changed by the user, relayed 2026-11-24; risk for a planned modernization fork: OpenAL / FFmpeg, SDL):** after the in-flight items, the
field-offset NOT EXACT entries first (is the `[reg+N]` difference a real layout / wrong-member error?), then the
~100 functional (D64) entries; shape entries with call-count differences join when they share a file; D271 still
applies. Left of both checks: the files not yet audited (done: sclient, the shared land family (land, landdmap,
unknown_46c730, rs_list), ui_starbase, camctrl_tractor / entersector, cameraeffects, avatar and the files of the night's three audits).

0. **GitHub (P-GH-10):** the claims and verify service are live on master; the rehearsal waits for the first
   outside contributor, then the public switch: [github-plan.md](github-plan.md) §4.5.7. Runs start with
   `python tools/run_branch.py start` (coordinator-pacing skill).

1. **Work items** (each at its file's next edit, unless it says otherwise):
   * A live landing / takeoff scenario to exercise the camctrl_pland / camctrl_takeoff behaviour fixes (none in the replay set).
   * **Pad-forced shapes, to retry now that the aux constructors are in co.cpp** (the pad counts declarations, so these forms cost nothing in the pad any more where they only add declarations): P-L5-1's `__SIGNAL_MEMBERS` guard, P-D1-1's Get_Size placement, and the retypes blocked by 'no aux pad keeps all six'; each keeps the client's form only if the co.cpp aux pad (auxpad.py sweep --lockfree) and the send pad still have a window.
   * **Budget devices (docs/data/budget-devices.md / .json, tools/re/budgetdev.py):** 168 measured devices hold 264 pairs (budget-held, source unproven): turn them into layer / file-placement items, the 58 holding `#pragma auto_inline` first; 567 devices are unmeasured (`budgetdev.py measure`), 13 are client-evidenced; a `dead-if0-call` kind is missing (a call in its own `if (0) { f(); }` raises the inline budget: soundlib 0x43D3E0's device, client-evidenced). Remove the free devices (they change no byte): sclient 0x7405E0's read, 0x7429B0's pragma, unknown_474530's two.
   * **Thunk-order names (binary.md §5.11; TN1 landed 2026-11-27: the 270 `keep` class rows are in the source):**
     - **TN2, what is left of the other on-order slots** (lists in `.work/run-2026-11-27-night/tn2_*.tsv`; compare names against the objects with `sigaudit.py --refresh`, since symbols.json's ours column can be stale): the 28 class differs (`tn2_classdiff.tsv`: 5 confirmed, 23 probable: LoginGalaxyClass -> GalaxyInfoClass, MessageFilterClass -> Subscription, FontManagerClass -> FontManager, LandPatchRecordClass -> DecorationStruct, Get_Table on LookupTableManagerClass against LookupTableClass ...; each a look, some are splits); the signature rows left out because they cost pairs or need a base-class change: EffectClass's dtor (friend list), Apply_Projectors (with the base-class change), the factory-made constructors (InvItemRender etc.: the factory as a static member), ClientLegoRootClass, StringInfo, MouseCursorEntry / Add_Movie / ShipPositionalStateClass (lost pairs), RawPacketClass, the EA / STL instantiations; Value_To_String(RaceType)'s `__stdcall` (it loses 0x849060 and its caller 0x4F70E0: the client's caller cleans the stack, so retail's YG is a wrapper or a wrong grade); SignalMap::Remove's retail QBE const name (a const on it in unknown_signalbase.h flipped ties in three files that never call it, so it stays off: find the retail form); 0x5A02E0 InvDataClass::NO_SLOT (parameter count); 0x857F20 CordMgr::Pump (the one on-order slot with no object of ours); the 21 Encode slots the 248 hits missed (`.work/run-2026-11-27-night/en1_miss.log`: 10 Packet_XXXX placeholders, 8 wrong class names, 3 near misses). After each landing: symbols.json's names (`symbols.py`), `gapguess.py state`, conventions.md §5 and D289's file names for what is newly named.
     - **The signature audit** (`tools/re/sigaudit.py`, docs/data/signature-audit.md; the user, 2026-11-27): rerun with `--refresh` after the renames above land. A byte-exact function with a different signature is a name-only fix (layout-equivalent types); a not-exact one is a lead for that function (to the stuck-function rounds first); a confirmed virtual checks its whole vtable family.
     - **The 2026-11-29 census's names (the big bang; `.work/namevote/coordinator-brief.md` and `.work/namevote/apply/` on the workstation):** hits.tsv's 265 slots (re-test with `gapguess.py test`, virtuals by override group), every old-form NAME 3 / 4 re-scored as 2 in the new tag form (names-review.md's "old form" column to 0 for 3 and 4; the generators with them), then agree.tsv's clean rows as NAME 3 (hash misses, ambiguous rows and scope clashes parked); the one decision row for the scale drafted in that PR. After it: the weekly local second vote (`namevote.py jobs --since REV` on the Mac), and names outside the 9 oversized files' local votes.
     - **TN3:** the 42 slots whose names are not `exact`, through `tools/re/symbols_named.json`. **The 9 `weak` class rows** wait for the review. The method rounds stopped after n2m4 (the 2026-11-28 04:40 entry, c2); n2m1's names are in the source except the 15 D290 refuted (2026-11-28 evening entry; `.work/R6/d290_checks.tsv`). Left: `run_local.py` / `tier2_methods.py score` should refuse a round's single-slot hits when the salted null expects at least as many false, then drop n2m2-n2m4's 40 at-chance singles from the state (they stay out of the source); InterfaceClass's base slots do not hash under its family's n2m1 names (Activate, Process_Input, Set_Control_Keys) and none of its slots is on the order: a class-name round for it; thunk-name-hits.tsv has no rows for the run 2026-11-28 step `r28b` (5 base slots, gapguess near hits).
     - **Left of the renames:** the retail names of `UnknownPacketBaseClass` (the packets' base; its virtual is `Encode` now, the class's own name is off the order) and `UnknownTextGadgetClass`; `client/unknown_798ae0` (NullCameraControllerClass: between camctrl_tractor and camera_manager in the object order; no name in that window has evidence, the best guess is camera_controller_null, low); the convention-built packet file names out of alphabetical order (`.work/run-2026-11-27-night/pkorder-proposals.md`: 13 high-confidence file renames, evidence a window plus a stem guess, NAME 3 at best; the packets' folder groups are the user's first) and the packets' two other folder groups (the first: create / delete character, registration result; the `pkglobal*` files); the other 116 unknown-named file stems as their classes get names (D289); the multi-class files' CRT initialiser count against binary.md §5.5's object gap.
   * **land_entry / spln_db.cpp 0x488870 Load_Entry** (parked, 103 masked with a form that was rejected: it needs a new spln_db.h member and a 58-line file-static helper with no client evidence, and adds lines): find the client's own split of the function first (the form is in attempts.csv).
   * **Names:** 0x94F000 = IndexBufferClass::Get_Total_Allocated_Memory (by the call order in 0x6A1180 / 0x53EB00 beside VertexBufferClass's 0x950DF0; symbols.json names neither yet: name both from ww3d2's objects); pdaint's Unknown_694AA0 (the chat window's
     Create_Get for its panel, as 0x56CCB0 for the window base) wants its client name.
   * **D237 / D248 (the end-to-end harness):** left after the one-session, event-driven e2e.py (48 s for the six scenarios) and the hooks' move into the d3d8shot proxy: (a) the retail comparison: `e2e.py run --retail` and `e2e.py compare` exist (packets sent per scenario; five scenarios SAME on first use); left: run the whole set and the recorded sessions (`/play N`) against retail, compare the shots per step (the same step's back buffer: a tolerance or a per-region diff), and give the checker a `retail` check; (c) gadget names come from a hand-kept table (tools/harness/e2e/gadgets.txt; the client does not log gadget names or rectangles: a proxy-side lookup); (d) the in-world `wait-quiet proxy` steps pass on their minimum when a window opens no file: a draw-count-stable event from the proxy would be a real "drawn" signal; (f) the checker's definition (P-T1-1), the smoke-set rule in builders.md. (e) `sp_warp` (the recording's warp and second fight) is not yet a scenario. (g) `expect-ink` (the first-row ink check of the refinery / manufacturing steps) for the vendor and jobs lists. (h) sp_combat's hotbar header is stale: Elanor's slots 4 / 5 are now Biocessation / Enrage Group. (i) tools/harness live.py's lock has no queue (a retail run was blocked by the live lock): a FIFO ticket.
   * **Left from the retail e2e comparison:** the recordings with a shot lead and no retail baseline are 8 of 10. ShipCustSettingsClass's Unknown10 / Unknown14 as one Vector2 (by-value Vector2 evidence in the client: the constructor 0x4F61C0 takes one). login_typed's shot differs by 7-10 cells on ours against identical retail runs (animation phase or a title shift; UI-02).
   * **relocaudit.py's flagged rows** (`python tools/re/relocaudit.py`: exact functions whose masked relocation targets differ from the client's; a report, not a crediting rule: stale symbols.json duplicates, fold / deleting-destructor rows give false hits): the open rel rows 0x851AE0 (+526) and 0x53EB00 (+250) of `behaudit.py rel`; pkmessageline's duration.h `__FILE__` row (next item). The ui_ping, ui_faction, soundrobj and meshmatdesc rows are done. Related: the older relaudit item in item 9.
   * **D283, the client's header strings and include spellings:** (a) tools: compile each app file from its project folder (`e:\build\beta\G\app\<project>`, the folder names source-paths.txt gives) with that project's relative `/I` list, in vc6.py / verify.py / build.py and dsp.py's per-folder projects (dsp.py is the nearest hook); (b) per project, the `#include` lines spelt as the client's strings show (slashes included; line-neutral, or asserts move); (c) measure: full verify, `pairs_cmp.py`, aux / send pad sweeps (relative include folders moved aux_roots' tie-breaks on 2026-11-16); land under D240 / D246. Then 0x4C32D0 KVArrayAccessorClass<float>::Get (blocked, "only the header's `__FILE__` differs"): check first whether anything instantiates the `<float>` Get at all, since the string alone should not stop its credit.
   * **co.cpp, regain 0x705450 (c25, D240 entry):** the client inlines `Find_Valid<bool>` at 0x6FDBD0 and its one client caller of the out-of-line copy 0x705450 is 0x6FCB70: find the form of 0x6FCB70 that calls it (0x6FEAC0's not-inlining there is the earlier lever) and regain the pair.
   * **unknown_82ecb0.h:** unknown_7979a0.cpp still declares 0x82ECB0 locally ("file unknown", stale): include unknown_82ecb0.h there once PR #244's claim (vessellaj's 0x780810-0x798571) clears (line-neutral; pad check). eff_seek.cpp and eff_o.cpp include it.
   * **Sibling leads (tools/re/siblings.py, `.work/run-2026-11-21/siblings.md`):** 308 parked / blocked functions ranked by an exact sibling (273 have one, 217 strong); tier 0 = 37 functions (a strong sibling and an untried control-structure difference), tier 1 = 10, tier 2 = 69. Tier 0's top leads are done: 0x738970, 0x824540, 0x747AF0 exact (0x7ACBB0, 0x45BC30 were stale rows); cut: 0x74ABC0 (48); parked: 0x6C38F0 (4: Get_Info(width, height) out of line, register), 0x749ED0 (21); round one tried and parked earlier: 0x43A1F0, 0x611300, 0x611710 (stale rows, already exact: 0x44C2E0, 0x44C520, 0x44C690). The rest of tier 0 and tiers 1-2: `siblings.md`. A round on a lead is new evidence under D271; 'untried' is a keyword match of attempts rows (it flagged 0x43C780's nesting, which had been tried twice).
   * **sclient.h** (at the next pad sweep): loadingview.cpp's file-static Release_Screen layer as an inline member of LoadingViewClass. The handoff's pad sweep also covers the 7 pad-held pairs that sclient.h's class-type `DurationClass` member (+0x12B0, 0x741180's 64-bit field) gained: confirm the send pad window; fallback `__int64`.
   * **fontsys.cpp / fontmanager.h** (at fontsys.cpp's next edit): move the file-local `Set_Complete` (unknown_6ca0c0.cpp) into fontmanager.h as a FontSys inline member; a new FontSys member declaration flips ui_option_quit 0x5CE830 under the full verify, so measure it against a base where 0x5CE830's D240 entry stands.
   * **tests/clienttest/data/basset.ini:** line 61's comment (0x4981E0 "not rebuilt") is stale; clienttest could use BASE-1091's Width= line.
   * **ui_scan.cpp:** 0x60D770 (the this-adjusting deleting-dtor thunk) belongs to the file before ui_scan.
   * **FontSys sub-objects (fontmanager.h; P-FN3-1's revisit point):** 0x6D5170 is at 2 rows (the timer loop's zero register, order) through provisional file-scope structs for the views at +0x2B4 and +0x430 (direct stores; the +0x430 view overlaps 0x440..0x4C4) beside 0x6CDBC0's view at +0x254 (pointer stores) in another file: one real member cannot serve both store forms, so the real sub-objects wait for the object's layout; then a layout change with the sclient pad check 0x74D990 / 0x758210 / 0x702240 and a full verify, measured against the font family's functions before keeping it (font32bit.h's `friend FontSys` line goes with it).
   * **ui_registration.cpp 0x5FBD30, 0x600000, 0x73B150 (cpacket) and their interim layers** (residue in item 10): (a) Get_Instance-style accessors at the other ui_*.cpp sites that call a `return [global]` copy (the client's `mov eax,[0xBE66C8]` copy of TutorialManagerClass::Get_Instance is called at 12 sites; 0x5F8130 exact through the inline static); (b) 0x73B150's provisional form: the panel reads at the sites are against the client's prologue stores 0x73B2E4-0x73B313: restore the locals once a frame-0x558 goto form exists; (c) interim inline layers to revisit with the budget-device list: cpacket Group_Status (0x73F680's single caller; out of line in the client), fontsys Refresh_Line / Set_Pass_Color / Apply_Shader / Step_Colour (file-static), the `auto_inline(off)` on 0x5F8EA0 (the client calls it at both sites) and on 0x5F2950 (client call sites). Leads: 0x5F3770 (Get_Unknown198 0x5F8110 out of line at the last five sites; two `operator[]` sites), 0x5FBD30 (map::insert at 16 sites, insert(P,X) 0x6056F0 at 9 push sites), 0x634140's NPC loop register, 0x73B150 case 22 `_Tidy` / case 9 assign.
   * **e2e, the recorded sessions and the retail comparison:** (a) recordings 2 to 6 (`/list`: ea/alex7, three ea/capture sessions, one of 2026-10; 7, 8, 9 and 10 have _play7 / _play8 / _play9 / _play10, named-only, run at the handoff and after starbase / packet landings: _play8 PASS on both clients, packets the same) have no scenario: one `playN.scn` each, on retail first (it is the expected result), then ours, fault by fault as play1 went. (b) A difference left between the two clients in play1 / play1_windows: ours has its VERB_REQUEST on the other side of a MASTER_JOIN (`e2e.py compare`; may be load timing; the one CLIENT_CHAT_REQUEST more or less is a playback race, see Tools); the target's nameplate in space is missing on ours; G_ASSERT 'Mounts' (inv_data_peek.cpp l.104) and FAIL_IF '!future_weapons' (ui_pda_equip.cpp l.363) fire at each sector entry, data-caused and not code (O4, 2026-11-14: 0x5D2210 tests as the client; FutureWeapons missing / Unknown70 clear, likely the same for 'Mounts'). (d) Windows no scenario reaches in the home sector: ui_pterm / ptmis / ptnew / ptppl, ui_manu_util, ui_avatar_dialog, ui_interrupt, ui_symbolchat, ui_skill_info, ui_dynamicwindow; ui_treem / ui_test / ui_sinfo / ui_string_list are created by nothing in the built tree yet: a recording with a longer starbase stay is the way to the station ones (recording 1's lasts 5 s). (e) A phantom-class sweep: a file-local class declared only to call one member of a real class through a cast links to a generated stand-in (ui_popup_browser and four more, ui_item_examination, ui_slot_info were found by windows that did nothing): grep the casts of singleton accessors and of members to file-local classes, and check each against the link's generated list. (f) NavigationDataClass's members after NavigationPacketClass's fields (Signature, PlayerHasVisited, NavType, IsHuge; radar_system_data_cache.cpp, starmap_data.cpp, nav_list_builder.cpp use them). (g) kv_util.cpp's writer 0x4BB0E0 (0x262 bytes, lines 45-47 and 188; no scenario hits it). (i) _play7 (eight sector sessions, ~6400 s) is to be rerun to its end once e2e.py's Events are bounded (Tools, C22(a)): the first run stopped an hour into session 5 (5738 s) when the host ran low on memory; ours was alive there; ours-only watchdog stalls > 5 s while rendering the starbase (SBaseViewClass::Unknown_0C into WW3D::Render) are a lead (E2, 2026-11-15). (h) The two Unknown688830Item views (client_item_property_builder.h, inv_render.cpp: +0x58 an int in one, ItemFlagsStruct in the other) merged, so inv_render.cpp includes the builder's header.
   * **D240, the match audit (a queue of items to review / rework):** 0x7058C0 is not DeltaCompoundClass's `??_G` (the client's calls 0x401587 -> 0x701CD0, vtable 0xB00E9C's destructor; the real one is 0x4A3CD0): a false shape credit, its removal a D240 loss with that evidence, done by a builder with a verify, not at a drain. tools/re/matchaudit.py and docs/data/match-audit.md / .json hold classes 1, 2 and 4; losses of a rework are recorded in accepted-corrections.json until regained. Left: class (3), contradicted (a client.exe form not yet applied: an assert / FAIL_IF text in asserts.txt, RTTI or class-methods drops the pair when applied; batch, one compile per form); class (2)'s confirmation beyond five files (6,602 unconfirmed pairs in 114 files; the sample: 7 of 406 fell); full pad sets (a full `sendpad.py` and `auxpad.py` sweep with `--hold`, which writes the per-value sets, then `matchaudit.py pad && matchaudit.py table`; class 1 so far from partial sweeps: sclient 0x702240 / 0x74D990 / 0x758210, aux_roots 0x6FB1E0 / 0x7014B0 / 0x701D70 / 0x702240 / 0x7045F0). Review queue: R-D130, the seven confirmed pairs (control_keys_manager 0x71BCC0, ui_mfd 0x5BF210, ui_chat_panel 0x565D80, ui_radio_main 0x5EA370, eff_robj 0x6EF4C0 / 0x6EFA70 / 0x6EFDE0); the D130 dead reads added by run 2026-11-11b (attrib_dir 0x4D6820; unknown_7cef30's shared inline constructor, three reads, behind 0x7D5600, 0x7D6180, 0x7D6A60, 0x7D9790, 0x7DA760, 0x7DAD50, 0x7DB2D0); R-view / guard files by pairs held (sclient 468, ui_registration 197, cpacket 148, fontdatabase 145, ui_starbase 145, client_lego_impl 142, scriptedmovie 128, galaxy_map_robj 124, co 121; LineDisplayClientClass's view in 33 files); R-unstable (43 pairs with two or more flips: aux_roots 9, land 5, sclient 4); `__INTRFACE_MEMBERS` (about 30 files cast the guarded view). The D240 entry for 0x6D80A0 (DX8Wrapper::Convert_Color_Clamp, inlined into the client's Switch) is deleted when fontsys.cpp emits it (rect3d's Set_Force_Visible form lost it).
   * **Type leads (TY):** (a) the vector<int> users that are the client's vector<unsigned long> (VI is working it); (b) name 0x5C40C0 (no symbol yet).
   * **e2e (recording 7):** retire `_play7` from the handoff checks (the user: long idle at one starbase); recording 7 alone carries TALK_TREE / TALK_TREE_ACTION / JOB_* / STARBASE_AVATAR_CHANGE and sectors 4510, 4520, 45201, 1910 (`.work/rec7/`); the user offers a new recording without idle periods; check `_play9.scn`'s note that the client sends STARBASE_AVATAR_CHANGE at 10701 (9 / 10 carry none); a request-gated replay (antprox holds a recorded reply until its request) is a candidate antprox item.
   * **Builder proposals settled under D246** (moved from section 3; apply at each file's next edit unless the call says otherwise):
     * **P-L15-1** (2026-11-11, L15; recommend as stated, with aux pad time): strconv_lib.h's MoneyClass `Type_Name` / `Value_To_String` take the value by value (the client pushes the 8-byte value; the stub's Type_Name returns 'MoneyClass', the client's string is 'MoneyType'). **Call (coordinator, D246, 2026-11-12):** accepted (the client pushes the 8-byte value; its string is MoneyType): at strconv_lib.h's next edit, with an aux pad check at the landing.
     * **P-L16-1** (2026-11-11, L16; M1 raised the same split; recommend as stated): split mv3dview.h into meshsnd.h / mv3dsnd.h at their drafts (D24; meshsnd.obj 0x7ED150-0x7EDCA0 and mv3dsnd.obj 0x7EDCB0-0x7EEF50 are objects of their own), and fold ui_proc_impl.h into ui_proc.h. **Call (coordinator, D246, 2026-11-12):** accepted (meshsnd.obj and mv3dsnd.obj are objects of their own in the client): split at the drafts' next edit.
     * **P-L17-3** (2026-11-11, L17; recommend as stated, D66 (vi)): `Set_Scene` by `RefCountPtr<SimpleSceneClass>`: it trades 0x514960 / 0x514990 for the identical 0x5149C0 / 0x5149F0. **Call (coordinator, D246, 2026-11-12):** accepted as D66 (vi) (identical bytes traded): apply at bridge_int / the scene setter's next edit.
     * **P-L19-2** (2026-11-11, L19; recommend as stated): MobReactionType into faction_and_reputation.h, and FormationState wired into auxroots.py, with one auxpad and one sendpad sweep after regenerating symbols.json (patches under `.work/wt/L19/.work/far/` if that worktree still exists). **Call (coordinator, D246, 2026-11-12):** accepted: MobReactionType into faction_and_reputation.h and FormationState into auxroots.py, with one auxpad and one sendpad sweep after the symbols.json regeneration (a landing's job, not a builder's).
     * **P-P2-2** (2026-11-11, P2; recommend as stated): RsTrackClass's hsv parameters as `const Vector3 &`. **Call (coordinator, D246, 2026-11-12):** accepted (the callers pass the address of one Vector3): at rs_track's next edit.
     * **P-L7-1** (2026-11-11, L7; recommend accept): accept the two D130 dead reads kept in ClientObjectDataAccessClass<T>::Get 0x79E300 / Bind (co_data.cpp) while Get stays NOT EXACT (register-only, esi / edi swapped, 10 rows; ~70 forms; stash `docs/attempts/0x79E300/`). 57 byte-identical instances wait on Get as their caller (D54 tie-break). **Call (coordinator, D246, 2026-11-12):** accepted provisionally: the two D130 dead reads stay while Get 0x79E300 is NOT EXACT; they are on the match audit's R-D130 review queue and go when Get is exact.
     * **P-L8-1** (2026-11-11, L8; recommend as stated, its own item): stop avatar_desc.h reaching permstr.h (a permstr static appears through it; seen in sbase_info.cpp). **Call (coordinator, D246, 2026-11-12):** accepted as its own item: avatar_desc.h stops reaching permstr.h.
     * **P-E1-1** (2026-11-11, E1; recommend keeping): the name item_effect.cpp until evidence (object from 0x834D30; its end is not established). **Call (coordinator, D246, 2026-11-12):** kept: item_effect.cpp until evidence of its end.
     * **P-E1-2** (2026-11-11, E1; recommend as stated): type ItemEffectClass::Usage as EffectGeneratorUsageBF once aux_roots.h's enum is shareable with app/common (a *BF enum redeclared there breaks every aux_roots.h includer). **Call (coordinator, D246, 2026-11-12):** accepted, waiting on aux_roots.h's enum becoming shareable with app/common.
     * **P-O6-1** (2026-11-11, O6; recommend retyping once the cause is known): retype slot +0x8C in ui_slot_info.h to return `UISkillInfoClass *` once it is known why the D188 short credit 0x532170 does not survive a return-type change. Not applied. **Call (coordinator, D246, 2026-11-12):** queued, not applied: retype slot +0x8C once the D188 short credit 0x532170's cause is known.
     * **P-L5-1** (2026-11-10, L5; recommend keeping the guard): the SignalMap / SignalList members sit behind a `__SIGNAL_MEMBERS` guard (as `__INTRFACE_MEMBERS`), because with them visible to sclient.cpp no pad value 0..63 keeps 0x758210 / 0x702240 / 0x74D990 together; keep the guard until sclient's pad is retired. **Call (coordinator, D246, 2026-11-12):** kept: the `__SIGNAL_MEMBERS` guard stays until sclient's pad is retired.
     * **P-FN3-1** (2026-11-09, FN3; D221 revisited, recommend still no): no FontSys sub-object for +0x2B4..+0x2CC. 0x6CE4E0 and 0x6CD6F0 became exact without one. A byte scan of 0x6C0000-0x6E0000 (`.work/fn3/scan2b4.py`) finds the range's address taken only in the constructor 0x6D5170 (`lea edi, [esi+0x2B4]`, edi..edi+0xC pushed to WW3D::Get_Device_Resolution, then +0x2C4 / +0x2C8 / Scale stored); no call passes it as `this`, nothing copies it as a block, and every other function (Render, Change_Text, 0x6CE4E0, Update_Text, 0x6CE7D0) uses the fields one by one. Revisit with a sub-object whose inline init is that block when 0x6D5170 is worked (fontmanager.h, with the sclient pad check 0x74D990 / 0x758210 / 0x702240). **Call (coordinator, D246, 2026-11-12):** kept as D221: no FontSys sub-object until 0x6D5170 is worked.
   * **D137 placements and names** (moved from section 3 by the user; apply at each file's next edit):
     * **P-M2-6** (2026-11-10, M2; recommend as stated): the queue's score under-weights world windows (no POC walk past character select exists). The coordinator adds the next POC run's `gen` stubs.log lines as a +10 to the rows they name, rather than rebuilding the walk.
   * **starmap_pip.cpp / nav_list_line_draw.cpp (S1):** starmap_pip.cpp's object is 0x7BF820-0x7C3A90: NOT EXACT 0x7C0440 (parked, shape 0.80; lead: the client's `add eax, 0x38` load of Position.X; item 10). nav_list_line_draw.cpp (NavListLineDrawClass): 0x7B99C0 parked (inline-budget, item 10).
   * **ui_starbase.cpp:** classes in `docs/data/not-exact.md`: inline-budget 0x6366A0, 0x639630 (the client inlines begin() in the lit loop); register 0x641FA0; frame / shape 0x63DFE0 (when it is rebuilt exact, take 0x633010 out of the auto_inline(off) bracket), 0x63E2B0, 0x63E770 (6-row order, LIMIT). Draft batch in `.work/wt/O4/.work/O4/m/`: the tables 0xB90C60 and 0xB90BF8; then 0x634140's callees.
   * **aux_roots.h / item_state.cpp:** aux_roots.h includes common/item_state.h instead of redeclaring ItemStateEnum (check the pad with the change); client_item_property_special_skill_requirement's unwind-only RefCountPtr destructor is named through tools/re/symbols_named.json (funclet lever, workflow.md 3.4).
   * **ClientItemPropertySpecialClass slot +0x08:** stays neutral; search its callers outside 0x530000-0x570000 before naming it (low priority).
   * **land.cpp, unknown_46c730.cpp, unknown_474530.cpp (L20):** the map's object is three (land.cpp 0x468E90-0x46C730; unknown_46c730.cpp 0x46C730-0x4744C0: lighting, lightmap upload, horizons; unknown_474530.cpp 0x474530-0x47F520: LandPatchClass, Render, decorations); NOT EXACT 0x46AA40, 0x47C6A0 (classes in item 10); functions not attempted (Render 0x474B30, Build 0x47A2F0, ...; `.work/L20/nocallers.py` lists the ones without a client caller). Levers: a function with no caller in the client is the neighbour's inline layer (Load_Prototype_Names); own statement mass moves the inline budget both ways; inline accessors change the FPU code; the `c + 0, 0 - s` pattern is Matrix3D::Rotate_Z on an identity.
   * **The Get_View() lever's partial cuts** (InterfaceClass's view through `Get_View()`, workflow.md 3.1.2): ui_petition_entry 0x5D4890 (12: setters Set_Unknown3B / Set_Unknown58 in, the first read only), ui_starbase 0x6366A0 (4: parked after five batches, 4 -> 4; item 10). ui_chat_panel 0x56C180, ui_power 0x5DBFC0 and ui_ship_cust 0x618CA0 are exact.
   * **audio (musicmanager.cpp, unknown_431e30.cpp, musiclist.cpp, ambientsoundmanager.cpp):** ambientsoundmanager.cpp's note: its object starts after 0x433CB0, not at 0x433C80 (fix at its next edit); 0x43AAB0 is a `_Construct` COMDAT of an unrelated 0xF4-byte type (callers 0x607250, 0x7D3CC0, 0x7DDB60), not musicmanager's; parked 0x43A1F0 (register: this / section name in edi / ebp, 19 forms).
   * **ui_symbolchat.cpp / unknown_56e170.cpp:** The reply list's name UIChatReplyListClass (NAME 1) and UISymbolChatClass (NAME 2) stay until evidence.
   * **Unlanded for a PR that can take /accept-d66** (the run PR passes by itself without them): wt/IM8 316190e83 (WinMain compiled inside main.cpp's object, the generators to unknown_4441e0.cpp: initialisers 941 -> 940 = retail's; D66 (v) moves 0x526DE0, 0x4441E0, 0x444200, 0x444220, 0x444240 and five D240 crediting losses 0x4442C0, 0x444380, 0x445260, 0x445300, 0x445540, each with its accepted-corrections.json entry when it lands) and 7ba4e3edd (the g_assert statics: D66 moves 0x4E93B0, 0x4E93E0); wt/FB8 3fd33728b (item 10). Also wt/A8 78a05bf85 (ui_line_display's $E338 0x5AA540 / $E350 0x5AADA0 number the Delta globals in the client's order: a new aux_mission.h and the generated aux_roots_mission.h via tools/re/auxroots.py's NESTED_SPLITS; a gated tools path: /verify-approved), wt/GN20 0a177ef64 (0x75BB50 exact with 0x48E910: D66 (i) shared holders 0x48C500 / 0x510CC0: /accept-d66), and the handoff pad sweep on local branch pads/2026-11-26 d4f63a7a3 (aux pad 60 -> 62, send pad 57 -> 59, +5 co pad-held pairs; the pads live in tools/re/auxroots.py, a gated path: land it with the next PR the user approves, resweeping if the tree moved).
   * **color_common.cpp / item_template.cpp (D66 move, needs /accept-d66 at the merge):** 0x831950 (item_template.cpp defines it) lies after item_template's ctype guard 0x831920, in color_common's object: move it into color_common.cpp; item_template.cpp's provisional name cannot link before color_common. The check box gadget (unknown_7e7e00.cpp, CheckBoxGadgetClass) joins P-L13-2: ui_manu.cpp onto gadget.h / unknown_675120.h / unknown_7e7e00.h.
   * **unknown_490900.cpp:** 0x491550's declaration, local in starmap_pip.cpp, moves into unknown_490900.h with a pad sweep (in the header it moved the send pad).
   * **unknown_445740.cpp (steering, provisional name; likely an fp_*.cpp):** rename the file once its fp_* name is found; 6 partials 0x446000 (masked 0, order-only: the fmul stack operands), 0x446CB0, 0x446E60, 0x447480, 0x4479F0, 0x447B30 (0x447E20 exact; lead: FPU-stack scalarisation of a Vector3 result; `Vector3 r; r = f();` keeps Y on the FPU and made 0x447180 exact, workflow.md 3.1.2; 0x447480 kept at 0 / 0, closer to the client).
   * **FormationState (aux_roots.h):** of the eleven D240 entries only skill_data 0x6A4F40's is still in accepted-corrections.json and it is exact again (its entry goes in the corrections PR, D268); symbols_named.json has W4FormationState (was W4UnknownB03970Enum); the generated symbols.json / ghidra_symbols.py's 44 entries wait for P-T1b-2's regeneration (Tools).
   * **bridge_int.cpp (L17):** 17 of 19 exact + 11 instances; NOT EXACT Do_Frame 0x53BD40, Play_Animation 0x53CD60 (classes in item 10).
   * **sclient.cpp (layout_b9):** sclient.cpp's local UIHotKeysClass becomes an include of ui_hot_keys.h (header move: pad check, after B9-4); retype ChatPanelInterface::Unknown_5638E0(int key) and ChatWindowInterface::Unknown_B8(int key) to `const char *text` (0x745FF0 passes the chat line; Unknown_B8 casts it back; header change: pad check).
   * **fp_tt.cpp (span 0x449360-0x44AC40):** 0x44A980 (vector<SubsCouponStruct>::operator=) lies inside its span, probably a COMDAT or folded identical code: check whether fp_tt.cpp includes unknown_7cef30.h.
   * **mclient.cpp / meshsnd.cpp / mv3dsnd.cpp (M1):** NOT EXACT 0x7ECDC0, 0x7EDCB0, 0x7EE340 (classes in item 10). Leads: sclient.cpp's Unknown_BB9C40 / Unknown_BBB5D0 are DX8Wrapper's / SortingRendererClass's `_EnableTriangleDraw` bools; ClientClass +0x18 is RSLRegistry (the assert; the class rename is P-M1b-1 in section 3); mv3dview.h's split into meshsnd.h / mv3dsnd.h (item 8).
   * **spln_db.cpp (P1):** the remaining NOT EXACT functions (item 10) hang on where GenericNode's ctor / Unlink / Link are emitted (file or build level).
   * **Types (C12):** sclient.h's `deque<int>` Unknown11AC / Unknown120C and emote_data.h's `deque<int>` Queue are distinct client copies (0x755A10 / 0x7E6570): one of them has another element type; find it from the copies' element size / constructor before the next sclient pad sweep (FE, run 2026-11-15b).
   * **ww3d2 `TextureClass::MipCountType`:** the names of
     0x925C50 / 0x925CC0 in symbols.json are stale (the initial map's Generals names; our dx8wrapper.obj emits the global
     `MipCountType`, Zero Hour's under D9): no retype.
   * **ui_talkt:** `Unknown_497300` becomes `Create_Peek` once 0x497300 is named (byte-identical).
   * **FontSys::Set_Color sweep (C17 a, FN):** replace the written-out `X->Unknown494.Color = c; X->Unknown4A4 = X->Unknown494;` with `FontSys::Set_Color` in the NOT EXACT functions that carry it (ui_starbase 0x634140 has two).
   * **faction_and_reputation.cpp (L19):** the FormationState converters' placement (item 8; P-L19-2 in section 3). **tsk_movie.cpp (LB2):** its private BINKMovie copy can include binkmovie's header.
   * **Unknown86CRecordClass -> InfluenceClass (provisional, file-name evidence only):** client.h's class, derived from UnknownAF0DD0Class; touches sclient: a pad check. **MainViewClass::Unknown_513600** retypes to `RenderObjClass *` (pad check).
   * **debris.cpp:121:** try the `Set_Force_Visible(true)` lever (workflow.md §3.1.2, inline budget) if its function is an inline-budget miss.
   * **Shared headers (each at its users' next edit):** RObj2Texture (0x4973E0 / 0x497700 / 0x4976B0) with `Vector2i` from the client's int pushes; UIAvatrPullClass; `ui_log.h` for UILogClass (declared locally in ui_chat_panel.cpp); client_item_property_builder.h's InvDataClass merged into inv_data.h.
   * **sclient.cpp:** include unknown_723210.h for SClientUnknown12BCClass (line-neutral; pad check). **ui_skill_info.cpp:** its notes say the object starts at 0x62B930; it starts at 0x62B8D0 (fix at its next edit).
   * **app/shared/unknown_8b4560.cpp (0x8B44C0-0x8B4560) is probably part of wlib's unknown_8b45b0.cpp object** (0x8B4F10 calls its 0x8B44E0): merge the two (unknown_8b45b0.cpp is PROVISIONAL, D137, NAME 1: file name from the address).
   * **D237 (e2e):** one more scenario that picks an item of the options combo (UIComboBoxClass; the options window opens 15 windows).
   * New-file work: the week of 2026-11-17's queue, `.work/week-2026-11-17/queue.md` (written by its session 1, [week-plan-2026-11-17.md](archive/week-plan-2026-11-17.md)); until then the old one (D225), `.work/week-2026-11-10/queue.md` (574 rows; states in state.tsv; `merge.py` regenerates) is the source.
   * Types: P-SM1-2 (OrbitalManager's ctor takes a shared callback base and ClientClass). strconv: D57's range and
     milestones.md still give the root object 0x4A3990 (it starts at 0x4A3B40).
   * Data and records: the .bss int Unknown_BE71D4 (in postate.cpp; set at cpacket.cpp:1354 and sclient.cpp:2720, antprox W33) moves to its owner, CLIENT_SET_TIME 0x737960's
     file or sclient 0x7472A0's, when 0x737960 is rebuilt; P-MV2-3 (anything
     added to duration.h re-sweeps auxpad.py).
   
   * SClient's aux code (SCI): Player's aux tree compiles in sclient.cpp (D137 interim, SC1; auxroots.py
     SEND_HEADER_ROOTS, DEF_ORDER, aux_roots.cpp SYMBOL_PAD 53 (window 52..54), aux_roots_send.h SEND_SYMBOL_PAD 43 (window 42..44): each a narrow
     window, re-sweep with any header change, through the importer path: workflow.md 3.4).
     SClient::Init 0x741180 (inline budget 0.69; 0x758970 itself is exact now): the client calls RefCountPtr operator= 0x758970
     out of line in 0x74C9D0's else branch (stash docs/attempts/741180/). Retyping PlayerVarAuxData loses 41 of cpacket.cpp's functions (aux_roots_send.h): dropped.
   * The character info window (BIO / AVS2 / BF1): ui_cinfo.cpp's UICinfoClass (0x5734D0-0x5745AF, 14 exact) makes four tabs: ui_bio.cpp's UIBioClass and 0x549640 (0x124, string
     ATTRIBUTES), 0x5C4170 (0xEC, MISSIONS), 0x58D080 (0xE4, FACTION_MENU), placed by TB1 as
     ui_attrb_skills.cpp (0x549640-0x54B75F, UIAttrbSkillsClass over UISkillsClass (ui_skills.cpp, SK1; was the interim skill base Unknown62D1F0Class)),
     ui_missn.cpp (0x5C4170-0x5C735F, UIMissnClass), ui_faction.cpp (0x58D080-0x58EB4F, UIFactionClass); round 2 by TB2 (+41). Left: 0x54A200 0.71 (register: ecx / edx
     swapped in the inlined 0x54B370); missn 0x5C5DB0 (6 masked rows, was 155: no reward local), faction 0x58DC20 0.65
     (register: reputation in esi, its slot +0x28 vs ebx / +0x14).
     ui_buff.cpp (0x5608D0-0x561DC0, on gd_buffgadg.h since BF1): ui_cpit.cpp's UICpitGadget674260Class should switch to
     the interim unknown_674260.h (needs unknown_675120.h there): with the next ui_cpit builder. gd_buffgadg NOT EXACT: 0x6661F0 (register). Leads: `operator>` for
     duration.h (0x667950 / 0x6661F0 compare `.Time >`; re-sweep auxpad.py after, P-MV2-3); Unknown_671300Class's own header
     for ui_avatr / ui_avatar_cust / gd_buffgadg once its file is found (near gd_slot_data.cpp).
     ui_avsel 0x55F140 (register: the profession index, prof + race * 2 then + race).
   * ui_avatar_cust.cpp (UAC, on Unknown5BB320Class now): key handler
     0x54CBC0 (slot +0x68, NOT EXACT 29 rows, the Login group's backward cross-jump into case 1's tail: the inlined 0x54EAD0 copies call the converting ctor 0x551D40 out of line
     with the dtor inline, ours the reverse; try the getter chain inside the inlined copies); ui_avatr's NOT EXACT 0x54EC30 (register); keep 0x551320's FAIL_IF
     lines 2210 / 2214 when inserting above it). ui_avatr.cpp's file-static Set_Rate (interim) is probably ShipPipClass's
     inline setter: move it into ship_pip.h with a full verify; the commented-out UIAvatrFlash block goes in a neutral
     pass that absorbs the line shift (0x55C280's FAIL_IF lines sit below it).
   * The network stack (NET): cordcon pumpInternal
     0x853A30 (43 masked rows; the resend copy's EH state 9 vs the client's 10: one more numbered object between the full-datagram
     Write and the copy), handlePacket 0x851AE0 (661 masked rows, was 1890: wlib's getPointer on the CordListClass stand-in), cordmgr Pump
     0x857F20 0.30; ACK2 0x85ABB0 0.58 / Pump_Connections
     0x858A60 0.74 (frame: declaration order does not move it), Go_Away 0x8586D0 0.65 (lport / lip in dead parameter slots),
     register lotteries write 0x850C70, examinePacket 0x8514D0, buildHeader 0x8551F0, ACK1 0x85A430, openc
     0x84FF70 (three LIMIT REACHED). P-FB1-2 (pumpConnections 0x8BE270, LIMIT REACHED: try UDP's thin-forwarder lever from Send_Data
     6e78f015 before a third round). P-NW6-1: the
     remaining call-site NULL forms (Unlisten, ~CordMgr, Connect) are redundant; leave them until a neutral pass.
   * Login / character select (LG1-LG3): ui_login's ctor 0x5ACB80 0.88 (order,
     LIMIT REACHED); ui_avsel 0x55E070 (register), 0x55F140 (parked; its
     iterator copies 0x560090 / 0x5600B0 come out of line only with it; the rest up to ui_bio's 0x5603E0 is exact); tsk_login (CS10): Go_Next_Step 0x769500 / Go_Back_Step 0x769680 have one residue
     each, the client's `push ebx; mov ebx,1` before the jump table (parked: 8 local / flag forms fail; needs a lever proven
     elsewhere first),
     LIMIT REACHED 0x767F50; Cycle_Focus 0x443270 is probably
     `Set_WW3D_Load_On_Demand(true)` (+0x4074). cpacket.cpp / sclient.cpp include galaxy_map_client.h at their next
     edit (their partial GalaxyMapClientClass declarations).
   * html and the galaxy map (HV2, GM2): htmlview's parser 0x7710D0 (18 KB, assert line
     926, gap left for it; its template copies 0x778CF0-0x779120; frame 0x298 vs the client's 0x284 since D185's bef21977:
     find the inlined copies adding 0x14, then fix line 469's stale "0x27C" comment), Hit_Test 0x7772C0 0.77 (order) and
     Draw_Item 0x7767A0 0.72 (shrink-wrap, workflow.md §3.1.2) both at the D89 limit, Draw_Line_32 0x7778E0 parked (stash). galaxy_map's four iterator Next (0.75 register);
     0x7A8B70 (the galaxy map's renderer) walks the iterators.
   * ui_attrb.cpp (AT2; the client's own file, object 0x546A80-0x54962F): the attributes panel's NOT EXACT
     0x547C20 (layout 0.61: the client leaves the valid branch's null result unmerged) and 0x547FD0 (inline budget 0.48:
     only the valid branch's Cast out of line); the skill panel's 0x548D60 (0.73, register in the title's colour stores,
     9 forms).
   * optdlg.cpp (the client's file; WinMain's 0x847D20 dialog stays, D69): 0x84BE60 (target_generator_summary, register 0.68): an inline operator|= gives the siblings'
     bytes (0x4F58A0 / 0x835390 / 0x83D290), not its ebx form.
   * ui_starbase.cpp: UIStarbaseClass::Unknown_54 0x634140 NOT EXACT (20 masked rows, frame exact: item 10; once 0.55, SU1: frame 0x1D0 vs ours 0x1A0, every later stack
     offset differs; the first entry's `std::string("")` is out of line in the client; zero in ebx vs eax): try one RefCountPtr
     per Create_Get / Create_NEW block and three char[32] name buffers.
   * ui_analyze.cpp (AN1; UIAnalyzeClass 0x11C over Unknown5BB320Class, ui_manu.cpp's near-copy; ui_analyze.h
     interim NAME 1): slot +0x60 0x544D80 functional (AN2; inline budget: the client calls the finds / Casts out of line); Validity (0xC41640) and Mode (0xC41634) are one
     field type each, shared with ui_manu (0x5468D0 is called from ui_manu's 0x5B1230); NOT EXACT 0x544D80 (24 masked rows; agy Neon next). The file-wide question, why the client calls
     Find_Field / Cast out of line, also covers ~10 of ui_manu's NOT EXACT functions.
   * ui_playeropt.cpp (CP1; UIPlayerOptClass 0x114, ui_friends' twin, 0x5D8C40-0x5DAE8F).
   * avatar_pip.cpp (AP1; AvatarPipClass 0x3C, 0x7E31B0-0x7E49AF): NOT EXACT 0x7E3A20 (4 masked rows after the float Translate overload, the robj local that merges the release tails and a dead pos copy, provisional in item 8; left: Rotate_Y's operand order).
   * ui_ptrade.cpp (PT1 / PT2; UIPTradeClass in sclient.h, interim D137, base Unknown5BB320Class, 0xE8): NOT
     EXACT only 0x5E2CE0 (0.84, register: key 3 reads the client through edx, the client eax; 7 forms). 0x5E1B80 / 0x5E1B90 are the previous file's.
     money.cpp's operators 0x4F0500 / 0x4F0700 / 0x4F0740 are stubs in clienttest until money.cpp links there.
   * ui_friends.cpp (FR1 / FR2; UIFriendsClass 0x14C over UIChatPanelBaseClass, 0x58F0F0-0x5921F0): all exact (0x5908B0 by B27).
     ui_friends.h interim (NAME 1).
   * The item examination window (IE1 / IE2; ui_item_examination*.cpp, 0x531430-0x53AB4F): ui_item_examination.cpp's
     local LineDisplayClientClass onto the real header in a line-neutral edit.
     Interim names (D137): ui_item_examination_attributes / _description / _specials.cpp.
   * The expression library (app/shared/expr/, EX1-EX4): NOT EXACT expr_math_parser_impl Add_Similar 0x4D0DF0
     (register), Parse_Level 0x4D10E0 (inline budget: a token scope closing before the returns, untried);
     Visit_Binary 0x4CB260 / 0x4CFB00 (shape: a merged tail, 28 calls vs 24);
     0x4C7B70's guarded initialiser wants a D99
     row. Lead (tools): a vtable-slot pairing for the operator classes' byte-identical dtors / deleting dtors (~60 addresses
     in 0x4C9EC0-0x4CAC60 and 0x4CE2A0-0x4CF500, "multiple" today). Interim names (D137): expr_lexer_matchers.cpp,
     expr_math_token.cpp, the expr_math_float / int headers.
   * **vector<string>::erase's callers and the chat window (CH1, CW1, EB1):** the unwritten callers of vector<string>::erase 0x4FC7C0, to start
     from EB1's rule (workflow.md §3.1): the ui_chat_window's dtor
     0x562440, sclient 0x74DFF0; other sorted-insert loops with `it++` (ui_guild's member lists,
     ui_friends) may want `++it`; cpacket
     0x73B150 (0.42, the range ctor 0x73F680 out of line);
     symbols.json's name for the thunk 0x4105DC ('DynamicScreenMeshClass::Set_Aspect') is wrong: it is
     ChatPanelInterface::Unknown_565F60's.
   * **sbaseview.h / ui_refinery (RF1):** sbaseview.h's SBaseViewUnknown184Class -> `class
     UIRefineryClass;` with the SEND_SYMBOL_PAD sweep in the same change (a plain forward declaration gained 0x702240 and
     lost 0x758210), then drop sbaseview.cpp case 5's cast; ui_refinery near misses 0x5EDCC0 (0.77, inline-budget: the
     'NegotiatedCost' Cast out of line, 0x5EDFD0 (0.38, a probe reached
     0.48).
   * **ui_chat_panel 0x56B700 (OP1):** its NOT EXACT may be request 6's fields (the client: channel in Unknown24,
     " " in Unknown34; ours Unknown14 / Unknown24).
   * **fontsys (FN4):** 0x6CCE60 (Update_Text's countdowns,
     0.48, no attempts yet).
   * **Font types:** Font32Class's XSpacing / MinSpacing reachable; unknown_6ca0c0.cpp and unknown_6cce60.cpp merged
     when evidence names the object (D137); FontSys::Font +0x24C as `RefCountPtr<Font32Class>` (0x588DC0 passes
     its address as one); sclient.h's `SClientFontDatabaseClass::Unknown_6C52B0(int)` is
     `FontStringFilesClass::Load(const char *)`. FontColorStruct / FontEffectStruct stay in their .cpp files (in
     fontdatabase.h they cost Load_Init its match).
   * **Leads from the POC client's queue (`.work/poc/ledger.md`; the client is now the one build, `build.py link --program client`, run by `clientrun.py`):** Next, in order: avatar.cpp's functional NOT EXACT functions toward exact (RefCountPtr members +0x2B0..+0x2E4 /
     +0xBC as the client has them; 0x782200); gen globals the client starts at 1 (0xBB9654, 0xBBB084) and TextureLoader's 0xC01290; the /O2
     constant-in-ebx residue blocking 0x769500 / 0x769680 (.work/wt/lgx/.work/lgx/find_ebx1.py);
     ui_registration.cpp's rest: 0x5FA0B0 (the getter
     0x5FFFE0 pairs with 0x5FBD30), functional toward exact 0x5F9460 (attempts.csv rows),
     ro_funcs 0x496960;
     ENBAssetManager (enbassetmgr.cpp: EA published it, `C:\EnBDevelopment\EA\CnC_Renegade\Code\ww3d2\hueshift\
     enbassetmgr.cpp`): the ledger's queue: BINK (E&B's
     BINKMovie gaps 0xA161B0-0xA17330), SORT2-3, LD2 (shipcust_desc), DW's icon / move / toggle.
     Leads by file: tooltip
     0x6AB930 / 0x6ABC60, filter match
     udpconn's constructor,
   * Leftovers by file (attempts.csv rows for each): cordcon handlePacket / pumpInternal (match the timebufs' frame offsets +0xE8 / +0xC0 first), openc / write (register);
     cordmgr Pump / Go_Away / ACK2;
     font32bit Make_Proportional 0x6BC120 (75); fontsys
     Render 0x6D8270 (compare order + floor / scale form)
     (functional);
     dynamic windows' Set_Alignment; ui_avsel 0x55F140 (erase inline on the FAIL_IF path), 0x55E070
     (register); htmlview Parse exact (frame: 16 Wstrings, 4 attribute stacks; `.work/HV3`) and a harness test for it.
     Files: interface_scene's 0x6DAD40. Header merges:
     ui_avsel's UIAvselEditClass onto textgadg.h; P-UI-2 (intrface.h's __INTRFACE_MEMBERS guard); P-MC-2 / P-LINK-2 (the font
     globals 0xBE67B8 / BC / C4 and Unknown_496110 one type each).
   * ui_combobox.cpp (CS14 / CS16 / GS1): its stand-in GadgetClass -> the real gadget.h (then gd_slider.h can be included; the rows and the
     text field +0x5C bit 4 / +0x61 / +0x68 FontSys * belong to an unidentified derived gadget); ui_manu.cpp holds the
     same kind of stand-in.
   * ui_ship_cust.cpp (CS21 / SC1: the starbase's buy-ship window StarbaseShipCustomizeInterface, RTTI 0xB89BB0,
     declared in ui_ship_cust.h; ctor 0x6181B0 / dtor 0x6186A0 exact; 28 exact): NOT EXACT (attempts rows): slot +0x54
     0x618CA0 0.73 (SC2: every call matches; registers left: Selected_Decal via [ebp+0xF0] where the client reuses ebx,
     eax / ecx / edx swaps),
     0x61A4D0 0.76 (the client calls _Tree::begin 0x61FBE0 out of line; routing through 0x61BC50 does it but puts _Inc
     out of line and loses 0x6209D0; tail registers), 0x61BD80 (item 10's partial row), 0x61F250 0.78 (register: the inlined
     0x61AD30's hull / wing loops),
     the part's operator= 0x619320
     emitted, not exact (its loop pointer starts at +0x08, the client's at +0x18).
   * POC character creation (full-flow input `.work/run-2026-11-04/in_full.txt`, coordinator
     check `.work/coord/pocfull.sh`): swatch (negative) and secret decals untested; the functional
     NOT EXACT functions toward exact: decal Load's two base materials use Create_NEW for 0x75CFA0
     (same body as Create_Get 0x47D040; the name is a guess until another caller of 0x75CFA0 is read: proj_decal_manager
     0x7633E0, galaxy map 0x7B2B30);
     ui_shipcust's (CS3 / CS7 / CS9; attempts rows for each): 0x627200 0.86 (LIMIT REACHED;
     by-value signatures landed 5e63a2c2: frame 0x30 vs 0x2C, ebp pushed per case, case 0's Unknown054 test branches the
     other way);
     ctor 0x622180 0.37 (the client calls ShipCustPartClass's operator= 0x619320
     out of line), 0x621390
     0.65 (register; push_back drops 0x8810F0-0x881250's duplicates, still held by pknamedecal: D66 (i)); LIMIT REACHED),
     ShipPip (PIP, CS5) 0x80CE10
     0.84 (7 bytes: one `mov ecx, edi` in the inlined Translate(-center), docs/attempts/80CE10/; no other exact
     client copy of the inlined Translate(-v) exists to compare with), 0x80D5E0 (31 masked rows, was 116: r17 / r19 Translate FPU order, eax / ecx at four Unknown_80E7D0 sites; the inlined
     Unknown_80E7D0 returns in eax, the client's in ecx; likely 0x80CE10's blocker: wwmath's Matrix3D::Translate inline body),
      avatar.cpp (CS12 / CS15: the file follows the client's address order,
     padded to its `__LINE__`s; re-pad after edits with `.work/cs12/reorder.py SRC OUT`): every member the client holds
     as a RefCountPtr is one now (AR1); AR2 / AR3: all but 20 of the 138 functions from 0x77B870 exact
     (ctor 0x77B870, dtor 0x77C080, the LOD overrides; PlayerNLPClass's ctor / dtor 0x78EB50 / 0x78EB80 out of line in
     nlp.cpp). Interim (D137): 0x782FF0's tail reads Unknown0C0 through a raw `HAnimClass **`; avatar.h's free inline
     `Unknown_Block_Value` (NAME 1, inferred from 0x784700's inline-site count). Left: 0x782200 0.69, 0x780AF0 (LIMIT REACHED); functional for the POC: 0x780810, 0x781EA0,
     0x788900, 0x788F90. `.work/cs12/reorder.py` uses only the client's
     first N lines when the tree has fewer anchors (AR3's rule); the
     teleport loader 0x788F90 functional (NOT EXACT); ctor / dtor; ship_pip's `Unknown_Zoom` is a provisional file-static helper (NAME 1); the server's answer to GLOBAL_CREATE_CHARACTER (LoginTask +0x20 approved,
     +0x1090 errors 8-13) once antprox /REPLAY answers opcode 0x0072 (it logs it as ignored).
   * ui_chat_panel / ui_manu leads (CGP): 0x56B700 register only (178 = 178), inline budget 0x565390, register 0x5AFCD0, order 0x5AFA00.
   * landdmap (TK9, TK18): 0x468920 (the cell builder, NOT EXACT, frame 0x8C vs 0x90 after
     TK18's 22 forms: the client keeps X on the FPU and Y in a spare slot for the upper point, perhaps one inline
     building both points from floats by value); 0x468760 0.46 (generators in docs/attempts/468760/).
   * ui_avatr.cpp (TK6, TK11; AvatarCreationInterface) is ui_avatar_cust.cpp's twin:
     leads 0x553AF0 (ctor), 0x556F80 onward, and ui_avatar_cust's 0x54B370-0x550670 (a function rebuilt in
     one is the template for the other); 0x55C350 sits at ui_avatr.cpp's end (interim, D137: in the client after line
     2207).
     scriptedmovie's 0x8099B0 (register 0.82) blocks vector copies (with Create_Object 0x804290, exact now, it held five: recount).
   * hash_map() copies (TK5): 12 out-of-line hash_map() copies besides lookup_table's 0x4EE810 (exact now)
     go exact with _M_initialize_buckets written out in sgistl's three-argument hashtable ctor (sgistl_adapt.py;
     `.work/tk5/sgistl_g.patch`: +19 and +11 tie-break) but lose 66 (the hashtable(n,hf,eql) copies inline into their
     class ctors; `.work/tk5/cmp_g.log`): a lead, not landable.
   * sbaseview.cpp (SBV / SB2 / SB3 / SB4): 0x6A1180 is exact (B30) through the file's include order (codegen, no client evidence: provisional; frameint.cpp's 0x53EB00 is the same code). Interim (D137):
     sbaseview.h's +0x184 / +0x188 / +0x198 neutral stand-ins.
     unknown_490900.h (SBaseViewUnknown68Class = ScriptedMovieViewerSettingsStruct, +0x00 the scene LightClass) is interim
     (D137): revisit when 0x4909D0's file is found (its lights may be Vector4s, as 0x6A0590's are).
   * aux_roots' colour 0xB00A00 is probably wwmath's Vector3 (its
     KVPair's Get_Type_Name 0x4B24F0 returns 'Vector3'; keep BLOB_NE's dword operator!=). Leads: ui_group 0x5946D0's
     Action2PacketClass string `_Tidy` (case 35-39 or pkaction.h), then 0x593180 out of line; SClient::Shutdown
     0x741BB0 (implicit, inline-shaped dtors of SClientUnknown1334 / 1338 / ProjDecalManager); landdmap 0x466F60's
     spacing temporaries.
   * SY1 / chat panel (ChatPanelUIBase): the POC replay (WE1's input) crashes after world entry in
     ViewClass::Unknown_14+0x44 reading 0x88 (SClient::Do_Frame -> MainViewClass::Unknown_14), with the baseline exe
     too; replay the POC once for the chat panel's real handler registration (P-OM1-1). Batch b1108's leads
     (attempts.csv): 0x788900 (shape, 0.59), and RT1's 33 only-closer stashes; D185's helper-copy
     cases 0x44E470, 0x500760. 0x56C180's NOT EXACT note predates the SignalMap retype: re-check.
   * ui_registration.cpp (RG1): 0x5FBD30 (Next) and 0x600000 (reply handler) are written NOT EXACT; the likely yield is the out-of-line STL copies at 0x604xxx-0x60Cxxx,
     which need the real 0xF4-byte entry type. Sub14C's slots 0x7DFED0-0x7E15B0 are real code now
     (unknown_7dfed0.cpp, XR2); the 0xB08C90-range flags may read 0. Function starts for 0x5EED20-0x5EF070's `$E`
     initialisers would let them count (D99). 16 NOT EXACT (attempts.csv).
   * money: ui_popup_browser's ctor, the camctrl stubs of states 3, 7, 9 (A5, functional). Leads: LegoClass::Unknown_3C to
     `const std::string &` at the next symbols.py refresh (WE8: loses 0x72CBF0 now); the enum-statics header 0xBE3B44 /
     0xC416A8 / 0xC41658 (0x68FAE0, 0x54B6F0; NM1).
   * radar_data / kv_encoder, not rebuilt (RD1, KV1): 0x497700 (RObj2Texture) uncredited.
   * WE1's functional 0x744690 (NOT EXACT) toward exact.
   * The triage plan's runs (D163; the log entry of 2026-10-31 15:40): `.work/triage/plan.md` (rerun `triage.py plan`
     after each run): 33 runs of 3+ neighbouring functions with no pair and one suggested file, 10 agreeing with both
     neighbours (the hint's file was right 23 of 23 in TG1 / TG2's six; the 2026-11-05 night run found it wrong for
     ui_item_examination's panels; on 2026-11-06 the file was right more often than its boundaries, see that entry), 16
     naming a file not in the tree; 2,735 template instances; 379 library
     kinds in the app range to check against gaps. Each run is a bounded builder item: claim the bare range
     (`run_branch.py claim 0xLO-0xHI`). The table is tracked in `docs/data/triage.*` (D172).
   * ui_guild.cpp (provisional): 0x81C380 is exact (B38); its string helper
     0x81D290 (calls 0x4FB810 / 0x4FC990).
   * client_item_property_builder.cpp: 0x522860 exact (B34); ui_item_examination's router /
     builder stand-ins (need D218 carried out first: UISlotInfoItem = InvDataClass, UISlotInfoItemUnknown54Class =
     InvDataPeekClass in shared headers, ui_item_examination and inv_render onto them). client_item_property_attribute.h:
     the client's inline code the tree lacks (13 functions, 18 asserts, used by its includers); the visitor's slot +0x20
     takes a ClientItemPropertyClass * (the base's Accept passes `this`: retype with symbols_named.json `replaces` rows);
     0x51F8E0 (7 bytes, no callers, stores RefCountClass's vtable, between dynamic_window_vertical and the base: an
     out-of-line inline destructor copy of one of the two).
   * ui_jobs.cpp: 0x5A3FB0 (the client expands the job's delete and list::erase three inline levels down).
   * ui_trade.cpp: NOT EXACT 0x651510 (register), 0x651F60 (register 0.68: the client pushes a zeroed edx twice on the -1 call), the insertion sort 0x653450 (by price or by name; inline-budget 0.23, stash docs/attempts/0x653450/:
     ours makes 41 calls against the client's 31, compare which before trying assign forms); the hash-set users
     0x652030 / 0x6522D0 (likely an SGI hash container local's dtor) / 0x652670.
   * The inline-budget census (any file): its `o` entries in small callers, lever (a) or (b) (workflow.md §3.1; lab paths
     under Tools).
   * fontsys.cpp: Update_Text 0x6D64C0 (a round of its own, Fable-eligible per D72; F1): the client calls Convert_Color_Clamp out of line twice and ShaderClass::Reset where ours calls Clamp_Color, three `??_H` vector ctors, the argument read as a dword; 0x6D60C0 (69: the Play_Sound_On layer with three dead Is_Empty reads gives masked 45 but is a budget device that makes nothing exact: stashed docs/attempts/6D60C0/, not landed).
   * sclient.cpp: 0x741180 (above).
   * **World leads (GS1, ID1, SB1, TX1, SK1, CE1):** the dtor behind table 0xB08C34 (SG1; item_effect_description.cpp
     is E1's, see below); the 0x42A410 key-binding writer's retype (ControlKeyComboStruct against KernelEventClass); Unknown_671300Class's
     second ctor argument as RenderObjClass * (UV1: ui_cpit passes `(int)uv`; ui_avatr / ui_avatar_cust's local declarations
     must change with it); the chat panel's
     missing tabs and dynamic_window_background.cpp(147)'s AnimationData assert; money.cpp's 0x4F1E20 (number to words, L15's lead); SB1's next ui_starbase lead 0x640360; symbols.json misnames 0x58A640
     (it is UIDynamicWindowClass::Get_Center, SK1); antprox's replay does not echo CLIENT_CHAT_REQUEST 0x00A3 (antprox repo).
   * Work item (evidence-backed): rename Unknown78A910AvatarClass +0x3B9 to `Sequential` (the client's INI key; B1's P-B1-1).
   * ui_starbase.cpp / starbase_lights.cpp (B1): the +0xD4 stand-in's SGI hashtable / list internals 0x643930-0x643C20 and
     0x644740-0x644C10 want a real `hash_map<unsigned, UIStarbaseUnknownCCClass *>` at +0xD4 on sbase_info.cpp's pattern;
     open in the range: 0x641FA0.
   * sgistl (L8): `hash_map(size_type)` instance 0x699150 (inline-budget); the identical `~hash_map` instances 0x697A10 /
     0x697D70 / 0x698530 are ambiguous (lead in libs/sgistl).
   * co_data.cpp (L7): Get 0x79E300 is the one residue the 57 byte-identical instances wait on (Parked leftovers; P-L7-1); the 56 functions of the Opus queue's list 1 wait on it too (wrappers byte-identical to 0x509C10 / 0x78E870, told apart only by the call target), parked until a lever is proven elsewhere.
   * Item specials (X1): Family-wide names for the base's Unknown fields: P-L14-2.
   * Chat panel child windows (L13): the NOT EXACT ones of the CP1 / CP2 / CP3 files are in item 10 (lead: an inline TextGadgetClass setter for the +0x58 / +0x38 pair).
   * Gadgets (L12, G1): 0x6B56A0; the private GadgetClass views (P-L12-4, left of D239).
   * ui_combobox.cpp (L10): lead: own-slot Unknown_58() at the first ctor's end; the empty 0x57A310 expanded in
     Toggle_Drop_Down / Add_Item as the budget notch.
   * **wt/Q1's forms:** ui_chat_window's Vector3 tl, rebased onto the current ui_analyze / ui_manu, or dropped.
   * **Block-shape frame lever (D252)** across the frame class's remaining members, then the parked ones once each.
   * **Inline-budget class's 'multiple' callees through their callers (CR8: 88 app multiples left):** lead: align a located caller's calls only over the tied symbols the client's branches reach (0x56C180's Create_Get); 0x56CD50 / 0x780810 need app inline-budget fixes, not crediting.
   * **aux_roots' 9 untried functions** (pad-sensitive: one builder, the landing retunes).
   * **Starbase render stalls:** ours-only stalls over 5 s in `_play7` (SBaseViewClass::Unknown_0C into WW3D::Render).
   * **The starbase gadget's file** (unknown_6b6050.cpp): confirm its range (0x6B6170 is not a function start).
   * **Client-names rows with most work left** (counts of 2026-11-14, recount with notexact.py first): co.cpp, ui_registration, mainview, ui_manu, attrib_dir, ui_chat_panel's rest, ui_scan.
   * **ui_interrupt.cpp:** its local inline `operator >` and `Millisecond` say "duration.h's, not rebuilt there yet";
     app/shared/duration.h exists without them: move them into duration.h (pairs checked) or drop the interim note.
   * **Placeholder tags:** "NAME 1 neutral placeholder" on Cord_CRC / Cord_SHA in app/client/unknown_8b3e70.cpp / .h and
     libs/wwonline/wlib/unknown_8b45b0.h, names symbols.json already has: retag or drop.
   * **Score snapshots in comments:** "NOT EXACT: 0.93 / 0.72" figures (linebox.cpp:83, nav_list_line_draw.cpp:130, ...):
     re-measure or drop the numbers at each file's next edit.
   * **0x4DD240 AttribDirCollective::MemberStruct:** its caller Add_Member is exact now.
   * **wlib 0x8B6FE0** is a second byte-identical Wstring::get and needs its own symbol.
   * **Static initialisers left after XA:** unknown_memregistry's `Servers` sits in a local holder class (interim, D137): make it a static member of MemoryConnectionFactoryClass at memconn.h's next pad retune (memconn.h reaches sclient); crediting-only: co.cpp's basset.ini local static atexit 0x6F5830 (not in the CRT table), the ui_refinery / ui_registration flag initialisers (byte-identical copies). Provisional names: DbgStepDeque, MemoryServerRegistryClass, event.cpp's two `{"", "", -1}` statics, ui_manu's Unknown_Filter_Seconds.
   * **Ties after CR5 (fresh objects, `.work/hm/check_fresh.log`):** CR5's 34 "cands=0" ties, a different class. Use verify objects for any tie analysis, never main-tree build/app/obj.
   * **App CRT / atexit initialisers still not exact (`.work/xi/list.tsv` is the old list; the aux_roots.h split, the PermStringInit pairs and most `<string>` guards landed):** 7 `<string>` guards (guard + Delta); 13 of the 75 delta-typeid-init rows (VC6 batches T<float> / A<InvSlot> into the ctype guard; the non-template UnknownRTTIClass<T>::Cast form was rejected: the client reaches Cast through auxdata.h's Unknown_Find_Field, assert line 155, and no client form supports a direct call; the rows stay open with that lead); 16 `<string>` guards objmatch credits to a neighbouring object (SG's "thief" guards; queued); the old list's 14 guarded atexit stubs and 49 other starts are not recounted. Client families: `.work/dt/cset.log`; land.obj's empty ctype id `ret` 0x46C710 has no guarded initialiser.
   * **Image (tools/re/imagediff.py), the last extra app CRT initialisers:** ours runs 942 against retail's 940 (`binary.md` §5.3-5.5): the files still left are viewbttn, main_client and ui_mfd_extended_context_strings (+1 each: one header split each, on the CRT table's object order) and message_server (-1); a lost address needs a D240 entry with that evidence. The app-wide `<string>` census for viewbttn / main_client (which objects hold a guarded `<string>` initialiser) is a tool item (item 9).
   * **Image, the exact build's .text surplus (D286):** with retail's object set on the line (`build.py link --program client-exact`), the code before deffont (0x683940) runs +4,576 bytes late and +4,752 at the end of the app region; .text 0x6E711A against 0x6E58DD, which pushes every later section one page late (most of the image figure). Find which objects' runs are longer than retail's (our map's per-object .text against retail's object runs, binary.md §5.4's +7,304 at its time): not-yet-exact functions, padding of objects retail lacks, COMDATs placed in another object. A change that removes an object of retail's set only cancels the surplus (D286's calls).
   * **Image (retail's link), source changes measured by binary.md §5.8 / §5.9 (each a VM verify):** (a) the auth product id "2184": a new interim header (D137) with `static char *AUTH_PRODUCT = "2184";` included first by the 218 objects §5.8 lists, each on an existing blank line (tsk_login keeps only its AUTH_INI on its line 30, ui_registration its RegistrationGameId); (b) the emote tables (EmoteNames[7], EmoteSounds[7]) as static arrays in pktriggeremote.h, which emote_data.h includes; co_data.cpp's include of emote_data.h becomes `class EmoteDataClass;`; the include moves of binary.md §5.10 so each object's .data opens in retail's order (9 right, 0 missing, 0 wrong; 448 bytes of .data); cpacket's two unreferenced 0.01f floats after the tables are another file static; (c) unused statics / globals of §5.9's .bss gap sizes in kv_pair.cpp, kv_util.cpp or message_record.cpp, unknown_847d20.cpp or pal_mgr.cpp, the cord files, ui_mfd; (d) the include spellings of ui_analyze, ui_avatar_cust, viewbttn, tsk_login, the first packets object and co_subtype_base (the orphan `__FILE__` literals); (e) retail's full link had 46,082 +- 3 publics: at least ~95 left unexplained (the CRT tail's 370 unmatched functions, 39,878 bytes, settle the library share).
   * **Crediting leads:** 14 ties whose caller reaches a copy outside the symbol's hits (hash_map<string, ...> ctors, Create_Peek, ~GalaxyMapRequestPacketClass).
   * **spln_db.cpp's helpers:** Save_Entry 0x487F00 (inline-budget 0.48: the client inlines Write_String and Save_Curve but keeps their out-of-line copies 0x488FB0 / 0x4881F0); Load_Entry 0x488870 parked (0.30). 0x488260 / 0x488320 have no start. Keep each function's line count (later asserts' __LINE__).
   * **ui_manu 0x5B16C0 (34 masked) / 0x5B1230 (25):** at the 0x5B1ED0 site the client calls the raw find 0x5B70C0, ours 0x5B6DB0: only dropping 0x5B3850's Get_List layer fixes it, which loses 0x5B3850 / 0x5B1ED0; lead: a 0x5B3850 form without that layer that stays exact. 0x5B3640 is exact through two dead root-NULL finds, and 0x5B1230 (frame 0x3C, the client's) / 0x5B16C0 trade with those dead finds (0x5B1230 is 18 without them): they need a 0x5B3640 form other than dead finds.
   * **Work items (run 2026-11-24-night):** 0x53D250's AssetManager / TheInstance read (in #293's range); 7 Delta numbering initialisers in another class order (ui_line_display's `$E338` 0x5AA540 and `$E350` 0x5AADA0 number the delta types' UnknownGlobal IDs from one counter (0xBE3B44) in another order than the client: DeltaTemplateClass<int>, <SkillLevelAvailable>, <bool> rotated, DeltaItemArrayClass too; the IDs are unique and compared for equality only, no visible effect expected; ui_cpit 0x585090; order-only, the auxroots levers). **Tools / tests:** kerneltest does not link (LNK2005 AssetManager, now defined in kernel.cpp: declare it extern in the test and point it at 0xBDADC0; Unknown_Get_Ticks: app.lib's unknown_root.obj pulled in beside the test's clock stand-in).
   * **Names (run 2026-11-24-night):** the assert-text names (`.work/r3/assert-text.tsv`, `.work/r5/audit.tsv` "names" rows: ui_chat_window_split UnknownEC = AnimCombo, avatar Unknown218 = BlendTime, ...); 0xB7D2E0 is OptionFontInterface's type descriptor. N1's thunk-order corrections still open against signature-audit.tsv: private / protected constructors of 0x6A5EA0, 0x732030, 0x539980; 0x77B590's access; 0x56CEC0's const (0x44BAF0, 0x753DF0, 0x4300C0 have no audit row: check them against thunk-names.tsv). Family-wide naming by the thunk order: Value_To_String overloads, the KVEncoder family (Unknown_00 / Add_*), the Send_Packet overrides. Regenerate symbols.json from the objects (`symbols.py --objs ...`) at a quiet handoff (shorts 0x50AAC0, 0x79D130, 0x8879D0 out of short_known after renames; the two S2 named entries).
   * **Behaviour (test plan, run 2026-11-24-night):** sb_jobs_accept's missing JOB_DESCRIPTION (live); sb_jobs' draw count (low priority).
   * **Behaviour (test plan): play1, play1_windows, world_entry at the head vary run to run** (6885980db: 24, 23, 23 / 25 SAME in three default-set runs, a different first difference each run; b2630a8bd: 25 / 25 in one run): run the default set three times at each head (b2630a8bd, 6885980db or later) and compare those three scenarios' verdicts and draw-log signatures before calling either a landing's effect or timing.
   * **inv_data / slot_data:** SlotDataClass::Unknown30 / Unknown40 as `std::vector<int>` with `int` loop variables (may be the source form; it removes 0x688B90's `unsigned long` cast of slot / index; a whole-app verify decides).
2. **Step 9 (D90)**, left in its files (history: the log entries of 2026-10-28 and 2026-10-29):
   * co.cpp: the thunks 0x70E2A0-0x70E2D0 (too short for verify to count); type 28's aim 0x70E850 (frame / shape);
     the base's slot +0x04 0x7251C0 (a pure placeholder) and its attach / detach rows; the damage state 0x6FE1E0;
     0x6FCB70, 0x6FC9A0, 0x6F3FA0, 0x6F4610, Process_AI 0x744260; 0x6FD310 parked for good (IB3).
     Leads: P-DF1-1 (the shared inline-budget cause: auxdata.h's Unknown_Find_Field against 0x7079B0's size), P-DF1-2
     (delta_array.h's bounds accessor stays co.cpp-local until the 0x6FB1E0 canary is understood), `Unknown_Find_Valid`
     and the inline-member form on 0x6F3FA0 / 0x6FBEF0 / Get_Name. SUBPARTS 180 is NOT_DRIVEN until clienttest's fake
     models get slot +0xF8 and an asset-manager stand-in (P-DM1-2).
   * postate.cpp: 0x7179A0 inline budget (a tryv2 sweep). extrap.cpp: its NOT EXACT rows.
   * px: parked Overlap 0x44E470 (the client inlines in reverse source order; lead: a nested helper for the enter
     half), On_Enter 0x44F5D0, On_Exit 0x44F6E0 (a kept `&it->second`); 0x454730 order (leads: an explicit
     Matrix3D::Transform_Vector + Matrix3::Multiply, or A's box built after B's); 0x453F10 (the client keeps self /
     other in ecx / edi from the start; lead: a per-box struct or named Get_*_Vector locals); 0x454590 is a {int,
     string, string} _Construct with callers in three other files, not a px function.
   * cpacket.cpp: ADVANCED 62 / SIMPLE 8 drift (one fix likely gains both: the drift divisor's CSE, the state pointer
     in ebp), CLIENT_CHAT_LIST 164 (each case's return repeats the profile tail; lead: a `break` into one exit),
     START 5 / STARBASE_AVATAR_CHANGE 158 / MESSAGE_CHATSTREAM 95 register, CLIENT_SET_TIME 52 shape, DAMAGE 100 frame.
   * sclient.cpp: P-T18-1 (a rebuilding commit deletes the member's hand-written clienttest stub: Render 0x744690, the
     chat commands 0x74ABC0, Print, Unknown_34 / _64, ...); the destructor's `++it` loop once the UI base exists (P-T7-2); next lead the 0x740050 clear (TestEffectStruct exists).
   * Parked after two rounds: Unknown_50, Pre_Run, Run, Start_Game, Go_Next / Back_Step,
     SClient's Init / Shutdown. D92's Fable round: ClientClass's constructor (item 7).
   * Lead for the rest: the auto_inline lever on other NOT EXACT app functions that call a same-file function out of
     line.

3. **The packet classes:** 260 of 260 declared, about 255 rebuilt. Lead (F9): the shared-helper reading for
   the other app/packets files parked at inline budget whose ctors / Builds / Prints loop over containers.

4. **The SGI hash_map's users (D87):** control_keys_manager's P-H11-2
   pair and Load_Definitions 0x71B1F0 (Fable-eligible); kv_list's 0x4B6B60 (why
   0x4B7030 is a one-caller find instance); co_player_relationship and
   option.cpp after the eval. Load_Definitions 0x71B1F0 is parked (inline-budget). Lead (P-L21-1): find which sgistl `hash_map()` form each instantiation / file uses (per type, not global; from `.work/L21-keep/sgistl-cmp.log`); it may unblock 0x71B1F0.

5. **Land and the views (M2.4, D46):**
   * land.cpp: the big functions (LD7, 2026-11-05; best forms in docs/attempts/46F120/ld7_46F120_c3.cpp.txt and
     docs/attempts/470F80/ld7_470F80_carry.cpp.txt): 0x46F120 60 masked rows (left: the operand order, 8 swaps (`.work/b22/cmp2.py --swaps`,
     `len2order.py`); Nearest_Normal's natural dot order; HeightFieldClass's three floats as a real Vector3 member in place of
     the provisional `Get_Scale()` cast accessor, with the 12-byte by-value slot at -376 and the integer move at 0x46F167 as the evidence), 0x470F80 2042 (left: frame 0x7C vs 0x6C, the loops'
     pointer counters); Render 0x474B30 is a structural gap (the
     client's second dynamic VB / IB pass, inlined render-state debug names); Get_Downhill's case 2 / 3 tail merge;
     Get_Triangles 0x465D30 (its second push_back's end() load; Fable-eligible); Build 0x47A2F0 (parked;
     it can only gain itself, its helpers are `multiple`; its RefCountPtr form parked: the client calls insert(it, n,
     x) 0x47D690 out of line), Update_Patches 0x46B3C0 shape; the stars' Load 0x481DB0 (order); landdmap 0x466780-0x469000's rest (Matrox only, never runs); the global byte 0xBFAE52 set during the prototype load is unknown.
   * mainview.cpp: ctor 0x50B360 order (try SB4's `Get_Client()` lever that made Init 0x50BA60 exact), Update
     0x50F1B0 frame (DurationClass::operator+ out of line costs aux_roots' pad), picking 0x512BB0 shape, 0x5C25C0 shape (the client keeps * 0.01 and * scale apart), 0x514010 / 0x6B4480 shape,
     the three Render_*_Mode; 0x513CD0 / 0x513D20 are ambiguous twins.
   * The views: the loading view's 0x691830 (frame 0x548); the other views' constructors / destructors (mv3dsnd.cpp's, item 10);
     sbaseview.cpp (lead: 0x69F710 order);
     scriptedmovie.cpp (the dtor 0x8008B0, the loader 0x8099B0, 0x8059A0 shape).
   * POC world entry (WE1's path; run `clientrun.py replay --input .work/WE1/input.txt --seconds 140 --shots 1` with
     `D3D8SHOT_EVERY=2000 D3D8SHOT_MAX=500`; in-world frames from ~280000): the POC enters the sector and draws the
     backdrop, the orbitals, the player's ship as retail's, lit by the real lights, under the cockpit HUD with the radar
     panel (ui_scan.cpp). Open (retail ~170 draws per frame, the POC ~114 at WE9; WE7's `.work/we7/drawsum.py`): the
     chat window's split class's NOT EXACT dtor 0x572040 (inline-budget;
     a 0.77 form with dead reads stashed);
     ChatWindowInterface's NOT EXACT (attempts.csv, CW2); the chat reply list 0x56E2A0 (fc_symbolchat.ini: likely
     ui_symbolchat.cpp) and the combo box's ctor 0x578210; the
     PDA's NOT EXACT 0x693E70, 0x695780, 0x695A00, 0x695FE0 and its windows' former POC stand-ins (vault, experience,
     and PW1's D179 stand-ins under the cargo and equipment windows: DynamicWindowIconClass::Create 0x519A20, 0x51A9C0,
     0x66CC00, combo 0x5789E0 / 0x57B480, ship PIP 0x541DE0 / 0x66DA50, stats 0x6A2ED0; the star map
     set-up's class, GadgetPipSceneClass 0x66ACE0, GadgetStarmapClass 0x7B4700); in the world the chat panel's tabs are
     missing and the chat text colour differs from retail's (red against green: SClient +0x13CC, 0x765540 / 0x765BE0 /
     0x765E40), the cargo window shows no items (the replay's cargo is empty: a replay with items is the next check of item_template.cpp) and
     drag is untested; asserts every run: soundlib(838) x4, interface_static_sort_list(503) once, dynamic_window_background.cpp(147)
     AnimationData x4, Mounts inv_data_peek.cpp(104) on the equipment list; starmap_pip.cpp's rest (0x7C2DA0-0x7C30E0; NOT EXACT 0x7C0C80, 0x7C1770 (frame, 0.88: retry the slot order now that +0x68 is a
     Vector3), 0x7C2060, 0x7C3830) and sclient.h's +0xA8 as UIStarmapClass (mainview including ui_starmap.h lost
     0x512A00 / 0x514960: read its objdiff first); ui_scan's 0x610370 (inline-budget), UIScanThreatClass::Unknown_Refresh (declared, inline in 0x60DF90 / 0x60F1A0), NOT
     EXACT 0x60E300, 0x60E580, 0x60D8D0, 0x60E6A0, 0x60F1A0; the target lines need a replay that selects a target;
     Jupiter needs its CREATE + PLANET_POSITIONAL_UPDATE in antprox's replay (antprox repo); the render states:
     rs_list's twins 0x45A750 / 0x45A7E0; enbscene's NOT EXACT 0x75F8B0 (field-offset) and 0x75FB00 (FP order);
     camera_manager.cpp / camctrl_takeoff.cpp's local MainViewSceneClass -> enbscene.h where lines hold; Evidence-backed
     cleanups: the 0x755AF0-0x755C30 COMDAT copies are sclient.cpp's, tied to SClient::Init 0x741180 (NOT EXACT).

6. **Step 8's tail:** at LIMIT (Rate Count, the UDP constructor 0x82CBF0 register: try
   tonight's thin-forwarder / `it._Inc()` levers first) or in the Fable queue (TimedLog 0x824540).

7. **The Fable queue** under D89 / D97 (by unlock value; D136: not pruned, rounds scheduled more often):
   Load_Definitions 0x71B1F0 (25 masked rows; left: First_Valid 0x71BCC0 out of line in the client at the section line,
   the fourth KeyMappingStruct temporary's array constructor inline; untried: the loop body (auto_ptr, psw / sim
   references) with the missing layer, and a check whether 0x71DCE0, emitted but uncredited, is ambiguous with three sibling
   constructors); P-F8-3 (0x6FBEF0 with a per-field inline
   helper, low priority). Low priority: TimedLog 0x824540 (P-S1-1), option.cpp Get_String 0x7F9700 (D108),
   CLIENT_CHAT_EVENT 0x73B150 (P-T20-1), the kv_list destructor's twin 0x4B6B60 if a lever appears, the distortion
   draw 0x9961E0 (LIMIT), the ShdMesh ctor 0xA08F80 (LIMIT). Out for good (register / order): Make_Screen_Shot,
   Update_Movie_Capture's LockRect residue, Rate Count, Run / Start_Game / Go_*, 0x6FD310.

8. **Provisional placements (D137;** revisit when evidence appears; new ones are added here and marked
   `// PLACEMENT: provisional (D137)` in the source at each file's next edit, three files so far):
   co_subtypes.cpp / co_subtype_base.cpp (D122, D132: no __FILE__); unknown_px_callbacks.cpp (D124) and
   unknown_px_factories.cpp (D139); PxObject 0x4557F0-0x455860 in px_collision.cpp (D125); px_wrapper.h (PX1); the
   view at SClient +0x1358 at mainview.cpp's end (D138); the Doppler flag 0xC404F8 in mainview.cpp (P-MV1-3); the
   0x514CC0-class and Unknown65B810ViewClass files (LD4); step 8's unknown_memregistry.cpp / unknown_listener.cpp /
   unknown_rate.cpp (D86); inpkeys.cpp (H19); unknown_font_split_string.cpp (LS1: between split_string.obj and
   symbol_substitution.obj in link order, so its real name sorts between those); Unknown5BB320Class in sclient.h
   (CP1); ui_group's +0xE8 object 0x5927E0-0x593180 in ui_group.cpp (UG1); rs_track.h's
   interim rs_list / rs_proj_sup classes (RT1); scriptedmovieline.cpp / .h (LC1, 2026-10-31: the object
   0x7FFC50-0x7FFE9F between option.cpp and scriptedmovie.cpp, no __FILE__); unknown_screenfade.cpp (TG3,
   2026-10-31: the screen fade / letterbox object 0x7FF010-0x7FFC4F between option.obj and scriptedmovieline.obj,
   its own statics, no __FILE__; NAME 1); from the 2026-11-02 runs: unknown_6ca0c0.cpp / unknown_6cce60.cpp (font
   layout), unknown_msgbox.cpp, unknown_51c800.cpp, unknown_515640.cpp, unknown_458710.cpp, unknown_45e3f0.cpp,
   unknown_message.cpp / _record / _server / _filter (and Unknown_4BE9D0 in the filter's), mousetbl.h, enbassetmgr.h.
   Added by later runs: delta_visitor.cpp (KV2), unknown_45d840.cpp, unknown_763e00.cpp/.h (RS1), cammod.cpp, camctrl.h,
   unknown_798ae0.cpp, unknown_7979a0.cpp (CM1), ui_proc.h, observer.h (UP1; the .cpp names are the client's),
   TimeMgrClass (SN1, D24 NAME 3), DeltaVisitorClass::Visit_Children 0x4B0860 left in unknown_root.cpp (moving it loses
   0x4A46F0), kv_encoder.cpp, kv_acc.cpp, kv_acc_string.h, kv_acc_time.h, kv_time_adds.cpp (no `__FILE__`;
   KVFilterEncoderClass's 0x4B5AD0-0x4B5D70 belong in kv_encoder_base.cpp's object by position, `<string>` initialiser
   at 0x4B5E80), 0x7BE5A0 as closing radar_system_data_cache.cpp and the PermStringInitClass static at 0x7BB180's owner
   (position and shape only, RD1), starmap_data.cpp's local `RObj2Texture` stand-in, ui_registration.h's classes under
   `__UI_REGISTRATION_MEMBERS` (they left the .cpp to hold the ctor's assert on line 369), slot_data.h's name (RTTI's
   class, link order only; ui_slot_scut.h and three others keep SlotDataClass stand-ins), skill_ability_names'
   `Unknown_815320`-style free functions, radar_system.h against sclient.h's same-layout stand-in, radar_system.cpp's
   `PDAInterfaceUnknownA0Class : MapPipClass` (base unverified), targeting.cpp's name (no client string; the asserts say
   'targeting'; sorts between target_reticle and ui_starmap), 0x68FB60 / 0x68FC80 at inv_render.cpp's end (P-IR2-1),
   unknown_67d430.* (no __FILE__), unknown_671300.h, ro_offset.cpp, ro_proxy.h's name, unknown_45a090.cpp and
   unknown_45f390.cpp (the 'link' and 'sound' render states; rs_link.cpp / rs_sound.cpp would fit the link order: no
   client string), ui_mfd_extended_context.cpp's name (NAME 1), target_generator_summary.cpp's name, the Unknown_B0804C
   tooltip width in gd_attrb_skills.cpp, ui_starmap.h's StarmapPipClass.
   No __FILE__, or a name from a window string: unknown_7cef30.cpp / .h (XR1: the
   subs-interface account client, RegistrationUnknown1ACClass, object 0x7CECC0-0x7DFE70), unknown_7dfed0.cpp / .h (XR2:
   Sub14CImplClass, the registration reader over MSXML), unknown_7e1e40.cpp / .h (XR2: Sub14CUnknown18Class, the reply
   download; the account / subscription XML reader range 0x7C9000-0x7E3000 between ui_starmap.cpp and avatar_pip.cpp), ui_log.cpp ('UI_LOG', the log book window) and ui_guild.cpp ('UI_GUILD'), both TM1's, ui_jobs.h (JB1:
   UIJobsClass over Unknown5BB320Class, interim), client_item_property_builder.h (IP1), ui_guild_list.cpp / .h (GL1:
   'UI_GUILD_LIST', object 0x81E030-0x81F0FF), client_item_property_unknown_529810 / _description / _name /
   _option_auto_fire.cpp (IP2: the property classes 0x529810-0x52B380 without a `__FILE__`), client_item_property.cpp /
   _attribute.cpp / _attribute_distance / _float / _integer / _percent / _seconds / _string.cpp (IP3: 0x51F900-0x521B1F,
   no asserts), ui_inv.h (UI1: UIInvClass, named from the file, D24; no RTTI) and ui_slot_data.h (UI1: its base
   UISlotDataClass 0x62DE80, declared only; ui_attrb_skills.h's Unknown62D1F0Class may move onto it),
   ui_option_account.cpp / .h (MT1: the options' account
   page 'opt05a', UIOptionAccountClass, no string names the file), ui_option_channel.cpp / .h ('opt06a') and
   ui_option_check.cpp / .h ('opt03a') (OP1: named after the tooltip sections UI_OPTION_CHANNEL / UI_OPTION_CHECK),
   ui_radio_main.cpp / .h ('cht01', tooltip 'UI_RADIO_MAIN') and ui_radio_join.cpp / .h ('cht03', 'Join Private
   Channel') (CH1: no asserts in either), ui_radio_list.cpp / .h ('cht02') and ui_radio_admin.cpp / .h ('cht05',
   'UI_RADIO_ADMIN') (CW1: no strings name them).

   From the 2026-11-09b night run: inv_data.cpp / .h (ID1: InvDataClass, client `__FILE__` 0xB8FDC4; the header placement is D137), ui_pda_cargo.h
   and ui_pda_equip.h (PW1: the .cpps follow the client's `__FILE__`, the headers are D137), unknown_764fd0.cpp (GS1: the chat
   colours at SClient +0x13CC, no `__FILE__`), gd_inv_slider.cpp's class Unknown669FB0Class (PW1: the name is interim),
   drag_mouse.cpp (SMouseDragClass) and drag_slot_data.cpp, ui_skills.cpp, ui_slot_info.cpp (SK1: names to confirm at their next
   edit; ui_slot_data.cpp's SlotDataInterface is RTTI), ui_slot_data.h (the UI1 entry above: now defined). 2026-11-10: ui_stringentry.cpp / .h (TC1: UIPTradeCreditsClass
   0x649890-0x64A32F, file named from the tooltip section UI_STRINGENTRY, NAME 2; the class name should become
   UIStringEntryClass in a cross-cutting rename: it serves the guild, ignore and friends entries too), gd_dynamicelement.cpp
   (DW1: DynamicElementGadgetClass 0x6686F0, NAME 1, placed between gd_buffgadg and gd_dynamicwindow), gadget_collection_interface.h
   (DW1: GadgetCollectionInterface / GadgetEvent are RTTI names, the header's name is interim), ui_guild.h (CP2).
   unknown_5bb250.h / .cpp (Unknown5BB320Class's own header and object 0x5BB250-0x5BB6D0; the link order puts it between ui_mesh.cpp and ui_mfd.cpp);
   eff_rs.cpp (RenderStateEffectClass, name provisional); unknown_signalbase.cpp, signal_list.cpp and signal_map.cpp (the signal
   classes' three objects 0x4F7930-0x4F9BF0, names provisional); unknown_6af220.cpp / .h (the GM tools' player inventory window
   'tsi27a', 0x6AF220); unknown_6b2460.cpp / .h (the GM mission log window); unknown_7c96f0.cpp (0x7C96F0 split off settings_store.cpp);
   settings_store.cpp's placement under app/client/tasks/ (P-M2-3: it sits after ui_starmap in the link order); unknown_5b7ab0.cpp / .h
   (the five-option menu window, 0x5B7AB0); DebrisFieldClass as a view in debrsint.h; ui_power.cpp's name (no `__FILE__`, NAME 1).

   From the 2026-11-11b night run (interim, D137): Bounded_Strcpy 0x4A1590 (unknown_4a1590.h) defined at uvcontrl.cpp's end (P-M1-5; until a file name appears); unknown_4fac20.cpp and unknown_4fb810.cpp (L15: the objects 0x4FAC20-0x4FB800 and 0x4FB810-0x4FCBC0, one header unknown_4fac20.h for the two; no `__FILE__`); unknown_46c730.cpp and unknown_474530.cpp (L20: land's other two objects, 0x46C730-0x4744C0 and 0x474530-0x47F520); unknown_8b4560.cpp gaining 0x8B44C0 / 0x8B44E0 (H1: the CRT wrappers `_atoi64` / `_i64toa`); the class names in ui_option_control_keys.h and ui_option_font.h (CP2, NAME 1); faction_and_reputation's FormationState converters (L19; P-L19-2); `Get_Size()` on DeltaCompoundClass, the base (D1, P-D1-1: the client's FAIL_IF texts do not say which class declares it); mv3dview.h holding the three sound classes MeshSoundClass / MeshSoundListClass / Movie3DSoundClass (L16: split into meshsnd.h / mv3dsnd.h at their drafts, D24).
   Also provisional (D137, mark `// PLACEMENT: provisional (D137)` at the next edit): unknown_431e30.cpp (the audio object after musicmanager; NAME 1, file name from the queue, no `__FILE__`) with 0x433CB0 moved into it (D66); selector.cpp's derived classes in the .cpp (object 0x49FA80-0x4A0B70; class names SelectorClass etc. NAME 3); manufacturing_defs.cpp's UnknownBufferClass ctors 0x845200 / 0x845240 (they open the object 0x845200-0x8462A0); unknown_56e170.cpp (no `__FILE__`; bounds ChatPanelUIBase 0x56E160 and ChatWindowInterface's ctor 0x56F420); ui_vault.h; distance_calc.cpp / .h (0x831E90-0x83209F, after color_common's object; sorts between color_common and effect_description) and unknown_490900.cpp / .h (0x490900-0x491660); emote_data.cpp's SegmentedLineClass::Get_Noise_Amplitude / Get_Width 0x9692B0 / 0x9691B0 (segline.cpp order) and eff_line.cpp's LineEffectClass; UnknownSectorPairClass (NAME 1, sector_types); unknown_445740.cpp (steering object 0x445740-0x448BD0, between main.cpp's object and fp_ita.cpp's).
   Also provisional (D137, mark `// PLACEMENT: provisional (D137)` at the next edit): chat_filter.cpp (0x4E0840-0x4E42B0: ChatFilterClass, ChatWordFilterClass, ChatTreeFilterClass, ChatFilterNodeClass, ChatFilterSymbolsClass, NAME 2; the object next to chat_filter_util.cpp, which has a `__FILE__`; split by the guard bytes 0x4E0810 / 0x4E4290); ui_pterm.cpp (0x5DDCA0-0x5DE6D8) with pt_data.h (record fields named from their ini keys, NAME 2) and unknown_5de6e0.cpp (0x5DE6E0-0x5DE88A: VC6 inlined these tiny functions when defined in ui_pterm.cpp, the client calls them out of line); ui_petition.cpp / ui_petition_player.cpp (UIPetitionClass 0xCC, UIPetitionPlayerClass 0xC8: class names from the tooltip sections UI_PETITION / UI_PETITION_PLAYER, NAME 1; file names by link order and guarded ctype ends); ui_manu_util.h (UIManuUnknownC0Class 0x5B7370-0x5B7A8A, moved out of ui_manu.h; placement by object bounds); timer_manager.h (TimerManager, TimerClientClass, MemberCallbackClass<T,F,A>; object 0x4A0C40-0x4A0F9B, the counter 0x4A0F90 placed by its .bss 0xBE39F4 before uvcontrl's 0xBE39F8); callback_manager.h (CallbackManager, object 0x49B920-0x49D2CF; names from the WWPROFILE label and assert text); safe_ptr.h (SafePtrBaseClass / SafePtrTargetClass, 0x4F5E10-0x4F5F3C; m_prev from a G_ASSERT; 0x4F6160 / 0x4F6190 belong to shipcust_desc.cpp); ui_string_list.h (UIStringListClass).
   Also provisional (D137, mark `// PLACEMENT: provisional (D137)` at the next edit): line2d.cpp (0x6DFD80 splits it from linebox.cpp; no string) with its base Unknown6E1AB0Class (unknown_6e1ab0.cpp, vtable 0xAFF894); time_string_format.h's placement; unknown_4dfbf0.cpp / unknown_4e0700.cpp (AttribLinkModClass, AttribBinaryModClass, AttribSumModClass; objects split by the <string> guards 0x4DF820 / 0x4E06D0 / 0x4E0810); unknown_586240.cpp (UISpaceLightsClass) and unknown_58b680.cpp (UIMountHullClass); unknown_723210.cpp / .h; unknown_761c80.cpp; game_action_validity.cpp (named from the GameActionValidityBitFlag enum's Type_Name, no `__FILE__`); ui_commands.cpp (UICommandsClass, NAME 1).
   Also provisional (D137, mark `// PLACEMENT: provisional (D137)` at the next edit): eff_warp.cpp's name (no __FILE__; object 0x6F25A0-0x6F27C0; 0x6F2690 PREFIX).
   Also provisional (D137, 2026-11-14 night run): unknown_8b3e70.cpp into libs/wwonline/wlib (A5: 0x8B3EC0 non-static, cordmgr's Cord_CRC retired) and unknown_8b5450.cpp with 0x8B52D0-0x8B5450 into wlib/threadfac.cpp (A5; threadfac.h is EA-derived: one item); sclient.h keeps the old CameraEffectsClass view and the SList<UnknownAFFE6CClass> form behind `#ifdef __CAMERAEFFECTS_MEMBERS` (S1: the unguarded form lost pad + 2): one declaration once sclient.h's pad allows.
   Also provisional (D137): unknown_8b5450.cpp holds QB's 0x8B52D0..0x8B53D0 (the _beginthread / CritSec launchers, the same order as matchbot wlib's threadfac.cpp, directly before Runnable 0x8B5450; C5): moving the file to libs/wwonline/wlib/threadfac.cpp (libdefs + shard) is evidence-backed, for a quiet landing; unknown_4f1e20.cpp (new, QC: number to words, 0x4F1E20 / 0x4F2440 / 0x4F25A0; the name is provisional, D137: an iostream object lies before it and the <string> static 0x4F25A0 closes it; C15).
   Also provisional (D137): unknown_7196c0.cpp (the Info / comparators out of mainview, 0x7196C0-0x719730: the CRT XCU table and .bss order), unknown_4a2690.cpp (GClass relations), kernel/unknown_4441e0.cpp; pal_mgr.cpp's 0x848C80 (RelationshipClass ctor: the next object's only function, here by position; revisit on a `__FILE__` or name evidence for a p-file); policy.cpp's DeltaUnknownCounter (the Delta numbering counter 0xBE3B44, .bss order).
   Also provisional (D137, 2026-11-18): kv_filter_encoder.cpp (KVFilterEncoderClass out of kv_encoder) and ui_attrb_skill_panel.cpp (Unknown548D60Class out of ui_attrb), named by CRT entries 85-86 / 226-227 marking their own objects (PS); unknown_4d3190, unknown_70e2e0, unknown_85bf30, unknown_725050, unknown_79d250, unknown_835040 (SG); the class name DeltaDerivedItemArrayClass in delta_item_array.h and the headers aux_ship.h / aux_ship_player.h (AB, NAME 1); the aux_roots.h family headers (AS: aux_group / skill / player / item / manu / lego / faction / buff / harvestable / shipinv / roots_all, a provisional layout).
   Also provisional (D137, 2026-11-19): UIStarbaseUnknown1F8Class in sbaseview.h (its functions span unknown_644e50.cpp and unknown_646170.cpp: its own header once its file is named); kv_acc_string.cpp, kv_acc_time.cpp, aux_decoration.h, aux_shake.h, aux_roots_decoration.h (new files); ControlKeysInstancesClass (NAME 1).
   Also provisional (D137): delta_money.h (NAME 1, SCI); unknown_585920.cpp (0x585920 .. 0x585D10, 0x5860B0, 0x671300 / 0x6714F0 / 0x671570 / 0x671630, all exact): revisit when objmatch places it.
   Also provisional (D137, 2026-11-22): ui_cpit.cpp's inline `Unknown_Cpit_Engine` copy in 0x5821C0 (a second body of 0x584000's code, a budget device; 0 lost, masked 4 -> 0: revisit when 0x584000's inline depth is explained); unknown_6ca0c0.cpp's file-static `Append_Dots` copy (share it through a header, or move 0x6CA0C0 into fontsys.cpp's object: both call Get_Length out of line in the "..." append); pdaint 0x693E70's duplicated sound-42 play block at case 10's inner else (same behaviour, the client has one block); avatar_pip.cpp 0x7E3A20's dead Vector3 pos copy (kept for sum order); enbdazzle.cpp 0x75DEE0's D272 devices (`if (0) { scene->Destroy_Iterator(NULL); }`, `visibility * 1.0f`, `occluders.size() > 0`; verify-neutral elsewhere); ui_starbase.cpp's file-static accessors `Unknown_View_Layer` (for `*UnknownB0->Unknown80`) and `Unknown_Map_Manager` (for `->EnvironmentMapManager`; NAME D10: an accessor's home is open); ui_manu.cpp's explicit `template class UnknownRTTIClass<UIManuTechLevelFilterClass>;` at its end (the D164 precedent in that file; keeps Cast 0x5B7300 exact). Also co.cpp 0x6FBEF0's pass-through two-layer find helpers (Unknown_Find_Inner, *_2L) and its dead Get_Game_ID read (budget devices that made it exact).
   * **unknown_7cef30.cpp / ui_registration.cpp:** 0x60A3E0 (~SubsBundleStruct, now inline) is a COMDAT another object
     contributed (ui_registration's region, its unwind funclets call it): its body into the header so ui_registration holds it
     too (untested: 0x7D3960 / 0x7D3CC0's inline order may depend on its place); ui_registration 0x6053F0 (vector<int>
     insert) exact would give 0x605670 / 0x609000 their contributing holder.
   * **Provisional forms (inline layers and accessors written from the bytes alone; NAME 1):** inv_render.cpp's file-static inline layers Unknown_Cannot_Use / Unknown_Refresh (the client has 0x68EAE0 out of line here and inlined in 0x68E360; they cut 0x68C6B0's residue 27 -> 8 with one D272 dead read); sclient.cpp's file-static accessor Unknown_Chase_Flag for the +0x34 flag (0x744C10; no client evidence beyond the bytes, as ui_starbase's accessors); sclient.cpp's site store `*(volatile int *)&Unknown12B4 = 0;` in 0x744D80 (every client copy keeps the 12B0 / 12B4 stores in source order; a volatile member declaration loses the constructor 0x7405E0); unknown_6cce60.cpp's one-liner Add_Dots (0x6CCE60). c13: galaxy_map_render 0x7AD850's eight dead reads in Unknown_Distance (the inline distance helper) and its Get_Line reference (provisional, bytes only). Revisit each when a name or a caller shows the real layer.
   * **sclient.cpp Unknown_Player_Avatar (PROVISIONAL):** the `env` local and the `/reply` id local are kept on bytes, not on a client name (0x749A70 and its callers); revisit when evidence for their names appears.
   * **ui_mfd_extended_context_base.h and unknown_4441e0.cpp (provisional, D137):** the header holds the initialiser the client has once (CRT initialisers 942 -> 941) and unknown_4441e0.cpp the WinMain generators; revisit with the object-order rule of `binary.md` §5.7 (our object order is LINK's breadth-first first-reference walk from _WinMain@16; a zero slot is the padding of data contributions, S/5).
   * **ClientClass +0x10D4 / +0x10DC / +0x10E4 / +0x1110 as Vector2 (provisional for the Z band and the +0x1110 pair, D137):** the constructor's store order; cpacket stores Min.X / Min.Y / Max.X / Max.Y there; sclient passes &Unknown10D4 as one block; any two-float inline-constructed class compiles the same: revisit when the class's client name appears.
   * **Two provisional spellings (bytes only, NAME 1):** avatar.cpp 0x783B50's RefCountPtr objects through Message_Error's ellipsis (the client's `mov eax,[esi+0x2bc]` at 0x784453) with no flags local; sclient.cpp 0x74CA90's braced if / else lookups sized by the FAIL_IF `__LINE__` spacing, `push_back` and the knob without a local.
   * **IM's object runs (unverified, run 2026-11-24-night):** DeltaVisitorClass::Visit_Children 0x4B0860 sits in delta_visitor's run, not unknown_root.cpp's; Unknown_684E00 is not in deffont.cpp's run; Bitmap2DObjClass's ctor 0x974420 sits in render2d's run; Unknown_429D00 arrived in the incremental update (probably not inpdsp.cpp's).
   * **Chat channel names 0xBA8C20-0xBA8C50:** place them in chat_defs.cpp (their owner, evidence: the client's channel-name table); and find the owner of 0xB90C60, which lies between pdaint and sbaseview (provisional: neither).

   * **Provisional forms (bytes only; revisit each when a name or a caller shows the real layer):** fontsys.cpp's file-scope struct view at +0x254 (0x6CDBC0, pointer stores) and font32bit.h's `friend FontSys`; 0x6D5170's views at +0x2B4 and +0x430 (direct stores, in their own file; real sub-objects: item 1); HeightFieldClass's `Get_Scale()` cast accessor (0x46F120; real member: item 5); ui_avatar_cust.cpp 0x550A10's two dead finds (the middle of the 1-3 exact window, a D272 budget device; 0x6A1C90 now has 0x6A0590's form, identical bytes); px.cpp 0x44C900's line of 72 dead `Notified.size()` reads (D272; client evidence: 0x44D370 is called at all five sites and 0x44D580 / 0x444160 at the end; it earns 0x44D580's pair, removing it returns residue 18); ui_starbase.cpp 0x63AC60's empty `for` loop before the tag loop (a marked device, bytes only: the client's source there is unknown); app/wwudp/unknown_84df30.cpp (CordChannelClass and its pool, split out of the cordcon objects on the CRT table's padding rule and the template-instantiation block before CordCon's constructor 0x84F640; the file name is provisional). shiputils.cpp 0x812390 is a declaration-count tie-break (two hoisted mapper loads, flipped by duration.h's Clamp_Int inline): list it in pad-held.json's tie-break watch at the handoff's pad sweep (D279) rather than retuning it.
   * **Provisional devices and placements of run 2026-11-27 (D272 / D137; revisit when a name or a caller shows the real layer):** 0x73CC90's 8 dead size() reads, 0x7B9DC0's 4 dead `(void)(count + k)` sums, 0x5E5360's dead read, 0x522860's 18 dead sums, 0x64D770's two and 0x64C8D0's six dead max_size() reads (FB25, ui_talkt.cpp), 0x437C30's five dead max_size() reads (B40, musiclist.cpp), 0x7C2760 / 0x5D6EE0's in-TU explicit specialization of Unknown_Find_Set_Field with dead reads after its Find_Field site (B39, starmap_pip.cpp and ui_petition_player_entry.cpp; ODR mismatch in name only), 0x55BAC0's two dead Num_Refs reads in its file-static layer over 0x497300 (B36: the same plain layer recurs in Set_Palette, 0x557290: a header inline over 0x497300 once a second file gains); sbaseview.cpp's include order for 0x6A1180 (no client evidence); pktriggeremote.h's emote tables (c18) and cpacket.cpp's two 0.01f statics (IM15) wait for a placement. More D272 devices and forms (not the client's source; revisit when a name or a caller shows the real layer): 0x622180's loop that clears Unknown220 (the client stores three entries unrolled; the loop is a register lever that cuts 318 -> 62 and behaves the same: replace it with an unrolled form that keeps the allocation), its 9 dead size() and 4 max_size() reads and the file-static +0x3A4 accessor in ui_avsel's style; 0x741BB0's 12 dead member sums (10 is the cliff; they also make 0x702240 / 0x758210 exact inside sclient.obj, which the full verify does not credit); 0x7A8B70's 7 dead SectorNum sums; 0x7EDCB0's 12 dead Num_Records() reads; 0x53EB00's dead text.Is_Empty() and file-static one-line layers; 0x512400's 9 dead ChatPanel.Peek() reads (exact with them); 0x5B4B10's dead Unknown0BA0 sum.
   * **Provisional devices and placements of run 2026-11-28 evening (D272 / D137; revisit when a name or a caller shows the real layer):** ui_verb.cpp's one-line Verb_Count layer in Clear_Buttons (makes the client's own out-of-line size() 0x659BF0 exact, +1, no loss; 0x658C90's residue went 25 -> 41, partial); Get_INI 0x4E9E00's 8 dead reads (53 -> 14; they hold the two exact operator= copies 0x4EAC00 / 0x4EB4C0, so they stay); the other dead reads that make functions exact: one dead `timedlist.size()` in 0x750800, one dead `size()` after the loop in 0x84E260 (with its Message_Count(v) layer), two dead `BytesRead_` sums at the end of 0x850FD0, two dead root-NULL finds in 0x5B3640, five dead `Children.size()` after the ExpectedQuality site in 0x5B4B10, and a dead `std::allocator<char>().max_size()` in the FAIL_IF block of the four InvDataPeekClass getters 0x68A090 / 0x68A270 / 0x68A450 / 0x68A8C0.
   * **Provisional devices and placements of run 2026-11-28 day (D272 / D137; revisit when a name or a caller shows the real layer):** camctrl_dock.cpp's two file-static inline module setters at 0x792750's +0x14 / +0x18 stores (they make it exact, no behaviour change; `budgetdev.py` lists them; the client's source is probably a member setter on CameraModule79C8E0Class, whose header move is untested and touches exact siblings); 0x851AE0 handlePacket's return order (a layout lever, marked in attempts.csv; with its three dead `Sent.size()` reads after the resend insert).
   * **Provisional devices and placements (D272 / D137; revisit when a name or a caller shows the real layer):** ui_scan.cpp's file-static `Scan_Clock` layer around the DurationClass argument (0x60E6A0; the lead is a ClientClass clock accessor in client.h, with one site of evidence so far), NAME 2 file-static layers that make functions exact: `Rotate_Bar` (bar2d 0x6B6900), `Channel_Text` (ui_radio_join 0x5EB2F0), `Copy_Field` (0x4B8A20), `Erase_Char` (0x4FD3B0), `Negate_Float` (0x7140E0), `Set_Target_Speed` (0x7102B0), `Positional_State` identity layers (0x734130), the static inline `Unknown_Damage_Pool` (0x709A40), the protected `Parse_Or_Unrolled` / `Parse_And_Unrolled` (0x49A430), and the dead reads that make functions exact: 104 `Notified.size()` + 31 `(void)(box->Self + k)` sums in 0x44C900 (the grid's mid-plateau, no cap), twelve `Get_Avatar_ID()` in 0x744560, one `size()` + three `Unknown1394.size()` in 0x74BFB0, six `Children.size()` + an unreachable find taking acceleration by reference in 0x717430, four allocator `max_size()` in 0x732880, three `Skill.max_size()` in 0x52F010, two `name.Get_String()` in 0x5BDED0, one `(void)(count + 1)` in 0x596770, the dead self-assignments `up.Y = up.Y; up.Z = up.Z` in 0x718830, two `str.size()` in 0x4FD3B0, three `first.Peek()` in 0x671CB0, `#pragma inline_depth(0)` around the SoundManagerClass ctor 0x75AB10 and `#pragma auto_inline(off)` around 0x7B75E0's helper and 0x5A02E0 (their budget holders). Pad-held pairs (D279: co 0x701D70 / 0x702240 / 0x7045F0, sclient 0x702240) wait for the handoff sweep.
9. **Tools:** behaudit_known.tsv: the three `inconsistent` rel rows 0x851AE0 +526, 0x53EB00 +250, 0x6A1180 +2b5 are codegen (offset shifts; the client's call counts equal ours): add them as known on the tools branch. The site-local volatile reads at 0x5C25C0 and 0x6661F0 are provisional devices: list them with the budget devices (budgetdev.py has no `volatile-read` kind yet). The Claims Action: check that the next merged run PR's pull_request_target (closed) run succeeds and drops
   its claims from `claims-state` (11 startup_failure runs 2026-11-09 16:02Z-18:11Z only, none since, workflow unchanged;
   treated as transient; on a recurrence capture the run's annotations in the UI: `--log-failed` and the jobs API are
   empty for startup_failure). P-LD3-2 (`wt.py bring-over` accepts named D119 ambiguous addresses, checked against the ambiguous
   column) with P-CS1-2 (the same flag for D66 (i) / (v) moves when pairs_cmp's lost-outright list is empty); promote
   P9's worktree scripts (`.work/p9/wt.py`'s leftovers, `checks.sh`, `commit_wt.py`; commit_json.py must keep
   imports.json's maps sorted); the compare-and-swap commit rule (`update-ref master NEW OLD`) into commit_mine
   (H17's race); H16's
   `.work/h16/fm_gen.py` / `commit_h16.py` pattern for generated files; promote the inline-budget lab (IB1's
   `.work/ib1/e1-e11.py` and `census.txt`, IB2's variant runner `.work/ib2/vr.py`: its marker insertion
   shifts `__LINE__`) into tools/re if the census walk goes on; auxroots.py's pad comment is stale (SYMBOL_PAD 58,
   SEND_SYMBOL_PAD 47, DEF_ORDER); `appfile.py match` mixes overloads and its pad windows differ from the importer's
   (workflow.md 3.4, 3.6). `wt.py bring-over --sendpad` (tools/vc6/sendpad.py) has not yet run on a real bring-over that loses sclient
   pairs: check it at the first one; a cheaper pre-sweep of the current pad +-8 would cut its ~5 min.
   Run 2026-11-11b's tool leads: `wt.py remove` leaves the branch behind; sendpad's "no value" log line reads as if the pad moved (reword it); `--first-window` writes no per-value sets JSON (matchaudit's class 1 needs a full `--hold` sweep now and then).
   Tools (builders' leads): `appfile.py show` / `draft` for a new file: an `--range` option (a throwaway wrapper sets the range's `file` in memory today); `appfile.py`'s `// @0xADDR` marker should attach to a `template <...>` function (it skips the template line); `ledger.py describe` should strip a leading `headers/` (a doubled `headers/headers/` shard); `e2e.py` should refuse or warn when the linked client has no movie library (every scenario then fails at `_login:11`); the crediting rule for identical vector COMDATs ('multiple': selector.cpp's 0x4A0B90 / 0x4A0BD0 / 0x4A0C10); the generated symbols.json / ghidra_symbols.py's 44 W4UnknownB03970Enum entries (A16 renamed symbols_named.json's to W4FormationState; they wait on P-T1b-2's regeneration); tools/re/auxroots.py's BLOB_FORMS / BLOB_CONV[0xB01A40] I0C -> ProjDecalAssetID (A14, C19: generator metadata, so a regeneration keeps aux_roots.h's rename); e2e.py's Events bounded in memory (E2, C22(a)): events.log written as lines arrive and a bounded window kept (or repeats of G_ASSERT / FAIL_IF lines dropped), before _play7 is rerun (agy A18 not landed when filed). 2026-11-14 night run: `attempts.py check` should match by address, not by unqualified name (N1: other files' Unknown_68 LIMIT rows flagged against viewbttn); objmatch / symbols.json keep both addresses for one class name in two libraries (A2: wwmath's and app's LookupTableClass, 0x4EDAD0 blocked); e2e.py / msglisten should mark the stubs.log copy appended to messages.log (F1). clientpoc.py's stop_listener reads every G_ASSERT / FAIL_IF line of stubs.log into a list at close: stream or fold them too for hour-long `--messages` runs (A18, C23).
   Tool leads (budgetdev, trybatch): `budgetdev.py measure` removed 0x593180's two dead Peek() as free although they held NOT EXACT caller 0x5946D0: check the not-exact callers' residue before removing a device; `trybatch.py` option for a raw (unmasked) diff beside the masked one (masked 0 can hide raw x87 rows on near-exact functions); a jump-target compare (`.work/fb19/jcmp.py OBJ SYMBOL ADDR END`) into tools/re, or trybatch's BRANCH at any residue; budgetdev.py to recognise `p.X;` dead-read devices.
   Tool leads: regenerate symbols.json on a quiet tree (it names 0xA049C0 DefinitionMgrClass::Name from strings; the bytes say it is definitionmgr's `_$E` initialiser); reword tools/vc6/README.md's linkgate row (4 baseline symbols) at its next touch.
   Data and generated files: symbols.json / ghidra_symbols.py keep 15 old D198 names (and vtable 0xAFB5F4 reads
   `??_7Unknown_675120Class@@6B@`: it is UIBackGadget's, D208): run `symbols.py` with every library's `--objs` at the
   next refresh (without them it rewrites the file wholesale).
   symbols.json: the next full regeneration (workflow.md §3.4, every `lost outright` checked against the client's vtable
   layout first). SY1's lead: D100's range (and the self name) could reject a `??_G` / `??_E` whose
   vtable's slot count differs from the object's `??_7` (it would have avoided 0x723AB0).
   datacmp (`tools/re/datacmp.py`, D201): ui_manu `_Unknown_BE5C20`: 104 bytes in our .data, first byte 5; the client's
   0xBE5C20 is outside its raw data (BSS), so it holds nothing initialised there: either that symbol is not at that
   address, or the object initialises what the client sets at run time. Less certain than the two constants datacmp
   found first (fixed).
   The rest of the static table audit (`tools/re/datacmp.py`, D201: run when wanted): 739 of 932 symbols compared at its
   first full run, 193 not placed (`--list-unplaced`); left: 4-byte scalars (BridgeNear / BridgeFar, ...), constants
   read only by non-exact functions, tables the compiler inlined or emitted no symbol for, 8 masked pointers in 7 tables
   (ui_attrb 0xB79F04, ui_analyze 0xB7967C, ui_manu 0xB81868, ...).
   The 2026-11-10 review's tool changes (D223; the audit tables are `.work/audit/traps-*.md`; 1 and 4-10
   made 2026-11-10, tests in `tools/test_toolfixes.py`; 2, 3 and 11 the same day after the user's yes; left, each retiring the trap bullets named):
   (12) the five-hour window's percentage
   in the heartbeat line; (13) auxroots.py's stale pad-window comments, with a `generate` diff proving the headers
   unchanged; (14) reproduce before fixing: build.py on a deleted tracked file, names.py's two-line-signature marker
   and wwonline, tryv2's restore failure (OSError 22).
   Approved 2026-11-11, to carry out (app code, the next run): D229 (guard 0x7CB2E0's `MessageBoxA` to log
   unattended, then switch the settings store's five stand-in callers). The pool queue does not wait for host
   memory yet (a lease still fails on "Unable to allocate"; workflow.md §3.5). From the 2026-11-10 analysis (M1 / M2), each when a builder next touches
   the tool: `appfile.py show` gains a "boundary" column (the window objects' end marker: two 16-byte adjustor
   thunks, slots 0 / 1 of the secondary tables, e.g. 0x6B2440 / 0x6B2450) and the stray-pair rule for `triage.py
   plan` / app_inventory's "between" (M2); `vtscan_a.py` + `class_blocks` into tools/re as `objspan.py ADDR` (class
   spans from a vtable's installers and slots), plus triage.md's reading rule "a hint naming a file whose assert
   functions lie elsewhere is wrong at a boundary" (M1; it corrected six hints); names.py / notexact.py write
   `address -> file:line` for every definition it can tie to an address, so the queue's "absent" stops counting
   written code (M1, 266 functions). Naming evidence for conventions.md ("Client wins"), no renames now: the link
   order is alphabetical inside each library group, groups in address order, and bounds every provisional name
   (`map_b_ordchk.py` lists 20 tree names that cannot be the client's, e.g. control_key_list, scriptedmovieline,
   nlp, rawfile, settings_store); add that check to names.py's review. The packet objects 0x85C5F0-0x8B20D0 are in
   alphabetical order of class names the tree does not use; the client names packet files by topic (pkitemba).
   * **Generated VC6 workspace (D248, D259, D260; landed 2026-11-16, what is left):** (a) clienttest and udpreplay as workspace projects (their build steps write wrapper files: clienttest.py / udpreplay.py build); (b) the POC on the IDE build by default: e2e.py / clientpoc.py / the checker deploy with `msdev.py make --project clientpoc --deploy` instead of `build.py link`, after a few runs side by side; (c) linkgate.py (wt.py bring-over's link check) on msdev.py, then `build.py link` retired; (d) ui_avatr.obj's two functions that differ between the builds (exact in neither), if they ever match in one.
   * **data_binder.h line 47's note** calls 0x79DE00 the type map's default constructor; appfile matches it as
     `DataBinderClass<ClientObjectClass*>`'s constructor (owner plus one member): correct the note at the next edit
     (on the same line: the file's `__LINE__`s matter).
   * **tools/re/auxroots.py ENUM_EXTERN** still lists GuildRankType, InterruptStateType and SkillLevelAvailabilityStruct (and manufacturing_defs' types): drop them, a regeneration would bring the deleted stand-ins back.
   * **A bring-over verify that reports 0 client functions after a lock wait should fail loudly, not compare** (the command-line cause is fixed in vc6.py; another cause would give the same bogus 'lost outright').
   * **appfile.py size data for 0x76E9D0** (html loader Open) includes the static initializer (reported PREFIX): its range should end at the function's ret.
   * **A disassembler for OUR linked exe under tools/harness** (pefile + capstone; tools/re/client.py refuses a non-retail exe): to confirm a CRASH line's call chain, whose client.map frames are a raw stack scan.
   * **ledger.py describe should add copy / expected / in_tree / merged / ambiguous / headers_from for non-app libraries** (O29: `describe wlib` raises KeyError 'expected').
   * **names.py should scan libs/wwonline** (O29).
   Run 2026-11-15 tool leads: lv2_intcopy.py into tools/re or an explain.py "value copy" hint; rerun explain.py over the Opus queue's list 3 (its classes are stale); symbols.json's 0x6689C0 argument type against gd_dynamicwindow.h; a String_Trim 0x4FAC20 symbols_named row; the stl_hashtable.h comment through sgistl_adapt.py; explain.py naming the callee when a pushed immediate differs; lv1_callees.py's unnamed-callee pairing (P-LV1-3).
   Crediting and scan tool leads: (C19 b, SD) `appfile.MARKER` should also parse `// 0xADDR` (272 of 406 app files are invisible to marker scans); (C19 c, SD) `lits.py` (app literals the client lacks, with a spacing / underscore variant; `.work/SD/lits.py` in wt/SD, with strscan.py and rename_named.py) into tools/re as a post-landing check; (C2, LIB) rerun order for docs/data/rtlib-tiling.json and coverage.md after naming landings: `rttile.py`, then `symbols.py --coverage-only` (rttile needs `.work/libs` to regenerate).

   * **Tools (2026-11-19):** trybatch should flag a form that renames a variable inside a FAIL_IF / assert (relocation masking hides the string); attempts.py's D271 progress test should read the masked residue rows in a row's evidence; matchaudit.py's D130 device (D272).
   * **Tools (2026-11-22):** clientimage.py's `crt_registered_starts` misses atexit registrations through incremental thunks (`j_atexit` 0x75E076): `$E138` 0x75E6B0 and the 0x190-byte int3 run before it (0x75E520..0x75E6AF) sit inside 0x75DEE0's explain / trybatch span and add 422 rows: add the thunked atexit targets, and trim int3 fill over 31 bytes from the spans (app-functions.json follows).
   * **Matcher tie-break by relocation target for byte-identical `??_E` copies:** 0x47CCE0 / 0x47CDA0 re-match as multiple (their bodies are the same bytes, the relocation target differs); tie-break by the target so they can be credited.
   * **Tools:** docs/data/bytematch-ww3d2.json keeps stale Z / R duplicate rows (relocaudit hits): filter them in its generator, never by hand.
   * **Crediting tools:** the census has 134 left, siblings 109 (124 rows without picking evidence after the 'two symbols, one body' rule: most need files or names for instances we lack, copy2 / short-copy2 not a rule);
   * **0x7BDF40 (CRT entry 654, NB's proposal A):** credited by cr2_xcu_known to co's `_$E300` while it sits in radar_system's stretch (651-655): settle when radar_system's numbering is worked (D240 by the CRT table, or the owning file).
   * **CR6's app multiples (96 left):** `$E` 26 (no pairs to gain; lead: move KVEncoderClass out of delta.h so encode / lookup / policy / unknown_changes / delta_visitor stop reaching kv_encoder_base.h, about 12 includers), Create 22 over 6 free copies (callers Build_Decorations 0x47A2F0, ChatPanel 0x56C180, UICpit 0x57DD20, UIStarbase 0x634140, all parked), STL 18, RefCountPtr 10, other 16; 22 have no free copy.
     Next crediting lead: XCU / atexit entries as non-starts. Scripts: CK's `.work/CK/`, CR7's `.work/cr7/`.
   * **Tools to promote into tools/re:** `.work/sib/vtname.py`, `split.py`, `vtslot.py`, SN's `.work/wt/SN/.work/sn/stale_scan.py` (run it after a rename landing) and `vtscan.py`, LV's `late.py` (filter its candidates through cmpcalls' state counts first: most are not EH-state cases), CB's `.work/cb/nopad.py`. CR2's USE_CR2_TILING may be redundant after the jmp-pad and CRT-registered starts (keep until a census shows it credits nothing else); D27's verified starts now include jmp rel32 + padding and CRT-registered starts (clientimage switches).
   * **`.work/coord/open_rows.py`** to the new queue.tsv columns; **`triage.py plan --out`** (the week queue's written output).
   * **0x4A4C90** (Delta.cpp's static initialiser) as a verified function start.
   * **Tools (P3):** Ghidra body lengths into app-functions.json (P3).
   * **progress.py's unplaced NOT EXACT comments (189, estimated at the median 848 bytes on the card):** resolve each through the addresses in its own text and the file's ledger shard (count a function once); the list is `.work/coord/ne_unresolved.py`'s.
   * **Pad tools:** (P1) the send pad as a 42-enumerator enum at sclient.cpp's top (window 7 -> 28, verified 0 / 0) needs sendpad.py retargeted (it writes aux_roots_send.h's SEND_SYMBOL_PAD); (P4) bring-over's retune runs `--lockfree` and also watches co.cpp's aux pad (today an aux-pad loss needs a builder's sweep before the landing); a sweep `--watch` override (after a rebase that lost watched addresses the sweep's summary is wrong).
   * **relaudit (tools/re/relaudit.py, credited functions whose masked relocations point elsewhere):** make it a verify-side check, and withdraw the false credits it found (correct losses): co 0x6FD7A0, 0x722770, 0x7228C0, 0x685E80; 0x492470 and 0x4941A0; 0x56DF30.
   * **auxreplay's build prints Unknown_B08C90 / B08C94 / B08CA0 unresolved** (it still links and runs equal): the per-object const ints PAD named as client copies per object; find whether it predates the aux constructors' move into co.cpp and give auxreplay its definitions.
   * **pool.py lease** takes ~37 s per VM and dominates short trybatch batches: make it faster.
   * **e2e compare** should leave out a CLIENT_CHAT_REQUEST on a sector connection after its SERVER_HANDOFF (a playback race on retail and ours: workflow.md 3.7).
   * **claims.py resolve / check** should count attempts.csv `exact` (D99) rows as done (mainview's #111 was handed out though LD4 finished it, TK12); LD4's D99 rows 0x514D30 / 0x514D50 / 0x514D70 carry stale names (As_Main_View, UIViewClass::Unknown_44 / _58): fix at the mainview rows' next touch.
   * **Tools (2026-11-24):** (a) `budgetdev.py --freeset` / apply must measure every function's residue in the file, not only the exact pairs (a device was dropped that a NOT EXACT function needed). (b) name the `Create_Get<HAnimClass>` twin 0x57B6B0 in symbols.json (link-level only; seen at ui_starbase 0x634140). (c) relabel chatgadg's two D64 markers with their class and 'semantics checked' (comment-only; needs a verify).
   * **Tools (run 2026-11-24-night):** the exact credit (or docs_check) should compare literal contents (36 % real after filters on not-exact functions, 98 % on exact functions' literals). `vc6.py source_alias` should take each file's `__FILE__` spelling from the client's own strings (`app\Client\` for 257 files, `app\client\` for 39; `.work/r2/filecase.py`). `attempts.py residue_of` reads the first `residue N` token ("residue 14 -> 10" counts 14). `tools/re/thunkname.py` as a check in the names workflow (on the tools branch).
   * **Tools (sendpad.py):** watch skill_data 0x4A0880 and 0x6A4F40 (skill_data.cpp includes aux_roots_send.h; the sweep's middle value 50 lost both, 57 keeps them), or derive the watch set from every object that includes aux_roots_send.h.
   * **Tools (behaudit, tools/re/behaudit.py):** (a) `seeds` skips a variant row whose address has a newer, better-scored attempts row (11 of 16 rows were stale). (b) Fold relscan's in-switch "shifted" literals into the `rel` check as case-order leads. (c) Run `behaudit.py all` at each handoff on the fresh build: open rows to a builder, codegen rows to `behaudit_known.tsv`. (d) A check for the D185 variant stashes above the tree (`.work/sd/varcheck.py`) belongs in the same audit.
   * **Tools (explain.py / trybatch / budgetdev):** explain.py counts `oldnames` aliases (`_strupr` / `__strupr` 0xA41C70) as one target. trybatch prints a per-use frame-slot mismatch count beside the masked residue (`.work/b4/framecheck.py`). budgetdev.py knows two new device kinds: "statement repeated before a tail merge" and "shared by goto" (0x5C5DB0, 0x5646A0; each stays described above its function, D272). A lever sweep of the parked register-only list: same-file inlined callees' spellings and repeated / shared statements under `trybatch --file-check`. The literal-source `_Eos` store form (0x5646A0 case 3, 0x7DC420 and two more sites) is a lead for the next round.
   * **Tools (baseline.py, the test plan):** (a) pool a draw's varying fields across all shots carrying it (same texture hash + FVF), so draw noise is measured once; (b) treat world_entry's planet draws 7-9 as time-driven; (c) a partial-session verify reports NOT COMPARABLE (the order case is done: check it covers partial sets); (d) lock play1_entered / play1_windows' `w_*` shots on the loading screen's second `fc_map_load00.ini` read (needs a re-capture; test-plan §7).
   * **Tools (the live station and key scenarios):** (a) sb_jobs_accept fails when the random board has no Explore job: make the local Net-7 server (D270) seed one Explore slot in RefreshJobs, no scenario change (retail passes it; a change needs a re-capture). (b) IN-01: a keyboard-faithful hold (each repeat with lParam bit 30, which the client drops outside text entry) as a new opt-in step, never a change to `hold` (walk loops, sp_flight's MOVE packets). (c) sb_refinery: re-aim to -5.5 with tolerance 2.5 (the reach edge is y -5.0) at the next station-set capture (changes the scenario text); sb_vault joins the live station set and its retail baseline joins the store with UI-04's capture.
   * **Tools (harness):** `clienttest.py build` / `udpreplay.py build` with no VM leased fail with an IndexError at `hosts()[0]`: lease one themselves or say so.
   * **Tools (behaudit, trybatch, build.py, tools/re):** (a) datacmp / behaudit data: a pointer against NULL is a real row, not "read neither string". (b) paramcheck's entry-depth tracking; the ledger fallback for every behaudit check (lit / rel / imm / fpu / tables have it). (c) prof.py / sites.py into tools/re. (d) tools/re's 171 tests are never run by `discover -s tools` (no package marker): run them by discovery after fixing the two objmatch failures (GapEdge, ObXcuOnePerEntry). (e) `appfile.py match` keeps only the last file's object.
   * **Tools (objects and initialisers):** a matcher rule for update guests (a far exact own function does not stretch its object's range; COMDAT ranges unchanged); zseq.py as the standing per-object initialiser check; objseq.py hard-codes the earlier run's object list (derive it).
   * **Tools (the test plan, baseline.py / camtrack):** antprox-rs (the AntaresProxy-Rust repo) injecting CAMERA_CONTROL 1 on a landing, to reach B-01 / B-02 (the local Net-7 sends none); hash scenarios without their comments (verify --run left three older sp_gate runs out); a cut-aware polyline in camtrack; more retail ui_account and sp_gate runs for the next C session.
   * **Tools (xcu_position, the crediting of CRT initialisers; c16, IM7):** end a stretch at a header static that opens the next object, and credit an object's `.CRT$XCU` table run when its code is out of order: it would regain the three D240 losses of the evening (0x8C0660 udp, 0x448BE0 / 0x448C10 fp_ita). With it, the app-wide `<string>` census (viewbttn, main_client).
   * **Tools (baseline.py, shots and draw logs; c19, CS3):** leave-one-out (or more stored runs) for shots and draw logs, as packets have it: ours differs in a different shot in each space run (timing).
   * **Tools (antprox placement, AntaresProxy-Rust; c23, CS4):** ours' placement path through antprox: the frame-tick / MovementID addresses, or a retail switch for the wire's estimate that keeps its patches (ours gets no Net-7 patches and the wire's-estimate placement, which moves the mob's death distance: sp_nexttarget's rate gap). The change goes in the Rust project, not in this tree. antprox's RS21 placement reads the client's frame tick (SClient +0x10BC, 0x745D6F -> 0x717430) and MovementID (type-4 state +0x1C, 0x717856-0x71785F) only for a build it knows, so ours (unknown hash) gets the wire's estimate: compare ours with retail only when both are placed alike (`tools/harness/antprox_frames_patch.py`, the SP-06 row). Open live checks: SP-11's mob-death distance (rerun with both clients placed alike, 10+ runs a side, if the rerun in flight does not settle it); A15's note that MovementID is Net-7's 100 ms tick (the update comes from antprox's integrator: re-read it).
   * **Tools (2026-11-26):** (a) trybatch: the builders' operand-order tools become columns of its report: `.work/b22/cmp2.py` (the SWAPS count, `--swaps`), `.work/fb13/cmp2.py` (alignment cut at calls, slot roles voted per block), `.work/b22/len2order.py`, `.work/fb17/orders.py` (an operand-order column). (b) `.work/fb15/flow.py OBJ SYMBOL` (a flow outline with jump targets) into tools/re. (c) siblings.py `--shape`: flag `[early]` only where explain.py reports a branch on another row (the client's exits decide), not from a sibling's early-return count. (d) budgetdev.py: list removed-loop devices (an empty or one-pass `for` loop kept as a device, as at ui_starbase 0x63AC60). (e) `attempts.py check FILE` prints LIMIT REACHED for a function whose newest row is exact. (f) `.work/a12/emu.py` into tools/re as `emucmp.py`: our object linked at client.exe's addresses and the client's bytes run in an x86 / x87 interpreter with logged callee stubs (calls, non-stack writes, stack depth compared): a behaviour check by execution for not-exact functions with few callees. (g) symbols.py: ten wide-char CRT names in symbols.json are their narrow twins (`_wprintf` 0xA26BEB calls `_output`: `_printf`; `__wfopen` 0xA27B12 is `_fopen`); avatar_desc's .bss base and message.obj's `Unknown_BE55D0` both claim 0xBE55D0.
   * **Tools (run 2026-11-27):** A15's `.work/a15/table.py` and `delta.py` into tools/harness (SP-06's tools); CS10: 5 retail runs per scenario before an RD-02 / AU-02 DIFF verdict, SP-06's jump-rate check (10+ runs a side); MV-01 needs a binkw32 logging proxy, WB-01..03 a BrowserEngine COM proxy, LY-02 the port's toolchain; budgetdev.py should count max_size() reads as a dead-read kind (FB25); play1 / play1_windows' packet compare races (A16: the starbase connection's 18-byte CLIENT_CHAT_REQUEST is sent only when the load and a first frame beat the playback's SERVER_HANDOFF at +4.1 s, a ~40 ms margin; `.work/a16/loadtime.py`): antreplay holds session 1's handoff until a frame is drawn, or the compare marks that packet optional; B-32's case: decode world_entry's 25 / 30-byte CLIENT_CHAT_REQUEST fields (the channel name at +0x24). Image: IM14's proposal (a), the exact recipe as the one client build (1.37 -> 15.74 %, the 94 unpulled objects' 78 initialisers then run, e2e / clienttest baselines retaken), is the user's (master / test image): progress.md section 3, P-IM14-1.
   * **Tools (trybatch / explain.py, attempts.py, wt.py, pkemit.py, inlineprof.py):** trybatch's masked count and explain.py's window run through int3 fill up to the next known start or a ledger start (0x75DEE0's tail is fill plus the exact atexit destructor, not residue; the 2026-11-22 entry above is the same fault): end the client window at an int3 run or a ledger start. `attempts.py record --stash` writes `docs/attempts/6CA0C0/` without the `0x` (existing folders have it). `wt.py`'s GENERATED set lacks `docs/data/ghidra_symbols.py` (every rebase over a symbols change stops on it) and `symbols_named.json`'s appended rows need a union merge. `pkemit.py`'s generated Encode declaration carries no `NAME 5` tag (the 250 confirmed / probable slots' tags are hand-written). `inlineprof.py profile` prints empty call strings for unresolved COMDATs (`.work/B10/calls.py` over objrel.py works).
   * **Tools (budget probe, sgistl):** a header-wide inline-budget probe for `hash_map(size_type)` 0x699150 (the sgistl constructor): the budget is the header's, so a per-site trybatch cannot measure it; not attempted in run 2026-11-28 evening.
   * **Tools (claims.py):** claims.py's index covers app functions only: index library not-exact functions (0x9182C0, 0x9961E0) from the ledger.
   * **Tools:** (a) explain.py's field-offset / literal class should be judged after register masking with a row-shift check: six functions listed under it (pdaint, ui_mesh, co 0x6F4610, ui_scut, ui_cinfo) were row misalignment, their behaviour the client's; (b) residues.tsv-style measurements use explain.py's `residue_raw` (stack offsets unmasked), not the masked count: nine masked-0 functions were stack / jump differences. (c) imagediff.py: a figure that does not depend on layout shifts (each paired / ledger function's bytes compared at its own displacement) beside the in-place one: a correct +0x10 growth of the incremental thunk table (one new out-of-line constructor) cost the in-place figure 12,171 bytes by breaking a run that lined up at displacement 0 by chance (unknown_445740.obj); read in-place drops after a size change before a region as layout drift.
10. **Parked leftovers** (each waits for a lever; `attempts.py show ADDR`): landdmap 0x468240 (0.41, inline budget: the client sends only the binary operator's D3DXVECTOR4 constructor out at sites 0-1, ours also the unary operator's and whole operators; find the own code that gives the client its extra budget; forms in attempts.csv); skill_data_peek
   0x6A5730 (register: the failure path's inlined string ctor `[ecx+ebx]` vs `[ebx+ecx]`; its success path is inline, so D14's dead max_size() device does nothing there); inv_render 0x68C6B0 (8); fontsys 0x6CD950 (0.71, register: index edi / slot ebp swapped by every clamp form, ~120 forms; a
   copy at the top fixes the registers but hoists the mov); fontdatabase's Set_Font 0x6C38F0
   register, Load 0x6C52B0 frame; the inlined StringClass::operator+=(TCHAR)'s base / index swap (LIMIT REACHED; lead:
   how the client's wwstring.h writes `m_Buffer[cur_len] = ch`); SoundDefClass 0x43D3E0; attrib_dir's Notify 0x4D71D0,
   Attach_Mod 0x4D4810; spln_db's
   Get_Color_Curves 0x485440, Create_Blend 0x486200 (inline budget: HashListClass::Find out of line), 0x486F60 (shape), Resolve 0x487660 (24 masked rows,
   `docs/attempts/487660/`: only the alpha lookup's HashListClass::Find is still inlined); the shaders' `multiple`
   functions (D88), Compute_Caps 0x9B0160, the meshmatdesc noise (D18 / D28); P-H11-2 (the _Instances destructor frees nodes without element destructors: leave
   unbuilt until another SGI user shows it); `selfname` into imports.json only when something needs it (D88 row);
   same-shape template instances stay `multiple` until their relocation targets have names in symbols.json (P9).
   * Parked near misses of the 2026-11-24 run (current residue; supersedes older rows of the same address; a row marked * waits for its branch to land):
     - orbitalmanager 0x4F45A0 (masked 0, 2 raw rows: the field order `center.Y + s*d`); 0x4F2CB0 cut 36 -> 10 masked (0.97)
     - sclient 0x749590 (3 rows, order), 0x749ED0 (21, slots)
     - unknown_75b7b0 0x75B8F0 (residue 2 at best; frame 0x18 against the client's 0x24)*
     - ui_registration 0x5FA0B0 (register only: +0x2CC is the implicit member-wise `operator=`, same offsets, no semantic difference)*
     - co 0x6FF7A0 (slot pairing across the arms, 98 forms, parked under D271)*; landdmap 0x466F60 (68 -> 23 masked: the spacing array, the address-taken DWORD constant)*
     - enbscene 0x75F8B0 (field offset), 0x75FB00 (FP order); steering 0x447480 Seek (23 -> 13); 0x4991F0 (all parked; layouts match, x87 reassociation only)*
     - camctrl 0x794A90, 0x795C80, 0x796920 (the stashed seeds adopted after audit, 0.21-0.33 -> 0.71-0.87; register / shape; e2e of landing and takeoff owed after landing)*
     - camctrl_land 0x793CE0 (82 -> 19, register), avatar 0x781EA0 (78 -> 30, shape)*
     - ui_chat_panel 0x567540, 0x565390, 0x56B700 (90 -> 7)*
     - ui_manu 0x5B2FE0 (partial: order; third round, stop), 0x5B3E00 (partial)*
     - chatgadg 0x65DE90 (literal)*; gadget 0x65F780 Process_Input (residue 13, parked for good: batch 4 refuted the cross-jump reading)
     - ui_starbase 0x634140, 0x6366A0, 0x639630 and 0x63DFE0 (55 -> 53: case 3 before 4) (all four parked; no semantic difference)*
     - galaxy_map_render 0x7AB6D0, 0x7AD090, 0x7AD850*
     - ui_shipcust 0x622180 (361 -> 306), 0x621390 (182 -> 12), 0x627200*
   * Parked leftovers (current residue; supersedes older rows of the same address): 0x5F3770 ui_registration (432 masked rows: r12's one-line if / else gives the client's push 1 / jmp / push 0 but spills [ebp+0x120]'s address in r8 / r9; frame 0x80 against 0x7C first; the 0x6092D0 cut pattern at C5-C8), 0x5FBD30 (691: next r263 case 0xD's tail, case 0xC's Get_Selected_Text pointer in ebx), 0x600000 (341: next r92 / r98, the 0x7D8D60 failure path in place), 0x474B30 LandClass::Render (221: the patch site spends more budget in the client; the site_xz form makes the patch site exact but flips every ring Add: function-wide), 0x6D64C0 FontSys::Update_Text (145, frame: the client keeps right / done / pass / height in memory, frame 0xE4 against 0xB0, and reloads the profile flag from [esp+0x45] so its two early returns merge; statement levers spent), 0x73B150 (218, see the 2026-11-25-evening row), 0x5F1A10 and 0x5F2280 are exact; 0x47A2F0 Build_Decorations (5 masked rows, raw 75 from slot regressions: check `trybatch --slots`; stash docs/attempts/47A2F0); 0x7710D0 htmlview Parse (218 masked rows, budget: the <table> add 0x778CF0 inlines where the client calls it; the block / fontheight / tagend callee-saved rotation that every further client form triggers (li / body clamp-less adds, img count local, end-loop index, inset); the forms are ready in `.work/hv/v1..v17`: study VC6's register-candidate choice); 0x7772C0 Hit_Test (2 rows); 0x634140 ui_starbase (20 rows, frame exact, with the file-static accessors of item 8); 0x512BB0 MainView::Unknown_60 (masked 0, raw 14: the ray / dir dot product's load order); 0x55F140 (18 register rows); 0x454730 PxCollision (masked 0, raw 18 x87 operand rows; lead: `const Matrix3D &` to atm); 0x7B63C0 Update_Labels (11 rows: x87 forms; lead: the hoist_h form); 0x769500 / 0x769680 (20 each: the client's `ebx = 1` has no store; a store of 1 in the switch head gives the mov but doubles stores); 0x767F50 (2 register rows); 0x493620 (2 rows); 0x5646A0 (1 row: `_Eos` operand order); 0x9961E0 ww3d2 (masked 124: frame scope of the address-taken DynamicVB / IBAccess local + scalars); 0x470F80 (masked 293: j1's rank in the zero-offset order); 0x46F120 (60 masked, 8 operand swaps; item 5); 0x50F1B0 MainView::Update (10 masked rows, frame 0xCC the client's: r41 sun.Normalize() x87 peephole, r49 frame * offset fxch); 0x4691D0 Load_Assets (0 masked, raw 120, only same-liveness slot tie-swaps: color_map / name, width / height, i / detail_v); 0x8099B0 (2 rows: the no-code statement between the tab and skip loops); 0x7BCA70 RadarSystem (27, see the 2026-11-25-evening row); 0x7BB570 RadarData (47: block layout, the tail merge; parked after the second round); 0x9182C0 Make_Screen_Shot and 0x918B20 Update_Movie_Capture (the shared 5-row rectangle block, parked after ~190 forms); 0x5ACB80 (8 rows); 0x7AD850 (105 rows, frame 0x6C against 0x70); 0x7B99C0 (16), 0x567540 (masked 0, a frame slot swap): LV2's post-site sweep reached them.
   * Parked leftovers, the hub-order partials (current residue; supersedes older rows of the same address): fontsys 0x6D25D0 Get_Style (53 forms, all identical code); 0x6D5C10 (17 best: the three Justify[0] tails copy Extent.Y with mov where the client uses fld / fstp; the third tail stores strictly +4..+0x14: try an inlined AABox / Vector3 member for the tail), 0x6D60C0 (dead StringClass reads between and beside the two Play copies are all worse, 69 -> 103-136), 0x6C3030 (partial rows); missn 0x5C5DB0 (6 masked, 127 forms over two rounds; the reward local); inv_render 0x68C6B0 (8 masked, D271 round two, 37 forms; the client releases inv_data before `level = item_level`: block forms get that order but enregister, 48-58; lead: a DurationClass ctor / copy form that keeps the `$T` temporary in a block); co 0x6FF7A0 (0 masked, 14 raw rows, frame slots only; lead: a Find_Aux-style helper for the pick); mainview 0x50F1B0 Update (4 masked, was 10: row 49's x87 order Z, Y, X against ours X, Z, Y, 34 forms; lead: Matrix3D::Set's operator[] copies form, a shared header that needs a full verify).
   * Near-miss leads (open): 0x7C5690 (13: register rotation at time == LastTime; parked after the second round) and 0x693E70 (44, was 78; 26 more forms left it at 44: one play40 label with gotos from cases 2 and 3 / 8; the client has one sound-42 block, ours a second copy at case 10's inner else, item 8; lead: the later sites end in something VC6 merges into the play block while keeping the client's inline epilogues): left until new evidence.
   * Parked leftovers, current residues (supersede older rows of the same address; codegen only unless a lead says otherwise): 0x47A2F0 Build_Decorations (5 masked; 232 forms over 10 batches; a dummy-inline-symbols diagnostic reaches masked 0 but no client helper is behind it; lead: E&B's wwmath inline bodies (Cross_Product, Dot_Product, Sin / Cos, Rotate_Vector) against other client functions inlining them, for a missing local; start from `v6_47A2F0.py` b_nop3_6); 0x6D64C0 FontSys::Update_Text (145, frame; the line_height order is fixed); 0x73B150 (218); 0x470F80 (293; the client-frame form is stashed at 367); 0x853A30 (32: the client's index reset, unsigned length tests and quality subtraction are in; lead: the STL construct whose removed branch holds an object, a NULL EH-state action shifting the later states; an invented dead-branch Xtime device reaches 25 and is rejected); 0x7BCA70 radar_system (27; the client's text kept after the `!co` regression); 0x61A4D0 (the client calls _Tree::begin 0x61FBE0 out of line: LIMIT, behaviour only); viewbttn's `<string>` guard census (which of its objects carry the guard); 0x65F780 gadget Process_Input (13); 0x6FF4B0 (64, was 132: a switch on Type); 0x70B450 (49, was 61: the client's inlined 0x70B3D0); 0x487F00 Save_Entry (74, was 76).
   * Partial functions and their leads: 0x61BD80 (49: a non-spender construct around case 0's lookup; start from the one-read-fewer state), 0x749ED0 (21: both "Not monitoring" sites take this from its stack slot before the shared tail at 0x74A599; ours uses ebx on the /rad path), 0x639630 (3), 0x6366A0 (4, was 12: Unknown_7C's View / vtable and the door / Room registers swapped; parked 4 -> 4 after five batches: a never-assigned room local is the only form with the client's registers and its Room load in the else, where the client loads Room before the if); 0x641FA0 (38, register) parked after two rounds without a cut.
   * Leads from the 2026-11-21-night run (each report's next step; levers in workflow.md 3.1.2): 0x61BD80 (`end=2` restores 1274 / 1274 rows but res 224; non-spender wraps around case 0's Unknown_61BAC0(1) left 224 or 145);  0x4F45A0 (commutative operand order at 0x4F4794: `fld [ebp+0xc]; fmul [ebp-0x10]` reversed); 0x80D5E0 (parked after two rounds); 0x7A8B70 (317; push_back as insert(end(), x) cut it); 0x6C38F0 (register: Get_Info(width, height) out of line); 0x749ED0 (frame slot order).
   * Parked leftovers of the 2026-11-25-evening run (current residue; supersedes older rows of the same address): Fable round done (end of the escalation; parked until new evidence): 0x634140 (22), 0x7BCA70 (27: one shared advance where the client has three copies), 0x73B150 (218; lead: case 4 writes Unknown_74D990(3, buffer, 0) in both branches), 0x470F80 (293, behaviour only), 0x65F780 (13, for good). Cut, partial or parked: 0x6BC120 (34), 0x6CD950 (12), 0x853A30 / 0x84FF70 / 0x8514D0 / 0x854C90 (partial), 0x474B30 (139), 0x7710D0 (205, LIMIT), 0x58DC20 (50), 0x68FE10 (20), 0x6E0350 (12), 0x5BCE50 (76) / 0x6D5170 (2, order), 0x61BD80 (41), 0x449EA0 (masked 185), 0x46F120 / 0x693E70 (parked), 0x7E87C0 (Fable done: masked 8, raw 10; the FogColorR pushes sit 4 units off VC6's 80-unit scheduling chunk: four unreferenced labels make it exact, rejected under D272; stash docs/attempts/7E87C0/).
   * **Escalation spent (parked until new evidence):** ui_registration 0x5FBD30 (72) and 0x600000 (167); htmlview 0x7710D0 Parse (205).
   * Near misses by file (attempts.csv rows; the parenthesis is the closeness where recorded and the cause):
     - nav_list_line_draw 0x7B99C0 (inline-budget: Scene = NULL inlined where the client calls 0x7BA340)
     - starmap_pip 0x7C2CE0 (its caller 0x7C2850 is exact now); 0x7C0440 (shape 0.80, lead: the client's `add eax, 0x38` load of Position.X)
     - mv3dsnd 0x7EDCB0 (16, register); 0x7EED40 / 0x7EEE00 sit inside its Add
     - audio: musicmanager 0x43A1F0 Load_INI (inline-budget, best 0.74 with a dead size() after push_back, uncommitted); unknown_431e30 0x4328B0 Update (inline-budget: the client calls 0x432C00 out of line, ours inlines)
     - avatar 0x781EA0 (register: ebx against ebp zero; Unknown314 = 1 merged into = n), 0x788900 (shape 0.81), 0x780810, 0x782200, 0x788F90 (inline-budget), 0x783B50 (waits for its NLP / blink / face callees), 0x780AF0 (LIMIT REACHED); 0x780AC0 is the compiler's ColorizationHalfStruct::operator= (identical to 0x62A5D0 / 0x80B100), waits on 0x780810's inline budget
     - manufacturing_defs 0x845AA0 String_To_Value(ManufacturingModeBitFlag) (inline-budget: the failed lookup gets an inlined _Tidy(true), the client calls ??_G(0))
     - emote_data 0x7E70A0 (frame 0.31: the client's locals are 4 bytes larger); eff_line 0x6E6030 (stack slots only: raw rows 4, masked residue 0, explain 'identical', 30 forms in three batches without a cut (head local orders, delta / xzyz / inv / half / ternary / q forms; `q_mul_eq` coalesces -60 but flips r3 and `q *= s`): $T46775 / $T46777 at -72 / 0x20 against the client's -60 / 0x2c; the result temporary at 0x20 against the client's self-copy into p at 0x2c; a result variable `Vector2 q` gives that branch exactly but then `q *= s` loads q.Y first where the client keeps s on the x87 (`fst s; fmulp; fld s; fmul q.Y`): find the q form's slots with the p form's s multiply, trying the head's locals (view_start / view_end, delta, xz / yz))
     - ui_vault 0x657DA0 (order: INVENTORY_SORT argument loads)
     - ship_stats_display 0x6A34E0 (shape 0.72: the arrow texture pick's registers; a ternary spends the inline budget); shortcut_range_gauge 0x6A4020 (parked after round 2, shape 0.67: the hidden case laid out last; `1 - distance/range` before the frame time); ship_equip_pip 0x542EE0 (shape 0.92: Camera loaded early)
     - camera_manager 0x799E40 (14 rows, frame)
     - cammod_chase 0x79BFC0 (4 masked rows: the unused named float holding AccelClass::Get_Value is in)
     - chat_window / chat_window_history (CH2): 0x67F7F0 (register 0.68: the client spills this, max_lines, i); attempts.csv.
     - galaxy_map_pip 0x5404E0
     - galaxy_map_render 0x7AD850 (105 masked rows, frame 0x6C against the client's 0x70), 0x7AD090 (try 0x7AD850's forms: line as Get_Line()'s reference, the unbraced FAIL_IF), 0x7A8B70 (inline-budget; holds 0x7B18A0-0x7B1EC0's 11 template members; lead: its out-of-line helpers), 0x7AD5B0 (frame), 0x7AB6D0 (LIMIT REACHED); the template copies 0x7B18F0 (hash_map<int, RefCountPtr<GalaxyMapRenderSystemClass>>::operator[]), 0x7B1A50, 0x7B1A80, 0x7B1AB0, 0x7B1C80, 0x7B1DE0, 0x7B2AD0, 0x7AE6A0, 0x7AE7E0, 0x7AE840, 0x7B1060 and the iterator dtors 0x7A94A0 / 0x7A94D0 follow their callers
     - galaxy_map_robj 0x7B2B30 (register), 0x7B43F0 (order)
     - gd_text_editor 0x6732F0, 0x6735A0
     - gutter_data 0x7B54E0 (register)
     - inv_render and neighbours (IR2; don't spend heavily): 0x68C6B0, 0x68F510 (inline-budget), 0x68E360
       (register), 0x68FE10 (order). Stand-ins left in the new files: `Unknown66CC00Class` (HUD
       gadget), `Unknown688830Class`, `Item` (inv_data)
     - kv_encoder 0x4B5D70 (0.43, inline-budget; 0x4B5E40 and 0x4B5E60 stay unbuilt with it)
     - radar_data 0x7BB570 (0.54, register; the most bytes left, case 1 and case 0's copy registers are the lead),
       0x7BBC00 (0.76, inline-budget)
     - radar_system 0x7BCA70 (27, parked: Fable round done), 0x7BE3A0
     - rs_list 0x45B550
     - skill_data_peek 0x6A5730
     - starmap_data 0x7BEF50 (0.50, register)
     - target_generator_summary 0x84BE60
     - target_reticle 0x7C5690 TargetReticleClass::Update (register, parked at about 30 forms; its 16 no-code finds are
       not the client's source)
     - ui_mesh 0x5B8850, 0x5B8EE0, 0x5B8FF0
     - ui_mfd 0x5BECF0, 0x5BCE50, 0x5BD540, 0x5BDDF0; ui_mfd_extended_context_harvestable
       0x5C0350 (230: its merged return tails look like file / flag state (D12); `/Gf` cross-jumps identical `return("")` tails whatever the form, Neon round done); ui_mfdm 0x5C25C0
     - ui_proc 0x5DD3C0 (order 0.81)
     - ui_verb 0x658C90 (about 80 forms; 41 masked after the Verb_Count layer, was 25)
     - ui_talkt 0x64B6E0, 0x64CC90 (109, B33's Clear_Responses helper), 0x64D400 (lead for 0x64CC90: re-measure the Q2 Unknown_64E640 call form)
     - unknown_75b7b0 0x75BB50 (0.37, inline-budget); unknown_79c8e0 0x79C970 (0.52, shape);
       unknown_7979a0 0x7981B0 (raw 4: row 2's load order), 0x798570 (frame: the sizes are the client's, the slot order is left)
   * Near misses by file (attempts.csv rows where recorded):
     - client_item_property_builder 0x527F40 (0.78,
       frame)
       unknown_7e1e40 0x7E1F10 (frame: the EH states around the _bstr_t members, six forms)
     - ui_jobs 0x5A3FB0 (0.53, 14 forms: inline-budget / shape)
     - ui_log 0x5AB030 (13 rows, register); ui_guild 0x81A420
       (inline-budget)
     - ui_cpit 0x57D6C0 (0.58);
       ui_mfd 0x5BD540 (0.72: ours emits Unknown_MFD_Field / DeltaInterpolatorClass::
       Get_Value copies the client lacks)
     - fontsys 0x6D5C10 (FPU copy),
       0x6D60C0
     - eff_seek 0x6F0D40 (shape, parked: the point.Y read with the kept product; the user's form tested at residue 23, the point reads at residue 3 / frame 0xAC lose the kept product; the exact siblings 0x6F1390 / 0x6F1AD0 are the evidence for a next round)
     - ui_dynamicwindow Add_Text 0x58AE90 and 0x58B160 (inline-budget: the client calls std::string::_Eos out of line; six forms)
     - debrsint 0x53D250 (register), 0x53D9F0 (order); frameint 0x53EB00
       (register)
     - ui_power 0x5DC4A0 (inline-budget: Unknown_Find_Field out of line for the first plain field only; try the plain base class, the file-end inline_depth(2) and the extra find layer that made ui_experience 0x58C450 / 0x58CB50 and ui_power 0x5DBFC0 exact); 0x58CF60 matches but is not counted (its verified start runs
       over the statics)
   * Near misses from the 2026-11-09b night run (attempts.csv rows where recorded):
     - ui_starbase (SB1) 0x641FA0 (0.80, register), 0x63E2B0 (0.72), 0x63A100 (0.63), 0x63E770 (0.57)
     - chatgadg (CE1) 0x65BFD0, 0x65DE90
     - ui_skills / ui_slot_data / drag (SK1) 0x62D730, 0x62DE80, 0x62E320, 0x630070, 0x684F20, 0x685060, 0x685380
     - ui_pda_cargo / ui_pda_equip / gd_inv_slider (PW1): twelve (`attempts.py list`)
   * Near misses from the 2026-11-11 day run (explain.py class; attempts.csv rows):
     - co_data (L7) ClientObjectDataAccessClass<T>::Get 0x79E300 + twins 0x79E8B0 / 0x79EC90 / 0x79F070 / 0x79F450 (register-only,
       esi / edi swapped, 10 rows; ~70 forms; stash `docs/attempts/0x79E300/`; five further forms of the twins failed: shape / inline-budget, worse than register-only; the queue's 56 co_data functions wait on Get)
     - ui_inv (L9) 0x59FE30, 0x5A0D00 (register-only, untouched)
     - item_info (L11) ctors 0x83F490 / 0x83F710 (order-only, parked)
     - ui_starbase (B1) 0x640360,
       0x641C00, 0x645510 (frame; functional)
     - client_item_property_special_* (X1) _level_requirement 0x531080 (inline-budget); _level_requirement 0x530AA0 (frame)
   * Near misses from the 2026-11-11b night run (explain.py class; attempts.csv rows where recorded; wt/L18's stay with its branch bullet):
     - effect_description Fill_Values 0x8335D0 (register / prologue) with its string::find instance 0x8348B0 (its only caller is Fill_Values)
     - starmap_pip 0x7C0440 (shape, 0.80)
     - ui_popup_browser's ctor 0x5DAE90 (inline-budget, 0.44)
     - shiputils 0x80FF20 (layout: one epilogue per FAIL_IF exit), 0x812390 (294 rows: the client keeps both mappers in registers through the multi loop: index ebp, primary edi, secondary ebx, zero esi, skin reloaded; item 1)
     - fontdatabase 0x6C1500, 0x6C3030 (frame); the older 0x6C52B0, 0x6C38F0 are above
     - land 0x46AA40 Limit_Levels (register; frame and inlining are the client's), 0x46E670 (register-only), 0x472F80 (literal), 0x46D6B0, 0x46B3C0 (7), 0x46F120, 0x470F80 (shape)
     - bridge_int 0x53BD40 Do_Frame (order, 0.94; 2 x87 rows), 0x53CD60 Play_Animation (shape)
     - mclient Render 0x7ECDC0 (frame); meshsnd 0x7ED6C0 (literal: four float-literal rows); dtor 0x7EE340 (frame)
     - ui_option_font ctor 0x5CC350 (inline-budget), 0x5CC9D0 (frame)
     - ui_petition_stuck 0x5D7420 (register); ui_petition_player_entry 0x5D6550 (register)
     - JPEGWriterClass::Write / Encode_Component (library region, +2 pairs, inline-budget: only with a new idea)
   * sclient.cpp (B9): 0x74ABC0 (48 masked rows, was 0.65: it now inlines 0x743290 which the client calls; its logoff block is the two functions the client inlines there), 0x747AF0 (shape 0.74, 6 forms: unwind state set before the lea)
   * ui_avatar_dialog 0x552980 (0.51) (register per the report; attempts rows)
   * fp_tt / debris: 0x449540 (104, frame), 0x449EA0 (frame, 0.26, 1 form: PxWrapper::Get_Avoidance inline)
   * ui_groupfind / ui_groupopt: 0x59B220 (inline-budget 0.70) and 0x59BC40 (inline-budget 0.63): rtti.h's Cast 0x598D80 is out of line in the client, the same open problem as ui_group 0x598370 (`#pragma inline_depth(1)` fixed 0x59BC40 but broke the ctor / dtor); 0x59B380 (shape / scheduling 0.74)
   * manufacturing_category_ui_util 0x7EA190 (0.61) and 0x7EB4D0 (0.66) (shape: VC6 inlines the string assign at case 160, the client at case 153)
   * ui_interrupt 0x59E2C0 (register-only, 0.85, 8 forms)
   * fontsys Render 0x6D8270 (frame, 0.52, 2 forms; 0x6D8080, 0x6D8B70 and 0x6D8B80 are compiler-made); line2d Set 0x6DFA50 (frame, 0.77 only in a non-client order, 0.64 kept; two rounds); linebox 0x6E0350 (order 0.93); gauge3d copy ctor 0x6D9980 (order-only)
   * influence 0x7E87C0 (inline-budget 0.68)
   * time_string_format inline-budget 0x4FE780, 0x4FEDB0, 0x4FF390, 0x4FF490, 0x4FF590, 0x4FF6A0 (std::string _Tidy / append inline one layer more than the client's: perhaps one missing source layer)
   * ui_treem 0x655460 (inline-budget 0.27), 0x655700 (order 0.80);  gd_uisld 0x675F00 (order); game_action_validity 0x83CA30 (inline-budget, 38 forms)
   * html image / gifload: Set_Data 0x76D4A0 (literal), Decode 0x76D990 (17), Get_Next_Code 0x76DF60 (shape), Draw 0x76E610 (shape); the loader's Open 0x76E9D0 is PREFIX (Tools)
   * ui_chat_panel 0x569A00 (shape 0.64)
   * Session 9 night run (2026-11-14, attempts rows each): musicmanager.cpp; sclient Init 0x741180 (B96; inline budget, parked after the second round), Shutdown 0x741BB0 (0.73, inline budget: the +0x133C element's destructor, then register), Render 0x744690 (B97; order, 0.81; the transform copy), 0x744260 (shape 0.81), 0x745750 (inline budget); spln_db.cpp x3 (A3; inline-budget / shape) and soundlib 0x4402E0 (A3; blocked COMDATs); unknown_499180.cpp 0x4991F0 (A11); 0x62AA20 (A17; partial: `static const` 0.29f keeps the FPU load but VC6 does not CSE -0.29f); ui_chat_panel / attrib_dir_collective / fontsys / linebox (A13) and avatar.cpp / galaxy_map_render.cpp (A15: 34 attempts rows, D89 rows parked). 0x42C4E0 (A13) is a shared holder, for /accept-d66.
   * wlib unknown_8b45b0.cpp (O29): Cord_SHA 0x8B4A90 NOT EXACT, register only (911 vs 912 bytes; logic = hashlib SHA-1; no lever found). unknown_5dd960.cpp (O28): ctor 0x5DD960 order (shape 0.87, parked; dead code, no caller).
   * Run 2026-11-15 (attempts rows each): 0x514010 (shape 0.69), 0x463F00 Get_Downhill (0.84), 0x50B360 (order), 0x70E850 (10 rows, x87 order), 0x6F3FA0, 0x4FEDB0 Add_Unit, 0x744D80 (order 0.95), 0x570CD0 / 0x570E40 (shape), 0x79C970 (18 rows: fld st(0) / fld mem after Inv_Sqrt), 0x46F120, 0x49AE30, 0x6C3030 (inline-budget: ~pair's inlined _Tidy); frame misses fontsys 0x6D8270, fp_tt 0x449540, camera_manager 0x799E40. Run 2026-11-16 (attempts rows each): robj2texture 0x497700 now order-only (frame 0xA4 and 592 instructions as the client, masked 121 -> 2; D89 bans chasing it; FN, from BS2's draft); the early-return sweep's misses: 0x799E40, 0x6C1500 (the 4-byte-local sign without a working form), BS1's and BS2's ten and eight attempts rows; inline-budget IB2: 0x4DD240, 0x73F680, 0x598A10, 0x7C30E0 (a multiple pattern, no exact caller; untried for the same reason: 0x7099F0, the musicmanager four, 0x56CC30 / 0x56CD50); QA: inpkeys 0x42C650 / 0x42C830 (inline budget: the client inlines size() in reserve; a dropped iterator user changes nothing: dead end, FN), 0x42D330 / 0x42D600 (multiple behind them), 0x42D160 (D99 exact row); FN: 0x7EDCB0 (the ctor's inline_depth(0) sends HashListClass's base ctor out of line), 0x780810 / 0x780AC0 (implicit operator= theory wrong); QC: 0x4ABB80 (register), 0x468240 (frame: an out-of-line D3DXPLANE ctor for planes 0-1), 0x455A50 (inline budget); QB: D99 rows 0x8B5B70..0x8B5BD0, 0x8B6FE0.

   * StrEditClass::Process_Key 0x84AAD0 (parked after three rounds, none exact): lead: the shared delete / backspace tail sits in the backspace block in the client; untried: case 8 before 0x2E.
   * SplitStringClass::Split 0x4F9D90 (parked after three rounds, none exact): lead: the pad line's assign(const char *, n) is out of line in the client; the pad string is built outside the normal constructor path.
   * Run 2026-11-17: 0x693E70 PDAInterfaceClass::Unknown_68 (0.78: ebx zero in case 1, the play tail after case 10); sectorsound 0x43C780 Load_INI (parked, register residue 9, 23 forms: the client loads the spilled this before the pushes at 0x43C95B; esi = &Elevations; lead: keep max's reload at the block start with MaxElevation read into the struct).
   * Parked after round 2 (attempts.csv rows): unknown_phoneme 0x791400 / 0x7917B0 / 0x791BF0 (register), 0x791880 (shape); 0x84C470 (register, after a new lever); 0x719670 (two ids numbered from 0xBE3B44: not rebuilt; the zero CRT entry after it suggests postate.cpp); the late-helper lever (hashtemplate.h / listnode.h switches) does not reach 0x707040 (DeltaElementClass ctor 0x707430) or 0x7B18F0 (hashtable resize 0x7B2530): inline budget.

  * 0x707040 (AB, parked): inline-budget; `attempts.py show 0x707040`.
   * unknown_474530 Build_Decorations 0x47A2F0 (parked, residue above; its ten Create_NEW / vector helpers wait on it).
   * Parked leftovers, run 2026-11-24-night (current residue; supersedes older rows of the same address): 0x799E40 (6 rows; order: next agy Neon, then Fable high), 0x8099B0 (2 rows, a lead exists), 0x46CAE0 (4 register rows), 0x750F70 (one jump), 0x745750 (42), 0x797570 (parked after Opus round one). Also: 0x744260 SClient::Process_AI (10 rows, effect loop shape: codegen only).
   * Parked leftovers, run 2026-11-27 (current residue; supersedes older rows of the same address; attempts rows each): 0x6FF7A0 (2 rel8 jump targets, class branch), 0x6FF4B0 (26, inline budget: measure the budget order for a value-returning static inline over a __forceinline callee, B26's proposal; B40: one statement of any kind after the assign gives the client's assign but sends the default arm's first Find_Field out whole, inlineprof strings client `NGFCA NGFC NGFCA NGFCA M X TTTPE`, ours `NGFCA NGFC NGFA NGFA X TTTP`), 0x6C38F0 (4), 0x6A4020 (6, order), 0x4991F0 (2: one commuted product), 0x64CC90 (109), 0x4F9D90 (lead stashed: popfor_j_ipost, `trybatch --slots`), 0x7AD090 (49; idea: one statement holding several pure inline reads at 3 sums), 0x75FB00 (44), 0x767F50 (2), 0x611300 / 0x611710 (siblings, 20 / 100), 0x713670 (6), 0x6C3030 (1), 0x794A90 (9), 0x493620 (2), 0x55F140 (18), 0x7E3A20 (4), 0x5ACB80 (8), 0x6366A0 (4), 0x56B700 (2 order rows: a declaration-count tie-break), 0x744260 (10), 0x484D00 (6: GenericList::First_Valid out of line; lead: Save_Key_Names ending `return csave.End_Chunk();`), 0x487F00 (100; the Save / Save_Chunks cliff: ours inlining Save_Chunks makes Save call Save_Entry out of line). attrib_dir_collective.cpp's ledger description still lists 0x4DBFD0 NOT EXACT (it is exact: `ledger.py describe`). The night's rounds (same rule; `attempts.py show ADDR` has the forms and stashes): 0x6CA0C0 FontSys effect (29: r43 / r46 / r49 13, the Info.Text appends' [edx+esi]; r77 5, the DOWN wipes' amount in esi vs edi; r104 3; four 2-row regions); 0x851AE0 CordCon::handlePacket (12: r12 6, the acks byte dl vs al and the preheader reloads; r6 / r7 6, argument registers tied to the return tail; a round of its own for those and the return order) with 0x8514D0 examinePacket (13, register); 0x622180 ShipCustomizeInterface ctor (36, register: the Unknown220 loop is a register lever, not the client's form, see the provisional list); 0x4647C0 HeightMapClass::Cast_Ray (73); 0x449540 FpTT (104, frame); 0x6FCB70 co (94; lead: keep the Find_Valid layer, sites 4-6 without an EH temporary); 0x6A34E0 ship_stats_display (23, register); 0x80D5E0 ShipPip (31, register / order); 0x68E360 inv_render (15, register: needs a function-wide lever); 0x6E6030 eff_line (frame, 19 forms, no cut); 0x453F10 px_collision (18, register); 0x70E850 co_subtypes (10, order: x87 sums canonicalised); 0x6F4610 co (246, register phase); 0x7767A0 (16, register); 0x497700 robj2texture (masked 2, raw 55 slots); the claim runners' partial forms: 0x487660 Resolve (22), 0x486200 Create_Blend (24), 0x8586D0 Process_Go_Away_Packet (23), 0x8551F0 buildHeader (49), 0x59FE30 (25), 0x5A0D00 (41); 0x655460 (a form that is -5 / +1) and 0x59BC40 (a form that loses its ctor / dtor) not applied.
   * Parked leftovers, run 2026-11-28 day (current residue; supersedes older rows of the same address; attempts rows each): 0x80CE10 (2, order: one `mov ecx, edi` two FPU rows late in Translate(-center)); 0x7B63C0 (11; an `int[2]` array gives masked 0 but frame 0x38 against 0x3C: register lever, not the client's form); 0x744690 (33, order); 0x67F7F0 (47, register); 0x8B4A90 Cord_SHA (132, two rounds); 0x5FA0B0 (47: a `const char *eb` local in the loop gives 15 but adds 2 rows, register lever, form in the D14 worktree's `.work/D14/r4.py` inbody1); 0x68FE10 (20); 0x79BFC0 (4); 0x592C50 (masked 0, raw 24: frame 0xC0 against 0xBC, the loop temporary); 0x572040 (3); 0x6D8270 (33, frame); 0x500760 (42; six dead `key.max_size()` give 23, a device not kept, stash docs/attempts/500760/variant_500760_d17_maxsize6.cpp.txt); 0x5B16C0 (34); 0x5B3E00 (not started); 0x5D4890 (12); 0x58DC20 (50: the real class is register); 0x641FA0 (38); 0x4F2CB0 (10); 0x6E0350 (12); 0x46AA40 (58); 0x792750 and the others exact today are off this list.
   * Parked leftovers, run 2026-11-28 evening (current residue; supersedes older rows of the same address; attempts rows): 0x79E300 co_data Get (9 masked rows, 95 forms: every local form canonicalises to the same esi / edi swap in Bind's inlined Make_Value_Map; waits for a function-wide register lever, and the 57 instances wait on it); 0x5B1230 (25) / 0x5B16C0 (34) (trade with 0x5B3640's dead finds: see the ui_manu bullet in item 1); 0x7772C0 (2); 0x6D60C0 (69; its Play_Sound_On layer form, masked 45, is stashed in docs/attempts/6D60C0/play_sound_on_layer_45.diff.txt and not landed: devices land only where they make a function exact); 0x6BC120 (34: the Empty_Cell layer); 0x6D5920 (39), 0x6CD950 (12), 0x514010 (17), 0x50B360 (10, partial); sclient: 0x749590 (3, partial), 0x750F70, 0x745750, 0x74ABC0 Handle_Command (48; any Get_Avatar_ID() costs 26 rows); 0x6A5730 (parked: inline success path, the device does nothing); 0x68C6B0 (8); 0x42F3A0 (40), 0x43C780 (not touched), 0x7B54E0 (5); 0x7B99C0 (3), 0x66BDF0 (2), 0x44ADA0 (4), 0x84BE60 (23, partial), 0x484D00 (6, partial); 0x6732F0 (2), 0x54A200 (5), 0x6735A0 (7), 0x552980 (110), 0x64B6E0 (6), 0x547C20 (61); 0x4D0DF0 (4), 0x4D10E0 (33), 0x4EAFB0 (16), 0x4E9E00 Get_INI (14); 0x84FF70 (58), 0x850C70 (54: m.Flags = n != 1 is a register lever, not kept); 0x4ABB80 (44), 0x621390 (12), 0x651F60 (5), 0x675F00 (2), 0x6D9980 (2), 0x54EC30 (12), 0x733440 (5 -> 2 with an invented PlayerID local, not kept); 0x5B3E00 (123), 0x6FC9A0 (2), 0x6FF4B0 (26); 0x7C2060 (22), 0x65B930 (66), 0x53CD60 (60), 0x75F8B0 (11); 0x5BD540 / 0x611300 (not attempted), 0x699150 (not attempted: Tools).
   * Parked leftovers (current residue; supersedes older rows of the same address; attempts rows each, `attempts.py show ADDR`; masked residue unless it says raw; a class only where a report gave one): register: 0x7A8B70 galaxy_map_render (77 -> 26; best raw 192 -> 51 with the client's frame 0x60, masked 49 against the named_4 form: the register naming is left; devices stashed, not applied), 0x851AE0 cordcon (13: r12 6 acks via dl and the preheader reload copy, r6 3, r7 3; the ack loop's back-edge reload order rotates with the symbol counts of any earlier function in the TU: relaunch only with a new lever or after 0x84FF70 moves), 0x5FA0B0 (47: operator='s size() order, a scratch rotation; a `const char *eb` local gives 15 but adds 2 rows), 0x43C780 (9), 0x5BCE50 (76), 0x5AFCD0 (8), 0x6B56A0 (1) and 0x6B5FD0 (11) (a `new`'s EH state); order / x87: 0x749590 (3), 0x7E3A20 (4), 0x80CE10 (2: a one-mov scheduler tie in an inlined x87 block, 24 forms), 0x512BB0 (0 masked, 14 raw), 0x4D4810 (1: an fxch the surroundings decide), 0x50F1B0 (4: behaudit rel / imm / fpu empty, the x87 row order), 0x75FB00 (44 -> 28 by devices, 38 by a source form `Extent += Vector3(r, r, r)`, neither verified: the x87 order of inlined matrix code is a per-function tie-break moved by the count of class-type locals), 0x70E850 (10 -> 2 in drafts with one extra operator[] term, an indexed copy of EA's Inverse_Rotate_Vector; in matrix3d.h it loses exact 0x4469A0, not taken, D203); inline budget: 0x500760 (20), 0x5B16C0 (34, trades with 0x5B3640's dead finds), 0x658C90 (41: the first Clear_Buttons copy lacks the budget for size + copy at any depth), 0x745750 (42; the allocator max_size() lever fits only an _Eos store residue), 0x68E360 (15: the client's if / else of two Play_2D_Sound calls is in our source at its other 17 sites; with it r30 / r36 match but the registers rotate, 63), 0x699150 (12: the _M_initialize_buckets header probe is exact alone but loses 137 pairs, stashed), 0x468240 (129 partial: a layer + 24 dead sums, raw 215 -> 161, devices only, stashed); residue only (no class reported): 0x733440 (2: the id in edi as `this` dies into it, the client's in eax), 0x84BE60 (23: ebx to value against our zero constant, as its siblings 0x4F58A0 / 0x835390 / 0x83D290), 0x54A200 (5: the number of `*it` uses picks the loop shape), 0x59BC40 (39), 0x7BCA70 (27; a `while (true)` with a NULL break at each advance frees the zero register in drafts, 21 stashed), 0x68FE10 (20), 0x750F70 (0, one jump target), 0x485440 (35 -> 9 by dead reads, 9 stashed; a goto-fail form splits the merged return), 0x6D5C10 (24), 0x62D730 (25), 0x7E1F10 (33), 0x795C80 (17), 0x62AA20 (18), 0x769500 / 0x769680 (20), 0x4AA750 (13), 0x797570 (19 with the id local), 0x6D60C0 (32 by devices, stashed), 0x4F9D90 (201; a lead: a post-decrement counter, `while (n--)`), 0x7772C0 (2), 0x6FC9A0 / 0x8059A0 / 0x4991F0 / 0x767F50 / 0x6D5170 (2 each), 0x578350 (3), 0x572040 (3), 0x55E070 (2), 0x611300 (20), 0x5BD540 (54 -> 46 by __forceinline only, not landed), 0x707040 (46, partial), 0x493620 (2: a reference slot fixes the getter but swaps the this / zero registers, 46), 0x453F10 (18), 0x710A20 (5: turn 3 + tilt 2; a dead call taking `&turn` leaves a plain float on the FPU; partial, no third round), 0x713670 (6), 0x794A90 (9), 0x6D25D0 (1), 0x4D71D0 (4), 0x854C90 (2), 0x66BDF0 (2), 0x7917B0 (4), 0x791880 (5), 0x5BECF0 (5), 0x6B4480 (9), 0x61F250 (5), 0x6A4020 (6), 0x484D00 (6), 0x5B2FE0 (8), 0x7E87C0 (8), 0x46B3C0 (7: a named x87 float is popped at the block end, an unnamed value is computed at its first use; an unnamed reciprocal before inv_spacing; a Fable round proposed, not run), 0x5AB030 (13), 0x5ACB80 (8), 0x6C3030 (1), 0x6F0D40 (2, best not committed), 0x6C38F0 (4), 0x4D0DF0 (4), 0x713D70 (2), 0x6366A0 (4), 0x6A34E0 (23), 0x781EA0 (30), 0x7B54E0 (5), 0x621390 (12), 0x7C2060 (22), 0x634140 (22), 0x639630 (3), 0x749ED0 (4), 0x744260 (10), 0x627200 (13), 0x793740 (2), 0x6E0350 (12), 0x50B360 (4 stashed: the +0x68 / +0x69 flags as one sub-object with an inline ctor moves where VC6 drops a ??_H call's pushes, still needs devices; partial; its relocation rows are ILT thunks to the same callees), 0x49AE30, 0x6E6030, 0x7981B0, 0x446000, 0x592C50 (masked 0 but real stack / jump differences by explain.py's residue_raw); literal / field offset by explain.py (behaviour the client's in each): 0x695FE0 (11), 0x6F4610 (246; a by-value float accessor cuts it to 8: a device, not adopted), 0x5B8EE0 / 0x5B8FF0 (40), 0x611710 (100), 0x472F80 (13), 0x737960 (52), 0x7E70A0 (3 committed; masked 0 in a stash (x.X = 0; x.Z = 0 dead component inits) with the frame 0x64 against the client's 0x68, the scalar slot order); cut and left: 0x7B99C0 (3 -> 1: the inlined NavLineClass ctor takes sort first; left jbe against je), 0x7C0440 (12 -> 2), 0x449EA0 (185 -> 173), 0x80D5E0 (31 -> 26), 0x793CE0 (23 -> 19: an int id local for Find_Object's argument), 0x796920 (38), 0x7767A0 (16), 0x693E70 (44: no lever fits), 0x61BD80 (41), 0x46AA40 (58: offsets the client's by value, row misalignment), 0x65F780 (13), 0x463F00 (12), 0x464290 (17: the client's frame 0x40 kept), 0x4647C0 (66), 0x6DFA50 (masked 0, frame 0x5C against the client's 0x58); not retried (LIMIT; their 'literal' is x87 order): 0x4479F0, 0x447B30, 0x447480.
11. **Reminders:** D7 (revisited 2026-11-10, D224: byte-exact stays the goal; check in again if it becomes too costly;
   `docs/data/not-exact.md` shows how much functional code waits); which bool-return form gives a bare
   `setcc al` without the `xor`; the inline budget blocks most parked UI rows: a study of VC6's /Ob2 budget (F8 /
   IB3's levers, workflow.md §3.1.1's budget model) is the shared lead.
   antprox note (the user's other repository, not a task here): REQUEST_TIME's answers (RecordingClock) run about 13.6 s behind sector session 2's positional TimeStamps in recording 1; the retail client absorbs it. Also: after `/stop` its hand-off home leaves the avatar without a ship and with the recording's slot items and chat lines (the retail client shows the same).
   antprox's build table (AntaresProxy repo) calls 249f8524 EA's last client (D199): it is EA's 82663b2f plus Net-7's
   URL edits; correct the label there, and add 82663b2f if EA's exe should be recognised.

12. **The 2026-10-30 night's files**, left in each: rs_track.cpp's ctors 0x45FDA0 / 0x45FFB0 (order), 0x460E80;
   ui_group.cpp: 0x595530,
   0x597E40 (best: from 0x5979A0 / 0x597A60's forms), 0x592C50 and its NOT EXACT rows. ui_cpit.cpp: 8 parked, mostly
   inline budget (out-of-line Cast / Find_Field / _Tidy). ui_manu.cpp: 11 inline-budget
   parked. ui_scut.cpp: 4 parked (the bar's ctor 0x610F80 register, the control keys 0x611300 / 0x611710, 0x612820).
