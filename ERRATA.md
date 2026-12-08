# Catalytic Earth errata

**Effective:** 2026-07-13

This file corrects public-facing interpretations without deleting the original
artifacts. Artifact bytes and historical session records remain available for
audit. `CLAIMS.md` is the canonical current claim ledger.

## ER-001 — M-CSA holdout independence

- **Affected claim:** CE-005.
- **Previous wording:** the June 28 M-CSA surface was never-touched,
  leakage-safe independent validation and supported a deployment claim.
- **Correction:** the 126 later-frozen rows came from a heldout partition that
  had already been scored, including in the June 4 cofactor-fusion artifact.
  The June 28 numbers remain a retrospective diagnostic, but the surface was
  not independent and is permanently exhausted.
- **Required citation:**
  `data/governance/exposure_ledger.jsonl`, events EXP-0001, EXP-0002,
  EXP-0004, EXP-0005, and EXP-0009.

## ER-002 — chemistry endpoint

- **Affected claim:** CE-003.
- **Previous wording:** chemistry recovered 76% of mechanisms.
- **Correction:** 160/210 (76.19%) is coarse cofactor-bucket consistency.
  Exact fingerprint recovery was 65/210 (30.95%) on the featurizable,
  centroid-covered positive subset. Both numbers must be shown together.
- **Required caveat:** the similarity distributions did not establish a useful
  ID/OOS abstention boundary by themselves.

## ER-003 — current702 quality tier

- **Affected claim:** CE-001.
- **Previous wording:** `current702` is expert-curated gold or contains project
  gold labels.
- **Correction:** it is a project benchmark surface with 685 bronze, 17
  silver, and zero project-gold rows; 683 rows were automation-curated and 19
  author-reviewed. Upstream expert sources do not make downstream automated
  transfers independently reviewed.

## ER-004 — what 10,001 counts

- **Affected claim:** CE-002.
- **Previous wording:** 10,001 mechanisms were mapped.
- **Correction:** the total combines 8,305 positive fingerprint assignments
  and 1,696 OOS protein-label records. It counts neither distinct net reactions
  nor independently established catalytic mechanisms.

## ER-005 — undefined global coverage percentage

- **Affected claim:** CE-004.
- **Previous wording:** 57 fingerprints/54 families cover about 2% of known
  mechanism space.
- **Correction:** the percentage is withdrawn. No common unit or denominator
  was defined across reactions, mechanisms, families, fingerprints, EC
  classes, and protein records.

## ER-006 — Swiss-Prot/PDB-holo gold and deployment wording

- **Affected claim:** CE-006.
- **Previous wording:** the June 29 surface was independent mechanism gold,
  showed fail-safe deployment readiness, and was the last non-lab rung.
- **Correction:** it is a spent EC-proxy surface. Overall recovery was 45/64,
  including 2/16 metal, with 2/72 OOS false positives. Its labels were produced
  by a fixed EC-to-family mapping, not independent stepwise-mechanism
  adjudication. The 40% OOS ceiling was too permissive for deployment, and the
  three-family success view is post-hoc.

## ER-007 — GFAT2/O94808 PLP proxy assignment

- **Affected claim:** CE-016 and the O94808 row in the June 29 proxy surface.
- **Previous wording:** GFAT2 is `plp_dependent_enzyme` because EC 2.6.1.* is
  PLP by definition.
- **Correction:** the blanket EC-prefix rule is not chemically valid for
  GFAT2/EC 2.6.1.16. The assignment is withdrawn pending independent domain
  adjudication; the row must not count as a correct PLP-family recovery.
- **Record rule:** preserve the historical artifact byte-for-byte and carry
  this correction beside every current presentation or reuse of that row.

## ER-008 — post-hoc three-family endpoint

- **Affected claim:** CE-006 and CE-014.
- **Previous wording:** the 43/48 result on three non-metal families was a
  successful validation endpoint.
- **Correction:** that family subset was emphasized after the family
  decomposition was observed. It is exploratory, belongs in a `posthoc/`
  namespace, and needs a fresh disjoint test.

## ER-009 — predictor-to-atlas reframe and retained negative

- **Affected claim:** CE-007 and CE-015.
- **Previous risk:** the atlas reframe could obscure the original structural
  orphan/predictor hypothesis after it failed.
- **Correction:** the original hypothesis and the June 30 negative result are
  first-class records. On the tested families, Pfam exposed the family of every
  putative structural orphan; the atlas mission does not reverse that outcome.

## ER-010 — full-suite failure root-cause attribution

- **Affected claim:** CE-009 and Section 5.1 of the 2026-07-10 full review.
- **Previous wording:** many of the 74 failures and 20 errors reflected stale
  artifact hashes and checked-in state drift.
- **Correction:** the failure counts were real, but that attribution was too
  broad. Fifty-four failed tests surfaced 179 comparisons where recorded
  hashes matched the canonical Git LF blobs and differed only from Windows
  CRLF checkout bytes. Those comparisons are portability defects, not content
  drift. The audit found one genuine current lineage mismatch: the historical
  prediction contract points to a pre-expansion mechanism-fingerprint registry.
  That artifact is quarantined and its embedded hash was not refreshed.
