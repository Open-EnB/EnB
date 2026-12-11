# FontSys::Update_Effect at 0x6CA0C0

Claim #504, base `f3c501579d89b30c625aab32a4eab7f643673715`. The stock VC6 SP4 build has 2,680 instructions and 9,235 active code bytes. The 2004 client has 2,673 instructions and 9,211 bytes. The 13 differing instruction rows are confined to the four RANDLETTER branches. Expected unwind states match. In both the 2002 and 2004 clients the four branches reach one character-append tail at function offset +0x8F1. Three direct jumps to it start at +0x9E5, +0xA53 and +0xAF2.

## What sets the operand order

The inlined `StringClass::operator+=(char)` stores a character and a terminator. Each destination contains a sum of the string buffer and the prior length. The compiler's high-level integer-add rows already put the two operands in the order found in the x86 store. The two stores at each site yield the same rank pair. The stock source puts the length first at all six sites. Retail puts it first at the RIGHT and LEFT loops and at the first random-order append, then puts the buffer first at the three later sites.

| VC6 input | Buffer symbol key | Six length symbol keys, in source order | Buffer-first stores |
|---|---|---|---|
| Current source | 00F | 67E, 6E6, 6F7, 7A1, 7A7, 7AD | 0 |
| All seven float min/max calls as macros | 00F | 6B8, 740, 751, 75B, 801, 807 | Last 2 |
| Historical source, 70c57c18d | 017 | 685, 68C, 69D, 767, 76D, 773 | 0 |
| Historical source with its documented FO-13 diagnostic | 017 | 6BF, 726, 737, 801, 807, 80D | Last 3 |

For these direct-symbol operands VC6 compares unsigned ranks high first. At the current source's fourth site the length ranks 0x1F420 and the buffer ranks 0x101E0. The low rank bits wrap at symbol key 0x800. The observed length keys 0x801, 0x807 and 0x80D rank 0x10021, 0x100E1 and 0x101A1. Each is below the current buffer rank. With the current six-key spacing between consecutive late length symbols, the first of the three must start between 0x800 and 0x802 inclusive for all three to precede the wrap's upper boundary at 0x80F. This interval assumes the observed direct-buffer key and the same six-key spacing.

The historical FO-13 source reproduces the three client store orders and the four-way tail. It adds synthetic arithmetic and branches and was used only as a positive compiler control. On the current base, FO's first 17 counts retain the original six store orders. Counts 18 through 34 change inlining and yield only two stores in the same form. Keeping FADE's two float clamps as by-value calls while converting the five others to macros gives the late group 0x7E1, 0x7E7, 0x7ED. A further 18 comparisons of paired horizontal and vertical clip expressions left this group outside the required window. The seven-macro form also loses by-value floating-point stores and has 54 differing rows overall.

The exact `FontDatabaseClass::Split_Four` at 0x6C2A10 provides an independent control using the same char-append operator. There the buffer is an indirect operand. With the separate source character and cursor character its rank is 0x10007, below the length's 0x101C0. Keeping only one character raises the indirect rank to 0x1C007, above the length's 0x101A0. Both builds are 375 bytes. Only the two indexed stores differ. Its indirect operand explains why copying the second-character spelling does not establish an equivalent source change for Update_Effect's direct buffer.

## Source trials and remaining work

99 distinct ordinary Update_Effect source forms, checked by full translation-unit and affected-header content, yielded 54 distinct target byte strings. Sixteen tied the 13-row baseline and none improved it. They cover the RANDLETTER character and selection scopes, explicit fade/scale/stretch clamp values, all thirteen Approach uses, Point3D color arithmetic, physically shared duplicated computations, and matching horizontal or vertical wipe edges. The separate 34 current-source diagnostics, historical replay, and Split_Four controls are excluded from that count. The compiler's symbol keys explain the remaining stores. They do not identify the original source declarations or a production change suitable for a pair gain.

## Current-source tail reproduction

With stock VC6 SP4, retain the two by-value FADE clamps, spell the other five clamps with the existing MIN/MAX macros, and read Position components through Vector3::operator[]. All six destination addresses use the retail operand order. In a stock object, direct jumps at +0x9E5, +0xA53 and +0xAF2 reach +0x8F1. The same four offsets occur in both retail editions. This form has 72 raw differing rows overall. Expanding only the RANDLETTER ellipsis wrapper at its call site preserves all four offsets and reduces the raw difference to 56. These controls are available as `position-reads` and `position-reads-ellipsis` in the replay below. Both use the same six line numbers as the current source.

