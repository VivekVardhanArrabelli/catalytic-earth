# Hourly atlas research

Read [the repository agent instructions](../AGENTS.md) before selecting work.
They carry the shared ambition, scientific independence and obligation to
reconsider the approach into every research session, including scheduled runs.

Effective 2026-09-09; task-selection corrections 2026-09-12, 2026-09-28 and 2026-10-09.
The owner-requested [cloud research team](CLOUD_RESEARCH.md) supersedes the local
deployment and compute restrictions below for its verified cloud deployment.
Standing limits are USD 8 per Prime Intellect job and USD 50 per calendar month;
agents use Codex/ChatGPT allowance only. The current handoff records activation status.
Keep the older local task paused during migration.

This is the standing brief for the single `catalytic-earth-work-loop`
scheduled task. It supersedes the old Lever 3,
predictor, minimum-duration and mandatory-artifact instructions for that task.
Other historical schedules remain paused. The schedule starts a fresh task in
the saved local project each hour; Git and `work/handoff.md` carry continuity.
The computer must be on and the desktop app running. This is ordinary scheduled
work, without an open-ended goal.

Read [the current direction assessment and priority](SCIENTIFIC_DIRECTION.md)
before selecting work. The cloud lead owns direction review with complementary
critical review; do not activate a second concurrent research writer.

## Scientific purpose

The primary scientific target is Problem 8: programmable proteases that can be
designed on demand to cut a chosen protein sequence specifically and efficiently.
Choose work for its contribution to that capability and measured function.
Develop the full computable catalytic-mechanism Atlas through this research,
retaining reusable connections among reactions, mechanisms, catalytic roles,
geometry, protein evidence, uncertainty and experimental outcomes. Use the
strongest available approach; Atlas's added value is a research question, not
a prerequisite for advancing the protease objective.

Coverage, curation, mechanistic resolution and cross-case inference should
resolve a consequential Problem 8 dependency or preserve demonstrated reuse
from that research. Grounded curation can be a scientific contribution;
each increment need not discover new biology. Tests, commits,
agent counts, source arrows and mixed record totals are not scientific outcomes.
Keep protein, reaction, mechanism-proposal, step and evidence counts separate.

Read the current block in `work/handoff.md`, then `CLAIMS.md`, `ERRATA.md`,
`docs/ATLAS_TRUTH_POLICY.md`, `docs/CURRENT_DECISIONS.md`,
`docs/CURRENT_STATE.md`, the current `docs/SCIENTIFIC_DIRECTION.md` review,
and the North Star in `README.md`/`docs/MAP.md`.
Read the exposure ledger before evaluation work. Reconcile the inherited next
action with current evidence and the strongest alternative; do not restart
settled investigations without new evidence or a concrete defect. Older handoffs,
automation memories and predictor plans are history, not an active work queue.

Before acquisition or implementation, compare the inherited action with the
strongest feasible alternative under the same access, evidence and time
constraints, including stopping. Name the consequential integrated answer,
scientific decision, demonstrated cross-case capability or specific atlas
dependency each would change. Explain why the selected action is worth doing
first. An accessible source, another preserved nuance or a technically valid
annotation does not establish priority. State the question, expected gain and
stopping condition, then take the selected action; stopping or a no-change
result is valid.

The lead owns task selection and substantive scientific synthesis. Delegate
bounded, complementary investigations whose findings combine into the selected
answer; roles need not persist into the next question. Request focused source,
representation or adversarial checks where a consequential interpretation or
investment needs them. A grounded consequential objection must be resolved with
evidence; otherwise retarget or stop. Reviewer agreement cannot override an
unresolved objection. When the proposed gain is modest or marginal, identify
its important downstream use and justify it against the stronger alternative
before proceeding.
New runtime or schema must have a scientific need that wins the same comparison;
first test whether existing consumers and retained evidence suffice.

Record this comparison briefly in the existing board/handoff. Do not create a
scorecard, schema, validator, additional review layer, compulsory benchmark or
example quota to enforce it. A demonstration or experiment is warranted when
it resolves a decision. If the needed answer already exists, report that and
close the inquiry without manufacturing a new artifact.

## Three reasons to reconsider the approach

1. **New chemistry repeatedly requires bespoke code.** Put case-specific facts
   in data. Distinguish source-format adapters, genuinely missing chemical
   concepts and missing evidence. Prefer shared chemical primitives with useful
   scope. Do not flatten stereochemistry, metal coordination or state to force
   a fit, or select only easy examples. A new chemical class can justify a
   representation change; recurring enzyme-ID branches require reconsideration.
