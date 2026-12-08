"""Bakes an object cut out of another map at its place in this map: its own light pictures and corner light, and what it does to the light around it.
python lb_prefab.py <map> <job.json> [samples]
 job: {"add":[{"id":"a1","pack":"t2r-pf-house-f","m":[12 numbers, rows of the 3x4 pivot-space matrix]}], "hide":[draw numbers of the map]}
      "move":[{"draw":n,"m":[12 numbers, old world -> new world]}], "edit_file": pieces with removed / moved triangles (see edits)
 -> <cache>/<map>/bake/<id>/      model folder for the Game view (like models/<pack>, with this place's light)
    <cache>/<map>/bake/host/      changed light pictures of the map (<hash>.bin)
    <cache>/<map>/bake/<id>.npz , host.npz   the same numbers for the map build (lb_paks.py)"""
import os,sys,json,struct,time,shutil,hashlib,re,numpy as np; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import lb_core as C,lb_scene as L,lb_rig as R,lb_atlas as A,lb_bc as BC
from scipy.spatial import cKDTree
from scipy import ndimage
PLANT=re.compile('plant|grass|tree|bush|ivy|shrub|conifer|moss|foliage|leaf|fern|veg'); LUM=np.array([.2125,.7154,.0721]); NEAR=1.5
def pack_scene(pack):
    """a model folder read like a map, with the colours of its triangles"""
    D=L.CACHE+'lbpack/'+pack; src=L.CACHE+'models/'+pack
    if not os.path.isdir(D+'/map'):
        os.makedirs(D,exist_ok=True); import _winapi; _winapi.CreateJunction(os.path.abspath(src),os.path.abspath(D+'/map'))
    host=next(d for d in sorted(os.listdir(L.CACHE)) if os.path.exists(L.CACHE+d+'/probes.bin') and d!='lbpack')
    for f in os.listdir(L.CACHE+host):
        if f.endswith(('.bin','.dat')) and f!='sky.bin' and not os.path.exists(D+'/'+f): shutil.copy(L.CACHE+host+'/'+f,D+'/'+f)
    S=L.load('lbpack/'+pack); return S,C.matbake.run('lbpack/'+pack,S)
def mat34(m): return np.array(m,float).reshape(3,4)
def xf(M,P): return P@M[:,:3].T+M[:,3]
def xn(M,N): q=N@np.linalg.inv(M[:,:3]); return q/np.maximum(np.linalg.norm(q,axis=1,keepdims=True),1e-9)
def solid(S,mat,M,rx=''):
    """triangles and colour words of an asset at its place (the same clean-up as World)"""
    ok=((mat[:,0]>>24)>0)&np.isfinite(S.V).reshape(len(S.V),9).all(1)
    if rx: ok&=~np.array([bool(re.search(rx,n[0].lower())) for n in S.names])[S.tdraw]
    t=S.V[ok].astype(float); m=mat[ok][:,:4].copy(); met=1-(mat[ok][:,4]&255)/255.
    a=np.stack([((m[:,0]>>(8*k))&255)/255. for k in range(3)],1)**2*met[:,None]; m[:,0]=(m[:,0]&0xff000000)|sum((np.round(np.sqrt(a[:,k])*255).astype('<u4')<<(8*k)) for k in range(3))
    two=np.array([1 if x['cull'] else 0 for x in S.M],'<u4')[S.dr['m'][S.tdraw[ok]]]
    return xf(M,t.reshape(-1,3)).reshape(-1,3,3),m,two
def colour(mat):
    """colour words of map triangles the way World keeps them (metal darkens the colour)"""
    m=mat[:,:4].copy(); met=1-(mat[:,4]&255)/255.
    a=np.stack([((m[:,0]>>(8*k))&255)/255. for k in range(3)],1)**2*met[:,None]; m[:,0]=(m[:,0]&0xff000000)|sum((np.round(np.sqrt(a[:,k])*255).astype('<u4')<<(8*k)) for k in range(3)); return m
