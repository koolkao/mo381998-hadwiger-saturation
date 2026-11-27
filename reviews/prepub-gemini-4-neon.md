# gemini (505 s)

### Pre-Publication Referee Report: MathOverflow 381998 Package

---

### Summary of Assessment by Review Area

1. **Statement Faithfulness — PASS.**
   - **`MO381998.mo381998` ([393–396]) and `MO381998.answer` ([399–404]):** Faithfully encode the MathOverflow 381998 question. `SimpleGraph (Fin n)` captures finite, simple, undirected graphs. `G.Connected` implies `Nonempty (Fin n)` (ruling out `n = 0`), and `G ≠ ⊤` implies at least one missing edge (ruling out `n = 1` and ensuring the universal quantifier over non-edges is non-vacuous). `VertexCritical` (`∀ v, (G.induce ({v}ᶜ : Set V)).chromaticNumber < G.chromaticNumber`) avoids `⊤`-junk because every `SimpleGraph (Fin n)` is `n`-colorable (`chromaticNumber ≤ n < ⊤` in `ℕ∞`).
   - **$K_t$ minor and Hadwiger number:** `HasCompleteMinor` ([24–27]) requires `t` pairwise disjoint vertex sets, each inducing a `Connected` (hence nonempty, via `SimpleGraph.Connected.nonempty`) subgraph, with an edge between any two. `hadwigerNumber` uses `sSup` on `ℕ`, which is safe here because `isGreatest_hadwigerNumber` ([173–176]) proves it is a genuine maximum for every `[Fintype V]` graph. Allowing `t = 0` in the set does not diverge from the MO question's "largest positive integer" because `G.Connected` guarantees `HasCompleteMinor G 1`, so the maximum is $\ge 1$. Note that both files formalize minors via the standard $K_t$-model (branch-set) characterization rather than edge contractions; this equivalence is standard and transparently disclosed.
   - **`MO381998Check.check_answer` (`Check.lean`):** Independently restates the problem without `sSup` (using `IsGreatest`), writes `C9bar` explicitly mod 9 (bridged to `MO381998.G9 = (cycleGraph 9)ᶜ` via `C9bar_eq`), includes `(B i).Nonempty` explicitly in `CliqueMinor`, and defines edge addition as `fromEdgeSet (G.edgeSet ∪ {s(v, w)})` (bridged to `G ⊔ edge v w` via `addEdge_eq`). For `v ≠ w`, `s(v, w)` is non-diagonal, so `fromEdgeSet` matches $(V, E \cup \{\{v, w\}\})$ exactly.

2. **Soundness Hygiene — PASS (by inspection).**
   - Neither `MO381998.lean` nor `Check.lean` contains `sorry`, `admit`, `axiom`, `native_decide`, `implemented_by`, `extern`, `unsafe`, `partial`, `opaque`, or `csimp`.
   - All `decide` proofs reduce inside the Lean kernel (`of_decide_eq_true rfl`), introducing no compiler-trust axioms.
   - The two local `DecidableRel` instances (`A7` in `MO381998.lean:300–301`, `C9bar.Adj` in `Check.lean:36–37`) use `inferInstanceAs` on definitionally equal propositions and are kernel-checked (a `Decidable` instance cannot forge truth without axioms).
   - The only `set_option` directives (`MO381998.lean:239–240`) are scoped with `in` to `G9_no_clique5` and only raise typeclass-synthesis limits (`synthInstance.maxSize`, `synthInstance.maxHeartbeats`).
   - `BUILD-LOG.txt` reports `[propext, Classical.choice, Quot.sound]` for all eight printed theorems (which transitively cover `isGreatest_hadwigerNumber`, `KModel.two_mul_le`, and the auxiliary `Check` lemmas).