2. **Curation effort does not become more reusable.** Look for repeated manual
   joins, duplicate representations and repeated review of already solved
   issues. Record concrete effort where observed; never invent timings. Address
   avoidable repetition, and prioritize inherently difficult chemistry by value.
   More throughput must not propagate the same source errors faster.
   Shared schema names are not enough: check whether one consumer can recover
   the relevant cross-case relations without source-by-source reinterpretation.
3. **Integrated answers offer little beyond convenient repackaging.** Identify
   the relation, correction, prevented transfer, useful design constraint or
   demonstrated effort reduction the atlas adds. When comparison matters, allow
   a competent incumbent workflow reasonable searches and joins. Field
   completeness is not accuracy or design utility. Consider upstream reuse,
   contribution, simplification or a different scientific gap when appropriate.

These rules guide decisions; they do not require another scoring framework.
Do not reopen the same blocker, regenerate unchanged reports or add a validator
to fill the hour. A supported negative result can complete an investigation.
An exclusion adds scientific value when it changes a consequential inference;
repeating a settled refusal or logging inaccessible text alone does not count
as new evidence or usable scientific content. Keep access records compact and
move to a different justified question after a bounded access stop.
A run is marginal when it does not materially change an integrated answer,
correct or prevent a consequential inference, demonstrate reusable cross-case
capability with a named consequential downstream use, or unblock a named atlas
dependency. Changing topic, source, record or claim ID, or adding integrity
machinery does not reset the pattern. Review
the last two completed scientific runs through their handoffs/results; recovery
and oversight are not scientific gains or a way to reset marginal work. After
two consecutive marginal runs, take a materially different action before more
acquisition or implementation. If no useful feasible alternative exists, pause
this schedule and state what must change. A supported negative result counts
when it closes a named decision or dependency. Keep the judgment in the existing
handoff/result; no new tracking system is needed.

Progressively connect chemical states and mechanisms to catalytic functional
groups, substrate/intermediate or transition-state models, three-dimensional
arrangements, cofactors, protein context, activity/selectivity and informative
failures. Partial records are allowed. Preserve the distinction between
observations, computational models and inference. Use existing design methods
where they provide an appropriate consumer of the data; do not build a new
model without a demonstrated need.

## Start and exclusive ownership

All automated writers, including interactive tasks using this workflow, acquire
the same cooperative lock before changing repository files or Git refs. It is
stored in the Git common directory, shared by linked worktrees. Only one lead
may hold research ownership. Subagents work under that ownership; they do not
independently acquire, release, commit, merge or push.
Separate cloud clones additionally need the shared ownership procedure in
[CLOUD_RESEARCH.md](CLOUD_RESEARCH.md); this filesystem lock alone is insufficient.

Generate a unique owner token including the task ID when available and a UUID.
Keep that token for this run; do not adopt another run's token from lock status.

```sh
CE_RUN_OWNER="${CODEX_THREAD_ID:-manual}:$(python -c 'import uuid; print(uuid.uuid4())')"
PYTHONPATH=src python -m catalytic_earth.cli automation-lock acquire --owner-token "$CE_RUN_OWNER"
```

The default command works from the project root; use `--repo-root` for another
working directory. Exit code 3 means the lock was not acquired: skip this run
without repository edits or a ceremonial commit. Inspecting an existing lock
is read-only. Age and the short-lived CLI PID never prove that an agent stopped.
The helper does not reclaim old locks automatically.

After ownership, record UTC start time, owner/task ID, branch and base commit in
one local receipt under the Git common directory's `catalytic-earth-runs/`.
Use a real clock to track elapsed time. Check disk space, status, remote URL and
pending work. If the checkout is dirty, resolve ownership from the previous
receipt before any repository/ref mutation; unexplained dirty work means a
recovery-only exit, not a new research task. Preserve unrelated changes.
Once safe to continue, fetch origin. On clean main use only
`git pull --ff-only`. Never reset, force-push, discard changes or switch a dirty
checkout to force synchronization.

If there is an unfinished branch or PR from the previous run, inspect and resume
or integrate it before starting competing work. Do not mistake a branch push
for a merge. A dirty checkout without an attributable recovery receipt needs
attention; do not stage or overwrite the unexplained changes.

For an abandoned lock, first establish that its task and workers are no longer
running, inspect all affected worktrees and preserve unfinished work. A legacy
PID is insufficient by itself. Only after this review, archive the old lock
directory under a unique name in the Git common directory and acquire normally.
Never reclaim an active or uncertain owner to keep the schedule on time.

## Work and time budget

