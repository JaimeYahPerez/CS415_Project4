#!/usr/bin/env python3
"""Create deterministic CS415 signature test cases from uploaded warehouse tables.

SOURCE FACTS: product Reference, ABCCOD, Sector; storage originalLocation,x,y,z.
ASSUMPTIONS: product-to-location association, item weights, item values, and capacity
are simulated; z=1 and start=(0,0). These files are for a *scenario model*, not
measured product weights, prices, or verified picking records.
"""
from __future__ import annotations
import csv
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
RNG = random.Random(4152026)


def load_sources():
    with (ROOT/'source_data'/'Product.csv').open(newline='', encoding='utf-8-sig') as f:
        products = [{k:v.strip() for k,v in row.items()} for row in csv.DictReader(f, delimiter=';')]
    with (ROOT/'source_data'/'Storage_Location.csv').open(newline='', encoding='utf-8-sig') as f:
        locations = list(csv.DictReader(f))
    assert all(set(x) == {'Reference','ABCCOD','Sector'} for x in products)
    assert len({p['Reference'] for p in products}) == len(products)
    locations = [x for x in locations if x['z'] == '1']
    assert len({(int(x['x']),int(x['y'])) for x in locations}) == len(locations)
    return products, locations


def create_items(products,counts):
    byclass = {c:sorted((p for p in products if p['ABCCOD']==c),key=lambda x:x['Reference']) for c in 'ABC'}
    chosen = []
    for c, count in counts.items():
        chosen.extend(RNG.sample(byclass[c], count))
    RNG.shuffle(chosen)
    # Toy inventory attributes, not facts from Product.csv.
    ranges = {'A':(4,23,140,390),'B':(4,26,80,240),'C':(3,29,40,155)}
    items = []
    for p in chosen:
        wmin,wmax,vmin,vmax = ranges[p['ABCCOD']]
        items.append({**p, 'weight':RNG.randint(wmin,wmax), 'value':RNG.randint(vmin,vmax)})
    return items


def choose_locations(all_locations, count, layout):
    if layout == 'compact':
        pool = [p for p in all_locations if int(p['x']) <= 320 and int(p['y']) <= 250]
        choice = RNG.sample(pool,count)
    elif layout == 'dispersed':
        bins=[]
        for lo,hi in [(0,212),(270,482),(540,810),(868,1080),(1138,1440)]:
            bins.append([p for p in all_locations if lo <= int(p['y']) <= hi])
        choice=[]
        for i in range(count):
            target=bins[i % len(bins)]
            candidates=[p for p in target if p not in choice]
            choice.append(RNG.choice(candidates))
    elif layout == 'two_clusters':
        low = [p for p in all_locations if int(p['y']) <= 302]
        high = [p for p in all_locations if int(p['y']) >= 1138]
        choice=RNG.sample(low,count//2)+RNG.sample(high,count-count//2)
    else:
        raise ValueError(layout)
    RNG.shuffle(choice)
    assert len(choice)==len({p['originalLocation'] for p in choice})
    return choice


def write_case(prefix, label, items, locations, capacity, manifest, summary):
    assert len(items)==len(locations)
    stem=f'p{prefix:02d}'
    out=ROOT/'KnapsackTestData'
    (out/f'{stem}_c.txt').write_text(f'{capacity}\n',encoding='utf-8')
    (out/f'{stem}_w.txt').write_text(''.join(f"{p['weight']}\n" for p in items),encoding='utf-8')
    (out/f'{stem}_v.txt').write_text(''.join(f"{p['value']}\n" for p in items),encoding='utf-8')
    (ROOT/'signature_data'/f'{stem}_xy.txt').write_text(
        ''.join(f"{p['x']} {p['y']}\n" for p in locations),encoding='utf-8')
    summary.append({'case':stem, 'scenario':label,'n':len(items),'capacity':capacity,
                    'total_item_weight':sum(p['weight'] for p in items),
                    'total_item_value':sum(p['value'] for p in items),
                    'start_x':0,'start_y':0,'return_to_start':'false',
                    'position_dimension':'2D x,y', 'z_level':1})
    for i,(item,loc) in enumerate(zip(items,locations),1):
        manifest.append({'case':stem,'scenario':label,'item_index':i,
            'product_reference':item['Reference'], 'product_abc_class':item['ABCCOD'],
            'product_sector':item['Sector'],'simulated_weight_units':item['weight'],
            'simulated_value_points':item['value'],
            'assigned_storage_location':loc['originalLocation'],
            'source_x':loc['x'],'source_y':loc['y'],'source_z':loc['z'],
            'product_location_link':'SIMULATED (no join key in supplied CSVs)',
            'weight_value_origin':'SIMULATED (not present in supplied Product.csv)'})


def write_csv(path, rows):
    with path.open('w',newline='',encoding='utf-8') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)


def main():
    products, locations=load_sources()
    manifest=[]; summary=[]
    group_a=create_items(products,{'A':4,'B':4,'C':4})
    compact=choose_locations(locations, len(group_a),'compact')
    dispersed=choose_locations(locations, len(group_a),'dispersed')
    capacity_a=round(sum(x['weight'] for x in group_a)*0.52)
    write_case(11,'same-items_compact_warehouse_coordinates',group_a,compact,capacity_a,manifest,summary)
    write_case(12,'same-items_dispersed_warehouse_coordinates',group_a,dispersed,capacity_a,manifest,summary)
    group_b=create_items(products,{'A':6,'B':6,'C':6})
    clustered=choose_locations(locations,len(group_b),'two_clusters')
    capacity_b=round(sum(x['weight'] for x in group_b)*0.57)
    write_case(13,'two_distant_storage_clusters',group_b,clustered,capacity_b,manifest,summary)
    group_c=create_items(products,{'A':8,'B':8,'C':8})
    group_c_locations=choose_locations(locations,len(group_c),'dispersed')
    total_c=sum(x['weight'] for x in group_c)
    write_case(14,'same-layout_low_carry_capacity',group_c,group_c_locations,round(total_c*.40),manifest,summary)
    write_case(15,'same-layout_high_carry_capacity',group_c,group_c_locations,round(total_c*.85),manifest,summary)
    write_csv(ROOT/'signature_data'/'item_manifest.csv',manifest)
    write_csv(ROOT/'signature_data'/'case_summary.csv',summary)
    print('Created cases:')
    for row in summary: print(row)

if __name__=='__main__': main()
