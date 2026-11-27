# A vertex-critical graph in which every added edge raises the Hadwiger number: an answer to MathOverflow 381998

## 1. Credits first

The answer is assembled from known values, one observation, a computer census and a Lean check.

- **Known.** The Hadwiger numbers η(complement of C_n) = ⌊3n/4⌋ (n ≥ 7) and η(complement of P_n) = ⌊(3n+1)/4⌋
  (n ≥ 6) follow from
  J. Ivančo, Math. Slovaca 47 (1997) 393–403, Theorems 4–5 (he does not state them for cycles and paths; NOTE.md §7
  quotes his theorems and does the derivation). The cycle value is Corollary 6 of Fowler, Li and Pavelescu,
  Involve 16 (2023) 505–518, arXiv:2204.10134, stated for complements of wheels (it holds for n ≥ 5). Our upper-bound count is Ivančo's
  Corollary 1. Vertex-criticality of complements of odd cycles is a case of Pedersen, Plummer and Toft,
  J. Combin. 7 (2016), Theorem 2.6.
- **Not found in print, as far as we have searched:** the use of these values to answer the question (for n ≥ 7
  they differ exactly when n ≡ 1 (mod 4), which is immediate from the formulas); the census of all graphs on at most 10 vertices;
  the two sporadic 9-vertex examples; the Lean check.

## 2. The question and the answer

MathOverflow [381998](https://mathoverflow.net/questions/381998) (Dominic van der Zypen, 23 January 2021; no answers
as of 27 November 2026) asks for a connected, non-complete, vertex-critical graph G such that adding any
missing edge increases the Hadwiger number η (the largest t with a K_t minor). A counterexample to Hadwiger's
conjecture with the fewest vertices, and the most edges among those, would have these properties.

**Answer.** For every k ≥ 2, the complement G of the cycle C_{4k+1} works:

- G is connected, non-complete and vertex-critical, with χ(G) = 2k + 1;
- η(G) = 3k;
- adding any missing edge gives the complement of the path P_{4k+1}, whose Hadwiger number is 3k + 1.

The smallest case is the complement of C_9 (χ = 5, η = 6, and η = 7 after adding any missing edge). A computer census
shows that no graph on 8 or fewer vertices works, that exactly three graphs on 9 vertices work, and exactly three on
10 vertices (NOTE.md §5; two independent programs for n ≤ 9, the C programs alone for n = 10 in this version). These examples satisfy Hadwiger's conjecture (χ ≤ η); the question asks only for the
listed properties.

NOTE.md gives a short self-contained proof (§3), the remarks (§4), the census (§5) and the literature (§7).

## 3. How to check

**Lean.** Requirements: [elan](https://github.com/leanprover/elan). The toolchain (Lean v4.36.0) and Mathlib (commit
`fc4f59e577feb1a4956671bc04ac18aaaf8cd842`) are pinned by `lean-toolchain`, `lakefile.toml` and
`lake-manifest.json`.

```
lake exe cache get   # downloads the compiled Mathlib (several GB)
lake build           # builds MO381998.lean and Check.lean
```

The build prints `#print axioms` for the main theorems. Each must report only `[propext, Classical.choice, Quot.sound]`.
`BUILD-LOG.txt` records a from-scratch build of both modules. Neither file contains `sorry`, `admit`, `axiom` or
`native_decide`; the finite checks use the kernel's `decide`.

**Census.** Requirements: a C compiler, nauty's `geng`, Python 3 with networkx, and the CaDiCaL SAT solver.
`sh code/run_all.sh` rebuilds the C programs and regenerates the census for n ≤ 10, the table of η for the complements
of C_n and P_n (5 ≤ n ≤ 14) and the SAT checks, in a few minutes. `sh code/run_all.sh --slow` also reruns the
independent Python census (hours for n = 10). The outputs are in `code/out/`.

## 4. The Lean statements

