### Verdict: **CORRECT**

The theorem and proof are mathematically sound and fully answer MathOverflow 381998. There are no mathematical gaps or errors in the proof of the main theorem or Remarks 1–3. I note two minor expository/cosmetic points below (including an unused hypothesis in the Counting Lemma), and I separate the analytic proof from the unexecuted computational claims in Remark 4 / Verification.

---

### Line-by-Line Verification

#### (i) Vertex-criticality and chromatic number (Proof of 1)
- **Non-complete:** $C = C_{4k+1}$ has $4k+1 \ge 9$ edges, so $G = \overline{C}$ has non-edges. **Correct.**
- **Connected:** Any two vertices non-adjacent in $C$ are adjacent in $G$. Any two vertices adjacent in $C$ can be mapped by a rotation to $0$ and $1$; their neighborhoods in $C$ are $\{4k, 1\}$ and $\{0, 2\}$. For $n \ge 5$ (here $n \ge 9$, so $4k \ge 8$), $3 \notin \{0, 1, 2, 4k\}$, so $3$ is a common neighbor of $0$ and $1$ in $G$. Thus $\operatorname{diam}(G) = 2$ and $G$ is connected. **Correct.**
- **$\chi(G) = 2k+1$:** An independent set in $G$ is a clique in $C$. Since $C$ has girth $n \ge 9 > 3$, $\alpha(G) = \omega(C) = 2$, giving $\chi(G) \ge \lceil (4k+1)/2 \rceil = 2k+1$. The $2k+1$ disjoint sets $\{0,1\}, \{2,3\}, \dots, \{4k-2, 4k-1\}, \{4k\}$ partition $\mathbb{Z}_{4k+1}$ and each induces $K_2$ or $K_1$ in $C$, hence is independent in $G$. Thus $\chi(G) = 2k+1$. **Correct.**
- **Vertex-criticality:** For any $v \in \mathbb{Z}_{4k+1}$, $C - v$ is the $4k$-vertex path $v+1, v+2, \dots, v+4k \pmod n$, partitioned into the $2k$ edges $\{v+2j-1, v+2j\}$ ($1 \le j \le 2k$), which are independent sets in $G - v$. Hence $\chi(G - v) \le 2k < 2k+1 = \chi(G)$ for every $v$. (Minor expository note: saying "By symmetry" before "take any vertex $v$" is redundant, since the argument is already given for arbitrary $v \in \mathbb{Z}_n$.) **Correct.**
  - *Side remark:* $G$ is vertex-critical (as requested), though not edge-critical (for $n \ge 9$, deleting the edge $\{0,3\}$ of $G$ adds the chord $\{0,3\}$ to $C$, which creates no triangle in $C + \{0,3\}$, so $\alpha$ remains $2$ and $\chi$ remains $2k+1$).

---

#### (ii) Counting upper bound on $\eta$ (Counting Lemma & upper bounds in Proofs 2–3)
- **Correctness of the lemma:** Let $B_1, \dots, B_t$ be a $K_t$-model in $H = \overline{F}$, and let $S = \{v \in V : \{v\} = B_i \text{ for some } i\}$.
  - Because the blocks are pairwise disjoint, there are exactly $|S|$ singleton blocks. Any two distinct $u, w \in S$ correspond to distinct blocks $\{u\}, \{w\}$, which must have an edge between them in $H$; hence $S$ is a clique in $H$, equivalently an independent set in $F$.
  - Every block is nonempty by definition of a $K_t$-model, so blocks of size $\ge 2$ are indeed the only other possibility. There are $t - |S|$ such blocks, and pairwise disjointness gives
    $$|V| \ge \sum_{i=1}^t |B_i| \ge |S| + 2(t - |S|) = 2t - |S| \implies t \le \frac{|V| + |S|}{2}.$$
  - There is **no gap**.