3. **Paper Claims vs Code & Literature — NEEDS FIXES (1 BLOCKER, 2 SHOULD FIX).**
   - **Independent check of graph6 strings and complement descriptions:** Decoded by hand:
     - `HUzvvx}` has 9 non-edges forming $C_9$ (`01 12 23 34 45 56 67 78 08`), matching `examples.txt`.
     - `HQyu~x}` has 11 non-edges (`01 03 08 12 15 23 26 34 45 67 78`), which is indeed the 9-cycle `3-4-5-1-0-8-7-6-2-3` with chords `03` and `12`, triangle-free with 4-cycle `0-1-2-3-0` (girth 4).
     - `HUZurzm` has 12 non-edges (`01 04 07 12 23 26 34 38 45 56 67 78`); adding a 10th vertex adjacent to the three degree-2 vertices `{1, 5, 8}` gives the canonical Petersen graph (outer pentagon `0-1-2-3-4`, inner pentagram `7-6-5-9-8-7`).
     - `IUzvvx}~w` and `IUZurzm~w` are `HUzvvx}` and `HUZurzm` plus universal vertex 9 (`~w`). `IQyuz~{~w` has prefix `Qyuz~{` (non-edges `01 03 12 23 34 15 45 26 07 68 78`), which is `HQyu~x}` with vertices `7` and `8` swapped, plus universal vertex 9.
     - All numbers in `NOTE.md` §5 (`vc*.count`, `examples.txt`, `family-eta.txt`) and all `SAT` models checked (`HQyu~x}`, `HUZurzm`) are consistent.
   - **Ivančo 1997 (checked against attached OCR excerpt):** `NOTE.md` §7 accurately states Corollary 1 and Theorems 4–5 (noting that the OCR `[k/2]` in Theorem 4 is $\lceil k/2 \rceil$, verified directly on $T_3$ where $|V|=7, \alpha_0=3, \eta(\overline{T_3}) = 4 = 7 - \lceil 3/2 \rceil - 1$). The claim in §7 that $T_k$ ($k \ge 3$) and every member of $\mathcal{D}_k = \mathcal{A}_k \cup \mathcal{B}_k \cup \mathcal{C}_k \cup \{T_{k-1}\}$ ($k \ge 4$ even) has a vertex of degree $\ge 3$ is verified case-by-case: $T_{k-1}$ and $T_{1+k/2}$ have central degree $\ge 3$; $\mathcal{B}_k$ preserves $K_{t, k-t}$ vertex degrees ($\ge 3$); in $\mathcal{A}_k$, either some component of $T - w$ is $T_t$ ($t \ge 1$, giving its central vertex degree $t + 1 \ge 2$ — wait: for $t=1$, $T_1 = P_3$ has central degree 2, plus edge to $w$ gives degree 3) or all $k - 1 \ge 3$ components are $K_2$ (giving $\deg_T(w) \ge 3$). However, the top-level summaries omit the lower bounds $n \ge 7$ / $n \ge 6$ (see Finding 2).
   - **Major discrepancy:** The package claims the independent Python census already reproduced $n \le 10$ and points to `code/out/indep-n10-part*.txt`, whereas `out-summary.txt` states those runs are still in progress (see Finding 1).

4. **Census Code (`vc.c`, `hadw.c`, `eta.c`, `indep.py`, `family_g6.py`, `minorsat.py`, `run_all.sh`) — LOGICALLY SOUND (with minor nits).**
   - `vc.c`: Exact iterative backtracking chromatic number with lossless canonical-color symmetry breaking (`lim = min(maxc[i] + 1, k - 1)`), exact completeness check, lossless $\delta(G) \ge \chi(G) - 1$ filter, and exact check of $\chi(G - v) \le k - 1$ for every $v$.
   - `hadw.c`: Exact BFS induced-subgraph connectivity, exact canonical set-partition enumeration into `target` nonempty blocks, exact computation of $\eta(G)$ by upward scan, and exhaustive test of every unordered non-edge $\{a, b\}$ for a $K_{\eta+1}$-model.
   - Reductions (`geng -c -d2` and covering partitions): Both are mathematically lossless for connected, non-complete, vertex-critical graphs ($\chi \ge 3 \implies \delta \ge 2$; in any connected graph, any $K_t$-model with $t \ge 1$ extends greedily to a covering partition).
   - `indep.py`: Independent, mathematically sound implementation (no `-d2` filter, separate coloring and Stirling partition generator). However, calling `nx.subgraph` + `nx.is_connected` inside a Python partition loop for 5,529 10-vertex graphs (up to $S(10,5) = 42{,}525$ partitions per `hasK` call) makes the advertised "hours for n = 10" optimistic.
   - `sat/minorsat.py`: Verified both soundness and completeness of the parent-pointer + order-encoded level connectivity clauses, root-minimum and block-ordering symmetry breaking, disjointness, and inter-block adjacency clauses; additionally re-verifies every `SAT` model with NetworkX.

5. **Metadata — NEEDS FIXES (Findings 1, 2, 3, 4, 5, 8).**
   - `CITATION.cff` (CFF 1.2.0) and `.zenodo.json` are syntactically valid and consistent on title, version (`1.0.0`), release date (`2026-11-27`), author, and primary license (`Apache-2.0`), but inherit the premature `n = 10` Python claim and the unqualified $C_n$/$P_n$ formulas, and have minor consistency gaps with `README.md`/`NOTE.md`.