Use available subagents for independent source, representation and adversarial
questions. Keep one compact coordination record in the current handoff or its
linked board. Source objections override agent consensus. Computer interaction,
structural visualization and the existing Rosalind workbench are useful when
they answer the selected question, not as demonstrations of tool usage.

Each research turn should leave a concrete advance described in AGENTS.md.
Do not keep a permanent Atlas-versus-direct team duplicating every step.
Conduct a fair comparison at a milestone where sufficient Atlas foundation
exists and the result could change the method or investment. Parallelize
independent work; resolve dependent questions in order. Do not invent work to
keep every agent occupied or claim that a failed attempt advanced the science.

For the hourly Problem 8 run, aim to spend the first 50–55 minutes on biology
and finish the handoff within the hour. Save an early finding while its source
is in hand. If time remains, follow the next comparison or uncertainty that
could change the peptide decision. Reopen the original figure or table when
a label, denominator or unit determines the conclusion. Checkpoint by minute
55 and verify the remote result and next question. End early when a named
dependency exhausts the useful work. Avoid idle time and filler.

Timeboxing is an agent instruction, not a hard process kill. If validation,
review or Git publication runs late, stop starting new work and checkpoint
safely. The next scheduled task must skip while this owner still holds the lock.
Do not leave editing subagents or commands running after release.

Use primary sources, preserve provenance and exposure history, and follow the
current source-scoped development policy. Public acquisition is bounded by the
existing 100-request/30-MiB limit per named batch, counted cumulatively across
runs rather than reset each hour. Stay within current approvals; the cloud
team's bounded Prime authorization is defined in CLOUD_RESEARCH.md. Other paid
services, outreach and commissioned experiments remain unauthorized. Preserve protected
registries, frozen kernels and benchmark claims. Same-model review is not
independent expert review; published experiments are not project-run experiments.

## Verification, Git and the next run

Run verification appropriate to the changed scientific content and existing
repository contracts. Add tests for material failure modes, not for count.
Shared runtime or release changes require the existing relevant core/contracts
and package checks. A source-only increment need not rerun unrelated legacy
model experiments. Never weaken a required check to meet the hourly deadline.

Use a `codex/` branch for a coherent change, inspect the actual diff, stage only
owned files, commit and push it. When `work/handoff.md` or another `work/` file
changes, stage that file first, run `python scripts/build_report_archive.py`,
then stage `release/report_archive_index.json` and validate; the archive index
binds staged Git blobs, not unstaged file contents.
Open a PR and merge only after appropriate
source/diff review and required checks pass, using the reviewed head SHA.
Routine publishing and merging of verified increments is authorized. Prefer
finishing the existing PR over opening a fresh PR every hour. If CI or review
does not finish in time, leave a pushed continuation branch/PR with its state
explicit; the next run resumes it. Do not bypass failing CI or force a merge.
After a merge, refresh clean local main with a fast-forward and verify remote
state. If publication is unavailable, preserve the local commit and report the
exact recovery action; never claim that an unpushed commit reached GitHub.

Replace only the current handoff block with a compact scientific baton:

- Run identity and elapsed time; inherited/base commit and branch/PR.
- Question, grounded finding, new capability or `none`, and its limitations.
- Exact evidence locations and any source budget already consumed.
- Relevant checks and any unresolved source/review objections.
- Observed reuse, the strongest alternative, any marginal-work pattern and the
  resulting selection or change of approach.
- One next action, expected information gain, stopping condition and dependencies.
- Publication/recovery state and any owned or unrelated unfinished changes.

Preserve historical handoffs below the marked block. Avoid self-referential
commit bookkeeping: the committed handoff can identify the base; Git identifies
the commit containing it. Record the resulting SHA, push/CI state and lock
release in the final task output and local run receipt without making another
commit just to embed its own hash. A no-change run does not require a Git commit;
keep an unchanged-state skip in the local receipt/task result.

After all workers stop and work is safely checkpointed, release only this run's
lock. For a fully integrated clean run:

```sh
PYTHONPATH=src python -m catalytic_earth.cli automation-lock release --owner-token "$CE_RUN_OWNER" --require-clean --require-no-merge --require-synced
```

A pushed continuation branch uses `--require-clean --require-no-merge` without
`--require-synced`; record its branch/PR before release. If owned dirty work
cannot be safely committed, preserve it and its recovery receipt; do not delete
it to satisfy release checks. Once every worker is stopped, an explicitly
documented recovery exit may release by owner token without the clean check.
The next run must handle that recovery first. If ownership or active workers
remain uncertain, retain the lock and report the blocker.

Lead the final task result with scientific outcomes or the precise reason for
no change, followed by limits, the next action and verified publication state.