- **Remediation evidence:** `data/governance/test_baseline.json`, the preserved
  compressed complete-suite log under `release/validation/`, and
  `data/governance/historical_lineage_quarantine.json`. The pinned complete
  suite subsequently ran 2,586 tests with zero failures, zero errors, and one
  skip.
- **Claim boundary:** green software contracts do not validate any biological
  result.

## ER-011 — A0A177THN5 APX-specific interpretation

- **Affected claim:** CE-017 and the June 29 candidate shortlist/lab handoff.
- **Previous wording:** the nearest L-ascorbate-peroxidase reference and five
  conserved residues establish an APX-like candidate suitable for the proposed
  donor comparison.
- **Correction:** withdraw the donor-specific transfer and retire the larger
  APX-versus-CcP study premised on it. CcP-like remains a provisional working
  interpretation; no target-specific activity or radical state is established.
- **Evidence:** public UniProt and InterPro metadata plus primary peroxidase
  research, separated from inference in the
  [reassessment](docs/COMPUTATIONAL_REVIEW_20260905.md). In particular,
  InterPro's `Ccp1-like` group includes APX as well as CcP.
- **Record rule:** preserve historical outputs, add the specific correction to
  old handoff surfaces, and do not count this exposed candidate as a fresh test.

## ER-012 — subtilisin unmodified-target and trypsin structural context

- **Affected claim:** CE-018 and the frozen Atlas-10 subtilisin hypothesis.
- **Previous risk:** “unmodified-target record” and unmutated 1SUP wording
  could be read as an unmodified catalytic chemical state; 1PQ5 was described
  principally by its pH-5 condition.
- **Correction:** 1SUP has an unmutated protein sequence and a deposited PMS
  covalent modification of catalytic Ser221. Preserve His64 alternative
  conformations and PMS occupancy without deriving an active fraction.
  1PQ5 contains partially occupied ARG atoms in a primary-source-described
  autoproteolytic fragment context. Neither is a generic productive template.
- **Evidence:** retained mmCIF connection/modification/atom rows and the
  trypsin primary paper, linked by the
  [structural-context specification](data/atlas/structural_context/spec.json).
- **Record rule:** preserve the frozen Atlas-10 bytes; current query output
  adds the source-bound clarification alongside its historical result.

## ER-013 — growing peptidoglycan chain mislabeled as acceptor

- **Affected claim:** CE-020 and the M0970 component-role field in all three
  inherited state-probe report generations.
- **Previous wording:** the CHEBI:78435 component was called a named polymeric
  acceptor reactant with uninstantiated n.
- **Correction:** the primary SaMGT model puts the growing chain at the donor
  site and incoming lipid II at the acceptor site. Its 3VMT analogue has an
  inverted position-4 sugar hydroxyl and is described as unable to serve as
  substrate, so its pose is not a productive native-lipid-II template.
- **Evidence:** [source-bound correction and experiment limits](docs/ATLAS_POLYMER_CONTEXT.md).
  The four-PGT direction experiment does not directly test Q99T05/SaMGT;
  M-CSA's conflicting nucleophile-direction prose is retained.
- **Record rule:** historical reports stay byte-identical. The current
  `build_atlas50_state_probe.py --query-case` view applies the reviewed role
  correction beside its evidence and limitations. No gate, exact product,
  chain length, mechanism or processivity claim changes.

## ER-014 — nitrogenase central-N source depiction

- **Affected surface:** M0212 source-draft Step 12, flow o52, source atom
  m1.a83; current qualification CE-049.
- **Previous risk:** the preserved source sentence and arrow actor designate
  the cofactor's central atom as N without the primary elemental correction.
- **Correction:** Spatzal2011 identifies interstitial carbon in studied
  *A. vinelandii* FeMo cofactor. The exact central-N actor is elementally
  incompatible as depicted and unusable as a current chemical constraint.
- **Evidence:** [primary qualification and source bindings](docs/ATLAS_SOURCE_DRAFTS.md#nitrogenase-central-atom-identity).
- **Record rule:** preserve the source snapshot, compiled steps and arrows.
  Default compact and expanded source-draft queries carry the qualification.
  Do not replace every N, change substrate-derived m1.a34, infer an experimental
  atom map, substitute a corrected Fe–C step, or validate the full proposal.

## ER-015 — Kex2 threonine in Bevan Figure 4B

PR #154 attributed an approximately five- to sevenfold Lys/Thr catalytic
efficiency ratio to an internally quenched peptide series. The point read as
threonine is labeled P, for proline. Figure 4B contains no threonine point.
The two T points in Figure 4A belong to the peptidyl-MCA series. The fivefold
initial-rate prediction for the project's Arg–Ser peptide pair remains
unmeasured. [Bevan et al., Figure 4, p. 10388](https://brennerlab.net/files/bevan98.pdf#page=5)
· [Project handoff](https://github.com/VivekVardhanArrabelli/catalytic-earth/blob/main/work/handoff.md).

## Propagation rule

Current entry documents must link to this file and `CLAIMS.md`. Historical
documents may preserve old wording only when clearly marked historical or
superseded. Generated interfaces must expose corrections next to affected
results rather than requiring users to discover this file separately.