6. **What I Cannot Certify by Inspection Alone (no tool execution; partial packet):**
   - That `lake build` actually compiles `MO381998.lean` and `Check.lean` cleanly on Lean `v4.36.0` / Mathlib `fc4f59e577feb1a4956671bc04ac18aaaf8cd842`, or that `BUILD-LOG.txt` is genuine unmodified output from these exact files.
   - The contents of unattached repository files: `lean-toolchain`, `lake-manifest.json`, `LICENSE`, `reviews/*`, and the full `code/out/vc*.txt`, `h*.txt`, `indep-*.txt` files.
   - That `MO381998.answer` matches the external Left to Solve statement `OMA.S_mo_381998.main`, or that the separate Lean `v4.33.1` / Mathlib `0df444a` check passed.
   - The exact wording, theorem numbers, and expanded author given names of Fowler–Li–Pavelescu (2023) and Pedersen–Plummer–Toft (2016) (only Ivančo 1997 had an excerpt attached), the current status of the MathOverflow 381998 thread, and the unverified September 2026 OpenAI preprint mentioned in `NOTE.md` §7.

---

### Numbered Findings

1. **[BLOCKER] Incomplete independent Python census (`n = 3..9` rerun and `n = 10`) is claimed as completed and archived.**
   - **Where:** `NOTE.md` §5 ("It reproduces every count and every example for n ≤ 9 (`code/out/indep-n3-9.txt`) and for n = 10 (`code/out/indep-n10-part*.txt`, geng's output split into three parts)"); `REVIEW-RESPONSES.md` (item M3: "We also ran the independent Python program on n = 10 (all 11 716 571 connected graphs, no degree filter, in three parts), so both exhaustive implementations now cover n ≤ 10 (`code/out/`)"); `.zenodo.json` (`description`: "computed by C programs for n <= 10 and reproduced by an independent Python program"); `CITATION.cff` (`abstract`: "C programs for n <= 10 and an independent Python program"); contradicted by `out-summary.txt` ("indep (Python) outputs: n = 3..9 and n = 10 (three parts) are still running at review time").
   - **Problem:** Publishing or minting a Zenodo DOI with claims that `code/out/indep-n10-part*.txt` exist and confirm the `n = 10` C census before the runs have finished and been checked is a factual misrepresentation. Note also that `code/run_all.sh` only regenerates the total connected-graph counts in the `NOTE.md` §5 table (`21 .. 11 716 571`) when `--slow` finishes (`vc*.count` only counts `geng -c -d2` graphs).
   - **Fix:** Either wait for `indep-n3-9.txt` and `indep-n10-part{0,1,2}.txt` to complete, verify every count and example against `vc*.count` and `examples.txt`, and commit the outputs before release; or narrow the claim in `NOTE.md`, `REVIEW-RESPONSES.md`, `CITATION.cff`, `.zenodo.json`, and `code/run_all.sh` to independent Python verification for `n ≤ 9` (with `indep-n3-9.txt` completed and committed) and C-only for `n = 10`.

2. **[SHOULD FIX] Unqualified formulas $\eta(\overline{C_n}) = \lfloor 3n/4 \rfloor$ and $\eta(\overline{P_n}) = \lfloor (3n+1)/4 \rfloor$ in summaries omit their validity bounds ($n \ge 7$ and $n \ge 6$).**
   - **Where:** `README.md` §1 ("The Hadwiger numbers η(complement of C_n) = ⌊3n/4⌋ and η(complement of P_n) = ⌊(3n+1)/4⌋ follow from J. Ivančo…"), `NOTE.md` §0 (same sentence), `.zenodo.json` (`description`, same claim).
   - **Problem:** As stated without bounds on $n$, the path formula is false at $n = 4, 5$ ($\eta(\overline{P_5}) = 3 \ne 4$, as `NOTE.md` Remark 2 and `family-eta.txt` themselves show) and the cycle formula is false at $n = 3, 4$; furthermore, Ivančo's Theorems 4–5 only apply to $F \in \mathcal{G}_7$, so the derivation in `NOTE.md` §7 only yields $C_n$ for $n \ge 7$ and $P_n$ for $n \ge 6$.
   - **Fix:** State `n ≥ 7` (for $C_n$) and `n ≥ 6` (for $P_n$) in `README.md` §1, `NOTE.md` §0, and `.zenodo.json`.

