# gemini (305 s)

### Summary of Verdicts

| Part | Verdict | Key takeaway |
|---|---|---|
| **(1) Connectivity, non-completeness, $\chi$, vertex-criticality of $\overline{C_{4k+1}}$** | **CORRECT** | Every step is valid for all $k \ge 2$ (in fact $k \ge 1$). |
| **(2) Upper bound $\eta \le \lfloor (n + 2k)/2 \rfloor$ via Counting Lemma** | **CORRECT** | Disjointness, nonemptiness, and pairwise adjacency of singletons suffice; connectedness is not needed for an upper bound. |
| **(3) Explicit $K_{3k}$ and $K_{3k+1}$ models** | **CORRECT** | All disjointness, connectedness, and cross-adjacency checks hold for all $k \ge 2$; $k \ge 2$ is used at the exact right step ($2k \ge 4 > 2$). |
| **(4) Every missing edge gives $\overline{P_{4k+1}}$** | **CORRECT** | Non-edges of $\overline{C_n}$ are exactly edges of $C_n$; rotations act transitively on $E(C_n)$. |
| **(5) Faithfulness of `MO381998.lean` ($n = 9$)** | **CORRECT** *(with minor CI/scope notes)* | Faithfully states and proves MO 381998 for $G_9 = \overline{C_9}$; omits only the upper bound $\eta(G_9 + f) \le 7$ (not required by MO 381998) and needs a CI check against Mathlib `0df444a` (v4.33.1). |
| **Literature summary (`proof.md`, *Literature*)** | **FIXABLE GAP** | The unverified paraphrase of Ivančo (1997) Theorems 4–5 ("girth $\ge 7$ via vertex cover number") is false without additional hypotheses/correction terms (counterexamples below). |

---

### Part-by-Part Referee Audit

#### (1) Vertex-criticality, connectivity, and non-completeness of $\overline{C_{4k+1}}$ — **CORRECT**
Checked against `proof.md` (*Proof of 1*):
- **Non-complete:** $C_{4k+1}$ has $4k+1 \ge 9$ edges, so $G = \overline{C_{4k+1}}$ has non-edges.
- **Connected:** Distinct $u, v$ non-adjacent in $C$ are adjacent in $G$. If $u, v$ are adjacent in $C$ (WLOG $0, 1$), then $3 \not\equiv 0, 1, -1 \pmod n$ and $3 - 1 = 2 \not\equiv 0, 1, -1 \pmod n$ for all $n \ge 5$, so $3$ is a common $G$-neighbour. Hence $\operatorname{diam}(G) = 2$ and $G$ is connected.
- **$\chi(G) = 2k + 1$:** Since $n = 4k + 1 \ge 9 > 3$, $C_n$ is triangle-free, so $\alpha(G) = \omega(C_n) = 2$, giving $\chi(G) \ge \lceil (4k+1)/2 \rceil = 2k + 1$. The partition $\{0,1\}, \{2,3\}, \dots, \{4k-2, 4k-1\}, \{4k\}$ consists of $2k$ edges of $C$ and one singleton, hence $2k + 1$ independent sets of $G$.
- **Vertex-critical:** For any $v \in \mathbb{Z}_{4k+1}$, the residues $v+1, \dots, v+4k \pmod{4k+1}$ are precisely $V \setminus \{v\}$. Grouping into the $2k$ consecutive pairs $\{v+2j-1, v+2j\}$ ($1 \le j \le 2k$) partitions $V \setminus \{v\}$ into $2k$ edges of $C$, i.e. independent sets of $G - v$. Thus $\chi(G - v) \le 2k < 2k + 1 = \chi(G)$.
- *(Note: $G$ is vertex-critical, not edge-critical for $k \ge 2$, since deleting a long chord $\{0, 4\}$ from $G$ preserves $\alpha = 2$ and $\chi = 2k+1$; this is fine because MO 381998 asks specifically for vertex-criticality.)*

---

#### (2) Upper bound $\eta(G) \le \lfloor (n + 2k)/2 \rfloor$ via Counting Lemma — **CORRECT**
Checked against `proof.md` (*Notation*, *Counting lemma*, *Proof of 2*, *Proof of 3*):
- Every $K_t$-model $(B_1, \dots, B_t)$ in $H = \overline{F}$ has pairwise disjoint, nonempty blocks with an $H$-edge between every $B_i, B_j$ ($i \ne j$).
- Let $S = \{u \in V : \exists i,\, B_i = \{u\}\}$. By disjointness, $|S|$ equals the number of singleton blocks.
- For distinct $u, w \in S$ with $B_i = \{u\}$, $B_j = \{w\}$, we have $i \ne j$, so pairwise adjacency forces $u \sim_H w$, i.e. $u \not\sim_F w$. Hence $S$ is independent in $F$.
- Every non-singleton block is nonempty and therefore has size $\ge 2$. Disjointness yields
  $$|V| \ge \sum_{i=1}^t |B_i| \ge |S| + 2(t - |S|) = 2t - |S| \implies t \le \frac{|V| + |S|}{2}.$$