- **Minor expository critique (unused hypothesis):** The lemma states *"Let $H$ be the complement of a graph $F$ that has no 4-cycle (as a subgraph)"*, but the $C_4$-free assumption is **never used** in the Counting Lemma! The bound $t \le (|V| + |S|)/2 \le (|V| + \alpha(F))/2 = (|V| + \omega(H))/2$ holds for *every* graph $H = \overline{F}$. The $C_4$-free property is only used later in the lower-bound constructions (to ensure any two disjoint pairs are adjacent in $H$). Removing the unused hypothesis from the lemma makes the proof cleaner.
- **Application in Proof 2:** $\alpha(C_{4k+1}) = 2k$, so $t \le (4k+1 + 2k)/2 = 3k + \tfrac{1}{2}$, hence $t \le 3k$. **Correct.**
- **Application in Proof 3:** $\alpha(P_{4k+1}) = 2k+1$, so $t \le (4k+1 + 2k+1)/2 = 3k+1$. **Correct.**

---

#### (iii) Explicit $K_{3k}$- and $K_{3k+1}$-models (and explicit $k=2$, $n=9$ check)

##### General $k \ge 2$, $n = 4k+1$
1. **$K_{3k}$-model in $G = \overline{C_{4k+1}}$:**
   - **Blocks:** $2k$ singletons $\{2j\}$ ($0 \le j \le 2k-1$, i.e. $\{0\}, \{2\}, \dots, \{4k-2\}$) and $k$ pairs $\{o_i, o_{i+k}\} = \{2i-1, 2i+2k-1\}$ ($1 \le i \le k$). Vertex $4k$ is unused.
   - **Disjointness, nonemptiness, count:** Singletons use $2k$ distinct even vertices; pairs partition the $2k$ odd vertices $\{1, 3, \dots, 4k-1\}$ since $1 \le o_1 < \dots < o_k = 2k-1 < 2k+1 = o_{k+1} < \dots < o_{2k} = 4k-1$. Total $3k$ pairwise disjoint nonempty blocks. **Correct.**
   - **Internal connectivity:** Singletons are trivially connected. In each pair, $o_{i+k} - o_i = 2k$, so $d_C(o_i, o_{i+k}) = \min(2k, (4k+1)-2k) = 2k \ge 4 > 1$; hence $o_i o_{i+k} \in E(G)$. **Correct.**
   - **Singleton–singleton adjacency:** For $0 \le a < b \le 2k-1$, we have $2 \le 2b - 2a \le 4k-2 < 4k = n - 1$, so $2b - 2a \not\equiv \pm 1 \pmod{4k+1}$. In particular, the wrap-around pair $\{4k-2, 0\}$ has $C$-distance $\min(4k-2, 3) = 3 \ge 2$ (for $k \ge 2$). Thus all singletons are pairwise adjacent in $G$. **Correct.**
   - **Pair–pair adjacency:** Two disjoint pairs fail to have an edge between them in $G$ iff all 4 cross-pairs are edges of $C$, which yields a $4$-cycle in $C_{4k+1}$—impossible since $4k+1 \ge 9 > 4$. **Correct.**
   - **Singleton–pair adjacency:** A singleton $\{v\}$ is non-adjacent in $G$ to a pair $B$ iff $B \subseteq N_C(v) = \{v-1, v+1\} \pmod n$. Since $|B| = |N_C(v)| = 2$, this forces $B = \{v-1, v+1\} \pmod n$. For *every* $v \in \mathbb{Z}_n$ (including wrap-around $v = 0$, where $N_C(0) = \{4k, 1\}$), the two vertices of $N_C(v)$ are at $C$-distance $2$, whereas every pair $B$ has $C$-distance $2k \ge 4$ (this is precisely where $k \ge 2$ is required). Hence every singleton is adjacent in $G$ to every pair. **Correct.**

