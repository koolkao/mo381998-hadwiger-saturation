# The complement of C_{4k+1}: an answer to MathOverflow 381998

Ming-Chih Kao (Stanford University), 27 November 2026. Lean 4 / Mathlib files: `MO381998.lean` (proof) and
`Check.lean` (restatement and axiom report). Section 6 lists exactly what is machine-checked.

*AI disclosure.* The proofs, the Lean code, the programs and this text were written by Claude Code agents (Anthropic)
directed by the author, who is responsible for the work. The reviews in `reviews/` are automated reviews by large
language models (Fable 5.2, Astra 6.2, Gemini 4 Neon), not human referee reports.

## 0. Credits and what is new

The answer is assembled from known values, one observation and a computation. The known parts are:

- **The Hadwiger numbers.** η(complement of C_n) = ⌊3n/4⌋ for n ≥ 7 and η(complement of P_n) = ⌊(3n+1)/4⌋ for
  n ≥ 6 follow from
  J. Ivančo, *The Hadwiger number of complements of some graphs*, Math. Slovaca 47 (1997) 393–403, Theorems 4 and 5
  (see §7 for the exact statements and the derivation). Ivančo does not state either value for cycles or paths.
  The cycle value is stated, in terms of complements of wheels, by L. Fowler, G. Li and A. Pavelescu, *Complete minors in
  complements of non-separating planar graphs*, Involve 16 (2023) 505–518 (arXiv:2204.10134), Theorems 3 and 5 and
  Corollary 6 (there for n ≥ 5). Their K_{3t}-model for the wheel on 4t + 2 vertices (rim C_{4t+1}) is, up to relabelling, the
  K_{3k}-model of G used in §3 below.
- **The upper-bound count** (Lemma 1 below) is the bound η(complement of F) ≤ |V(F)| − ⌈α₀(F)/2⌉ of Ivančo's
  Corollary 1, where α₀ is the vertex covering number. Ivančo derives it from Theorem 1 of his 1988 paper
  (Math. Slovaca 38 (1988) 221–226) and the Gallai identity.
- **Vertex-criticality** of the complement of an odd cycle C_{2p+1} (p ≥ 2) is a special case of A. S. Pedersen,
  M. D. Plummer and B. Toft, *Inflations of anti-cycles and Hadwiger's Conjecture*, J. Combin. 7 (2016) 413–421,
  Theorem 2.6. It is also elementary (§3).

Not found in print, as far as we have searched (§7):

- the use of these values to answer the question: for n ≥ 7 they differ exactly when n ≡ 1 (mod 4), so the complement of
  C_{4k+1} (k ≥ 2) is vertex-critical and adding any missing edge raises its Hadwiger number. The comparison itself is
  immediate from the known formulas; we claim no priority for it, only that we have not seen it stated or applied;
- the computer census: no example on 8 or fewer vertices, exactly three on 9 vertices and three on 10 (§5);
- the two 9-vertex examples other than the complement of C_9;
- the Lean check of the 9-vertex case (§6).

We give a short self-contained proof of everything (§3), so the answer does not depend on reading the cited papers.

## 1. The question

