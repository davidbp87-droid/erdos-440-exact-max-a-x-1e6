import csv, json

rows = list(csv.DictReader(open("table.csv")))
res = dict(
    rows=[
        dict(
            x=int(r["x"]),
            max_A=int(r["max_A"]),
            terms=int(r["terms"]),
            bad_pairs=int(r["bad_pairs"]),
            end=int(r["end"]),
            ratio=float(r["ratio"]),
        )
        for r in rows
    ],
    erdos_szemeredi_c_approx=1.86,
    note="Corrected 2026-12-26: A(x) counts all good neighbouring pairs, "
    "bad pairs allowed between good runs; see FOLLOWUP.md.",
)
json.dump(res, open("results.json", "w"), indent=1)
print(res)