2. **$K_{3k+1}$-model in $G + e = \overline{P_{4k+1}}$ ($P = C - \{4k, 0\}$):**
   - **Blocks:** The $2k+1$ singletons $\{0\}, \{2\}, \dots, \{4k\}$ plus the same $k$ pairs $\{o_i, o_{i+k}\}$. All $4k+1$ vertices are partitioned into $3k+1$ disjoint nonempty blocks. **Correct.**
   - **Singleton–singleton adjacency:** Two distinct even vertices in $\{0, 2, \dots, 4k\}$ differ by at least $2$, whereas all edges of $P$ are $\{j, j+1\}$ ($0 \le j \le 4k-1$). In particular, $\{0, 4k\} = e \notin E(P)$, so $0$ and $4k$ are adjacent in $G + e$. **Correct.**
   - **Pair connectivity & pair–pair adjacency:** Both hold in $P$ (and are also automatically inherited from $G \subset G + e$). **Correct.**
   - **Singleton–pair adjacency:** For $v = 0$, $N_P(0) = \{1\}$; for $v = 4k$, $N_P(4k) = \{4k-1\}$; neither singleton neighborhood can contain a $2$-element block $B$. For $v \in \{2, 4, \dots, 4k-2\}$, $N_P(v) = \{v-1, v+1\}$ has $P$-distance $2$, whereas $o_{i+k} - o_i = 2k \ge 4$. Thus $B \not\subseteq N_P(v)$ for all $v$. **Correct.**
   - *(Minor phrasing polish: writing "$N_P(v) \subseteq \{v-1, v+1\}$, which is at distance 2 or is a single vertex" is slightly informal; cleaner is: "$N_P(v)$ is either a single vertex (when $v \in \{0, 4k\}$) or a pair of vertices at $P$-distance $2$, whereas every pair block has $P$-distance $2k \ge 4$.")*

##### Explicit check for $k = 2$, $n = 9$
Vertex set $\{0,1,2,3,4,5,6,7,8\}$, $C_9 = 0{-}1{-}2{-}3{-}4{-}5{-}6{-}7{-}8{-}0$, $P_9 = C_9 - \{8,0\}$.

- **$K_6$-model in $G = \overline{C_9}$:** Singletons $\{0\}, \{2\}, \{4\}, \{6\}$; pairs $\{1, 5\}, \{3, 7\}$ (vertex $8$ unused).
  - Disjointness: covers $\{0,\dots,7\}$ with 6 nonempty disjoint sets. ✓
  - Pair connectivity: $d_{C_9}(1,5) = 4 > 1$ and $d_{C_9}(3,7) = 4 > 1$, so $15, 37 \in E(G)$. ✓
  - Singletons pairwise adjacent: differences among $\{0,2,4,6\}$ are $2, 4, 6$ (cyclic distances $2, 4, 3$), none equal to $1$. ✓
  - Pairs adjacent: $\{1,5\}$ and $\{3,7\}$ actually have all 4 cross-edges $13, 17, 53, 57 \in E(G)$. ✓
  - Singleton–pair edges in $G$:
    - $0$ to $\{1,5\}$ via $05$; to $\{3,7\}$ via $03, 07$.
    - $2$ to $\{1,5\}$ via $25$; to $\{3,7\}$ via $27$.
    - $4$ to $\{1,5\}$ via $41$; to $\{3,7\}$ via $47$.
    - $6$ to $\{1,5\}$ via $61$; to $\{3,7\}$ via $63$. ✓
- **$K_7$-model in $G + \{8,0\} = \overline{P_9}$:** Add singleton $\{8\}$.
  - All adjacencies not involving $\{8\}$ remain valid since $G \subset G + \{8,0\}$.
  - $\{8\}$ to $\{0\}$: edge $\{8,0\} \in E(G + e)$ (deleted from $C_9$). ✓
  - $\{8\}$ to $\{2\}, \{4\}, \{6\}$: $82, 84, 86 \in E(G) \subset E(G+e)$. ✓
  - $\{8\}$ to $\{1,5\}$: via $81$ and $85$. ✓
  - $\{8\}$ to $\{3,7\}$: via $83$ (note $87 \notin E(G+e)$, so $83$ is essential and present). ✓

Everything checks out completely.

---

#### (iv) Validity of the symmetry reduction to $e = \{4k, 0\}$
- Every non-edge of $G$ is an edge $\{i, i+1\} \pmod n$ of $C$.
- The rotation $\rho_r(x) = x + r \pmod n$ is an automorphism of $C$, hence of $G = \overline{C}$.
- Setting $r = i + 1$ maps $e = \{4k, 0\} = \{-1, 0\}$ to $\{i, i+1\}$.
- Therefore $\rho_{i+1}$ is an isomorphism from $G + e$ to $G + \{i, i+1\}$, so $\eta(G + f) = \eta(G + e)$ for every non-edge $f$ of $G$. **Completely valid.**

---