The compiler reserves symbol keys in blocks of 32. At 0x1070BF23, C2 initializes the key at offset +0x1C of each 0x54-byte entry. Observing block allocation without changing emitted procedure bytes or relocations shows the relevant block requested via return address 0x10701988. Its base was 0x7A0 for stock source, 0x7E0 for the five macro substitutions, and 0x800 after switching Position reads to the indexed form. The three late lengths occupy offsets 1, 7 and 13 of that block in all three builds. A neighboring FontSys method added to the translation unit, including the entire reconstructed unknown_6cce60.cpp before or after Update_Effect, left the six stock keys unchanged.

The continuation tested 786 additional distinct source inputs with the unmodified backend. The count compares the full changed translation-unit and header contents against the first round and excludes synthetic compiler diagnostics. These trials included historical case bodies, member and vector access patterns from matched FontSys methods, RANDLETTER selection logic, template and macro clamps, scalar scopes, and shared inline operations. The best whole-function stock result stayed at 13 differing rows. The separate [rank and allocation controls](rank-control.md) give the source character boundary, exact diagnostic, and 52-row all-stores stock control.

## Replay

`claim504_rank.py.txt` works from a repository checkout with Python 3, GNU binutils, and the normal VC6 compile environment. It writes a private instrumented DLL from stock C2.DLL SHA-256 `5649bd68ed833fcf4396c4a0a834e94ab1ec162316b3cbc3d8a9beabdc54e517`. It samples the integer-add IR at 0x10765A69 after global expression sorting. Each log row contains source line, operand kind, unsigned comparison rank and direct-symbol key.

1. Start with a private checkout of the indicated revision and its ordinary verify-app response file for `unknown_6ca0c0.cpp`, or `fontdatabase.cpp` for Split_Four. For a source variant, use `python docs/attempts/6CA0C0/claim504_rank.py.txt form FORM unused-path.cpp` and copy that file into the private checkout at the corresponding original path. The forms are `base` and `seven-macros` on f3c501579, `FO-13` on 70c57c18d, and `split-one-char` on f3c501579. For the unmodified historical and Split_Four controls compile their checkout sources directly.
2. Run `python docs/attempts/6CA0C0/claim504_rank.py.txt observer STOCK_C2.DLL new/private/C2.DLL`. Add `--split` for Split_Four. The destination must be a new file in an existing directory. On the Unix host the script uses the 32-bit i386 GNU assembler and linker.
3. Compile with the ordinary app flags and source mapping twice. In a VC6 command prompt, use `cl @unit.rsp /Fostock.obj`, then `cl @unit.rsp /B2"PATH-TO-PRIVATE-C2.DLL" /Foobserved.obj >observed.log 2>&1`. Both use /MT /W3 /O2 /Ob2 /GX. The response file supplies the ordinary includes and preprocessor symbols.
4. From the repo root, run `python docs/attempts/6CA0C0/claim504_rank.py.txt check stock.obj observed.obj` and then `python docs/attempts/6CA0C0/claim504_rank.py.txt read observed.log 148,154,181,186,190,193` for the current source and seven-macro form. For the historical baseline use `161,167,194,199,203,206`. For FO-13 use `163,169,196,201,205,208`. Both Split_Four controls use `696`. The check compares the entire emitted procedure and its resolved COFF relocation tuples. The counts below include data associated with the procedure.

| Stock control | Procedure SHA-256 | Relocation entries |
|---|---|---:|
| Current Update_Effect | 98f0e133b108a46fde042e324f97c57665b76f2bb7b8ceb927b3a6554f6c40d7 | 275 |
| Seven macro calls | 98e2ece39a645b12428fb1f0447a8458fe99d72c814bb2071fe58eb424091a2f | 276 |
| Historical baseline | 6c63f666811a0be2a5b47a7a53576255ad3e98885b50d448e9c4a16eb57ef715 | 275 |
| Historical FO-13 | 2692f77277281d01015c84c9ba705069d6a8b2959ecd21f92b48d631ea1ab3a5 | 273 |
| Split_Four | 7ae1f1242e7a6a70301ae8321a0c7cafb8626dbcf0dbcc92fa617ff258c6a321 | 17 |
| Split_Four with one char | e2d375c6bee4b357c31b4bd92d1e81fb94900a7ea90a9a03e99430822fc479bf | 17 |

All six checked objects agreed with the stock procedure and every relocation entry.