MathOverflow [381998](https://mathoverflow.net/questions/381998), "Increasing the Hadwiger number by making any pair of
non-adjacent points adjacent", was asked by Dominic van der Zypen on 23 January 2021 (CC BY-SA 4.0). Archived copies
from 2021, 2022 and 2024 show no answers or comments, and the StackExchange API record fetched during one of the
automated reviews on 27 November 2026 (`reviews/math-fable-5.2.md`) showed 0 answers. The quotation below is licensed
[CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). In the asker's words:

> Let G = (V, E) be a finite, simple, undirected graph. The Hadwiger number η(G) of G is defined to be the largest
> positive integer n ∈ ℕ such that the complete graph K_n is a minor of G. We say that a graph is vertex-critical if
> removing any vertex reduces the chromatic number.
>
> Question. What is an example of a connected, non-complete vertex-critical graph G = (V, E) with the following
> property? Adding any edge increases the Hadwiger number — or more formally: for v ≠ w ∈ V with {v, w} ∉ E we get
> η((V, E ∪ {{v, w}})) > η((V, E)).
>
> Motivation. Any minimal counterexample to Hadwiger's conjecture has the properties given in the question.

## 2. Answer

**Theorem.** Let k ≥ 2, n = 4k + 1, and let G be the complement of the cycle C_n. Then

1. G is connected, non-complete and vertex-critical, with χ(G) = 2k + 1;
2. η(G) = 3k;
3. η(G + f) = 3k + 1 for every non-edge f of G.

So G answers the question. The smallest case is the complement of C_9: χ = 5, η = 6, and adding any of its 9 missing
edges gives η = 7. By the census of §5, no smaller graph works.

These examples have χ = 2k + 1 ≤ 3k = η, so they satisfy Hadwiger's conjecture with room to spare. The question asks
only for the listed properties. A counterexample with the fewest vertices, and with the most edges among those, has
them: fewest vertices gives vertex-criticality, and if adding some missing edge did not raise η, the larger graph
would still be a counterexample (χ cannot drop), contradicting the choice. Our examples show that these properties
alone do not force a counterexample.

## 3. Proof

**Notation.** A *K_t-model* in a graph H is a family of t pairwise disjoint, nonempty vertex sets B_1, …, B_t such
that each H[B_i] is connected and, for i ≠ j, some edge of H joins B_i to B_j. H has a K_t minor exactly when it
has a K_t-model.

Fix k ≥ 2 and n = 4k + 1. Put C = C_n on vertex set ℤ_n (i ~ i ± 1) and G = complement of C. The non-edges of G
are exactly the edges of C. The rotations of ℤ_n are automorphisms of C, hence of G, and they act transitively on
the edges of C. So it is enough to treat the non-edge e = {4k, 0}. Then G + e is the complement of the path
P = C − e = 0 − 1 − ⋯ − 4k.

### Part 1: connectivity, non-completeness, chromatic number, vertex-criticality

- G is non-complete because C has edges.
- G is connected. Vertices not adjacent in C are adjacent in G. Two vertices adjacent in C can be rotated to 0 and
  1, and vertex 3 is adjacent in C to neither of them (n ≥ 5), so it is a common G-neighbour.
- χ(G) = 2k + 1. An independent set of G is a clique of C, and C is triangle-free, so it has at most 2 vertices.
  Hence χ(G) ≥ ⌈n/2⌉ = 2k + 1. The classes {0,1}, {2,3}, …, {4k−2, 4k−1}, {4k} are cliques of C, hence independent
  in G, so χ(G) = 2k + 1.
- G is vertex-critical. For any vertex v, the 4k remaining vertices split into the 2k consecutive pairs
  {v+1, v+2}, …, {v+4k−1, v+4k}. These are edges of C, so they are independent in G − v, and χ(G − v) ≤ 2k < χ(G).

### Lemma 1 (counting bound; Ivančo 1997, Corollary 1)

Let H be the complement of a graph F on vertex set V, and let B_1, …, B_t be a K_t-model in H. Then
2t ≤ |V| + α(F), where α is the independence number. Equivalently t ≤ |V| − ⌈α₀(F)/2⌉, since α + α₀ = |V|.

*Proof.* Let S be the set of vertices that form singleton blocks. Two singleton blocks {u}, {w} must be joined by an
edge of H, so S is independent in F and |S| ≤ α(F). The other t − |S| blocks have at least 2 vertices each, and the
blocks are disjoint, so |S| + 2(t − |S|) ≤ |V|. ∎

Connectivity of the blocks is not used here.

### Part 2: η(G) = 3k

*Upper bound.* α(C_{4k+1}) = 2k, so Lemma 1 gives 2t ≤ 6k + 1, that is t ≤ 3k.

*Lower bound.* Put o_j = 2j − 1. A K_{3k}-model in G is given by

- the 2k singletons {0}, {2}, …, {4k − 2};
- the k pairs {o_i, o_{i+k}} for 1 ≤ i ≤ k (the odd vertices 1, 3, …, 4k − 1, matched at distance 2k).

Vertex 4k is unused. The checks:

- *Each pair is connected in G.* Its two vertices differ by 2k, so their C-distance is 2k ≥ 4 and they are adjacent
  in G.
- *The singletons are pairwise adjacent in G.* Two of the even vertices 0, 2, …, 4k − 2 differ by an even d with
  2 ≤ d ≤ 4k − 2, while C-adjacency needs d ∈ {1, 4k}.
- *The pairs are pairwise adjacent.* Two disjoint pairs are non-adjacent in G only if all four cross pairs are edges
  of C. That would be a 4-cycle in C, and C has none.
- *Each singleton {v} is adjacent to each pair.* {v} is non-adjacent to a pair B only if B ⊆ N_C(v) = {v − 1, v + 1}.
  These two vertices are at C-distance 2, while each pair is at C-distance 2k ≥ 4. (For v = 0, N_C(0) = {4k, 1}, and
  4k is in no block.)

### Part 3: η(G + f) = 3k + 1 for every non-edge f

By symmetry take f = e, so G + e is the complement of the path P.

*Upper bound.* α(P_{4k+1}) = 2k + 1, so Lemma 1 gives 2t ≤ 6k + 2, that is t ≤ 3k + 1. (Alternatively: adding one
edge raises η by at most one, because deleting the block that contains one endpoint of the new edge leaves a model of
the old graph.)

*Lower bound.* A K_{3k+1}-model in G + e is given by the 2k + 1 singletons {0}, {2}, …, {4k} and the same k pairs.
The checks are those of Part 2 with P in place of C:

- the even vertices are pairwise non-adjacent in P (0 and 4k are no longer adjacent, since e was deleted from C);
- each pair is at P-distance 2k ≥ 4, so it is an edge of G + e;
- P has no 4-cycle, so the pairs are pairwise adjacent;
- N_P(v) is a single vertex (v ∈ {0, 4k}) or the pair {v − 1, v + 1} at P-distance 2, so it contains no pair block.

Hence η(G + f) = 3k + 1 > 3k = η(G). ∎

## 4. Remarks

1. **k = 1 fails.** The complement of C_5 is C_5, with η = 3. Adding a chord gives a 5-vertex outerplanar graph,
   which has no K_4 minor.
2. **Exactly n ≡ 1 (mod 4) works among complements of cycles.** For n ≥ 7, ⌊3n/4⌋ < ⌊(3n+1)/4⌋ exactly when 4
   divides 3n + 1, that is n ≡ 1 (mod 4). For n ≡ 0, 2, 3 (mod 4) adding an edge leaves η unchanged. Our computation
   confirms both formulas for 6 ≤ n ≤ 14 (`code/out/family-eta.txt`). For n = 5 the path formula fails:
   η(complement of P_5) = 3, an exception covered by Ivančo's Theorem 5 (vertex cover number 2 and a P_4).
3. **More examples from apexes.** If H is an example, so is the join K_1 + H. Indeed χ(K_1 + H) = χ(H) + 1, deleting
   the apex leaves H and deleting v ∈ V(H) leaves K_1 + (H − v), so K_1 + H is vertex-critical; η(K_1 + H) = η(H) + 1
   (delete the block containing the apex from a model); and every non-edge of K_1 + H lies inside H. So
   K_m + (complement of C_{4k+1}) works for all m ≥ 0 and k ≥ 2.
4. **Minor-saturation.** In the language of graph minors, the theorem says that the complement of C_{4k+1} is
   edge-maximal without a K_{3k+1} minor (K_{3k+1}-minor-saturated). Both earlier automated reviews pointed out this
   terminology (`reviews/math-fable-5.2.md`, `reviews/math-gemini-4-neon-r0.md`).
5. **The family has α = 2.** This is the class of graphs studied by Plummer, Stiebitz and Toft (Discuss. Math. Graph
   Theory 23 (2003) 333–363, as cited in [5]) and by Pedersen, Plummer and Toft [5], who treat it as an open case of
   Hadwiger's conjecture (but see the unverified claim in §7).

## 5. Computation: the census on at most 10 vertices

We searched all connected graphs on n ≤ 10 vertices, one per isomorphism class, for examples: connected,
non-complete, vertex-critical, and every added edge raises η. The counts below are of isomorphism classes.

| n | connected graphs | of minimum degree ≥ 2 | non-complete vertex-critical | examples |
|---|---|---|---|---|
| 1, 2 | 1, 1 | – | 0 | 0 |
| 3 | 2 | 1 | 0 | 0 |
| 4 | 6 | 3 | 0 | 0 |
| 5 | 21 | 11 | 1 | 0 |
| 6 | 112 | 61 | 1 | 0 |
| 7 | 853 | 507 | 9 | 0 |
| 8 | 11 117 | 7 442 | 16 | 0 |
| 9 | 261 080 | 197 772 | 369 | 3 |
| 10 | 11 716 571 | 9 808 209 | 5 529 | 3 |

Every connected graph on at most 2 vertices is complete. The column "of minimum degree ≥ 2" is the input of the C
programs (`code/out/vc<n>.count`); the column "connected graphs" is the input of the Python program
(`code/out/indep-n3-9.txt` and, for n = 10, `code/out/indep-n10-part*.txt`) and agrees with the known numbers of connected graphs.

The three examples on 9 vertices (graph6):

- `HUzvvx}`, the complement of C_9 (χ = 5, η = 6);
- `HQyu~x}`, whose complement has the edges 01 03 08 12 15 23 26 34 45 67 78: a 9-cycle with two chords,
  triangle-free with girth 4 (χ = η = 5);
- `HUZurzm`, whose complement is the Petersen graph minus a vertex (complement edges 01 04 07 12 23 26 34 38 45 56
  67 78; χ = η = 5).

The three examples on 10 vertices are these three with a universal vertex added (Remark 3): `IQyuz~{~w`,
`IUZurzm~w` and `IUzvvx}~w`.

**How the search works, and what each program covers.**

- **C programs (n ≤ 10).** `code/vc.c` reads nauty's `geng -c -d2` output (connected graphs of minimum degree at
  least 2), computes the exact chromatic number by backtracking and keeps the non-complete vertex-critical graphs.
  `code/hadw.c` computes η exactly and tests the non-edges one by one, stopping at the first that does not raise η
  (so every non-edge of every reported example is tested). Two reductions are used, both lossless:
  - *Minimum degree.* A connected, non-complete, vertex-critical graph has χ ≥ 3 (χ = 1 gives K_1, and a connected
    vertex-critical graph with χ = 2 is K_2), and a vertex-critical graph has minimum degree at least χ − 1 (if
    deg v < χ − 1, a (χ − 1)-colouring of G − v extends to v). So the filter `-d2` loses nothing.
  - *Covering partitions.* In a connected graph every K_t-model with t ≥ 1 extends to a partition of V into t connected,
    pairwise adjacent blocks: add an unused vertex adjacent to a block to that block, and repeat. So `hadw.c`
    enumerates only set partitions of V into t blocks.