def edits(S,J,skip=()):
    """level pieces changed in the editor -> {draw: (world triangles (n,3,3), their triangle numbers in the draw, box of what changed)}
    J['move']: whole pieces moved, [{draw, m}] (m: 12 numbers, old world -> new world);  J['edit_file']: pieces with removed / moved triangles,
    per piece: draw, n, then n times (triangle number, 9 floats world).  A removed triangle is a point (or left out)."""
    E={}; skip=set(int(x) for x in skip)
    def put(i,t,src):
        if i in skip or i>=len(S.dr) or not S.keep[i]: return
        a=S.first[i]; n=int(S.first[i+1]-a)
        if not n: return
        ok=(src>=0)&(src<n); t,src=t[ok],src[ok]; old=S.V[a:a+n].astype(float)
        ch=np.abs(t-old[src]).reshape(len(t),9).max(1)>2e-3 if len(t) else np.zeros(0,bool)
        gone=np.setdiff1d(np.arange(n),src); po=np.concatenate([old[gone].reshape(-1,3),old[src[ch]].reshape(-1,3)]); pn=t[ch].reshape(-1,3); po=po[np.isfinite(po).all(1)]; pn=pn[np.isfinite(pn).all(1)]; p=np.concatenate([po,pn])
        # where it was and where it is now are two places: a piece moved 15 m must not make one 15 m box (that rebaked the whole house)
        if len(p): E[i]=(t.astype(np.float32),src,(p.min(0),p.max(0)),int(len(gone)+ch.sum()),[(q.min(0),q.max(0)) for q in (po,pn) if len(q)])
    for e in J.get('move',[]):
        i=int(e['draw'])
        if i<len(S.dr): a,b=S.first[i],S.first[i+1]; put(i,xf(mat34(e['m']),S.V[a:b].reshape(-1,3).astype(float)).reshape(-1,3,3),np.arange(b-a))
    f=J.get('edit_file')
    if f and os.path.exists(f):
        b=open(f,'rb').read(); p=0; dt=np.dtype([('t','<u4'),('v','<f4',9)])
        while p+8<=len(b):
            i,n=struct.unpack_from('<2I',b,p); p+=8
            if p+40*n>len(b): break
            r=np.frombuffer(b,dt,n,p); p+=40*n; put(int(i),r['v'].reshape(-1,3,3).astype(float),r['t'].astype(np.int64))
    return E
def placed(T,i,mv):
    """texel / corner numbers i at their place before and after the change (pieces in mv moved by its matrix)"""
    t=[T[k][i] for k in ('pos','n','du','dv')]
    if not mv: return t,t,np.zeros(len(i),bool)
    d=T['draw'][i]; u=[x.copy() for x in t]; was=np.zeros(len(i),bool)
    for k,M in mv.items():
        j=d==k
        if j.any(): was|=j; u[0][j]=xf(M,t[0][j]); u[1][j]=xn(M,t[1][j]); u[2][j]=t[2][j]@M[:,:3].T; u[3][j]=t[3][j]@M[:,:3].T
    return t,[x.astype('<f4') for x in u],was
def newhash(*k): return hashlib.sha1('|'.join(str(x) for x in k).encode()).hexdigest()[:16]
def split(E,M,n):
    m=np.einsum('ijk,j->ik',M.astype(float),LUM); D=m/np.maximum(np.linalg.norm(m,axis=1,keepdims=True),1e-9); nd=np.clip((D*n).sum(1),0,1); return E/(nd+.21)[:,None],D
STRUCT=re.compile('roof|wall|wood|brick|plaster|siding|slate|asphalt|concrete|sidewalk|road|ground|floor|stone|cobble|cinder|fence|shingle|carpet|insulation|rubble|board|trim'); SHINY=re.compile('plant|tree|bush|ivy|shrub|foliage|fern|glass|metal|steel|ceramic|marble|window|tile-|tiles-|plastic|chrome|light|lamp')
def rough(S,mat,only=None):
    """median roughness of each material (area weighted) and its area; metal left out"""
    a=np.linalg.norm(np.cross(S.V[:,1]-S.V[:,0],S.V[:,2]-S.V[:,0]),axis=1)/2; w=((mat[:,0]>>24)>0)&((mat[:,4]&255)<60)&np.isfinite(a)&(a>0)
    if only is not None: w&=only
    i=np.where(w)[0]; m=S.dr['m'][S.tdraw[i]]; r=((mat[i,4]>>8)&255)/255.; o={}
    for k in np.unique(m): j=np.where(m==k)[0]; j=j[np.argsort(r[j])]; c=np.cumsum(a[i[j]]); o[int(k)]=(float(r[j[np.searchsorted(c,c[-1]/2)]]),float(c[-1]))
    return o
def matname(D,k):
    for l in open(D+'/%d.txt'%k,encoding='latin1'):
        if l.startswith('N '): return l[2:].split(':')[0].lower().replace('background','')
    return ''
def mid(v):
    v=sorted(v); c=np.cumsum([x[1] for x in v]); return v[int(np.searchsorted(c,c[-1]/2))][0] if v else 0