- Connectedness of $H[B_i]$ is not used in this direction, which is completely valid for an upper bound (it only makes the upper bound stronger: it holds even for disconnected branch sets).
- Applying this to $F = C_{4k+1}$ ($\alpha(C_{4k+1}) = 2k$) gives $t \le \lfloor (6k+1)/2 \rfloor = 3k$; applying it to $F = P_{4k+1}$ ($\alpha(P_{4k+1}) = 2k+1$) gives $t \le (6k+2)/2 = 3k+1$. (The bounds $|S| \le 2k$ and $|S| \le 2k+1$ are stated without proof, which is completely standard; the edge-cover argument is already implicit in *Proof of 1*.)

---

#### (3) Explicit $K_{3k}$ and $K_{3k+1}$ minors — **CORRECT**
Checked against `proof.md` (*Proof of 2* and *Proof of 3*):
- **$K_{3k}$-model in $G = \overline{C_{4k+1}}$ ($k \ge 2$):**
  - Blocks: $2k$ even singletons $\{0\}, \{2\}, \dots, \{4k-2\}$ and $k$ odd pairs $P_i = \{2i-1, 2i+2k-1\}$ for $1 \le i \le k$; vertex $4k$ is unused.
  - *Disjointness & nonemptiness:* Singletons cover the $2k$ even integers in $\{0, \dots, 4k-2\}$; $\{o_i : 1 \le i \le k\} = \{1, 3, \dots, 2k-1\}$ and $\{o_{i+k} : 1 \le i \le k\} = \{2k+1, \dots, 4k-1\}$ are disjoint sets of odd integers in $\{1, \dots, 4k-1\}$. All $3k$ blocks are nonempty and pairwise disjoint.
  - *Connectedness of blocks in $G$:* Singletons are trivially connected. Each pair has difference $2k$, so $C$-distance $\min(2k, 2k+1) = 2k \ge 4 > 1$, hence $o_i \sim_G o_{i+k}$.
  - *Singleton–singleton adjacency:* Distinct even $u < w \le 4k-2$ satisfy $2 \le w - u \le 4k-2$, avoiding $\{1, 4k\}$, so $u \not\sim_C w$ and $u \sim_G w$. (Excluding $4k$ is essential because $\{4k, 0\} \in E(C)$.)
  - *Pair–pair adjacency:* Disjoint pairs with no $G$-edge between them would have all four cross-edges in $C$, forming a $C_4$ in $C_{4k+1}$ — impossible since $4k+1 \ge 9$.
  - *Singleton–pair adjacency:* A singleton $\{v\}$ is non-adjacent in $G$ to a disjoint pair $P_i$ iff $P_i \subseteq N_C(v) = \{v-1, v+1\}$. The two vertices of $N_C(v)$ have $C$-distance $2$, whereas $P_i$ has $C$-distance $2k \ge 4$ (this is precisely where $k \ge 2$ is needed; at $k = 1$, $P_1 = \{1, 3\} = N_{C_5}(2)$).
- **$K_{3k+1}$-model in $G + e = \overline{P_{4k+1}}$ ($e = \{4k, 0\}$, $k \ge 2$):**
  - Adding $\{4k\}$ to the singletons gives $2k+1$ singletons and $k$ pairs partitioning $\{0, \dots, 4k\}$.
  - All checks carry over: distinct even vertices in $\{0, \dots, 4k\}$ satisfy $|u - w| \ge 2 > 1$, so they are non-adjacent in $P$; $P$ has no $C_4$; pairs have $P$-distance $2k \ge 4 > 1$; and for every $v$, $|N_P(v)| = 1$ (if $v \in \{0, 4k\}$) or $N_P(v) = \{v-1, v+1\}$ has $P$-distance $2 < 4 \le 2k$, so $P_i \not\subseteq N_P(v)$.

---

#### (4) Adding any missing edge yields $\overline{P_{4k+1}}$ — **CORRECT**
Checked against `proof.md` (*Notation* and *Proof of 3*):
- By definition of graph complement, the missing edges (non-edges) of $G = \overline{C_n}$ are precisely the edges of $C_n$.
- For any $f \in E(C_n)$, $E(G + f) = \binom{V}{2} \setminus (E(C_n) \setminus \{f\})$, so $G + f = \overline{C_n - f}$.
- Deleting any edge from $C_n$ gives a path $P_n$, and rotations $x \mapsto x + r \pmod n$ are automorphisms of $C_n$ (and hence of $G$) acting transitively on $E(C_n)$, sending $e = \{4k, 0\}$ to $\{r-1, r\}$. Thus $G + f \cong G + e = \overline{P_{4k+1}}$ for every missing edge $f$ of $G$.