- **Python program (independent).** `code/indep.py` is a separate implementation with networkx: no degree filter,
  its own backtracking colouring and its own set-partition generator. It reproduces every count and every example
  for n ≤ 10: `code/out/indep-n3-9.txt` for n ≤ 9, and for n = 10 three parts (`code/out/indep-n10-part*.txt`:
  4 630 799 + 3 909 874 + 3 175 898 = 11 716 571 connected graphs, 1 499 + 2 003 + 2 027 = 5 529 non-complete
  vertex-critical graphs, and the same three examples).
  Both programs take one graph per isomorphism class from nauty's `geng`.
- **SAT (selected graphs).** `code/sat/minorsat.py` encodes "G has a K_t-model" (blocks need not cover V) for the
  CaDiCaL SAT solver and re-checks every satisfying model with networkx. It confirms η for the complements of C_n and
  P_n with n = 9, 13, 17 and for the two sporadic examples (`code/out/sat.txt`). It checks these values only; it does
  not certify the census. The UNSAT answers are solver results, without a checked proof certificate.

All outputs are in `code/out/`; `code/run_all.sh` regenerates them and stops with an error if any step fails or
gives an unexpected result.

## 6. What is machine-checked

`MO381998.lean` (Lean v4.36.0, Mathlib `fc4f59e577`) proves, for G9 = (cycleGraph 9)ᶜ:

- `mo381998`: G9 is connected, G9 ≠ ⊤, G9 is vertex-critical, and for all a ≠ b not adjacent in G9,
  `hadwigerNumber G9 < hadwigerNumber (G9 ⊔ edge a b)`;
- `chromatic_G9`: χ(G9) = 5; `hadwiger_G9`: η(G9) = 6; `hadwiger_sup_edge`: η(G9 ⊔ edge a b) = 7 for every non-edge;
- `answer`: the existential statement ∃ n, ∃ G on `Fin n`, with these four properties;
- in general: Lemma 1 (`KModel.two_mul_le`), and `hadwigerNumber_sup_edge_le`: η(G ⊔ edge a b) ≤ η(G) + 1 for
  every finite graph.

Here `HasCompleteMinor G t` asks for t pairwise disjoint vertex sets, each inducing a connected subgraph, pairwise
joined by an edge, and `hadwigerNumber G` is the supremum of such t; `isGreatest_hadwigerNumber` proves that for a
finite graph this is a maximum. `Check.lean` restates the answer from the question text with its own definitions: the
complement of C_9 written with arithmetic mod 9, minors with explicitly nonempty branch sets, η as a greatest element
(no `sSup`), and the added edge as `fromEdgeSet (E ∪ {s(v, w)})`. It proves `check_answer` from the main file and
prints the axioms. All theorems use only `propext`, `Classical.choice` and `Quot.sound`; there is no `sorry` and no
`native_decide` (`BUILD-LOG.txt`).

