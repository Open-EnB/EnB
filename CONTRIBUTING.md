# Contributing

This project rebuilds Westwood's Earth & Beyond `client.exe` as C++ that compiles back to the
same bytes. Contributions are welcome, but the working method is strict because the only judge is
a byte comparison against a binary this repository does not contain.

## Where the work is now

Nearly every function of the client compiles back to its bytes. What is left has four boards, each generated from
the tree, each row one claim with a clear end. Pick any; they do not depend on each other. **The naming board has the most open
work, and needs neither VC6 nor a guess at what Westwood wrote: start there.**

| Board | A row is | It is done when | Needs VC6? | Claim |
|---|---|---|---|---|
| [Naming](docs/data/describe.md) | a file whose functions and members are still called `Unknown...` | each name describes the thing, or says why it cannot; or 40 are settled | No | `describe app/client/FILE` |
| [Budget devices](docs/data/budget-devices.md) | code Westwood did not write that holds an exact function (D302) | the client's own form replaces it and no pair is lost | Yes | `device 0xADDR` |
| [`.bss` order](docs/data/bss-order.md) | an object whose variables are not in the client's order | the object leaves the board and no pair is lost | to land; the search is Python only | `bss OBJECT` |
| [Name bounties](docs/data/name-bounties.md) | a class whose original name we do not know, or know and have not landed | `bounty.py try` says FOUND, or the proven name is in the source | to land; the search is Python only | `name CLASS` |

**Naming.** Read the code, say what each thing is or does, and tag it. [docs/naming-guide.md](docs/naming-guide.md) has the steps, the checks
and the few renames that can move bytes. A reasoned "cannot tell" counts as much as a name. These pull requests land after a
maintainer has read them.

**Budget devices.** Nearly every row is settled by client evidence; take one only with a new idea. Start with the rows that hold pairs (the `Measured` table, `budget-held`). The new form is backed by
client.exe (bytes, a call, a string, an assert, RTTI) and the pull request names that evidence. Trading a device for
another form without evidence is not a replacement. A device you tested and could not replace is worth a row in
`docs/data/attempts.csv` (`tools/re/attempts.py`): it counts as a finished claim.

**`.bss` order.** This one fixes real behaviour: a variable at another address is why our client still sends one byte
retail does not (#703). VC6 sorts these variables by a key we can now compute, so the board gives each misplaced variable
the range its key must fall in. `python tools/re/bsskey.py names LO HI WORD...` tests names at once.

**Name bounties.** Ranked by how many functions the name would confirm. `python tools/re/thunknames/bounty.py try
OURS=GUESS` answers in a second; `search OURS --stems A,B` tries whole families. The "proven" table on top is work with
no guessing left: rename the class in the source.

A row you worked and could not finish is a normal result. Record what you tried (`attempts.py`, `bounty.py --record`)
and release the claim; the next person starts from your notes.

**Not now: the pad-held addresses.** The pairs in [docs/data/pad-held.json](docs/data/pad-held.json) are exact at some
symbol-key shifts and not at others: VC6 breaks optimizer ties by the count of declarations before a function (D279).
Moving declarations until one comes out exact works only until the next header change, so they are left for one pass at
the end; `claims.py` says so when a unit holds one. A declaration the client itself evidences is welcome at any time.

## Before you start

1. Read [README.md](README.md) for what the project is and what it leaves out.
2. Read [CLAUDE.md](CLAUDE.md). It is written for AI coding agents, but it is also the shortest
   statement of the hard rules for people: the git tree is authoritative, "client wins" in
   naming disputes, patches go through the importer, generated files are never hand-edited.
3. Read [docs/workflow.md](docs/workflow.md): the fix loop (section 2) and the known traps
   (section 3). Most failed attempts are in the trap list already.
4. Read [docs/builders.md](docs/builders.md) if you will work in a focused session on one item: the
   rules, the report format, who runs what.
5. Index of everything else: [docs/README.md](docs/README.md). Agents: [AGENTS.md](AGENTS.md).
6. Install the pre-push hook once per clone: `git config core.hooksPath tools/hooks` (it runs
   `tools/prepush_check.py` before anything leaves your machine).

You need the retail client (SHA-256 in [docs/binary.md](docs/binary.md)), EA's published
Westwood source, and Visual C++ 6.0 SP4 to verify byte for byte. None of them is in this
repository (see "What is deliberately not here" in the README).
[docs/setup-vc6.md](docs/setup-vc6.md) builds the VC6 VM from public downloads with one script.

## Lanes (D151)

| Lane | Needs VC6? | Checked by |
|---|---|---|
| Reverse-engineering notes: names (D56), layouts, call maps, evidence | No | review |
| Python tools and their tests | No | CI |
| Documentation | No | `tools/docs_check.py`, review |
| C++ written without VC6 | No | the verify service (`vc6-verify`) before it lands |
| C++ verified with VC6 | Yes | your `pairs_cmp.py` result, then the verify service |

Issues and pull requests carry the labels `no-vc6` or `needs-vc6`.

## Claims and pull requests

Before rebuilding functions, claim them (`python tools/claims.py claim UNIT`, at most 30 functions
not yet exact; [AGENTS.md](AGENTS.md) has the steps and the time limits), so two people or agents
do not rebuild the same code. Before replacing budget devices, claim their functions the same way
with a device unit (`claim device 0xADDR`, a range, or `device app/client/FILE.cpp`; a row with no address is claimed through the functions it holds). Then work on a branch of your fork and open a pull request against
`master` that says `Claims #N`; nobody pushes to `master`, maintainers included (D148).

* One pull request per claim; commit inside it as you like. It reaches `master` as one commit with
  you as its author (D157).
* Every pull request is verified before it reaches `master`: the maintainer's verify service
  builds it with VC6 SP4 on its VMs and posts `vc6-verify`. A pull request that changes Python,
  scripts or workflows waits until a maintainer has read it, because those would run on the
  verifying machine. Its comment also reports the exact image against the base's (the no-thunk
  figure, and each function whose unequal bytes changed): a report, never a reason to fail.
