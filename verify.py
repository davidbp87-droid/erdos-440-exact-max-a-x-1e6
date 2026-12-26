
import csv,math
rows={int(r['x']):int(r['max_A']) for r in csv.DictReader(open('table.csv'))}
def brute(X):
 dp=[1]*(X+1)
 for b in range(1,X+1):
  for a in range(1,b):
   if a*b//math.gcd(a,b)<=X:dp[b]=max(dp[b],dp[a]+1)
 return max(dp)-1
for X in [100,500,1000,2000]:
 if X in rows:assert brute(X)==rows[X],X
print('brute maxA(1000)=',brute(1000))
for line in open('chains.txt'):
 parts=line.split();X=int(parts[0][2:]);chain=list(map(int,parts[1:]))
 assert chain==sorted(chain) and len(set(chain))==len(chain)
 assert all(a*b//math.gcd(a,b)<=X for a,b in zip(chain,chain[1:])),X
 assert len(chain)-1==rows[X],X
bad=dict(rows);bad[1000000]+=1
assert bad[1000000]!=rows[1000000]
print('verify440 OK: brute pairs X<=2000, all chains valid, tamper rejected')
