#!/usr/bin/env python3
"""Validate complete captured TAM all-in benchmark log."""
import collections,re,sys
text=sys.stdin.read() if len(sys.argv)<2 or sys.argv[1]=='-' else open(sys.argv[1],encoding='ascii').read()
f=[]
ledger=re.search(r'^TAM_LEDGER rec=(\d+) post=(\d+) pair=(\d+) common=(\d+) incremental_direct=(\d+) incremental_posting=(\d+) incremental_proposal=(\d+) stack=(\d+)$',text,re.M)
if not ledger:f.append('missing ledger')
else:
 vals=list(map(int,ledger.groups()))
 if vals[:3]!=[256,128,256] or vals[3]<256 or vals[4:7]!=[0,128,384]:f.append('ledger size mismatch')
 if vals[7]!=6144:f.append('stack configuration mismatch')
ready=re.search(r'^TAM_READY records=64 features=16 queries=256 independent_receipt=([0-9a-f]{8}) timer_hz=(\d+)$',text,re.M)
if not ready:f.append('missing ready receipt')
receipt=ready.group(1) if ready else ''
rows=re.findall(r'^TAM_BATCH round=(\d+) slot=(\d+) method=(direct|posting|proposal_exact) scans=(\d+) setup_cycles=(\d+) query_cycles=(\d+) allin_cycles=(\d+) independent_receipt=([0-9a-f]{8})$',text,re.M)
if len(rows)!=90:f.append(f'expected 90 batches, got {len(rows)}')
orders=collections.defaultdict(list);counts=collections.Counter()
for row in rows:
 r,slot,m,n,setup,q,allin,rec=row;r,slot,n,setup,q,allin=map(int,(r,slot,n,setup,q,allin));orders[r].append((slot,m));counts[r,m]+=1
 if n!=256 or q<=0 or allin!=setup+q:f.append(f'invalid times/scans: round {r} {m}')
 if m!='direct' and setup<=0:f.append(f'missing index setup duration: round {r} {m}')
 if receipt and rec!=receipt:f.append(f'independent receipt mismatch: round {r} {m}')
perms=[('direct','posting','proposal_exact'),('direct','proposal_exact','posting'),('posting','direct','proposal_exact'),('posting','proposal_exact','direct'),('proposal_exact','direct','posting'),('proposal_exact','posting','direct')]
for r in range(30):
 if any(counts[r,m]!=1 for m in ('direct','posting','proposal_exact')):f.append(f'method coverage round {r}')
 seq=tuple(m for _,m in sorted(orders[r]))
 if seq!=perms[r%6]:f.append(f'method order round {r}')
if not re.search(r'^TAM_PASS rounds=30 methods=3 oracle=scalar$',text,re.M):f.append('missing terminator')
if re.search(r'^TAM_FAIL',text,re.M):f.append('firmware failed')
if f:print('VERIFY_FAIL\n'+'\n'.join(f));sys.exit(1)
assert ready
print(f'VERIFY_PASS batches=90 rounds=30 methods=3 receipt={ready.group(1)} timer_hz={ready.group(2)} ledger=validated')
