"""Identify changed compiler declarations and all callers that need proof review."""
import argparse
import collections
import copy
import json
from pathlib import Path

from bootstrap import expand
import correspondence as wire


def graph(raw):
    m=wire.Reconstruction(expand(raw))
    by_id={v.hex():k for k,v in m.ids.items()}
    local={}
    calls={}
    for name,decl in m.nodes.items():
        d=copy.deepcopy(decl)
        d.pop('node_id',None)
        targets=set()
        for i in wire.instructions(d):
            if i[1]=='call_self':
                i[1:2]=['call','@self']
            if i[1]=='call':
                ref=i[2]
                n=by_id[ref[1:].lower()] if ref.startswith('#') else ref[1:]
                if n=='self':
                    n=name
                targets.add(n)
                i[2]='@'+n
        local[name]=wire.show(d)
        calls[name]=targets
    return m,local,calls


def impact(before,after):
    a,x,ga=graph(before)
    b,y,gb=graph(after)
    shared=x.keys() & y.keys()
    changed={n for n in shared if x[n]!=y[n]}
    added=y.keys()-x.keys()
    removed=x.keys()-y.keys()
    parents=collections.defaultdict(set)
    for g in (ga,gb):
        for caller,targets in g.items():
            for target in targets:
                parents[target].add(caller)
    direct=changed|added|removed
    affected=set(direct)
    todo=list(direct)
    while todo:
        for parent in parents[todo.pop()]:
            if parent not in affected:
                affected.add(parent)
                todo.append(parent)
    identity={n for n in shared if a.ids[n]!=b.ids[n]}
    aliases={n for n in a.aliases.keys()|b.aliases.keys() if a.aliases.get(n)!=b.aliases.get(n)}
    out={'added':added,'removed':removed,'direct_changes':changed,
         'transitive_callers':affected-direct,'changed_ids':identity,
         'alias_targets_to_review':aliases,'unaffected_by_call_graph':shared-affected-identity}
    return {'before_sha256':wire.sha(before).hex(),'after_sha256':wire.sha(after).hex(),
            **{k:sorted(v) for k,v in out.items()},'proofs_automatically_transferred':[],
            'obligations':['Recheck all direct changes and their callers, including contracts and recursive groups.',
                           'Recheck offsets, pool indices, linking, alias targets and the complete output for each build.',
                           'Review VM, host, external specification and rulebook changes independently of the guest graph.',
                           'A stable declaration is only a candidate for proof reuse. Check assumptions and transcriptions again.']}


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('before',type=Path)
    p.add_argument('after',type=Path)
    args=p.parse_args()
    print(json.dumps(impact(args.before.read_bytes(),args.after.read_bytes()),indent=2))