#### (v) Satisfaction of all requirements of MO 381998
The question asks for a graph $G$ that is:
1. **Connected:** Yes ($\operatorname{diam}(G) = 2$).
2. **Non-complete:** Yes ($|E(\overline{G})| = 4k+1 > 0$).
3. **Vertex-critical** ($\chi(G - v) < \chi(G)$ for every $v$): Yes ($\chi(G) = 2k+1$, $\chi(G - v) = 2k$).
4. **Adding any non-edge increases $\eta$:** Yes ($\eta(G) = 3k$, $\eta(G + f) = 3k+1$ for every non-edge $f$).

All requirements as stated are satisfied.

---

### Checks on Remarks and Verification
- **Remark 1 ($k=1$):** $\overline{C_5} \cong C_5$, and $C_5 + e$ is outerplanar, so $\eta(C_5 + e) = 3 = \eta(C_5)$. **Correct.**
- **Remark 2 ($n \equiv 3 \pmod 4$ and formula for $6 \le n \le 14$):** For $n = 4k+3$, the Counting Lemma gives $\eta(\overline{P_{4k+3}}) \le \lfloor (6k+5)/2 \rfloor = 3k+2$, and $\eta(\overline{C_{4k+3}}) = 3k+2$ already holds for all $k \ge 1$ (e.g., for $n=7$: singletons $\{0\}, \{2\}, \{4\}$ and pairs $\{1,5\}, \{3,6\}$ give a $K_5$-model). Also $\lfloor 3n/4 \rfloor$ and $\lfloor (3n+1)/4 \rfloor$ indeed differ iff $n \equiv 1 \pmod 4$. **Correct.**
- **Remark 3 (apexes $K_1 + H$):** If $H$ is non-complete and vertex-critical, then $K_1 + H$ is connected, non-complete, and vertex-critical ($\chi((K_1+H)-a) = \chi(H) < \chi(H)+1$, and $\chi((K_1+H)-v) = \chi(H-v)+1 < \chi(H)+1$ for $v \in V(H)$). Moreover $\eta(K_1 + H) = \eta(H) + 1$ holds for every graph $H$ (adding $\{a\}$ gives $\ge$; removing the block containing $a$—or any block if $a$ is unused—gives $\le$). Every non-edge of $K_1 + H$ lies in $H$, so $(K_1+H)+f = K_1+(H+f)$ has Hadwiger number $\eta(H+f)+1 > \eta(H)+1$. **Correct.**
- **Remark 4 & Verification:** The theoretical justifications in Way 1 are sound: (a) in any connected graph, a $K_t$-model extends to a spanning partition into $t$ connected pairwise-adjacent blocks by repeatedly absorbing adjacent unused vertices; (b) any connected, non-complete, vertex-critical graph has $\chi \ge 3$ and hence $\delta \ge 2$, so `geng -c -d2` loses no candidates. The specific counts for $n \le 10$ and SAT results are computational claims not independently verified here.

---

### Literature Context
- **Individual ingredients are well known:**
  - Odd antiholes $\overline{C_{2m+1}}$ are classical examples of vertex-critical graphs with $\alpha = 2$ (and minimal imperfect graphs).
  - The upper bound $\eta(H) \le \lfloor (|V(H)| + \omega(H))/2 \rfloor$ is elementary folklore, standard in work on Hadwiger's conjecture for graphs with $\alpha = 2$ (e.g., Duchet–Meyniel 1982; Plummer–Stiebitz–Toft 2003; Pedersen–Toft 2005; Chudnovsky–Seymour 2012) and on Nordhaus–Gaddum bounds for $\eta$.
  - The property "adding any non-edge increases $\eta(G)$" is precisely the standard notion of being **edge-maximal $K_{\eta(G)+1}$-minor-free** (or **$K_{\eta(G)+1}$-minor-saturated**), studied extensively in structural graph theory (e.g., Wagner's theorem for $K_5$, Jørgensen / Song–Thomas for $K_6$, and work on minor-saturated graphs).
- **The specific combination for MO 381998:** While $\eta(\overline{C_n}) = \lfloor 3n/4 \rfloor$ ($n \ge 5$) fits directly into the $\alpha = 2$ Hadwiger literature, I am not aware of a published paper that specifically singles out $\overline{C_{4k+1}}$ ($k \ge 2$) as a family of vertex-critical, edge-maximal $K_{t+1}$-minor-free graphs answering MO 381998 (note that I cannot perform a bibliographic search in this no-tools pass).
