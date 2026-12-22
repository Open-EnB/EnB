# agy builders (D187)

Gemini 3.8 Flash (high) through the Antigravity CLI runs on the user's Google subscription, outside the Claude windows;
`tools/agy/README.md` has the steps. `pacing.py` cannot see agy's quota (no CLI or API figure), so:

- **Read the agy window yourself**, never ask: `python .work/coord/agyquota.py sample` (agy `/usage`; the Gemini group's
  5h and weekly buckets, shared by every Gemini model) at the start and every heartbeat. Calibrate with the streams:
  about 1-1.2 % of the 5-hour window per 100k `result.usage.total_tokens`; one 5h window is about a third of the agy week.
  **Gemini 4 Hydrogen (high)** (`gemini-4-hydrogen-high`, the user's model from 2026-11-14 on, replacing 3.8 Flash): an
  item of three small new files or five files' untried functions costs 0.2-2.3M tokens and 20-50 minutes; four starting
  at once took 14 points of the window in 11 minutes (start-up reads). Plan the launches so the window is spent by its
  reset, the last ones ending before it or running into the next window.
- **Detached launch** (the memory reaper kills `run_in_background` launchers): PowerShell `Start-Process` of Git Bash
  `bash.exe -lc` with the whole command as one quoted argument (`'"cd /c/... && RUN_DIR=... sh tools/agy/launch.sh ID
  MODEL 100m"'`): unquoted, the shell starts and does nothing. Read a finished builder's report with
  `.work/coord/agy_report.py RUN_DIR ID`. A stream's final `status: ERROR` with a complete report is not a failure.
- **agy's Claude / GPT bucket (Opus through agy) burns far faster than Gemini's:** two Opus builders took 44 points of
  its 5-hour window in 20 minutes and its whole week in about two windows. A builder cut off at the quota hands back
  without a report and can leave uncommitted rows or edits: read `git log run..wt/ID` and `git status` in its
  worktree, commit its attempts rows yourself, save an unverified source diff under the run folder and remove the
  worktree, release its claims.
- **A 429** (`RESOURCE_EXHAUSTED`, "Individual quota reached", with a reset time) in a stream stops agy launches until the
  reset. Quotas are per model: Flash only (Opus through agy ran out in one short item).
- **A hung shell background task holds an agy builder to its print timeout** (a grep left running kept one for over an hour; exit 3): its committed work survives, so read its branch and report before declaring the item lost; with the stream silent for hours and its commits already final, read `git log run..wt/ID` before waiting on the timeout, land the commits and stop its `agy.exe` (the process you started); briefs say to run long commands in the foreground with a timeout.
- **A monitor or wait loop that uses `pgrep` fires early on Windows** (Git Bash does not see Windows processes): lander and builder briefs say `tasklist`.
- **Memory and VMs** count as for any builder (3-4 at a time on this host); each works in its own `wt.py` worktree.
- **Each exit:** log `result.usage` (never the builder's own token figure), land with `wt.py bring-over ID --target
  run/<date>` (several finished at once: `wt.py bring-over A B C --target run/<date>`, one verify;
  both resolve and regenerate generated-file conflicts; another file's conflict: `wt.py rebase ID`, which stops on it
  for the builder), run the heartbeat; after client code lands, the client
  check is yours (`tools/agy/poc_check.sh`): agy builders' own client runs crash at startup and prove nothing.
- **Briefs** name every WinMain stand-in that opens a dialog (0x847D20, 0x846C90) and say it stays (D69).