---

#### (5) Faithfulness of `MO381998.lean` for the $n = 9$ case — **CORRECT** *(minor scope & CI notes)*
Checked against `MO381998.lean`:
- **Graph definition:** `G9 := (cycleGraph 9)ᶜ` on `Fin 9` is faithfully $\overline{C_9}$.
- **Minor / Hadwiger definitions (`KModel`, `HasCliqueMinor`, `hadwigerNumber`, lines 18–29):**
  - `KModel G t` requires `B : Fin t → Finset V`, `nonempty`, pairwise `disjoint`, `(G.induce (B i : Set V)).Connected`, and `adjacent` between every $i \ne j$. No degeneracy or loophole.
  - `hadwigerNumber G := sSup {t | HasCliqueMinor G t}` in `ℕ`. On finite `V` (`Fin 9`), the set is nonempty (contains `0`) and bounded above by `Fintype.card V` (proved in `KModel.le_card`), so `sSup` is the exact maximum. *(Side note: on infinite graphs with unbounded clique minors, `ℕ`-valued `sSup` returns `0`; harmless here since `mo381998` is specialized to `Fin 9`.)*
- **Vertex-criticality (`VertexCritical`, lines 32–33):**
  - `∀ v : V, (G.induce ({v}ᶜ : Set V)).chromaticNumber < G.chromaticNumber` faithfully captures $\chi(G - v) < \chi(G)$ for every vertex $v$.
- **Adding any missing edge (`hadwiger_increases`, `adj7`, `mo381998`):**
  - `∀ a b : Fin 9, a ≠ b → ¬ G9.Adj a b → hadwigerNumber G9 < hadwigerNumber (G9 ⊔ edge a b)` quantifies over all missing edges `{a, b}` of `G9`. By `adj7`, `(G9 ⊔ edge a b).Adj x y` adds exactly the single undirected edge `{a, b}` (`a ≠ b`).
- **Proof soundness:**
  - `KModel.two_mul_le` faithfully formalizes the counting lemma in general.
  - `lab6` absorbs the unused vertex `8` into `{4}` (giving block `{4, 8}`, adjacent in `G9` since $8 - 4 = 4 \not\equiv \pm 1 \pmod 9$) so that `KModel.ofLabel` can use a total labelling; valid and strictly stronger than a non-spanning model.
  - `base7` and its rotations `lab7 r v := base7 (v - r)` match the proof's $K_7$-model verbatim.
  - All finite checks use `decide` (no `native_decide`, no `sorry`, only standard axioms expected).
- **Two non-blocking notes:**
  1. *Scope vs. Theorem part 3:* `MO381998.lean` proves `hadwigerNumber G9 = 6` (`hadwiger_G9`) and `7 ≤ hadwigerNumber (G9 ⊔ edge a b)` (`K7_after_edge`, `hadwiger_increases`), not exact equality `hadwigerNumber (G9 ⊔ edge a b) = 7`. Both `MO381998.lean` (module docstring: "from 6 to at least 7") and `proof.md` (*Lean*: `> 6`) state this accurately, and MO 381998 only asks for a strict increase.
  2. *CI Mathlib version risk (`0df444a` / Lean v4.33.1 vs. local v4.36):* `proof.md` only reports compilation on Lean v4.36. Before merging, verify on Lean v4.33.1 / Mathlib `0df444a` that:
     - `SimpleGraph.edge`, `edge_adj`, and `edge_comm` exist with the same names/types (if absent in `0df444a`, replace with `SimpleGraph.fromEdgeSet {s(a, b)}`);
     - `chromaticNumber_eq_iff_colorable_not_colorable` and `Colorable.chromaticNumber_le` match;
     - `decide` on `G9_no_clique5` (already needing `maxHeartbeats 400000` and `maxSize 4096`) and `lab7_adj'` stays within CI heartbeat limits on v4.33.1.

---

### Remarks, Minimality, and Literature Check

