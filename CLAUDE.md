# Earth & Beyond client: C++ reconstruction

We rebuild Westwood's `client.exe` (Visual C++ 6.0 SP4) as the C++ it was written in. Nearly every function already
compiles back to its bytes. What is left is order and names: where the compiler and linker put things, and what Westwood
called them. Work is judged by the linked image, not by the number of functions matched.

**Finished** (D330) means: outside the thunk table, the two-stage exact image equals EA's client byte for byte
(`imagediff.py --exact`, the `no-thunk` line). Names on the thunk table are tracked beside it (D331,
`docs/data/name-bounties.md`) and never hold it up.

## Start here
1. `docs/progress.md`: the newest log entry, then §4 (open work).
2. The board for your work: `docs/data/bss-order.md`, `docs/data/budget-devices.md`, `docs/data/name-bounties.md`.
3. `docs/workflow.md` §2 (the fix loop) and §3.0 (traps for everyone). The rest of §3 is looked up with `grep`, never read
   through. Builders: `docs/builders.md`. Index: `docs/README.md`; tools: `tools/re/README.md`, `tools/vc6/README.md`.

## Rules
**Evidence.**
- client.exe decides. Its strings, RTTI, bytes, thunk order and `.bss` order outrank our conventions, our earlier names
  and any model's opinion. "Retail" is either EA's image (`82663b2f…7562`) or the Net-7-era one (`249f8524…51c4`): they
  differ only in 11 URL strings of `.data` (D287).
- Say what is measured and what is inferred. A search or an oracle needs a control (known answers it must find) and a null
  (wrong answers it must refuse) before its results reach the source.
- No code is added only to steer the compiler (D302): no dead reads, pads, or helpers that exist to spend an inline
  budget. Existing ones are on the budget-device board and are being removed.
- An order-fit name must also describe the thing it names (D319). Inline assembly stays where the client has it (D70).

**Keeping a change** (D332).
- Compare pair sets before and after (`pairs_cmp.py`), never totals: no unexplained loss. D66 lists what is not a loss.
  A form the client itself evidences may land with its losses, each entered in `accepted-corrections.json` (D240).
- For a layout change, link the exact image (`build.py`, see Tools; `imageloop.py` wraps it for a quick local loop) and compare per function
  (`imageresidue.py --tsv`). Pairs mask relocations and order, so "0 gained, 0 lost" says nothing about layout.
- A change to a file that has a stage-1 stand-in (`build/2004-02-05`) is finished when the exact image links again without
  `--allow-stale`. The coordinator carries it over; a contributor never has to.

**Safety** (D69).
- Never a modal dialog nobody can answer; no screen grabs (a program's own back buffer only); never run in or write to the
  game's install folder (reading and copying out are fine); no registry changes outside client.exe's own keys (D181).
- Never push `master`. Work on a branch, open a PR. Builders do not push. `git add` by name; never stage
  `.claude/settings.json`.
- Generated files (`docs/data/*`, `docs/imports.md`, `coverage.md`, `app-inventory.md`) are written by their tools only.

**Who decides** (D246).
- The coordinator decides whatever evidence or a measurement settles, and writes it down: a rule as a row in progress.md
  §2, a single case under `Calls` in the log entry.
- The user decides: inputs from outside the original program (SDKs, data, credits), safety, what reaches `master`, these
  rules. Ask once, in progress.md §3, and go on with something else.

## How we work
- **Find the mechanism first.** When several places fail alike, work out the rule that produces them, reading the compiler
  or linker itself if need be, before trying variants. The `.bss` key was measured from outside for a week; reading it
  out of `C1XX.DLL` took one sitting.
- **One ladder** (D333, builders.md §4). Builders start at Sonnet 5.6 medium, then Opus 5.6 medium, then Opus 5.6 extra high; an
  item none of them moves is parked with its notes (`attempts.py record`) until there is new evidence. The coordinator
  finds the mechanism, a builder applies it over the tree, a tool checks the result.
- **Few and independent.** One or two investigations at a time, plus builders for work that is already understood. Unspent
  quota is not a problem to solve.
- **Contributors first** (D334). Keep all three boards stocked with rows that have a clear end. Answer a PR before starting
  new work. Do not take a row a contributor has claimed. An honest "tried, did not work" with its notes is a finished claim.

## Tools, in this order
`docs/data/*` and `symbols.json`; then `tools/re/client.py dis|name|refs|callers` and the other `tools/re` scripts; then
`pseudocode.py --show ADDR` (never delete `.work/pseudo/`); REA last (about 5 minutes to start). VC6: the standard
commands are `verify.py`, `build.py build` and `build.py link --program client-exact` (the two-stage exact image), each with
`--pool K` on build VMs. **Two or more builders at once: every one of them uses `--pool 1`, never `ENB_VC6_LOCAL=1`**: the
workstation compiles one job at a time, so local builders only queue. Local is for a single session's quick loop.

## Context
Send output of unknown size to `.work/log/` and read the summary. Never read progress.md, workflow.md or conventions.md
whole. Give digging through logs or history to a subagent and keep its conclusion. One topic per session.

## Handoff and commits
Prepend a log entry to `docs/progress.md`; regenerate the boards; delete landed items from §4 rather than marking them
done; put new traps in workflow.md §3. A session that landed anything, or during which contributors landed anything, ends
with an entry. Commit subjects are one imperative sentence with the evidence or the gain; end with the `Co-Authored-By`
line of the model that wrote it (D71).
