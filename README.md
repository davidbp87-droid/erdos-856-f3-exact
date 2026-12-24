# Erdős Problem #856 — exact values of f₃(N) for N ≤ 88

**Finite partial result. Erdős #856 remains open; no prize is claimed or, to our
knowledge, attached to it.**

## Problem

Let k ≥ 3 and f_k(N) be the maximum of Σ_{n∈A} 1/n over A ⊆ {1,…,N} containing
no k distinct elements with the same pairwise least common multiple. Estimate
f_k(N). (erdosproblems.com/856, after Erdős [Er70, p.127].) Known bounds for
k=3 are of the shape (log N)^{0.438} ≲ f₃(N) ≲ (log N)^{0.889} for large N
(Tang–Zhang 2025); the growth question is open.

## Result

Exact values of **f₃(N) for every 1 ≤ N ≤ 88**, with an explicit maximizing set
for each N (`table88.json`). In particular

- f₃(60) = 33287044551835367539895867/9690712164777231700912800 ≈ 3.434943065673
- f₃(80) ≈ 3.548135772265
- f₃(88) ≈ 3.585305347275, attained e.g. by
  {1,3,4,5,6,7,8,9,10,11,13,14,16,17,19,22,23,25,26,27,29,31,32,34,37,38,41,
   43,46,47,49,53,58,59,60,61,62,64,67,71,73,74,79,81,82,83,84,86}.

Prior exact records found in a literature search on 2026-12-23: exact values /
optimizers through N=52 (branch-and-bound table, Sep 2026) and a Lean-checked
proof that the optimizer first changes at N=35 (VERIFIED submission,
erdosproblemaday, Dec 2026). Our table agrees with both at N=35 and N=52.
No exact values beyond N=52 were found in that search; novelty beyond that is
claimed only with this caveat. Uniqueness of optimizers is **not** claimed.

## Method (exactness)

Maximizing Σ1/n over admissible A is equivalent to minimizing the deletion cost
Σ_{n∉A} 1/n subject to deleting at least one element of every "bad triple"
{a,b,c} with lcm(a,b)=lcm(a,c)=lcm(b,c) (a weighted 3-uniform hitting set).

1. Candidate optimizers were found with a floating-point MILP (HiGHS via
   `scipy.optimize.milp`, `milp_table.py`). **The MILP is not part of the
   exactness claim.**
2. Optimality of each candidate is certified by `exact_bb.c`, a branch-and-bound
   in exact integer arithmetic: weights are scaled by L=lcm(1,…,N) (≤ 2^123 for
   N≤88, held in `unsigned __int128` with an overflow check), branching deletes
   one element of an uncovered bad triple, and pruning uses a packing lower
   bound (pairwise-disjoint uncovered bad triples each force a deletion of at
   least their minimum weight). Node counts are in `certify88.log`
   (largest: 3,768,118 nodes at N=88).

## Reproduce

```sh
bash run_all.sh        # verifier + exact certification of all N<=88
python3 verify.py      # admissibility, exact values, anchors, brute force N<=20, mutations
```

## Authorship / AI disclosure

David Balsa <davidbp87@gmail.com>. This work was produced with AI assistance
(Muse Spark 1.3, including adversarial self-review); David authorized the work
and its publication but did not personally check the mathematics. It is not
human peer review.


Correction (2026-12-24, review tyqylm): Zenodo record 25561430 (earlier the same day) reports the k=3 optimal sets up to N=104; our exact table for N<=88 sits inside that range and should be compared with and cited against it.
