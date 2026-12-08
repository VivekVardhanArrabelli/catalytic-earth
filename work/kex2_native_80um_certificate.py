"""Certify the historical 80 µM reporter comparison at printed centers or rounding limits.

Run with either "central" or "rounded". Each box holds ranges for net Q
conversion, scaled exposure and the LKR KM/turnover multiplier ratio. SciPy
proposes dual weights. Only the exact rational bounds and integer separation
allow a box to be excluded. See the current scientific handoff for the model.
"""
import math
import sys
from fractions import Fraction as Q
from functools import lru_cache
from itertools import chain
import numpy as np
from scipy.optimize import linprog

def R(a):
    return Q(str(a))
M=10**7
D=Q(87,20)
retained=Q(31,50)
historical=Q(351,18400)
k=tuple(map(R,[21,45,23,31,.19,18]))
K=tuple(map(R,[13,17,3.9,150,55,800]))

@lru_cache(None)
def log_reduced(x):
    # x between 1 and 2 inclusive. Omitted positive terms are geometrically bounded.
    r=(x-1)/(x+1)
    r2=r*r
    term=r
    partial=Q()
    for n in range(14):
        partial+=term/(2*n+1)
        term*=r2
    return 2*partial,2*(partial+term/(29*(1-r2)))

@lru_cache(None)
def F(x):
    if x==0:
        return Q(1),Q(1)
    assert 0<x<1
    a=1/(1-x)
    e=a.numerator.bit_length()-a.denominator.bit_length()
    if a<2**e:
        e-=1
    small=a/2**e
    assert 1<=small<2
    l,u=log_reduced(small)
    l2,u2=log_reduced(Q(2))
    grid=10**10
    return Q(math.floor((l+e*l2)*grid/x),grid),Q(math.ceil((u+e*u2)*grid/x),grid)

def line(cols,rhs):
    row=np.zeros(24,dtype=np.int64)
    for ind,coeff in cols:
        row[ind]=math.floor(coeff*M)
    return row,math.ceil(rhs*M)

base=[]
for i in range(6):
    for sign in [1,-1]:
        base.append(line([(i,sign),(12+i,-1)],sign))
        base.append(line([(6+i,sign),(18+i,-1)],sign))
    for z in [Q(1,8),8]:
        base.append(line([(i,1+z),(6+i,-D)],D*z))
        base.append(line([(i,-D*(1+z)),(6+i,1)],-z))
base.append(line([(12+i,1) for i in range(6)],Q(4,5)))
base.append(line([(18+i,1) for i in range(6)],2))
bounds10=np.array([18]*6+[30]*6+[8]*6+[20]*6,dtype=object)
bounds_for_search=[(0,float(u)/10) for u in bounds10]+[(0,None)]

def model(box,bad,low,high):
    x,X,h,H,a,A=box
    extra=[line([(2,a),(8,-1)],0),line([(2,-A),(8,1)],0),
           line([(5,-historical*A),(11,1)],0)]
    for i,r in enumerate(low):
        if i<4:
            extra.append(line([(i,-k[i]*H),(i+6,r*K[i]*F(r*x)[0])],-80*r))
        t=high[i]/retained
        if t*X<1:
            extra.append(line([(i,k[i]*h),(i+6,-t*K[i]*F(t*X)[1])],80*t))
    typ,i,t=bad
    if typ=='vmax':
        extra.append(line([(6+i,-1)],-t))
    elif typ=='low':
        extra.append(line([(i,k[i]*h*x),(6+i,-t*K[i]*F(t)[1])],80*t))
    elif typ=='high':
        extra.append(line([(i,-k[i]*H*X),(6+i,t*K[i]*F(t)[0])],-80*t))
    A,b=zip(*chain(base,extra))
    return np.array(A),np.array(b)

def excludes(A,b):
    n=len(b)
    res=linprog(np.r_[np.zeros(24),1.],A_ub=np.column_stack((A/M,-np.ones(n))),
                b_ub=b/M,bounds=bounds_for_search,method='highs')
    if not res.success or res.fun<1e-8:
        return False
    q=np.maximum(0,np.rint(-res.ineqlin.marginals*10**9))
    q=np.array([int(t) for t in q],dtype=object)
    c=q@A.astype(object)
    gap=sum(min(0,z)*ub for z,ub in zip(c,bounds10))-10*int(q@b.astype(object))
    return gap>0

def run(label,indices):
    if label=='central':
        low=high=tuple(map(R,[1,1,.82,.36,.002]))
    elif label=='rounded':
        low=tuple(map(R,[1,.995,.815,.355,.002]))
        high=tuple(map(R,[1,1.005,.825,.365,.002]))
    else:
        raise ValueError('choose central or rounded')
    vq=R(1.2)
    bads=[('low',0,R(.5)),('high',0,R(.65)),('low',2,R(.68)),
          ('high',2,R(.85)),('vmax',0,vq),('vmax',2,R(2))]
    for j in indices:
        bad=bads[j]
        stack=[tuple(map(R,[0,1,0,21,0,15]))]
        visited=0
        pruned=0
        while stack:
            box=stack.pop()
            visited+=1
            if excludes(*model(box,bad,low,high)):
                pruned+=1
                continue
            sizes=[(box[1]-box[0])*R(2.7),(box[3]-box[2])*R(.79),
                   (box[5]-box[4])*R(.63)]
            if max(sizes)<R(.000001):
                raise ArithmeticError(f'Unresolved box for {label}, {bad}: {box}')
            i=2*sizes.index(max(sizes))
            mid=(box[i]+box[i+1])/2
            left=list(box)
            right=list(box)
            left[i+1]=mid
            right[i]=mid
            stack.extend([tuple(right),tuple(left)])
        else:
            print('CERTIFIED',label,j,bad,'visited',visited,'leaves',pruned,flush=True)
    d=R(.928)/R(.82) if label=='central' else R(.9275)/R(.825)
    small=(80+K[2]*2*F(R(.85))[1])/(80+K[2]*2)
    bounds=[small]
    for pl,pu in zip(map(R,[.50,.575]),map(R,[.575,.65])):
        g=d*R(.68)/pu
        bounds.append((80+K[0]*vq*F(1/g)[1])/(80+K[0]*vq*F(pl)[0]))
    print('BOUNDS',label,'d',float(d),'K/Q bounds',list(map(float,bounds)),
          'pass',max(bounds)<d,flush=True)

if __name__=='__main__':
    run(sys.argv[1],[int(i) for i in sys.argv[2:]] or range(6))
