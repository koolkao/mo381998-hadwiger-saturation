# Reviews and responses (27 November 2026)

## Reviews of the mathematics

These reviews saw the working draft `reviews/draft-proof.md` (then called `proof.md`) and the earlier Lean file, so
their line numbers refer to that draft. The draft's paths `hadw/`, `fable1/`, `gem1/` and `fable2/` are working
directories; the programs are now in `code/`, and the reports in `reviews/`.

- `reviews/math-gemini-4-neon-r0.md` (Gemini 4 Neon, first pass) and `reviews/math-fable-5.2.md` (Fable 5.2):
  referee reports on the proof. Both CORRECT. Fable also re-checked the models for 2 ≤ k < 60 and re-ran the search
  for n ≤ 8 with its own code.
- `reviews/math-astra-6.2.md` (Astra 6.2) and `reviews/math-gemini-4-neon.md` (Gemini 4 Neon): separate reviews of
  the proof, the census claims, the Lean statement and the literature. Both CORRECT on parts 1–5, each with one
  fixable gap.

| # | Finding (who) | Response |
|---|---|---|
| M1 | Unused hypothesis (no 4-cycles) in the counting lemma (Gemini r0) | **Fixed** already in the draft; NOTE.md §3, Lemma 1, has no hypothesis on F and says where the absence of 4-cycles is used. |
| M2 | Presentation: general argument for singleton adjacency; the wrap case N_C(0) = {4k, 1}; triangle-free suffices instead of girth; say that the examples satisfy χ ≤ η; label the census as computer-verified (Fable) | **Done** in NOTE.md §2, §3 and §5. |
| M3 | "Computer-verified (three independent programs)" overstates the coverage: two exhaustive implementations through n = 9, one through n = 10; the SAT runs check selected graphs only and cannot certify the census (Astra). Counts should be stated as isomorphism classes, and the `-d2` filter and the covering-partition search justified (Astra, Gemini) | **Fixed.** NOTE.md §5 now says which program covers what, counts isomorphism classes, proves that `-d2` and the covering partitions lose nothing, and says that SAT checks values only. The independent Python program was also started on n = 10 (all 11 716 571 connected graphs, no degree filter, in three parts); it has since finished and agrees (row P1), so the census is reproduced by two independent programs for n ≤ 10. |
| M4 | The paraphrase of Ivančo 1997, Theorems 4–5 ("η of the complement of any graph of girth ≥ 7 via the vertex cover number") is false as stated: P_4, P_5 and double stars are counterexamples (Gemini) | **Fixed.** We read the paper (Math. Slovaca 47 (1997) 393–403). NOTE.md §7 now quotes Corollary 1 and Theorems 4–5 with their exceptions (the spider T_k for odd α₀ ≥ 3; P_4 for α₀ = 2; the family 𝒟_k for even α₀ ≥ 4), and shows why the exceptions do not arise for C_n (n ≥ 7) and P_n (n ≥ 6): all exceptional graphs have a vertex of degree at least 3, except P_4 with α₀ = 2, which needs n ≤ 5. Gemini's examples are exactly these exceptions (P_5 and a double star have α₀ = 2 and contain P_4). |
| M5 | Replace "What is new here" by a statement that combining the known values with vertex-criticality answers the question; the formulas do not give priority for the observation (Astra) | **Fixed.** NOTE.md §0, README §1, CITATION.cff and .zenodo.json say that the comparison is immediate from the known formulas, claim no priority for it, and list as "not found in print" only its use to answer the question, the census, the sporadic examples and the Lean check. |
| M6 | The Lean file proves η(G9 + f) ≥ 7, not = 7 (Gemini, Astra; Astra gives the argument that one added edge raises η by at most one) | **Added.** `hadwigerNumber_sup_edge_le` proves η(G ⊔ edge a b) ≤ η(G) + 1 for every finite graph (delete the branch set containing a), and `hadwiger_sup_edge` proves η(G9 ⊔ edge a b) = 7. |
| M7 | Compilation on Lean v4.33.1 / Mathlib 0df444a and the axiom report were not verified (Astra, Gemini) | `BUILD-LOG.txt` records a from-scratch build of this package on its pinned Lean v4.36.0 with the `#print axioms` output. The same proof, adapted to the Left to Solve statement, was also checked with that venue's pinned Lean v4.33.1 / Mathlib 0df444a (accepted). |
| M8 | On infinite graphs the ℕ-valued `sSup` can be 0 (Gemini) | Harmless here: all graphs are finite. `isGreatest_hadwigerNumber` proves that on a finite graph `hadwigerNumber` is the largest t with a K_t minor, and `Check.lean` states η as a greatest element, without `sSup`. |
| M9 | Fowler–Li–Pavelescu give the cycle value only, not the path value (Astra) | Agreed; NOTE.md §0 and §7 cite them for the cycle value only. |
| M10 | Minor-saturation terminology; the α = 2 literature (Fable, Gemini r0) | Added as NOTE.md Remarks 4 and 5. |

