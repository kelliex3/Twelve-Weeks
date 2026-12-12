"""One-button bake for the editor: every object cut out of another map gets this map's light at its place.
python lb_bake.py <map> <job.json> [samples]     job as in lb_prefab.py (add: id, pack, m; hide, move, edit_file: level pieces removed / moved in the editor)
 Objects and changed level pieces that stand near each other are baked together.  The lights near a group are found once and kept (<cache>/<map>/lb/rig-<n>.npz).
 Lines "P <percent> <text>" tell the editor how far it is."""
import os,sys,json,glob,time,subprocess,numpy as np; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import lb_core as C,lb_scene as L,lb_rig as R,lb_prefab as P,lb_sky
NEAR=110.; ROOM=40.
def say(p,t): print('P %d %s'%(p,t),flush=True)
def box(j):
    S,mat=P.pack_scene(j['pack']); M=P.mat34(j['m']); ok=(mat[:,0]>>24)>0; v=P.xf(M,S.V[ok].reshape(-1,3).astype(float)); v=v[np.isfinite(v).all(1)]; return v.min(0),v.max(0)
def groups(B):
    g=[]
    for i in np.argsort([b[0][0] for b in B]):
        lo,hi=B[i]
        for q in g:
            a,b=np.minimum(q['lo'],lo),np.maximum(q['hi'],hi)
            if np.linalg.norm((b-a)[[0,2]])<NEAR: q['lo'],q['hi']=a,b; q['i'].append(int(i)); break
        else: g.append(dict(lo=lo,hi=hi,i=[int(i)]))
    return g
def near_atlases(S,lo,hi,most=10):
    """light pictures with the most surface around the place"""
    n={}
    for i in np.where(S.keep)[0]:
        h=S.M[S.dr['m'][i]]['lm'].get('LightColor')
        if not h: continue
        t=S.V[S.first[i]:S.first[i+1]].astype(float); c=t.mean(1); q=((c>=lo)&(c<=hi)).all(1)
        if q.any(): t=t[q]; n[h]=n.get(h,0)+np.linalg.norm(np.cross(t[:,1]-t[:,0],t[:,2]-t[:,0]),axis=1).sum()/2
    return [h for h,a in sorted(n.items(),key=lambda x:-x[1])[:most] if a>20]
def rig_for(name,S,lo,hi,tick):
    """the lights around a place: kept ones if they were found close by, else found now from ND's own light pictures"""
    D=L.CACHE+name+'/lb/'; os.makedirs(D,exist_ok=True); dm=max(os.path.getmtime(L.CACHE+name+'/map/draws.bin'),os.path.getmtime(D+'mat.bin') if os.path.exists(D+'mat.bin') else 0)     # lights found with older surface colours are found again
    for f in sorted(glob.glob(D+'rig-*.npz')):
        r=dict(np.load(f))
        if 'lo' in r and os.path.getmtime(f)>dm and (lo>=r['lo']+[15,5,15]).all() and (hi<=r['hi']-[15,5,15]).all(): return f,r
    a,b=lo-[ROOM,15,ROOM],hi+[ROOM,25,ROOM]; at=near_atlases(S,a,b)
    if not at: raise RuntimeError('no baked light around the object: move it to a place with light in the level')
    f=D+'rig-%d.npz'%len(glob.glob(D+'rig-*.npz')); r=R.find(name,tuple((lo+hi)/2),atlases=at,box=(a,b),out=f,S=S,tick=tick); r.update(lo=a,hi=b); np.savez(f,**r); return f,r
def run(name,jf,spp=192):
    J=json.load(open(jf)); add=J['add']; hide=[int(i) for i in J.get('hide',[])]; out=L.CACHE+name+'/bake/'; os.makedirs(out,exist_ok=True); say(1,'reading the map')
    S=L.load(name); C.matbake.run(name,S); say(6,'reading the objects')
    E=P.edits(S,J,hide+R.left_out(S,''))
    items=[('a',k,box(j)) for k,j in enumerate(add)]+[('e',i,e[2]) for i,e in E.items()]
    for i in hide:
        v=S.V[S.first[i]:S.first[i+1]].reshape(-1,3)
        if len(v): items.append(('h',i,(v.min(0),v.max(0))))
    G=groups([x[2] for x in items]); first=True
    for k,g in enumerate(G):
        sel=[items[i] for i in g['i']]; p=lambda x: int(8+92*(k+x)/len(G)); say(p(0),'finding the lights of this place')
        try: f,r=rig_for(name,S,g['lo'],g['hi'],lambda x,t:say(p(.6*x),t))
        except RuntimeError:
            if any(x[0]=='a' for x in sel): raise
            say(p(1),'no baked light around a changed level piece, left as it was'); continue
        h=float(np.median(r['holdout'])); say(p(.6),'baking (lights match the original to %.2f stops)'%h); step=[0]
        def log(t): step[0]+=1; say(p(.6+.39*(1-.93**step[0])),t)
        P.run(name,dict(add=[add[x[1]] for x in sel if x[0]=='a'],hide=[x[1] for x in sel if x[0]=='h'],move=J.get('move',[])),spp,rig=r,S=S,clear=first,log=log,E={x[1]:E[x[1]] for x in sel if x[0]=='e'}); first=False
    if first and os.path.isdir(out+'host'):      # nothing baked: no changed light of the map is left from before
        import shutil; shutil.rmtree(out+'host',ignore_errors=True)
    keep={j['id'] for j in add}
    for d in os.listdir(out):
        if os.path.isdir(out+d) and d!='host' and d not in keep:
            import shutil; shutil.rmtree(out+d,ignore_errors=True)
        elif d.endswith('.npz') and d!='host.npz' and d[:-4] not in keep: os.remove(out+d)
    json.dump(J,open(out+'job.json','w'),indent=1); say(100,'done')
if __name__=='__main__':
    if os.environ.get('LB_CHILD'): run(sys.argv[1],sys.argv[2],int(sys.argv[3]) if len(sys.argv)>3 else 192)
    else:   # the graphics card can be reset under us by another program: try once more (the lights found so far are kept).  Not more often: every reset hits all programs on the screen
        for k in range(2):
            p=subprocess.Popen([sys.executable,'-u']+sys.argv,env=dict(os.environ,LB_CHILD='1'),stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True,encoding='utf-8'); import threading; err=[]; th=threading.Thread(target=lambda:err.append(p.stderr.read())); th.start()
            for l in p.stdout: print(l,end='',flush=True)
            p.wait(); th.join()
            if p.returncode==0: break
            gpu=any(x in err[0] for x in ('887a00','8007000e','out of memory'))
            if not gpu or k: sys.stderr.write(err[0]+('\nThe graphics card was reset or ran out of memory twice, so the bake stopped. Nothing was changed. Close other programs that use the graphics card (video editor, recorder, game) and bake again.\n' if gpu else '')); sys.exit(1)
            say(1,'the graphics card was reset, trying once more'); time.sleep(5)
