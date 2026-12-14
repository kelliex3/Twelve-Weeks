"""every level of a map that holds no geometry (reflection pictures, sky, render settings): unpacked from the game archives, read only"""
import sys,os,json,glob; import gvpaths as GP
import editor_geometry as EG
D=GP.CACHE+'lightpaks/'
def levels(G):
    """[{'level': name, 'in': geometry is in the folder}] of the whole map.  A campaign part has no _levels.json: its list is the level set named in part.json"""
    G=G.replace(chr(92),'/').rstrip('/'); f=G+'/_levels.json'
    if os.path.exists(f): return json.load(open(f,encoding='utf-8'))['levels']
    f=os.path.dirname(G)+'/part.json'
    if not os.path.exists(f): return []
    lst=[GP.EDITOR+'resources/sp-campaign.json']+sorted(glob.glob(GP.EDITOR+'build-*/resources/sp-campaign.json'),key=os.path.getmtime,reverse=True); lst=[x for x in lst if os.path.exists(x)]
    if not lst: print('no sp-campaign.json: no sky and no light settings for this part'); return []
    lv=json.load(open(lst[0],encoding='utf-8'))['sets'].get(json.load(open(f,encoding='utf-8-sig'))['set'],[]); have={x.lower() for x in os.listdir(G)}
    far=lambda n: any(n.endswith(s) and n[:-len(s)] in lv for s in ('-low','-mid','-wide'))      # a copy for far away: nothing in it the full level lacks
    lv=sorted(lv,key=lambda n:n.startswith(('sky-outskirts','sky-gl-')))      # shared skies many parts load along with their own: the part's own sky first (sky.py takes the first)
    return [{'level':n,'in':n.lower()+'.pak' in have or far(n)} for n in lv]
def get(G):
    L=levels(G)
    if not L: return []
    idx=EG.index(); os.makedirs(D,exist_ok=True); out=[]; op={}
    for l in L:
        n=l['level']
        if l['in'] or n not in idx or 'audio' in n: continue
        a,path,size=idx[n]; o=D+n+'.pak'
        if not(os.path.exists(o) and os.path.getsize(o)==size):
            if a not in op: op[a]=EG.open_files(os.path.join(EG.MAIN,a))
            b=EG.extract(*op[a],path); open(o,'wb').write(b)
        out.append(o)
    return out
if __name__=='__main__':
    import ndpak
    for m in sys.argv[1:]:
        for p in get(GP.REPO+'maps-edit/%s/geometry/'%m):
            q=ndpak.Pak(p); n=[q.u32(i[3]+0x38) for i in q.items if i[1]=='SPECULAR_CUBEMAPSET']; print(m,os.path.basename(p),os.path.getsize(p),n,sorted({i[1] for i in q.items})[:14])