**Not formalized:** the family for k ≥ 3, the census, and the remarks. The same 9-vertex proof also closes the
Left to Solve statement for this question (prepared separately, against Lean v4.33.1 / Mathlib `0df444a`).

## 7. Literature

**Ivančo 1997, exact statements.** For a graph F, α₀(F) is its vertex covering number and 𝒢₇ is the family of graphs
with no cycle of length less than 7.

- *Corollary 1.* |V(F)| − α₀(F) ≤ η(complement of F) ≤ min{1 + |V(F)| − ω(F), |V(F)| − ⌈α₀(F)/2⌉}.
- *Theorem 4.* If F ∈ 𝒢₇ and k = α₀(F) is odd, then η(complement of F) = |V(F)| − ⌈k/2⌉ − 1 if k ≥ 3 and F contains
  the spider T_k (a centre joined to k paths of length 2), and |V(F)| − ⌈k/2⌉ otherwise.
- *Theorem 5.* If F ∈ 𝒢₇ and k = α₀(F) is even, then η(complement of F) = |V(F)| − k/2 − 1 if k = 2 and F contains
  P_4, or k ≥ 4 and F contains a subgraph from an explicit family 𝒟_k (defined before the theorem); and
  |V(F)| − k/2 otherwise.

So the formula |V| − ⌈α₀/2⌉ does not hold for every graph of girth at least 7; the exceptions matter (for example the
path P_5, or a double star). For cycles and paths they do not arise: C_n (n ≥ 7) and P_n are in 𝒢₇ and have maximum
degree 2, while T_k (k ≥ 3) and every member of 𝒟_k (k ≥ 4) have a vertex of degree at least 3. With
α₀(C_n) = ⌈n/2⌉ ≥ 4 for n ≥ 7 and α₀(P_n) = ⌊n/2⌋ ≥ 3 for n ≥ 6, this gives
η(complement of C_n) = n − ⌈⌈n/2⌉/2⌉ = ⌊3n/4⌋ (n ≥ 7) and η(complement of P_n) = n − ⌈⌊n/2⌋/2⌉ = ⌊(3n+1)/4⌋ (n ≥ 6).
For n = 4k + 1 these are 3k and 3k + 1. Ivančo defines η through partitions into connected, pairwise adjacent
classes of a connected graph, which agrees with the minor definition (§5).

