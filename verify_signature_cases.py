#!/usr/bin/env python3
"""Verify that generated p11..p15 files align with the source and manifest."""
import csv
from pathlib import Path
ROOT=Path(__file__).resolve().parent

def read_csv(path,delim=','):
    with path.open(newline='',encoding='utf-8-sig') as f:
        return list(csv.DictReader(f,delimiter=delim))

def main():
    prod={r['Reference']:{k:v.strip() for k,v in r.items()} for r in read_csv(ROOT/'source_data'/'Product.csv',';')}
    slots={r['originalLocation']:r for r in read_csv(ROOT/'source_data'/'Storage_Location.csv')}
    manifest=read_csv(ROOT/'signature_data'/'item_manifest.csv')
    by_case={}
    for r in manifest: by_case.setdefault(r['case'],[]).append(r)
    scenario=read_csv(ROOT/'signature_data'/'case_summary.csv')
    assert set(by_case)=={x['case'] for x in scenario}=={f'p{x}' for x in range(11,16)}
    for case, rows in by_case.items():
        rows.sort(key=lambda r:int(r['item_index']))
        n=len(rows)
        assert [int(r['item_index']) for r in rows]==list(range(1,n+1))
        cap=int((ROOT/'KnapsackTestData'/f'{case}_c.txt').read_text().strip())
        weights=[int(x) for x in (ROOT/'KnapsackTestData'/f'{case}_w.txt').read_text().split()]
        values=[int(x) for x in (ROOT/'KnapsackTestData'/f'{case}_v.txt').read_text().split()]
        coords=[tuple(map(int,line.split())) for line in (ROOT/'signature_data'/f'{case}_xy.txt').read_text().splitlines()]
        assert len(weights)==len(values)==len(coords)==n and cap>0
        assert len({r['assigned_storage_location'] for r in rows})==n
        for i,r in enumerate(rows):
            p=prod[r['product_reference']]
            s=slots[r['assigned_storage_location']]
            assert r['product_abc_class']==p['ABCCOD']
            assert int(r['simulated_weight_units'])==weights[i]>0
            assert int(r['simulated_value_points'])==values[i]>=0
            assert int(r['source_z'])==1
            assert (int(s['x']),int(s['y']))==coords[i]
    a=by_case['p11'];b=by_case['p12']
    for x,y in zip(a,b):
        assert (x['product_reference'],x['simulated_weight_units'],x['simulated_value_points']) == (y['product_reference'],y['simulated_weight_units'],y['simulated_value_points'])
    c=by_case['p14'];d=by_case['p15']
    for x,y in zip(c,d):
        assert (x['product_reference'],x['simulated_weight_units'],x['simulated_value_points'],x['assigned_storage_location']) == (y['product_reference'],y['simulated_weight_units'],y['simulated_value_points'],y['assigned_storage_location'])
    print('PASS: 5 cases,',len(manifest),'manifest records; source-linked coordinates and controlled pairs validated.')

if __name__=='__main__': main()
