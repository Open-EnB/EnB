---
name: naming
description: The builder's naming pass. Use when a builder has finished an item and before it reports the branch for landing; also when asked to name, re-name, tag or review the names of declarations in app/. Names every placeholder the item touched from what the code does, tests function names against the thunk order, and leaves every declaration on the changed lines tagged.
---

# Naming pass (builders, before landing)

The goal is a tree a maintainer can read: every declaration in `app/` says what it is or does, and its tag says
how sure we are. You have just rebuilt this code, so you know it better than anyone will later: this is the
moment its names are cheapest to get right. The scale and the tag form are in `docs/conventions.md` §1 ("Name
certainty"); read that paragraph first. What matters here:

| Score | You may write it when |
|---|---|
| 5 | the client names it and you can cite the evidence: a string, an assert, RTTI, `__FILE__`, or a thunk-order hit (step 3) |
| 3 | never. It takes a second model's blind vote, which runs weekly without you |
| 2 | the name says what the thing is or does (`builder`) |
| 1 | you looked and cannot tell (`neutral`, with the reason), or the name is a filler |

## Scope

Yours: every declaration on the lines your item added or changed, and every score-1 or score-2 name declared
in the functions and classes your item rebuilt (types, functions, members, globals, parameters, locals).
Not yours:

- Names at 3 or 5, and anything outside `app/` (rename a stand-in in `stubs/` or `tests/` only to follow a
  rename you made; add no tags there).
- A declaration in a header other items include (`sclient.h`, `client.h`, `pk.h`, any header your item did not
  create): do not rename it. Put the proposal in your report (old name, new name, where, why); the coordinator
  lands those alone. You may still tag such a line you had to touch.
- Generated code (`pk_classes.h` and the other `// BEGIN/END` generator blocks): change the generator's input,
  or report it; never hand-edit the output.
- File names (D289 covers those).

## Steps

1. **List the work.** With BASE the commit your worktree started from:

       python tools/re/declcensus.py --changed BASE > .work/<item>/untagged.log; tail -1 .work/<item>/untagged.log

   and, for the score 1-2 names of your files, the rows of `docs/data/names-review.md` for those paths
   (`grep -c` first, then read only your files' rows).

2. **Name each one from the code.** Read the declaration's uses: in the function, and at the calling sites
   (`python tools/re/client.py callers ADDR > log`, or grep the name in `app/`, logged). Ask what the thing
   is or does, then write that in the folder's style (conventions.md §1: `Capitalised_Words` methods,
   `CamelCase` members and types, the siblings' suffixes). A name the client's own text gives (an assert's
   expression, a log string, an ini key) beats your description: use it and tag it 5 with its kind.
   A name that restates the type (`robj`, `value`, `ptr`) or the position (`a`, `b`, `arg1`) does not
   describe: keep looking, or leave it at 1.

3. **Functions: test the name against the thunk order before you settle.**

       python tools/re/thunknames/tryname.py 0x67C920 Queue_Speech Play_Speech

   (the function's address, or `Class::Method`, then the names you would choose: two or three, not a list; every
   extra candidate raises the chance of a false hit). Read the result:
   - `on order`: the current name is already the client's. Do not rename; tag it `5 thunk <grade>` if untagged.
   - `HIT`: that name is the client's: `// NAME 5 thunk probable; was <old>`. A virtual needs the same name on
     every override: test them too, and if they hit together the grade is `confirmed`; if they do not, report
     it and rename nothing.
   - `miss`: with the right signature the client's name would have landed. Keep your description as a 2, and
     say in the report if you suspect the signature (const, a parameter's type) instead.
   - `not testable` / no slot: name by description, 2.

4. **Decline honestly.** If the code you have does not show what something is for (an empty override, a field
   only ever cleared, a flag passed through), leave the placeholder and tag it
   `// NAME 1 neutral: <what you saw>`. A wrong name that reads well costs more than a placeholder: nobody
   looks at it again.

5. **Rename.** A virtual slot across a hierarchy: `python tools/re/slotrename.py --class C --slot Old=New
   --write`. Anything else: every use in `app/`, and the stand-ins in `stubs/` and `tests/`. A header's and
   its .cpp's parameter names must match: fix the pair when you touch either. Never change a line count
   (asserts carry `__LINE__`): tags go at the end of the declaring line.

6. **Tag every declaration on your lines**, in the new form, one tag per line:

       void Queue_Speech(std::string text);     // NAME 5 thunk probable [text 2]; was Unknown_67C920
       int Find_Slot(int id, bool exact);       // NAME 2 builder [id 2, exact 2]; was Unknown_45A530
       int Unknown2C;                           // NAME 1 neutral: cleared before the tooltip, use not shown
       int count = 0;                           // NAME 2 builder

   - A function's tag scores the function; the bracket list scores each parameter. The tag sits on the
     declaration (the header, for a member); the definition takes it from there. A multi-line declaration is
     tagged on its closing line; several declarators on a line share one tag (`[x, y]`).
   - Keep `; was <old>` whenever you replace a placeholder: it carries the address or offset.
   - Convert an old-form tag (`// NAME n: evidence`) on any line you touch, keeping its evidence as the text.
     An old 3 or 4 is a 2 now unless you have 5's evidence.
   - Inside a multi-line macro, tag on the line above the macro with the name in brackets.

7. **Prove it.**

       python tools/re/declcensus.py --changed BASE > .work/<item>/untagged.log; tail -1 .work/<item>/untagged.log
       python tools/re/names.py > .work/<item>/names.log 2>&1; tail -2 .work/<item>/names.log

   The first must end `0 untagged declarations`; the second must report `0 malformed tags`. Commit
   `docs/data/names-review.md` with the change (your rows only, as for any shared record). Then the usual
   verify: a rename is name-only, so no pair may move; a pair that moves means the rename changed an overload,
   a macro or a string built from a name: revert that one and report it.

   The census is lexical. If it lists something that is not a declaration, or misses a tag that is there, do
   not bend the code to satisfy it: list the line in your report.

## Report (add to the builder's report)

One line each: names raised to 5 (name, evidence kind), names given at 2 (count), placeholders left at 1
(count, the commonest reason), shared-header renames proposed (old, new, where), thunk misses that suggest a
wrong signature, census false positives.