- **`MO381998.lean`** (the proof). For `G9 = (cycleGraph 9)ᶜ`:
  ```lean
  def HasCompleteMinor (G : SimpleGraph V) (t : ℕ) : Prop :=
    ∃ B : Fin t → Set V, (∀ i, (G.induce (B i)).Connected) ∧
      (Pairwise fun i j => Disjoint (B i) (B j)) ∧
      ∀ i j, i ≠ j → ∃ x ∈ B i, ∃ y ∈ B j, G.Adj x y
  noncomputable def hadwigerNumber (G : SimpleGraph V) : ℕ := sSup {t | HasCompleteMinor G t}
  def VertexCritical (G : SimpleGraph V) : Prop :=
    ∀ v : V, (G.induce ({v}ᶜ : Set V)).chromaticNumber < G.chromaticNumber

  theorem mo381998 :
      G9.Connected ∧ G9 ≠ ⊤ ∧ VertexCritical G9 ∧
        ∀ a b : Fin 9, a ≠ b → ¬ G9.Adj a b → hadwigerNumber G9 < hadwigerNumber (G9 ⊔ edge a b)
  theorem chromatic_G9 : G9.chromaticNumber = 5
  theorem hadwiger_G9 : hadwigerNumber G9 = 6
  theorem hadwiger_sup_edge (a b : Fin 9) (hab : a ≠ b) (hn : ¬ G9.Adj a b) :
      hadwigerNumber (G9 ⊔ edge a b) = 7
  theorem isGreatest_hadwigerNumber [Fintype V] (G : SimpleGraph V) :
      IsGreatest {t | HasCompleteMinor G t} (hadwigerNumber G)
  theorem hadwigerNumber_sup_edge_le [Fintype V] (G : SimpleGraph V) (a b : V) :
      hadwigerNumber (G ⊔ edge a b) ≤ hadwigerNumber G + 1
  ```
  `answer` packages `mo381998` as `∃ n, ∃ G : SimpleGraph (Fin n), …`, the form of the Left to Solve statement for
  this question. The connected branch sets of `HasCompleteMinor` are nonempty, because Mathlib's `Connected` includes
  nonemptiness. The upper bound η(G9) ≤ 6 is the counting bound of NOTE.md §3, proved in general (`KModel.two_mul_le`).
- **`Check.lean`** restates the answer from the question text with its own definitions: the complement of C_9 written
  with arithmetic mod 9, K_t minors with explicitly nonempty branch sets, η as a greatest element (`IsGreatest`, so no
  `sSup` convention), and the added edge as `fromEdgeSet (E ∪ {s(v, w)})`. It proves `check_answer` and prints the
  axioms.

**Not formalized:** the family for k ≥ 3, the census, and the remarks of NOTE.md §4.

## 5. Contents

| File | What it is |
|---|---|
| `NOTE.md` | credits, the answer, the proof, the remarks, the census, the literature |
| `MO381998.lean` | the Lean proof |
| `Check.lean` | the restatement from the MathOverflow text, and the axiom report |
| `BUILD-LOG.txt` | a from-scratch build on the pinned toolchain |
| `code/` | the census programs (C, Python, SAT), `run_all.sh`, and their outputs in `code/out/` |
| `REVIEW-RESPONSES.md`, `reviews/` | the referee reviews (of the mathematics, and of this package before publication) and our responses |

## 6. Authorship, AI disclosure, license

- Ming-Chih Kao (Stanford University, GitHub @koolkao).
- The proofs, the Lean code, the programs and this text were written by Claude Code agents (Anthropic) directed by
  the owner. Independent automated reviews checked the mathematics (Fable 5.2, Astra 6.2, Gemini 4 Neon) and the
  package before publication (Astra 6.2 and Gemini 4 Neon, separately).
- The owner directed the work and is responsible for it.
- Code and text: Apache License 2.0 (`LICENSE`). The question quoted in `NOTE.md` and in the header of `Check.lean`
  is by Dominic van der Zypen on MathOverflow, licensed
  [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/).
