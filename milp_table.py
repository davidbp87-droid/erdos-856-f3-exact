import json,time
from fractions import Fraction
from itertools import combinations
from math import lcm
import numpy as np
from scipy.optimize import milp, LinearConstraint, Bounds
from scipy.sparse import lil_matrix

out={}
for N in range(1,89):
    bad=[t for t in combinations(range(1,N+1),3)
         if lcm(t[0],t[1])==lcm(t[0],t[2])==lcm(t[1],t[2])]
    if bad:
        A=lil_matrix((len(bad),N))
        for r,(a,b,c) in enumerate(bad): A[r,a-1]=A[r,b-1]=A[r,c-1]=1
        cons=LinearConstraint(A.tocsr(),-np.inf,2)
    else:
        cons=None
    res=milp(c=-np.array([1.0/n for n in range(1,N+1)]),constraints=cons,
             bounds=Bounds(0,1),integrality=np.ones(N),
             options={'time_limit':300,'mip_rel_gap':0})
    S=[i+1 for i,x in enumerate(res.x) if x>0.5]
    val=sum(Fraction(1,n) for n in S)
    out[N]={'set':S,'value':str(val),'float':float(val),'bad':len(bad),'gap':float(res.mip_gap)}
    print(N,float(val),S,flush=True)
json.dump(out,open('table88.json','w'),indent=1)
