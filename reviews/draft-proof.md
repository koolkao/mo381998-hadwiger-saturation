# MathOverflow 381998: a vertex-critical graph in which every added edge raises the Hadwiger number

**Question** (Dominic van der Zypen, MO 381998, 23 Jan 2021, unanswered). Give a connected, non-complete,
vertex-critical graph G such that adding any non-edge increases the Hadwiger number η.
(Vertex-critical: χ(G − v) < χ(G) for every vertex v. η(G) is the largest t such that K_t is a minor of G.)

**Answer.** The complement of the cycle C_{4k+1}, for every k ≥ 2 (proved by hand below). These examples have
χ = 2k + 1 ≤ 3k = η, so they are not near-counterexamples to Hadwiger's conjecture; the question asks only for the
listed properties. The smallest one, the complement of C_9, has
9 vertices. Computer-verified (three independent programs): there are no examples on 8 or fewer vertices, and exactly three on
9 vertices.

## Notation

A *K_t-model* in a graph H is a family of t pairwise disjoint, nonempty vertex sets B_1, …, B_t such that each H[B_i]
is connected and, for i ≠ j, some edge of H joins B_i to B_j. H has a K_t minor exactly when it has a K_t-model.

Fix k ≥ 2 and n = 4k + 1. Put C = C_n on vertex set Z_n (i ~ i ± 1), G = complement of C, and for the edge
e = {4k, 0} of C let P = C − e, the path 0 − 1 − ⋯ − 4k. A non-edge of G is exactly an edge of C. The rotations of
Z_n are automorphisms of C, so they are automorphisms of G, and they act transitively on the edges of C. So it is
enough to treat the single non-edge e, and G + e is the complement of P.

## Theorem

For k ≥ 2 and n = 4k + 1:

1. G is connected, non-complete and vertex-critical, with χ(G) = 2k + 1.
2. η(G) = 3k.
3. For every non-edge f of G, η(G + f) = 3k + 1.

So G answers the question.

### Proof of 1

G is non-complete because C has edges. G is connected: two vertices adjacent in C (say 0 and 1) have the common
G-neighbour 3, since 3 is adjacent in C to neither 0 nor 1 when n ≥ 5. Vertices not adjacent in C are adjacent in G.

An independent set of G is a clique of C. C is triangle-free, so these cliques have at most 2 vertices. Hence
χ(G) ≥ ⌈n/2⌉ = 2k + 1. The 2k + 1 classes {0,1}, {2,3}, …, {4k−2, 4k−1}, {4k} are cliques of C, so they are
independent in G. Therefore χ(G) = 2k + 1.

Take any vertex v. G − v is the complement of the path v+1, v+2, …, v+4k on 4k vertices. The 2k
consecutive pairs {v+1, v+2}, {v+3, v+4}, …, {v+4k−1, v+4k} are edges of C, so they are independent in G. Hence
χ(G − v) ≤ 2k < χ(G), and G is vertex-critical.

### Counting lemma

Let H be the complement of a graph F, and let B_1, …, B_t be a K_t-model in H. (No assumption on F is needed here;
the absence of 4-cycles in C and P is used only in the lower-bound constructions.)
Let S be the set of vertices that form singleton blocks.

- Any two singleton blocks {u}, {w} must be adjacent in H, so S is independent in F.
- All other blocks have at least 2 vertices, so |S| + 2(t − |S|) ≤ |V|, that is, t ≤ (|V| + |S|)/2.

### Proof of 2

Upper bound. Apply the lemma with F = C. Then S is independent in C_{4k+1}, so |S| ≤ 2k, and
t ≤ (4k + 1 + 2k)/2 = 3k + 1/2. Hence t ≤ 3k.

Lower bound. A K_{3k}-model in G is given by:

- the 2k singletons {0}, {2}, …, {4k − 2};
- the k pairs {o_i, o_{i+k}} for 1 ≤ i ≤ k, where o_j = 2j − 1 (these are the odd vertices 1, 3, …, 4k − 1).

Vertex 4k is unused. We check the conditions:

- *Each pair is connected in G.* o_{i+k} − o_i = 2k, and the C-distance is min(2k, 2k + 1) = 2k ≥ 4. So the two
  vertices are not adjacent in C, and they are adjacent in G.
- *Any two singletons are adjacent in G.* Two of the even vertices 0, 2, …, 4k − 2 differ by an even d with
  2 ≤ d ≤ 4k − 2, while C-adjacency needs d ≡ ±1, i.e. d ∈ {1, 4k}. (E.g. 4k − 2 and 0 are at C-distance 3.)
- *Any two pairs are adjacent in G.* Two disjoint pairs are non-adjacent in G only if all four cross pairs are
  C-edges, which gives a 4-cycle in C. C has none.
- *Each singleton {v} is adjacent in G to each pair.* {v} is non-adjacent to a pair B only if B ⊆ N_C(v) = {v − 1, v + 1}.
  (For v = 0 this is {4k, 1}, and 4k lies in no block.) The two vertices of that set are at C-distance 2, while the two vertices of each of our pairs are at
  C-distance 2k ≥ 4.

Hence η(G) = 3k.

### Proof of 3

By symmetry, take f = e. Then G + e is the complement of the path P, and P has no 4-cycle.

Upper bound. By the lemma with F = P, S is independent in a path on 4k + 1 vertices, so |S| ≤ 2k + 1 and
t ≤ (6k + 2)/2 = 3k + 1.

Lower bound. A K_{3k+1}-model in G + e is given by:

- the 2k + 1 singletons {0}, {2}, …, {4k};
- the same k pairs {o_i, o_{i+k}}.

The checks are the same as in part 2, with the path P in place of C:

- *The singletons are pairwise adjacent in G + e.* The even vertices are pairwise non-adjacent in P; 0 and 4k are no
  longer adjacent because the edge e has been deleted from C.
- *Each pair is connected.* The two vertices of a pair differ by 2k ≥ 4, so they are not adjacent in P.
- *Any two pairs are adjacent.* P has no 4-cycle.
- *Each singleton is adjacent to each pair.* N_P(v) is a single vertex (v ∈ {0, 4k}) or the pair {v − 1, v + 1}
  at P-distance 2, whereas each pair block has P-distance 2k ≥ 4, so no pair block lies inside N_P(v).

Hence η(G + e) = 3k + 1 > 3k = η(G). ∎

## Remarks

1. **k = 1 fails.** The complement of C_5 is C_5. Adding a chord gives a graph with no K_4 minor.
2. **n ≡ 3 (mod 4) fails.** The same counting gives η(G + f) ≤ 3k + 2 for the complement of C_{4k+3}, and
   η = 3k + 2 already holds there (computed for n = 7, 11). Computed for 6 ≤ n ≤ 14: η(complement of C_n) = ⌊3n/4⌋ and
   η(complement of P_n) = ⌊(3n+1)/4⌋. These differ exactly when n ≡ 1 (mod 4).
3. **More examples from apexes.** If H is an example, so is K_1 + H (join with one vertex):
   - K_1 + H is vertex-critical, since χ(K_1 + H) = χ(H) + 1.
   - η(K_1 + H) = η(H) + 1: delete the block containing the apex from a model.
   - Every non-edge of K_1 + H lies inside H, and K_1 + H is connected and non-complete.

   So K_m + (complement of C_{4k+1}) works for all m ≥ 0 and k ≥ 2.
4. **Exhaustive search** (graph6, nauty geng, all connected graphs):

   | n | vertex-critical, non-complete | examples |
   |---|---|---|
   | ≤ 8 | 1, 1, 9, 16 (n = 5–8) | 0 |
   | 9 | 369 | 3 |
   | 10 | 5529 | 3 |

   The n = 9 examples are:
   - `HUzvvx}`, the complement of C_9;
   - `HQyu~x}` (complement edges 01 03 08 12 15 23 26 34 45 67 78; χ = η = 5);
   - `HUZurzm` (complement edges 01 04 07 12 23 26 34 38 45 56 67 78; χ = η = 5).

   The n = 10 examples are these three with a universal vertex added (`IQyuz~{~w`, `IUZurzm~w`, `IUzvvx}~w`).
