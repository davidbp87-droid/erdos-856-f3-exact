# Adversarial review (self-review, no prior verdict supplied to the checks)

Checks performed against the claim "f₃(N) exact for N≤88 with table optimizers":

1. **Definition fidelity.** Bad triple = three *distinct* elements with all three
   pairwise lcms equal. Code enumerates a<b<c and tests
   lcm(a,b)=lcm(a,c)=lcm(b,c). Mutation controls: {2,3,6} and {6,10,15} are
   rejected; single additions to the N=60 optimizer that create a bad triple
   are detected (verify.py).
2. **Hitting-set equivalence.** A is admissible iff its complement meets every
   bad triple; maximizing Σ_A 1/n = H_N − min deletion cost. No element is
   forced in/out a priori (1 can be deleted in principle; it never is optimal
   here since it lies in no bad triple — lcm(1,a)=a, lcm(1,b)=b, lcm(a,b) equal
   would force a=b).
3. **Floating-point MILP not trusted.** It only supplies incumbents. Exactness
   rests on exact_bb.c integer branch-and-bound. If the incumbent were
   suboptimal, the B&B would return a strictly cheaper deletion set; the
   certified sets in certify88.log match table88.json for every N (checked).
4. **Packing lower bound validity.** Disjoint uncovered bad triples require
   distinct deleted elements, each costing at least the triple's minimum
   weight; summing minima is a valid lower bound on remaining deletion cost.
   Pruning fires only when cost+LB ≥ incumbent, so no strictly better solution
   is pruned. Branching on all three elements of an uncovered triple is
   complete.
5. **Overflow.** L=lcm(1..88) has 123 bits. Costs/LBs are ≤ H_88·L < 5.1·L <
   2^126, inside unsigned __int128; the program also checks L's construction
   for overflow and would abort. N=89 would give L 130 bits — not attempted,
   and no claim is made beyond 88.
6. **Anchors / regression.** Table reproduces the Lean-checked first-change
   optimizer at N=35 and the previously published exact optimizer/value at
   N=52; brute force over all subsets agrees for N≤20.
7. **Scope honesty.** Finite exact values only. The asymptotic estimate asked
   by #856 (exponents between 0.438 and 0.889) is untouched; no prize claim;
   uniqueness of optimizers not claimed; novelty stated with dated-search
   caveat (exact beyond N=52 not found on 2026-12-23).

Residual risks: a bug shared by the bad-triple enumeration in both the MILP
table generator and exact_bb.c (mitigated by verify.py's independent
enumeration and brute force at small N, and by the N=35/52 anchors); prior
exact values beyond 52 existing outside the searched sources.


Correction (2026-12-24, review tyqylm): Zenodo record 25561430 (earlier the same day) reports the k=3 optimal sets up to N=104; our exact table for N<=88 sits inside that range and should be compared with and cited against it.