* Without VC6 you need not commit the ledger (`docs/data/imports/`): the landing commit carries the
  verified record.
* What gains pairs or removes budget devices, loses none, passes CI and changes only sources,
  headers and `docs/data` lands by itself; the rest after a maintainer's reading. AI agents' pull requests are welcome
  ([AGENTS.md](AGENTS.md)): say which model wrote it and who is accountable.

## How a change is kept

* A change to library or app code is kept only if the set of `(file, address)` pairs gains
  something and loses nothing (`tools/vc6/pairs_cmp.py`, decision D66 names the exceptions). A
  higher total is not enough, because totals hide swaps.
* A change that removes a budget device is kept when it loses nothing, with no pair gained: the
  function was exact before and is exact after, on the client's form. The verify service counts the
  devices a pull request removes (`budget devices -N` in its `vc6-verify` comment, from
  `python tools/re/budgetdev.py check --since master`), and that is such a change's score. It also
  lists any dead-code device a pull request adds: none is added in new work (D302).
* Names chosen without the client's own evidence carry a tag comment, `// NAME n: evidence`, on
  the declaring line (D56, [docs/conventions.md](docs/conventions.md) section 1). Functional
  code written from pseudocode instead of bytes carries `// NOT EXACT:` (D64).
* Inline assembly stays wherever the client has it, with a C-equivalent comment (D70).
* Run `python tools/re/names.py` and commit the regenerated `docs/data/names-review.md` and
  `docs/data/not-exact.md` with the change. Every landing on `master` rewrites those two, so GitHub
  may show your pull request as conflicting in them after `master` moves: leave it. The verify
  service merges and regenerates them itself and says so in its comment; only a conflict in another
  file needs your rebase.
* Run `python tools/docs_check.py` and `python tools/prepush_check.py` before opening a pull
  request. CI runs the same two.

## Decisions

Open questions are written down as proposals with a recommendation; the maintainer decides. The
decisions are numbered (D1, D2, ...) in the table in [docs/progress.md](docs/progress.md)
section 2, and code, comments and commit messages cite them. Do not renumber, reword or add a
D-number yourself: put the proposal in the pull request or an issue, and the maintainer records
the outcome.

## Commits

* One imperative sentence as the subject that states the evidence or the gain, with counts
  before and after where there are any ("Rebuild the composite listener byte-exact: app 1121 ->
  1128 client functions, +8 pairs, none lost"). `git log` has many examples.
* One finished piece per commit; commit by file name, never `git add -A`.
* Line endings need no care: the tree is LF everywhere and `.gitattributes` makes every checkout
  LF (D147). If a Windows tool wrote CRLF, `python tools/eol.py fix`.
* Docs stay UTF-8.

## Never commit binaries

No executables, DLLs, libraries, object files, VM disks, packet captures or recordings, and
nothing from the game's install folder or EA's data files. `tools/prepush_check.py` scans the
tree and the history for them (and for secrets and files over 5 MB) and CI fails on a hit. Large
scratch output goes in `.work/`, which is git-ignored.

## Licence

By contributing you agree that your work is released under the repository's licence
([LICENSE](LICENSE)): GPL v3 with Electronic Arts' additional terms. Do not paste code from
anywhere else unless its licence is compatible and you say where it came from.