## Pre-publication review of this package

Two separate reviews were run on the draft package, by Astra 6.2 (`reviews/prepub-astra-6.2.md`) and by Gemini 4 Neon
(`reviews/prepub-gemini-4-neon.md`). Neither saw the other's review. They received, in full: the question text,
README.md, NOTE.md, MO381998.lean, Check.lean, lakefile.toml, BUILD-LOG.txt, CITATION.cff, .zenodo.json, the draft
of this file, the census programs and `code/run_all.sh`, a summary of `code/out/`, and an OCR excerpt of Ivančo 1997
(Corollary 1, Theorems 4–5). Both found the Lean statements faithful and the soundness hygiene clean, and both gave the
verdict PUBLISH AFTER FIXES.

| # | Finding (who) | Response |
|---|---|---|
| P1 | BLOCKER: NOTE.md, REVIEW-RESPONSES.md, CITATION.cff and .zenodo.json described the Python replication of n = 10 as complete while it was still running (Astra, Gemini) | **Fixed.** Every file now says: two independent programs for n ≤ 9 (`code/out/indep-n3-9.txt`), the C programs alone for n = 10 in this version. The Python n = 10 outputs will be added in a later version if the run completes and agrees. **Update (28 Nov 2026, before the first release):** the run finished and agrees with the C programs (11 716 571 connected graphs, 5 529 non-complete vertex-critical graphs, the same three examples; `code/out/indep-n10-part*.txt`), so every file now says two independent programs for n ≤ 10. |
| P2 | `run_all.sh` could report success after a failed `geng` (pipe), masked SAT exit codes, `minorsat.py` exits 0 on UNKNOWN or MODEL-FAILED, `indep.py` ignores geng's status (Astra); `read` without `-r` and `echo` of graph6 strings (Gemini) | **Fixed.** `run_all.sh` writes geng's output to a file and checks its exit status, checks that `vc` read every graph and `hadw` processed every candidate, requires the expected SAT/UNSAT answer for each SAT run, uses `read -r`/`printf`, and stops on any failure. `minorsat.py` exits non-zero on UNKNOWN or MODEL-FAILED, and uses `mkstemp` and removes its temporary file. `indep.py` stops if geng fails. The fast part was rerun with the new script; the outputs did not change except the `nonedges` field (row P5). `code/out/indep-n3-9.txt` was produced by `indep.py` just before its two non-functional edits (the geng status check and the removal of an unused import). |
| P3 | Formula ranges missing in the summaries: Ivančo gives the cycle value for n ≥ 7 and the path value for n ≥ 6, the wheel result gives the cycle value for n ≥ 5; P_5 is an exception; at n = 5 the two actual values coincide although 5 ≡ 1 (mod 4); ".zenodo.json: exceptions do not arise for cycles and paths" is literally false (Astra, Gemini) | **Fixed** in README §1, NOTE.md §0, CITATION.cff and .zenodo.json: ranges stated, "for n ≥ 7 they differ exactly when n ≡ 1 (mod 4)", and the Zenodo text says the exceptions do not arise for C_n (n ≥ 7) or P_n (n ≥ 6) and that P_5 is one. NOTE.md Remark 2 already records the P_5 exception. |
| P4 | "Every minimal counterexample has these properties" needs the selection: fewest vertices, then most edges (Astra) | **Fixed** in README §2, NOTE.md §2 (with the two-line argument) and .zenodo.json. The asker's sentence is kept only as a quotation. |
| P5 | `hadw.c` reports `nonedges` = pairs tested, and NOTE.md said it "tests every non-edge", although it stops at the first failing pair (Astra) | **Fixed.** `hadw.c` now counts all non-edges separately; NOTE.md §5 says the test stops at the first non-edge that does not raise η, so every non-edge of every reported example is tested. The six reported examples are unchanged. |
| P6 | The covering-partition argument needs t ≥ 1 (Astra) | **Fixed** in NOTE.md §5. |
| P7 | NOTE.md §4 called the α = 2 case "still open" while §7 mentions an unverified claimed disproof (Astra) | **Fixed.** Remark 5 now says that Pedersen, Plummer and Toft treat it as an open case, and points to the unverified claim in §7. |
| P8 | CC BY-SA 4.0 link for the quotation in NOTE.md and Check.lean, and the quotation exception in the archival metadata (Astra, Gemini) | **Fixed** in NOTE.md §1, README §6, Check.lean, CITATION.cff and .zenodo.json. |
| P9 | NOTE.md lacked an AI disclosure and called the automated reviews "referees" (Gemini) | **Fixed.** NOTE.md has an AI-disclosure paragraph at the top, and §1 and Remark 4 call them automated reviews. |
| P10 | README promised pre-publication review records not yet present (Gemini) | **Fixed** by this section and `reviews/prepub-*.md`. |
| P11 | .zenodo.json omitted the remarks from "not formalized" (Gemini) | **Fixed.** |
| P12 | Code hygiene: `vc.c` header claimed a connectivity test (it relies on `geng -c`), unused variables; `eta.c` dead call and assumption of connected input; unused import in `indep.py`; `tempfile.mktemp` (Gemini) | **Fixed.** `eta.c` now states that it assumes connected input (true for the complements of C_n and P_n with n ≥ 5). |
| P13 | NOTE.md §5 table: the "connected graphs" column vs the `-d2` totals; n ≤ 2 (Gemini, Astra) | **Fixed.** The table has both columns, rows for every n ≤ 10, and a note that connected graphs on at most 2 vertices are complete. |
| P14 | SAT UNSAT answers have no checked certificate (Astra) | Stated in NOTE.md §5. The SAT runs are a cross-check of selected values only. |
| P15 | Add nauty (and CaDiCaL) to the references of CITATION.cff (Gemini) | **Done** for nauty (McKay–Piperno 2014, DOI checked on Crossref); CaDiCaL is cited by name and version in NOTE.md §8. |
| P16 | Not certifiable by inspection: the build, the v4.33.1 check, the Fowler–Li–Pavelescu and Pedersen–Plummer–Toft wording, the live MathOverflow status (Astra, Gemini) | `BUILD-LOG.txt` is a from-scratch build and includes the two Left to Solve verdicts. We re-read Fowler–Li–Pavelescu (Theorems 3 and 5, Corollary 6, and the case n = 4t + 2 of the proof of Theorem 3) and Pedersen–Plummer–Toft (Theorem 2.6, Remark 2.5) in the PDFs; the author names, volumes and pages were checked on Crossref. The MathOverflow status is as stated in NOTE.md §1. |
| P17 | `indep.py` may take longer than "hours" for n = 10 (Gemini) | Noted; README §3 says hours, and the run here takes several hours on a loaded machine. |