5. Every example satisfies χ ≤ η, consistent with Hadwiger's conjecture (which is still open for α = 2). The question only asks for the listed
   properties. Our family has α = 2, the class studied by Plummer, Stiebitz and Toft.

## Verification

- **Way 1.** C programs in `hadw/` (`vc.c` and `hadw.c`). They compute the exact chromatic number by backtracking and
  the exact Hadwiger number by enumerating partitions into t connected, pairwise adjacent blocks. For a connected graph,
  any K_t-model extends to such a partition. The search covers all connected graphs with n ≤ 10 (geng -c -d2).
- **Way 2.** `indep.py`, an independent Python and networkx re-implementation with no degree filter. It reproduces the
  counts and examples for n ≤ 8 (0 examples). It also reproduces n = 9 (`indep9.log`: 261080 connected graphs, 369 vertex-critical non-complete, the same 3 examples).
- **Way 3.** `sat/minorsat.py`, a SAT encoding of "K_t-model exists" solved with CaDiCaL 3.1.0. Branch sets do not
  have to cover V; connectivity uses parent pointers with order-encoded levels; SAT models are re-checked with networkx.
  Results:

  | graph | K_t with t = η | K_{η+1} |
  |---|---|---|
  | complement of C_9 | K_6 SAT | K_7 UNSAT |
  | complement of P_9 | K_7 SAT | K_8 UNSAT |
  | complement of C_13 | K_9 SAT | K_10 UNSAT |
  | complement of P_13 | K_10 SAT | K_11 UNSAT |
  | complement of C_17 | K_12 SAT | K_13 UNSAT |
  | complement of P_17 | K_13 SAT | K_14 UNSAT |
  | `HQyu~x}` | K_5 SAT | K_6 UNSAT |
  | `HUZurzm` | K_5 SAT | K_6 UNSAT |

## Referees

- Gemini 4 Neon (`gem1/out.txt`): CORRECT (minor: unused hypothesis in the counting lemma — fixed).
- Fable 5.2 (`fable2/out.txt`): CORRECT; independently re-checked the models for 2 ≤ k < 60 and the n ≤ 8 search;
  minor presentational suggestions applied.

## Literature (prior work to cite)

- **J. Ivančo, "The Hadwiger number of complements of some graphs", Math. Slovaca 47 (1997), no. 4, 393–403**
  (dml.cz/handle/10338.dmlcz/133144). Theorems 4–5 give η of the complement of any graph of girth ≥ 7 via the
  vertex cover number; they imply η(complement of C_{4k+1}) = 3k and η(complement of P_{4k+1}) = 3k + 1, and Remark 2
  for all n ≥ 7. (Found by Fable, fable1/out.txt; to be read in full by the librarian.)
- Fowler, Li, Pavelescu, Involve 16 (2023) 505–518, arXiv:2204.10134, Cor. 6: η of wheel complements, equivalent to
  η(complement of C_m) = ⌊3m/4⌋.

So the two Hadwiger numbers are known. What is new here is the observation that they differ exactly when n ≡ 1
(mod 4), which answers MO 381998, together with minimality (no example on ≤ 8 vertices) and the full list on 9 and
10 vertices. The self-contained proof above is short and is kept; Ivančo should be cited for parts 2–3.
Fable (fable1) independently re-ran the exhaustive n ≤ 9 search and found the same counts and the same 3 examples.

## Lean

`hadw/MO381998.lean` (Lean v4.36 + Mathlib, compiles with axioms propext, Classical.choice, Quot.sound only; no sorry,
no native_decide) proves the k = 2 case: for `(cycleGraph 9)ᶜ`, it is connected, not ⊤, vertex-critical (χ = 5),
`hadwigerNumber = 6`, and `hadwigerNumber (G ⊔ edge a b) > 6` for every non-adjacent pair a ≠ b. KModel/hadwigerNumber
are defined in the file (Mathlib has no graph minors); the upper bound is the counting lemma proved in general.