def dry(S,smat,As,mat,box,dst,log):
    """an object made for rain (walls and roofs shiny as water) in a dry place: its building surfaces get as dull as the ones around it.  'D n' in a material file = n*.1 rougher"""
    c=S.V.mean(1); near=((c>box[0]-60)&(c<box[1]+60)).all(1); host=mid([v for k,v in rough(S,smat,near).items() if STRUCT.search(matname(S.D,k)) and not SHINY.search(matname(S.D,k))])
    R_={k:v for k,v in rough(As,mat).items() if STRUCT.search(matname(dst,k)) and not SHINY.search(matname(dst,k))}; own=mid(list(R_.values()))
    log('roughness: the object %.2f, the place %.2f'%(own,host)); host=min(host,.7)
    if not R_ or own>.38 or host<own+.2: return
    for k,(r,a) in R_.items():
        n=int(np.clip(round((host-r)*10),0,6))
        if n>=2 and r<.4: open(dst+'/%d.txt'%k,'a',newline='\n').write('D %d\n'%n)
def bake_asset(S,W,rig,job,As,mat,out,spp,log):
    """As, mat: the asset; W: the scene with it in.  Writes the model folder and the numbers"""
    M=mat34(job['m']); pack=job['pack']; src=L.CACHE+'models/'+pack; dst=out+job['id']; shutil.rmtree(dst,ignore_errors=True); shutil.copytree(src,dst); res={}; swap={}
    # light pictures
    for h in sorted({m['lm'].get('LightColor') for m in As.M if m['lm'].get('LightColor')}):
        T=C.texels(As,h)
        if T is None: continue
        T['pos']=xf(M,T['pos']).astype('<f4'); T['n']=xn(M,T['n']).astype('<f4'); T['du']=(T['du']@M[:,:3].T).astype('<f4'); T['dv']=(T['dv']@M[:,:3].T).astype('<f4')
        b=R.bake(S,W,rig,[T[k] for k in ('pos','n','du','dv')],spp,aor=1.); ok=b['inv']<.5
        if not ok.any(): continue
        b=A.smooth(T,b,ok); l=A.layers(b,T['n']); lm=next(m['lm'] for m in As.M if m['lm'].get('LightColor')==h); P=A.fill(T['H'],T['W'],T['x'],T['y'],ok,l)
        for k,im,f in zip(('LightDir','LightColor','BaseColor','BentNormal'),P,(98,95,95,98)):
            if k in lm: nh=newhash(out,job['id'],lm[k]); swap[lm[k]]=nh; BC.write(L.TEX+nh+'.bin',im,f); res['tex_'+lm[k]]=np.frombuffer(bytes.fromhex(nh),np.uint8)
        log('%s: light picture %s, %d of %d texels'%(job['id'],h,ok.sum(),len(ok)))
    for k in range(len(As.M)):
        f=dst+'/%d.txt'%k; t=open(f).read(); u=t
        for a,b_ in swap.items(): u=u.replace(a,b_)
        if u!=t: open(f,'w',newline='\n').write(u)
    f=dst+'/arr.txt'
    if os.path.exists(f):
        t=open(f).read(); u=t
        for a,b_ in swap.items(): u=u.replace(a,b_)
        open(f,'w',newline='\n').write(u)
    # corner light
    P=[];N=[];VI=[];PL=[]; dr=As.dr.copy(); ii=[i for i in np.where(As.keep&(As.mode==3))[0]]
    for i in ii:
        w,n,u,ix=L.corners(As,i)
        if n is None: continue
        P.append(xf(M,w)); N.append(xn(M,n)); VI.append((i,len(w))); PL.append(np.full(len(w),bool(PLANT.search(As.names[i][0].lower())) ))
    if P:
        P,N,PL=[np.concatenate(x) for x in (P,N,PL)]; P=np.nan_to_num(P); N=np.nan_to_num(N); z=np.zeros_like(P); b=R.bake(S,W,rig,[P,N,z,z],max(spp,192),aor=1.); E,Mo,inv,sun=b['E'].copy(),b['M'].copy(),b['inv'],b['sun'].copy()
        if PL.any():   # leaves take the light of their brighter side
            q=R.bake(S,W,rig,[P[PL],-N[PL],z[PL],z[PL]],128,aor=1.); s=q['E'].sum(1)>E[PL].sum(1); j=np.where(PL)[0][s]; E[j]=q['E'][s]; Mo[j]=q['M'][s]; sun[PL]=np.maximum(sun[PL],q['sun']); inv=inv.copy(); inv[PL]=np.minimum(inv[PL],q['inv'])
        c,D=split(E,Mo,N); cl=c@LUM; bad=inv>.5
        k0=0
        for i,nv in VI:       # corners inside something: the mean of the good corners of the same piece
            s=slice(k0,k0+nv); g=~bad[s]
            if g.any() and not g.all():
                t=cKDTree(P[s][g]); d,j=t.query(P[s][~g],min(4,g.sum())); j=j.reshape(len(j) if np.ndim(j)>0 else 1,-1); x=cl[s]; y=sun[s]; gi=np.where(g)[0]; x[~g]=x[gi[j]].mean(1); y[~g]=y[gi[j]].mean(1); cl[s]=x; sun[s]=y
            k0+=nv
        v=np.zeros((len(cl),4),'<f4'); v[:,0]=cl*.21; v[:,1]=cl; v[:,2]=sun; geo=bytearray(open(dst+'/geo.bin','rb').read()); geo+=bytes(-len(geo)%16); base=len(geo)//16; geo+=v.tobytes()+bytes(16); open(dst+'/geo.bin','wb').write(geo)
        raw=bytearray(open(dst+'/draws.bin','rb').read()); k0=0
        for i,nv in VI: struct.pack_into('<12I',raw,8+1164*i+12+48*19,base+k0,0,0,nv,*(0,)*8); k0+=nv
        open(dst+'/draws.bin','wb').write(raw); res['vtx']=v[:,:3]; res['vtx_draw']=np.array(VI); log('%s: %d corner points'%(job['id'],len(v)))
    np.savez(out+job['id']+'.npz',**res); open(dst+'/ok','a').close(); return dst
