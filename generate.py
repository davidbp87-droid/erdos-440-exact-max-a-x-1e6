
import csv,json
rows=list(csv.DictReader(open('table.csv')))
res=dict(rows=[dict(x=int(r['x']),max_A=int(r['max_A']),end=int(r['end']),ratio=float(r['ratio'])) for r in rows],
 erdos_szemeredi_c_approx=1.86)
json.dump(res,open('results.json','w'),indent=1);print(res)
