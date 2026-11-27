# Referee report: claimed answer to MO 381998

**Verdict: CORRECT.** The theorem and its proof are complete and rigorous for every k ≥ 2. I found no gaps that affect validity, only minor presentational points listed at the end.

I fetched the original question from the Stack Exchange API, and it matches the statement as quoted (0 answers at the time of fetch). I also re-checked the main claims with my own short scripts, independent of `hadw/` and `sat/`.

## (i) Vertex-criticality and chromatic number: correct

- **Non-complete, connected.** Both are fine. The common G-neighbour 3 of 0 and 1 needs n ≥ 5, which holds.
- **χ(G) ≥ 2k+1.** Independent sets of G are cliques of C, and C is triangle-free, so they have size ≤ 2. This gives χ ≥ ⌈(4k+1)/2⌉ = 2k+1.
- **χ(G) ≤ 2k+1.** The classes {0,1}, …, {4k−2,4k−1}, {4k} partition Z_n into C-cliques.
- **Criticality.** C − v is the path v+1, …, v+4k on 4k vertices, and its 2k matching pairs give a proper 2k-colouring of G − v. So χ(G − v) ≤ 2k < 2k+1.

## (ii) Counting upper bound: correct

- **Lemma.** Two singleton blocks must be joined by an H-edge, so S is independent in F. Non-singleton blocks have ≥ 2 vertices and blocks are disjoint, so |S| + 2(t−|S|) ≤ |V|. The lemma needs no assumption on F, as stated.
- **G.** α(C_{4k+1}) = 2k gives t ≤ 3k + ½, so t ≤ 3k.
- **G + e.** α(P_{4k+1}) = 2k+1 gives t ≤ 3k+1.

## (iii) The explicit models: correct, including wrap-around

**Block structure.** The pairs {2i−1, 2i−1+2k} for i = 1..k partition the odd vertices 1, …, 4k−1 (the largest index is 4k−1). They are disjoint from the even singletons. That gives 2k + k = 3k blocks in G, and 2k+1 + k = 3k+1 blocks in G + e.

**K_{3k} in G.**
- **Pairs connected.** The difference is 2k, which is neither 1 nor 4k mod 4k+1, so the two vertices are G-adjacent.
- **Singletons pairwise adjacent.** Two evens in [0, 4k−2] differ by an even d with 2 ≤ d ≤ 4k−2. C-adjacency needs d ∈ {1, 4k}, so it never occurs. The wrap pair (4k−2, 0) is at C-distance 3, as stated.
- **Pair–pair.** Non-adjacency of disjoint pairs {a,b}, {c,d} forces the 4-cycle a–c–b–d in C. C_n with n ≥ 5 has none.
- **Singleton–pair.** Failure requires B = N_C(v) = {v−1, v+1}, which are at C-distance 2, while the pair blocks are at C-distance 2k ≥ 4.
  - The wrap case v = 0 has N_C(0) = {4k, 1}, and 4k lies in no pair.
  - This is exactly where k ≥ 2 is used: for k = 1 the pair {1,3} equals N_C(2).

**K_{3k+1} in G + e.**
- The evens 0, …, 4k are pairwise non-adjacent in P. The only C-adjacent even pair, {4k, 0}, is the deleted edge.
- The endpoints have N_P(0) = {1} and N_P(4k) = {4k−1}, which cannot contain a 2-vertex block.
- The other checks carry over because P ⊂ C.

**k = 2, n = 9 by hand.** The singletons are 0, 2, 4, 6 and the pairs are {1,5}, {3,7}; vertex 8 is unused.
- 1–5 and 3–7 are non-adjacent in C_9.
- The evens are pairwise non-adjacent, with 6–0 at distance 3.
- {1,5}–{3,7} is joined by 1–3.
- Each singleton reaches each pair:

  | singleton | N_C | edge to {1,5} | edge to {3,7} |
  |---|---|---|---|
  | 0 | {8,1} | 0–5 | 0–3 |
  | 2 | {1,3} | 2–5 | 2–7 |
  | 4 | {3,5} | 4–1 | 4–7 |
  | 6 | {5,7} | 6–1 | 6–3 |