**Fowler, Li and Pavelescu 2023.** Corollary 6: η(complement of W_n) = ⌊3(n − 1)/4⌋ for the wheel W_n on n ≥ 6
vertices. The complement of W_n is the complement of its rim C_{n−1} plus an isolated vertex, so this is
η(complement of C_m) = ⌊3m/4⌋ for m ≥ 5. They do not treat paths, criticality or the effect of adding an edge.

**Pedersen, Plummer and Toft 2016.** Theorem 2.6: an inflation G of the complement of C_{2p+1} (p ≥ 2) is
k-vertex-critical and different from K_k if and only if k > ω(G) and |V(G)| = 2k − 1. The complement of C_{2p+1}
itself has ω = p and 2p + 1 vertices, so it is (p + 1)-vertex-critical. Their Remark 2.5 notes that η can exceed χ
for these inflations. They do not compute η.

**An unverified recent claim.** An OpenAI preprint dated 23 September 2026 (github.com/openai/math, item 157,
"A counterexample to Hadwiger's conjecture") claims arbitrarily large graphs with independence number at most 2 and
fractional chromatic number above the Hadwiger number; we have not checked it, it gives no small explicit example,
and it does not mention this question.

**Searches.** OpenAlex (works citing Ivančo 1997: none), arXiv full text, Zenodo, GitHub code and repository search,
proofatlas.ai and web search found no answer to this question and no statement that the two Hadwiger numbers differ
exactly when n ≡ 1 (mod 4). We have not read Stiebitz, *On Hadwiger's number — a problem of the Nordhaus–Gaddum type*
(Discrete Math. 101 (1992) 307–317) or Li and Liu, *Hadwiger's conjecture for powers of cycles and their complements*
(European J. Combin. 28 (2007)); either may contain the values above. The MathOverflow thread had no answers in the
archived copies (latest 19 May 2024) or in the StackExchange API record of 27 November 2026 (§1).

## 8. References

1. D. van der Zypen, *Increasing the Hadwiger number by making any pair of non-adjacent points adjacent*,
   MathOverflow question 381998 (2021), https://mathoverflow.net/questions/381998.
2. J. Ivančo, *The Hadwiger number of complements of some graphs*, Math. Slovaca 47 (1997), no. 4, 393–403,
   http://dml.cz/dmlcz/133144.
3. J. Ivančo, *Some results on the Hadwiger numbers of graphs*, Math. Slovaca 38 (1988), 221–226 (cited through [2]).
4. L. Fowler, G. Li, A. Pavelescu, *Complete minors in complements of non-separating planar graphs*, Involve 16 (2023)
   505–518, doi:10.2140/involve.2023.16.505, arXiv:2204.10134.
5. A. S. Pedersen, M. D. Plummer, B. Toft, *Inflations of anti-cycles and Hadwiger's Conjecture*, J. Combin. 7 (2016)
   413–421, doi:10.4310/joc.2016.v7.n2.a10.
6. B. D. McKay, A. Piperno, *Practical graph isomorphism, II*, J. Symbolic Comput. 60 (2014) 94–112 (nauty, `geng`).
7. A. Biere et al., CaDiCaL SAT solver, version 3.1.0.
