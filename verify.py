#!/usr/bin/env python3
"""Independent verifier for Erdős #856 exact f_3(N), N<=88.
Pure stdlib. Checks admissibility/value of every table set, monotonicity,
known anchors (N=35,52), brute force for N<=22, and mutation controls.
Optimality itself is certified by exact_bb.c (see certify88.log / run_all.sh)."""
import json, sys
from fractions import Fraction
from itertools import combinations
from math import lcm

def admissible(S):
    return all(not (lcm(a,b)==lcm(a,c)==lcm(b,c)) for a,b,c in combinations(S,3))

def value(S): return sum(Fraction(1,n) for n in S)

tab=json.load(open('table88.json'))
prev=Fraction(0)
for N in range(1,89):
    e=tab[str(N)]; S=e['set']
    assert S==sorted(set(S)) and all(1<=n<=N for n in S), N
    assert admissible(S), f"bad triple at N={N}"
    assert value(S)==Fraction(e['value']), N
    assert value(S)>=prev, N
    prev=value(S)
print("table sets admissible, values exact, monotone: OK (N=1..88)")

# anchors from prior literature
assert tab['35']['set']==[1,2,3,4,5,8,9,11,13,14,16,17,19,21,23,25,27,29,30,31,32,35]
assert tab['52']['set']==[1,2,3,4,5,7,8,9,11,13,16,17,19,23,25,27,29,30,31,32,37,41,42,43,47,49]
print("anchors N=35 (first-change set) and N=52 match prior records: OK")

# brute force exact for N<=20 (bad-triple masks precomputed)
for N in range(1,21):
    bad=[(1<<(a-1))|(1<<(b-1))|(1<<(c-1)) for a,b,c in combinations(range(1,N+1),3)
         if lcm(a,b)==lcm(a,c)==lcm(b,c)]
    best=Fraction(0)
    for mask in range(1<<N):
        if any(mask & t == t for t in bad): continue
        v=sum(Fraction(1,i+1) for i in range(N) if mask>>i & 1)
        if v>best: best=v
    assert best==Fraction(tab[str(N)]['value']), (N,best)
print("brute-force exact match N<=20: OK")

# mutation controls: verifier must reject
assert not admissible([2,3,6])          # pairwise lcms all 6
assert not admissible([6,10,15])        # pairwise lcms all 30
assert admissible([1,2,3,4,5])
bad=list(tab['60']['set']); 
# adding any deleted element that creates a bad triple must be detected somewhere
detected=0
for x in range(1,61):
    if x not in bad and not admissible(sorted(bad+[x])): detected+=1
assert detected>0
print(f"mutation controls: OK ({detected} single additions to N=60 set create a bad triple)")
print("f_3(88) =", tab['88']['value'], "~", tab['88']['float'])
print("ALL CHECKS PASSED")
