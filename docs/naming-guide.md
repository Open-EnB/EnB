# Naming guide: giving the placeholders names

Most of `app/` compiles back to the client's bytes, but many functions and members are still called `Unknown_591C30` or
`Unknown0AE`. This work replaces those names with ones that say what the thing is or does. It needs no Visual C++ 6.0: the
maintainer's verify service compiles every pull request.

The board is [data/describe.md](data/describe.md): one row per `.cpp` with its `.h`. The scale and the tag form are in
[conventions.md](conventions.md) §1, "Name certainty".

## The steps

1. **Pick and claim a row.** `python tools/claims.py claim describe app/client/ui_friends`. A first row of 5 to 40 names is a good size.
2. **List its names.** `python tools/re/describeboard.py show app/client/ui_friends`.
3. **Read the uses, then name.** Read the function itself, its callers, and every read and write of a member. Write the name in the
   style of its neighbours: `Capitalised_Words` for functions, `CamelCase` for members and types, lower case for parameters and locals.
4. **Use the client's own words when it has any.** An assert's expression, a log string, an ini key or a format string beats a
   description. Those are score 5.
   Rename one member of one class at a time: several classes can each have an `Unknown34`, so a replace over a whole file renames the
   wrong ones. Look at the type in front of `.` or `->`.
5. **Test a function's name:** `python tools/re/thunknames/tryname.py 0x591C30 Add_Friend Request_Add_Friend`. Two or three candidates, not a
   list: each extra one raises the chance of a false hit. `HIT` means the client used that name (score 5, `thunk probable`). `miss` and
   `not testable` (the slot has no confirmed neighbours) leave it a description (score 2); do not try more names.
   A hit that the tool shows under another access (`protected`) counts only if the declaration can take that access on the same line, as
   `protected: void Foo(); public:`. Otherwise keep score 2 and say so in the tag. `on order` means the present name is already right. This tool reads your retail
   `client.exe`. Without one, skip the step and say so in the pull request: a maintainer tests the names.
6. **Tag the declaring line.**

       void Add_Friend(const char *name);   // NAME 2 builder [name 2]; was Unknown_591C30
       bool IsListShown;                    // NAME 2 builder: set while the friend list is open; was Unknown0AE
       int Unknown2C;                       // NAME 1 neutral: cleared before the tooltip, no reader found

   Use the kind `builder` for your own descriptions, whether a person or an agent wrote them. Keep `; was <old name>`: it carries
   the address or the offset. Every declaration on a line you change needs a tag, parameters and locals too: `[name 2, index 2]`.
7. **Check.** All four must pass (compare with the commit your branch started from; that is `origin/master` unless you were told otherwise):

       python tools/re/declcensus.py --changed origin/master     (ends with 0 untagged declarations)
       python tools/re/names.py                                  (0 malformed tags; commit the two files it writes)
       python tools/re/describeboard.py show UNIT --since origin/master
       python tools/docs_check.py

8. **Open the pull request** with `Claims #N`, the count of names settled and of names declined. Name the evidence of each score 5.

## When a claim is finished

Either the unit has no open name left, or you settled at least 40 of them and release the rest. A name is settled when it describes the
thing, or when its neutral tag says what you saw and why no name follows. **Declining is a full result.** A wrong name that reads well
is worse than a placeholder, because nobody looks at it again. `a placeholder kept` is not a reason; `never read` is.

## What a rename can move

Names reach the compiler, so a few renames change the client we build. The `vc6-verify` comment shows both the pairs and the exact image.

| You rename | What can change | So |
|---|---|---|
| a parameter, a local, a data member | a name of the same length: nothing. Another length: the order in which the compiler emits a few functions (below) | choose the name by its meaning |
| a function | its place in the linker's thunk table, which we track by name | test it with `tryname.py` (step 5) |
| a global, a file's `static`, a class's static member | VC6 sorts uninitialised variables by a hash of the name | do not rename it in the same commit as the rest; say in the pull request that the image needs a look |
| a function that has a `static` local | that local's hashed name contains the function's | a commit of its own, and the check below |
| a short empty virtual function | the tools find such a function by its name only, so its pair is lost | say so in the pull request: a maintainer adds its row to `tools/re/symbols_named.json` |
| a virtual function | every override must change with it | `python tools/re/slotrename.py --class C --slot Old=New --write`, then rename each `UNRESOLVED` line by hand if its object is of that class |

**Lengths.** The spelling of a member or parameter does not reach the client, but its length can. We renamed all 13,938 uses of `UnknownNN` members and
parameters at once (2027-01-01). With names of the same length all 769 objects stayed identical. With names six letters longer 34 of them changed, and the
exact image went from 136 to 2,016 bytes left. A claim changes far less than that, but it can move a few bytes.

So name by meaning and do not count letters. If `vc6-verify` shows that the exact image moved, say so in the pull request and leave it: a maintainer
handles it. It is no reason to keep a placeholder or to pick a worse word.

**Functions with a `static` local.** Before you rename a function, look for `static` inside its body. VC6 places those variables by a 10-bit hash of their
full name, and the client shows the order they must have. Two such functions of `sclient.cpp` cost 70 bytes of the exact image, and one virtual of `co.cpp` 18,000, until their names
were chosen again (2027-01-01). The compile check does not show this; only the exact image does. `python tools/re/bsskey.py diagnose sclient` prints the client's order, each variable's key and the window it must fall in; it needs
a retail `client.exe` and a built object. A name that fits is a description that passed a weak test, not the client's name: tag it
`NAME 2 builder [event 1]: order-fit, provisional; was Unknown_7436A0`. Without the tool, leave the placeholder and say why in its tag.

And these rules:

- **Never change a file's line count.** Asserts store their line number. Tags go at the end of the line.
- **Rename every use** in `app/`, `stubs/` and `tests/`. Old names in `docs/data/` are the tools' business.
- **A header that more than 10 files include** (the board's last column) gets a pull request of its own, so that others can rebase easily.
- **Types are not on this board.** A class whose original name is unknown is on the [bounty board](data/name-bounties.md).
- **Leave names at score 3 and 5 alone**, and everything in a file marked as generated.
- Change names and tags only. A better form of the code is another claim.