1. **Remarks 1–3 in `proof.md`:**
   - *Remark 1 ($k = 1$):* Correct. $\overline{C_5} \cong C_5$ has $\eta = 3$; adding a chord gives a 5-vertex, 6-edge outerplanar graph, which cannot contract to $K_4$ (any contraction reduces edge count below $6$, and any vertex deletion leaves $\le 4$ edges), so $\eta = 3$.
   - *Remark 3 (apexes $K_1 + H$):* Correct. $\chi(K_1 + H) = \chi(H) + 1$, deleting the apex leaves $H$ ($\chi = \chi(H)$), deleting $v \in V(H)$ leaves $K_1 + (H - v)$ ($\chi = \chi(H - v) + 1 < \chi(H) + 1$), $\eta(K_1 + H) = \eta(H) + 1$, and all non-edges lie inside $H$.
   - *Verification Way 1 (`geng -c -d2` and partition extension):* Both shortcuts are mathematically lossless. Every connected, non-complete, vertex-critical graph satisfies $\chi \ge 3$ and hence $\delta \ge \chi - 1 \ge 2$ (Dirac), so `-d2` drops no candidates. Every $K_t$-model ($t \ge 1$) in a connected graph extends to a partition of $V$ into $t$ connected pairwise-adjacent blocks by absorbing unused vertices along edges to existing blocks.
   - *Remark 4 (minimality on $n \le 8$ and $3$ examples on $n = 9, 10$):* As a no-tool referee, I cannot re-run the exhaustive search counts (`1, 1, 9, 16, 369, 5529`) or rule out missed graphs on $n \le 10$. However, the two non-$\overline{C_9}$ examples on $n = 9$ pass structural sanity checks:
     - `HQyu~x}` has complement $C_9$ (`0-8-7-6-2-1-5-4-3-0`) plus two chords (`01`, `23`), triangle-free (contains the 4-cycle `0-1-2-3-0`); hence $\overline{F} \subseteq \overline{C_9}$ is vertex-critical with $\chi = 5$.
     - `HUZurzm` has complement isomorphic to $\text{Petersen} - v$ (girth $5$, contains the Hamiltonian 9-cycle `0-1-2-3-8-7-6-5-4-0` plus chords `07, 26, 34`); hence $\overline{F} \subseteq \overline{C_9}$ is also vertex-critical with $\chi = 5$.

2. **Literature — FIXABLE GAP in `proof.md` (*Literature*):**
   - Yes, the Hadwiger numbers $\eta(\overline{C_n}) = \lfloor 3n/4 \rfloor$ and $\eta(\overline{P_n}) = \lfloor (3n+1)/4 \rfloor$ (for $n \ge 6$) are known in the literature (Ivančo, *Math. Slovaca* 47 (1997), 393–403; and Fowler–Li–Pavelescu, *Involve* 16 (2023), 505–518 / arXiv:2204.10134 for wheel complements, since $\overline{W_m} = K_1 \sqcup \overline{C_m}$ has $\eta(\overline{W_m}) = \eta(\overline{C_m})$). The observation that these two values differ iff $n \equiv 1 \pmod 4$, combined with vertex-criticality of $\overline{C_{4k+1}}$, cleanly resolves MO 381998, and keeping the short self-contained proof in `proof.md` is appropriate.
   - **However, `proof.md`'s paraphrase of Ivančo (1997) Theorems 4–5 is inaccurate as stated:**
     > "Theorems 4–5 give $\eta$ of the complement of any graph of girth $\ge 7$ via the vertex cover number; they imply $\eta(\overline{C_{4k+1}}) = 3k$ and $\eta(\overline{P_{4k+1}}) = 3k + 1$, and Remark 2 for all $n \ge 7$."
     - Note that $\lfloor (n + \alpha(F))/2 \rfloor = n - \lceil \tau(F)/2 \rceil$ (since $\tau(F) + \alpha(F) = n$), **but this formula does NOT hold for all graphs $F$ of girth $\ge 7$**:
       - Small paths (girth $\infty$): $F = P_4$ gives $\eta(\overline{P_4}) = 2 < 3 = n - \lceil \tau/2 \rceil$; $F = P_5$ gives $\eta(\overline{P_5}) = 3 < 4$.
       - Arbitrarily large trees (girth $\infty$): let $F$ be the double star obtained by joining the centers $c_1, c_2$ of two copies of $K_{1,m}$ ($m \ge 3$). Then $n = 2m + 2$, $\alpha(F) = 2m$, $\tau(F) = 2$, so $n - \lceil \tau(F)/2 \rceil = 2m + 1$. Yet $\eta(\overline{F}) = 2m$: in any $K_t$-model with $s$ singletons $S$, if $S$ contains neither center and $s = 2m$ then the remaining two vertices $\{c_1, c_2\}$ are non-adjacent in $\overline{F}$ (cannot form a connected pair block, so $t = 2m$); if $s \le 2m - 1$ then $2t \le (2m+2) + (2m-1) = 4m + 1 \implies t \le 2m$; if $S$ contains a center then $s \le m + 1$, so $2t \le 3m + 3 \le 4m \implies t \le 2m$ for $m \ge 3$.
     - Therefore Ivančo's Theorems 4–5 must either require extra hypotheses on $F$ (e.g., on vertex-cover structure / minimum degree / matching) or include a correction term beyond a bare function of $(n, \tau(F))$. Since `proof.md` explicitly notes the paper has not yet been read in full, **verify the exact statements of Ivančo's Theorems 4–5 and Fowler–Li–Pavelescu Corollary 6 from the primary papers before citing them**.