def wsmooth(P,N,V,d,cell=.25):
    """what a change does to the light, averaged over the same surface around it, the wider the farther from the change: light from a change
    metres away changes slowly over a wall, so a spot there is sample noise (dark blotches on a garage wall)"""
    ax=np.argmax(np.abs(N),1); side=ax*2+(N[np.arange(len(N)),ax]>0); key=np.c_[np.floor(P/cell).astype(np.int64),side]
    u,inv,cnt=np.unique(key,axis=0,return_inverse=True,return_counts=True); inv=np.asarray(inv).ravel()
    S_=np.zeros((len(u),V.shape[1])); np.add.at(S_,inv,V); C_=(u[:,:3]+.5)*cell; dc=np.full(len(u),1e9); np.minimum.at(dc,inv,d)
    R=np.clip(.35*dc,cell*.6,1.2); nb=cKDTree(C_).query_ball_point(C_,R); out=np.zeros_like(S_)
    for c,js in enumerate(nb):
        js=np.asarray(js); js=js[u[js,3]==u[c,3]]; out[c]=S_[js].sum(0)/cnt[js].sum()
    return out[inv]
def host(S,mat,rig,W0,W1,boxes,out,spp,log,clear=True,mv=None):
    """what the change does to the map's own light: ours with it / ours without it, times ND's own texels"""
    lo=np.min([b[0] for b in boxes],0); hi=np.max([b[1] for b in boxes],0); res={}; os.makedirs(out+'host',exist_ok=True)
    for f in os.listdir(out+'host') if clear else (): os.remove(out+'host/'+f)
    for h in sorted({m['lm'].get('LightColor') for m in S.M if m['lm'].get('LightColor')}):
        T=C.texels(S,h)
        if T is None: continue
        near=np.zeros(len(T['x']),bool); log('light on the ground around it')
        for a,b in boxes: r=np.clip(np.linalg.norm(b-a)*NEAR,4,16); d=np.maximum(np.maximum(a-T['pos'],T['pos']-b),0); near|=np.linalg.norm(d,axis=1)<r
        i=np.where(near)[0]
        if not len(i): continue
        # cheap look first: which texels change at all
        t0,t1,_=placed(T,i,mv); q=[R.bake(S,w,rig,t,32,aor=1.,bounce=1) for w,t in ((W0,t0),(W1,t1))]; df=np.abs(q[1]['E']-q[0]['E']).max(1)>.06*np.maximum(q[0]['E'],q[1]['E']).max(1)+1e-5; df|=np.abs(q[1]['sun']-q[0]['sun'])>.02; df|=np.abs(q[1]['open']-q[0]['open'])>.02
        if df.sum()<16: continue
        m=np.zeros((T['H'],T['W']),bool); m[T['y'][i[df]],T['x'][i[df]]]=True; m=ndimage.binary_dilation(ndimage.binary_opening(m,iterations=1)|(ndimage.uniform_filter(m.astype(np.float32),5)>.3),iterations=3); i=i[m[T['y'][i],T['x'][i]]]
        if len(i)<16: continue
        # two independent halves a side: where their two answers for the change disagree it is sample noise (dim rooms lit through a small gap), kept as ND
        t0,t1,mvd=placed(T,i,mv); hs=max(spp//2,16); pa=[R.bake(S,W,rig,t,hs,aor=1.,seed=sd) for sd in (1,2) for W,t in ((W0,t0),(W1,t1))]
        lgh=[np.log2((pa[k+1]['E'].mean(1)+5e-4)/(pa[k]['E'].mean(1)+5e-4)) for k in (0,2)]; b0,b1=[{k_:(v_+pa[j+2][k_])/2 if k_!='nan' else v_+pa[j+2][k_] for k_,v_ in pa[j].items()} for j in (0,1)]
        s={k:T[k][i] for k in ('x','y','pos','n','size')}; s.update(W=T['W'],H=T['H']); ok=(b0['inv']<.5)&(b1['inv']<.5); was=b0['inv']>=.5
        b0=A.smooth(s,b0,ok); b1=A.smooth(s,b1,ok); nd=C.nd(S,h); x,y=s['x'],s['y']; f=.0005; g=np.clip((b1['E']+f)/(b0['E']+f),0,8); lm=next(m['lm'] for m in S.M if m['lm'].get('LightColor')==h)
        E0,_,_=C.irr(nd,x,y,s['n']); l1=A.layers(b1,s['n']); inb=np.zeros(len(x),bool); P_=s['pos']
        for a_,b_ in boxes: inb|=((P_>=a_-.3)&(P_<=b_+.3)).all(1)
        was&=inb&(b1['inv']<.2)
        # really buried only where ND's own texel is black too: grass poking through a wall makes the inside face look buried to us, though ND lit it
        le=np.log2(E0.mean(1)+1e-5); rf=np.zeros((T['H'],T['W']),np.float32); rn=np.zeros_like(rf); rf[y[~was],x[~was]]=le[~was]; rn[y[~was],x[~was]]=1
        rf=ndimage.uniform_filter(rf,9); rn=ndimage.uniform_filter(rn,9); ref=np.where(rn[y,x]>1e-3,rf[y,x]/np.maximum(rn[y,x],1e-3),-99); was&=le<ref-2; dark=was.copy()     # uncovered = buried before, free after AND under a changed piece: a texel touching other geometry flips at random     # was buried under the piece: ours alone.  NOT where ND is only darker than ours: indoors ours leaks sun
        dark|=mvd     # a moved piece: our light alone at its new place 
        dark&=b1['inv']<.5
        g=np.clip(g,.25,4); w=np.clip((np.abs(np.log2(np.maximum(g.mean(1),1e-3)))-.12)/.25,0,1)     # changes under ~0.12 stop are sample noise, kept as ND
        sg=np.zeros((T['H'],T['W']),np.float32); sg[y,x]=((lgh[0]-lgh[1])/2)**2; cv=np.zeros_like(sg); cv[y,x]=1; sg=np.sqrt(ndimage.uniform_filter(sg,5)/np.maximum(ndimage.uniform_filter(cv,5),1e-3))[y,x]     # noise of the change, from the texels around
        sig=np.clip((np.abs(lgh[0]+lgh[1])/2/np.maximum(sg,.03)-2)/2,0,1); w=w*sig; log('around: %s, %d texels change less than their own noise, kept as ND'%(h,int((sig<.5).sum())))
        # only where our own light before the change matches ND's: indoors ours leaks sun and its before / after ratio is noise (a garage)
        fit=np.abs(np.log2((b0['E'].mean(1)+.002)/(E0.mean(1)+.002))); fm=np.zeros((T['H'],T['W']),np.float32); fm[y,x]=np.clip(1.6-fit,0,1); fm=ndimage.uniform_filter(fm,5); trust=fm[y,x]
        # where ours does not match ND (trust low) the ratio is not usable, but what the change adds or takes is: ND + (ours after - ours before), scaled to ND's level
        # from the texels around that the change leaves alone.  Only close to a changed piece and over 1/4 stop: the shadow of a moved fence on the wall
        lr=np.log2((E0.mean(1)+.002)/(b0['E'].mean(1)+.002)); q_=(w<.01)&ok; nm=np.zeros((T['H'],T['W']),np.float32); dn=np.zeros_like(nm); nm[y[q_],x[q_]]=lr[q_]; dn[y[q_],x[q_]]=1
        nm=ndimage.uniform_filter(nm,41); dn=ndimage.uniform_filter(dn,41); kl=np.where(dn[y,x]>1e-3,nm[y,x]/np.maximum(dn[y,x],1e-3),np.median(lr[q_]) if q_.any() else 0); kl=2**np.clip(kl,-3,3)
        go=np.clip(1+kl[:,None]*(b1['E']-b0['E'])/np.maximum(E0,1e-4),.25,4); cl=np.zeros(len(x),bool)
        for a_,b_ in boxes: cl|=(np.maximum(np.maximum(a_-P_,P_-b_),0)**2).sum(1)<4
        wo=np.clip((np.abs(np.log2(np.maximum(g.mean(1),1e-3)))-.25)/.25,0,1)*cl*(1-trust)*sig; go=1+(go-1)*wo[:,None]
        w=(w*trust)[:,None]; g=(1+(g-1)*w)*go; w=np.maximum(w,wo[:,None]); dd=np.full(len(P_),1e9)
        for a_,b_ in boxes: dd=np.minimum(dd,np.linalg.norm(np.maximum(np.maximum(a_-P_,P_-b_),0),axis=1))
        lg=np.log2(np.clip(g,1/16,16)); sm=ok&~dark; t_=np.clip(dd-.5,0,1)[:,None]     # far from the change its light changes slowly: the change averaged over the surface around (a spot there is sample noise)
        if sm.sum()>16: lg[sm]=lg[sm]*(1-t_[sm])+wsmooth(P_[sm],s['n'][sm],lg[sm],dd[sm])*t_[sm]
        g=2**lg; log('around: %s, %d texels near a change take ours after - before (ours does not match ND there)'%(h,int((wo>.5).sum()))); log('around: %s, %d of %d texels trusted (ours matches ND within a stop)'%(h,int((trust>.5).sum()),len(trust)))
        D0=nd['LightDir'][y,x].astype(float)/255; m0,m1=[np.einsum('ijk,j->ik',b['M'].astype(float),LUM) for b in (b0,b1)]; k=lambda v:v/np.maximum(np.linalg.norm(v,axis=1,keepdims=True),1e-9)
        Rm=np.repeat(np.eye(3)[None],len(i),0)     # a moved piece keeps ND's light, turned with it, times what the move does
        for q_,M_ in (mv or {}).items(): Rm[T['draw'][i]==q_]=M_[:,:3]
        L0=np.linalg.norm(D0[:,:3]*2-1,axis=1,keepdims=True); D=k(np.einsum('nij,nj->ni',Rm,k(D0[:,:3]*2-1)))+(k(m1)-k(m0))*w; D=k(D)*L0     # ND's length kept: a short vector = light from all around (making it 1 lit from a random side: black blocks)
        sn=np.clip(D0[:,3]*np.where(b0['sun']>.02,b1['sun']/np.maximum(b0['sun'],.02),1),0,1); sn=np.where((b0['sun']<.02)&(b1['sun']>.1),b1['sun'],sn); sn=D0[:,3]+(sn-D0[:,3])*w[:,0]     # sun seen: only where trusted, like the light
        new={'LightDir':np.c_[D*.5+.5,sn],'LightColor':nd['LightColor'][y,x]*g,'BaseColor':nd['BaseColor'][y,x]*g}
        if nd.get('BentNormal') is not None: bn=nd['BentNormal'][y,x].astype(float)/255; v=k(k(np.einsum('nij,nj->ni',Rm,k(bn[:,:3]*2-1)))+(k(b1['bent'])-k(b0['bent']))*w)*np.linalg.norm(bn[:,:3]*2-1,axis=1,keepdims=True); new['BentNormal']=np.c_[v*.5+.5,bn[:,3]+(np.clip(1-(1-bn[:,3])*np.clip((b1['open']+.02)/(b0['open']+.02),0,4),0,1)-bn[:,3])*w[:,0]]
        for j,c in enumerate(('LightDir','LightColor','BaseColor','BentNormal')):
            if c in new:
                v_=l1[j][dark].astype(np.float64)
                if c in ('LightColor','BaseColor'): v_=v_*np.where(mvd[dark],1,kl[dark])[:,None]     # uncovered: ours at ND's level around (ours indoors is darker than ND)
                new[c][dark]=v_
        if os.environ.get('LB_DBG'): os.makedirs(os.path.dirname(out.rstrip('/'))+'/lbdbg',exist_ok=True); np.savez(os.path.dirname(out.rstrip('/'))+'/lbdbg/'+h+'.npz',pos=P_,n=s['n'],E0=E0,b0=b0['E'],b1=b1['E'],s0=b0['sun'],s1=b1['sun'],g=g,w=w[:,0],wo=wo,trust=trust,sig=sig,dark=dark,ok=ok,go=go,kl=kl)
        same=(w[:,0]<.01)&(np.abs(lg).max(1)<.02)&~dark&~mvd; log('around: %s, ours alone %d (uncovered %d, moved %d), ratio %d, kept as ND %d'%(h,int(dark.sum()),int(was.sum()),int(mvd.sum()),int((~same&~dark).sum()),int(same.sum())))     # nothing to change here: ND's texel exactly, its block keeps its bytes
        for c,v in new.items():
            if c not in lm: continue
            v=v.astype(np.float32); kp=~(ok|dark)|same; v[kp]=nd[c][y,x][kp]/(255. if c in ('LightDir','BentNormal') else 1); im=nd[c].astype(np.float32)/(255. if c in ('LightDir','BentNormal') else 1); im[y,x]=v; ch=np.zeros((T['H'],T['W']),bool); ch[y[~kp],x[~kp]]=True; q=out+'host/'+lm[c]+'.bin'; BC.patch(q if os.path.exists(q) else L.TEX+lm[c]+'.bin',q,im,ch)
        res['idx_'+h]=np.stack([x,y],1); log('around: %s, %d texels change%s'%(h,len(i),', %d bad'%(b0['nan']+b1['nan']) if b0['nan']+b1['nan'] else ''))
    if not clear and os.path.exists(out+'host.npz'):     # earlier groups of the same bake: their texels stay (a texel baked twice: the later one)
        z=dict(np.load(out+'host.npz'))
        for kk,v in z.items(): res[kk]=np.unique(np.concatenate([v,res[kk]]),axis=0) if kk in res else v
    np.savez(out+'host.npz',**res)
def moved_(mv,i): return bool(mv) and i in mv and np.abs(np.asarray(mv[i],float).reshape(3,4)-np.eye(3,4)).max()>1e-3
def host_vtx(S,W0,W1,rig,boxes,out,spp,log,clear=True,mv=None):
    """the same for pieces lit per corner point (grass, props): vtx.bin = draw, count, 4 numbers a point"""
    P=[];N=[];V=[];PL=[];DR=[];k=0
    for i in np.where(S.keep&(S.mode==3)&(S.place[:,0]!=0xffffffff))[0]:
        t=S.V[S.first[i]:S.first[i+1]].reshape(-1,3)
        if not len(t): continue
        lo,hi=t.min(0),t.max(0)
        if not any(np.linalg.norm(np.maximum(np.maximum(a-hi,lo-b),0))<np.clip(np.linalg.norm(b-a)*.7,4,25) for a,b in boxes): continue
        w,n,u,ix=L.corners(S,i); a=S.G.stream(S.dr[i]['tab'].tobytes()[19*48:20*48])
        if n is None or a is None or len(a)<len(w) or not len(w): continue
        P.append(w); N.append(n); V.append((i,len(w),a[:len(w),:3])); PL.append(np.full(len(w),bool(PLANT.search(S.names[i][0].lower())))); DR.append(np.full(len(w),i))
    f=open(out+'host/vtx.bin','wb' if clear else 'ab'); cnt=0
    if P:
        P,N,PL,DR=[np.concatenate(x) for x in (P,N,PL,DR)]; P=np.nan_to_num(P).astype(np.float32); N=np.nan_to_num(N).astype(np.float32); z=np.zeros_like(P); r=[]
        _,(P1,N1,_,_),_=placed(dict(pos=P,n=N,du=z,dv=z,draw=DR),np.arange(len(P)),mv)
        for q,w,p_,n_ in ((0,W0,P,N),(1,W1,P1,N1)):
            b=R.bake(S,w,rig,[p_,n_,z,z],spp,aor=1.); e=b['E']@LUM
            if PL.any(): c=R.bake(S,w,rig,[p_[PL],-n_[PL],z[PL],z[PL]],spp,aor=1.); e[PL]+=c['E']@LUM
            r.append((e,b['sun'],b['inv']))
        (e0,s0,i0),(e1,s1,i1)=r; AA=np.concatenate([a_ for _,_,a_ in V]); MV=np.concatenate([np.full(n_,moved_(mv,i_)) for i_,n_,_ in V]); sg=np.where(s0>.02,np.clip(s1/np.maximum(s0,.02),0,1),1); k=0
        # 128 samples a corner: one corner's after / before swings 0..4 (fence laid flat).  Average the stops over the corner's neighbours on the same side
        ok_=(i0<.5)&(i1<.5); lg=np.log2((e1+5e-4)/(e0+5e-4)); g=np.ones(len(P))
        for d_ in np.unique(DR):
            j=np.where(DR==d_)[0]; tr=cKDTree(P1[j]); kk=min(12,len(j)); _,nb=tr.query(P1[j],kk); nb=nb.reshape(len(j),kk)
            wt=(ok_[j][nb]&((N1[j][nb]*N1[j][:,None]).sum(2)>.5)).astype(float); s_=(wt*lg[j][nb]).sum(1)/np.maximum(wt.sum(1),1e-9)
            s_=np.where(wt.sum(1)>=3,s_,0); s_=np.sign(s_)*np.maximum(np.abs(s_)-.1,0); g[j]=2**np.clip(s_,-3,3)
        for i,n,a in V:
            q=g[k:k+n]; sq=sg[k:k+n]; k+=n
            if (np.abs(np.log2(np.maximum(q,1e-3)))>.05).mean()<.02 and (sq<.95).mean()<.02 and not moved_(mv,i): continue
            v=np.zeros((n,4),'<f4'); v[:,:2]=a[:,:2]*q[:,None]; v[:,2]=a[:,2]*sq
            if moved_(mv,i):     # a moved piece: ND's corner light belongs to where it stood (its old shadows would move with it).  Our light at the new place, smoothed over same-side neighbours, at ND's level for this piece
                j=np.arange(k-n,k); tr=cKDTree(P1[j]); kk=min(12,n); _,nb=tr.query(P1[j],kk); nb=nb.reshape(n,kk); wt=((N1[j][nb]*N1[j][:,None]).sum(2)>.5)&ok_[j][nb]
                av=lambda e:np.where(wt.sum(1)>0,(wt*e[j][nb]).sum(1)/np.maximum(wt.sum(1),1),e[j]); m0,m1,u0,u1=av(e0),av(e1),av(s0),av(s1)
                c_=P1[j].mean(0); r_=np.linalg.norm(P1[j]-c_,axis=1).max()+4; nbr=np.where((np.linalg.norm(P-c_,axis=1)<r_)&~MV&ok_&(e0>1e-3))[0]     # ND's level from the unmoved pieces around the new place (the old place may sit in a shadow ours does not have)
                if len(nbr)<30: nbr=np.where(~MV&ok_&(e0>1e-3))[0]
                kl=np.median(AA[nbr,:2]/e0[nbr,None],0) if len(nbr) else np.ones(2); v[:,:2]=m1[:,None]*kl[None]
                sn=nbr[s0[nbr]>.1]; ks=float(np.clip(np.median(AA[sn,2]/s0[sn]),0,4)) if len(sn)>=10 else 1.; v[:,2]=np.clip(u1*ks,0,1)
            f.write(struct.pack('<2I',i,n)+v.tobytes()); cnt+=1
    f.close(); log('around: %d pieces lit per corner point change'%cnt)
def run(name,jf,spp=256,log=lambda t:print(t,flush=True),rig=None,S=None,clear=True,E=None):
    t0=time.time(); J=jf if isinstance(jf,dict) else json.load(open(jf)); out=L.CACHE+name+'/bake/'; os.makedirs(out,exist_ok=True); S=S or L.load(name); mat=C.matbake.run(name,S); rig=rig or R.load(name); rx=str(rig['drop']) if 'drop' in rig else ''; sp=R.left_out(S,rx); hide=list(J.get('hide',[])); add=[]; two=[]; As={}; boxes=[]
    for j in J['add']:
        if j['pack'] not in As: As[j['pack']]=pack_scene(j['pack'])
        t,m,tw=solid(*As[j['pack']],mat34(j['m']),rx); add.append((t,m)); two.append(tw); boxes.append((t.reshape(-1,3).min(0),t.reshape(-1,3).max(0)))
    for i in hide:
        v=S.V[S.first[i]:S.first[i+1]].reshape(-1,3)
        if len(v): boxes.append((v.min(0),v.max(0)))
    E={i:e for i,e in (edits(S,J,sp+hide) if E is None else E).items() if i not in set(sp)}; cull=np.array([1 if x['cull'] else 0 for x in S.M],'<u4')
    for i,(t,src,bx,nc,bxs) in E.items():     # level pieces removed / moved in the editor: the changed scene has them as they are now
        r=S.first[i]+src; ok=(mat[r,0]>>24)>0; add.append((t[ok],colour(mat[r[ok]]))); two.append(np.full(ok.sum(),cull[S.dr['m'][i]],'<u4')); boxes.extend(bxs); log('level piece %d (%s): %d triangles changed'%(i,S.names[i][0],nc))
    mv={int(e['draw']):mat34(e['m']) for e in J.get('move',[]) if int(e['draw']) in E}
    W0=C.World(S,mat,drop=sp); W1=C.World(S,mat,drop=sp+hide+list(E),add=add); W1.two=np.concatenate(two) if two else None; keep=dict(dst=[]); log('scene ready, %.0f s'%(time.time()-t0))
    for j,bx in zip(J['add'],boxes): keep['dst'].append(bake_asset(S,W1,rig,j,*As[j['pack']],out,spp,log)); dry(S,mat,*As[j['pack']],bx,keep['dst'][-1]+'/',log); log('%s done, %.0f s'%(j['id'],time.time()-t0))
    if J.get('around',True) and boxes: (host(S,mat,rig,W0,W1,boxes,out,spp,log,clear,mv),host_vtx(S,W0,W1,rig,boxes,out,128,log,clear,mv))
    json.dump(J,open(out+'job.json','w'),indent=1); log('done, %.0f s'%(time.time()-t0)); return out
if __name__=='__main__': run(sys.argv[1],sys.argv[2],int(sys.argv[3]) if len(sys.argv)>3 else 256)