- So K_6 is a minor, and the bound ⌊13/2⌋ = 6 gives η = 6.
- In G + {8,0}, add the singleton {8}. It is non-adjacent in P to 0, 2, 4, 6, and reaches the pairs via 8–1 and 8–3. So K_7 is a minor, and the bound (9+5)/2 = 7 gives η = 7.

**Machine check.** My script confirmed both models for all 2 ≤ k < 60, and confirmed that both fail at k = 1.

## (iv) Symmetry reduction: correct

Rotations of Z_n preserve C, hence G, and act transitively on E(C), which is the set of non-edges of G. An automorphism σ with σ(e) = f gives G + f ≅ G + e, so η(G + f) = η(G + e) = 3k+1 for every non-edge f.

## (v) Requirements of the question: all met

The graph is connected, non-complete and vertex-critical, and η rises strictly from 3k to 3k+1 for every non-adjacent pair. The question asks only for an example, so the infinite family more than suffices.

## Remarks and computational claims

- **Remark 1.** Correct: C_5 plus a chord is outerplanar, so η stays 3.
- **Remark 2.** The arithmetic is right. My brute force for 5 ≤ n ≤ 12 gives η(complement of C_n) = ⌊3n/4⌋ and η(complement of P_n) = ⌊(3n+1)/4⌋, differing only at n = 5 and 9. I did not check n = 13, 14.
- **Remark 3.** Correct. Criticality holds whether the apex or a vertex of H is deleted; η(K_1 + H) = η(H) + 1 by the delete-the-apex-block argument; non-edges lie in H. Connectivity and non-completeness are also preserved, which is worth saying explicitly.
- **Remark 4.**
  - For n ≤ 8, my independent search over all connected graphs reproduces the counts 1, 1, 9, 16 for n = 5–8 and finds 0 examples.
  - The three n = 9 graphs are examples, with the stated complement edge lists and χ = η = 5 for the two sporadic ones.
  - The three n = 10 graphs are examples.
  - I did not re-run the exhaustive n = 9, 10 searches, so "exactly three" on 9 and 10 vertices and the counts 369 and 5529 rest on the author's three computations.
  - The `-d2` filter is sound: a vertex-critical graph with χ ≥ 3 has δ ≥ χ − 1 ≥ 2, and χ ≤ 2 gives only K_1 and K_2.
- **Remark 5.** Correct: α(G) = ω(C_n) = 2, and the reference is Plummer–Stiebitz–Toft (2003).

## Literature

I do not know this result, or the formula η(complement of C_n) = ⌊3n/4⌋, as a stated theorem in the literature. I did not search, so I cannot rule out that it appears somewhere.

Two connections are worth citing:
- The property "every added edge raises η" says G is edge-maximal K_{η+1}-minor-free (minor-saturated).
- G lies in the α = 2 class of Plummer–Stiebitz–Toft, where Duchet–Meyniel gives η ≥ n/3 in general.

## Minor suggestions (none affect correctness)

1. In the singleton check, replace "consecutive ones differ by 2, and 4k−2 and 0 are at C-distance 3" with the one-line general argument: even difference d ∈ [2, 4k−2], adjacency needs d ∈ {1, 4k}.
2. In the singleton–pair check, mention the wrap case N_C(0) = {4k, 1} explicitly.
3. "Girth n ≥ 9" is more than needed; triangle-free suffices.
4. The motivation in the question is minimal counterexamples to Hadwiger's conjecture. It is worth stating up front that these examples satisfy χ = 2k+1 ≤ 3k = η, so they are not near-counterexamples.
5. Label "exactly three on 9 vertices" and "none on ≤ 8" as computer-verified; the theorem itself is fully proved by hand.