3. **[SHOULD FIX] `NOTE.md` omits AI authoring/review disclosure and refers to automated LLM reviews simply as "referees".**
   - **Where:** `NOTE.md` title block, §1 ("fetched by one of our referees on 27 November 2026 (`reviews/math-fable-5.2.md`)"), and §4 Remark 4 ("Both earlier referees pointed out this terminology (`reviews/math-fable-5.2.md`, `reviews/math-gemini-4-neon-r0.md`)").
   - **Problem:** `README.md` §6, `CITATION.cff`, and `.zenodo.json` disclose Claude Code authoring and automated reviews, but `NOTE.md` — the primary mathematical exposition — contains no AI disclosure and calls the LLM reviewers "referees", which can mislead readers who read or archive `NOTE.md` standalone.
   - **Fix:** Add a brief authorship/AI-disclosure note in `NOTE.md` matching `README.md` §6, and label the reviews in §1 and §4 Remark 4 as automated LLM reviews.

4. **[SHOULD FIX] `README.md` promises pre-publication review records in `REVIEW-RESPONSES.md` / `reviews/` that are not yet present.**
   - **Where:** `README.md` §5 (`REVIEW-RESPONSES.md`, `reviews/`), `README.md` §6 ("and the package before publication (Astra 6.2 and Gemini 4 Neon, separately)"), `REVIEW-RESPONSES.md` (currently contains only `## Reviews of the mathematics`).
   - **Fix:** Before tagging `v1.0.0`, commit the pre-publication review transcripts under `reviews/` and add a pre-publication review section with dispositions to `REVIEW-RESPONSES.md`.

5. **[SHOULD FIX] Minor scope mismatch in `.zenodo.json` regarding unformalized parts.**
   - **Where:** `.zenodo.json` (`description`: "Not formalized: the family for k >= 3 and the census.") vs `README.md` §4 and `NOTE.md` §6 ("Not formalized: the family for k ≥ 3, the census, and the remarks [of NOTE.md §4].").
   - **Fix:** Update `.zenodo.json` to also list the remarks as not formalized.

6. **[NIT] `code/run_all.sh` uses `read` without `-r` and `echo "$g"` on graph6 strings.**
   - **Where:** `code/run_all.sh`, lines 25–26 (`while read g kind n; do` and `e=$(echo "$g" | bin/eta ...)`).
   - **Problem:** Backslash `\` (ASCII 92) is a valid graph6 character. None of the 20 strings generated by `family_g6.py 5 14` contains `\` (verified by bit layout), so current outputs are unaffected, but extending the range would silently corrupt any graph6 string containing `\`.
   - **Fix:** Use `while IFS= read -r g kind n; do` and `printf '%s\n' "$g" | bin/eta`.

7. **[NIT] Minor code-hygiene items in the census scripts.**
   - `code/vc.c:1`: Comment states it outputs graphs that are "connected, non-complete, vertex-critical", but `vc.c` does not test connectivity (it relies on `geng -c -d2`); also unused `int k=0;` (line 6) and unused global `int col[32];` (line 8).
   - `code/eta.c:18–20`: Dead comment `// print the model for eta` and redundant discarded call `hasK(eta);`. Also worth noting in a header comment that `eta.c` assumes connected input graphs (valid for $\overline{C_n}, \overline{P_n}$ with $n \ge 5$, but would undercount disconnected graphs such as $\overline{C_4} = 2K_2$).
   - `code/indep.py:6`: Unused import `from functools import lru_cache`.
   - `code/sat/minorsat.py:39`: Uses deprecated `tempfile.mktemp(suffix='.cnf')` and leaks the temporary `.cnf` file on disk when no third argument is passed.

8. **[NIT] Metadata and documentation polish.**
   - `NOTE.md` §5: The table leaves "connected graphs" blank for `n ≤ 4` and `code/run_all.sh` starts at `n = 3`; a parenthetical noting that every connected graph on $n \le 2$ vertices is complete would close the gap cleanly.
   - `CITATION.cff` and `.zenodo.json`: Declare `Apache-2.0` without mentioning the CC BY-SA 4.0 carve-out for Dominic van der Zypen's quoted question text (noted in `README.md` §6). Consider adding a one-sentence note in `.zenodo.json`'s `description`, checking `"license": "Apache-2.0"` against Zenodo's current validator (InvenioRDM sometimes normalizes lowercase `"apache-2.0"`), and optionally adding `nauty` (McKay & Piperno 2014) and `CaDiCaL` (Biere et al.) to `CITATION.cff` `references` to match `NOTE.md` §8.

---

PUBLISH AFTER FIXES

