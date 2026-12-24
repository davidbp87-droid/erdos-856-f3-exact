# Submission — Erdős #856 (PARTIAL, finite exact values)

**Claim.** Exact values of f₃(N) for every 1 ≤ N ≤ 88, with explicit maximizing
sets, where f₃(N) is the maximum of Σ_{n∈A} 1/n over A ⊆ {1,…,N} with no three
distinct elements having equal pairwise least common multiples. In particular
f₃(88) ≈ 3.585305347275. This extends the exact table previously found in the
literature (through N=52; first optimizer change at N=35, Lean-checked) and
agrees with it at N=35 and N=52. Erdős #856 itself — the growth estimate for
f_k(N) — remains open; this is a finite partial result, not a solution, and no
prize is claimed.

**How to check.** Clone the repository and run `bash run_all.sh`: an
independent pure-Python verifier (admissibility, exact rational values,
anchors at N=35/52, brute force for N≤20, mutation controls) followed by exact
integer branch-and-bound certification of optimality for every N≤88
(weights scaled by lcm(1..N) in unsigned __int128; packing lower bound;
largest search 3,768,118 nodes at N=88). Candidate optimizers came from a
floating-point MILP, which plays no role in the exactness claim.

**Tools / disclosure.** AI-assisted research (Muse Spark 1.3) directed and
authorized by the submitter; adversarial self-review included in the repo
(ADVERSARIAL.md). No independent human verification is claimed.

David Balsa <davidbp87@gmail.com>


Correction (2026-12-24, review tyqylm): Zenodo record 25561430 (earlier the same day) reports the k=3 optimal sets up to N=104; our exact table for N<=88 sits inside that range and should be compared with and cited against it.
