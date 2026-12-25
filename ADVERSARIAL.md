# Adversarial self-audit — #440
- Off-by-one: A(x) counts indices, chain of L vertices gives L-1; table reports both.
- Predecessor enumeration completeness: a<b, lcm(a,b)<=x iff writing g=gcd(a,b), a=g*u, b=g*v, coprime u<v and g*u*v<=x, i.e. u<=x/b; verifier brute force x<=2000 catches omissions.
- Finite vs infinite: chain extends by large terms with lcm>x, so finite max equals max over infinite sequences.
- Negative control: altered max_A(10^6) rejected.
