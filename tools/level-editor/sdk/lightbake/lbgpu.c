// Compute + inline ray tracing on D3D12, driven from Python (lbgpu.py).  All data are plain buffers, so there are no descriptor heaps.
// gcc -O2 -s -shared -o lbgpu.dll lbgpu.c -ld3d12 -ldxgi -ldxguid
#define WIDL_C_INLINE_WRAPPERS
#define COBJMACROS
#define INITGUID
#include <windows.h>
#include <d3d12.h>
#include <dxgi1_4.h>
#include <stdio.h>
#include <stdlib.h>
typedef unsigned char u8;typedef unsigned u32;typedef unsigned long long u64;
#define X __declspec(dllexport)
#define NB 4096
#define NU 14
static ID3D12Device5*dev;static ID3D12CommandQueue*cq;static ID3D12Fence*fe;static u64 fv;static HANDLE ev;static ID3D12CommandAllocator*ca;static ID3D12GraphicsCommandList4*cl;
static ID3D12RootSignature*rs;static ID3D12Resource*B[NB];static u64 BS[NB];static u32 nb=1;static ID3D12PipelineState*P[256];static u32 np=1;static char err[300];typedef struct{ID3D12Resource*tl,**bl;u32 n;}SCN;static SCN SC[64];
static HRESULT bad(const char*w,HRESULT h){sprintf(err,"%s %08lx",w,(unsigned long)h);if(dev){HRESULT r=ID3D12Device5_GetDeviceRemovedReason(dev);if(FAILED(r))sprintf(err+strlen(err)," removed %08lx",(unsigned long)r);}return h;}
#define CK(x) do{HRESULT h_=(x);if(FAILED(h_)){bad(#x,h_);return -1;}}while(0)
X const char*lb_err(void){return err;}
static int run(void){CK(ID3D12GraphicsCommandList4_Close(cl));ID3D12CommandList*l=(void*)cl;ID3D12CommandQueue_ExecuteCommandLists(cq,1,&l);ID3D12CommandQueue_Signal(cq,fe,++fv);if(ID3D12Fence_GetCompletedValue(fe)<fv){ID3D12Fence_SetEventOnCompletion(fe,fv,ev);if(WaitForSingleObject(ev,60000)){sprintf(err,"timeout");return -1;}}CK(ID3D12Device5_GetDeviceRemovedReason(dev));ID3D12CommandAllocator_Reset(ca);ID3D12GraphicsCommandList4_Reset(cl,ca,0);return 0;}
static ID3D12Resource*mk(u64 n,int type,u32 fl,u32 st){D3D12_HEAP_PROPERTIES hp={type};D3D12_RESOURCE_DESC d;memset(&d,0,sizeof d);d.Dimension=1;d.Width=n<256?256:n;d.Height=1;d.DepthOrArraySize=1;d.MipLevels=1;d.SampleDesc.Count=1;d.Layout=1;d.Flags=fl;ID3D12Resource*r=0;HRESULT h=ID3D12Device5_CreateCommittedResource(dev,&hp,0,&d,st,0,&IID_ID3D12Resource,(void**)&r);if(FAILED(h))bad("memory",h);return r;}
X int lb_init(void){if(dev)return 0;IDXGIFactory4*f=0;CK(CreateDXGIFactory1(&IID_IDXGIFactory4,(void**)&f));IDXGIAdapter1*a=0;if(getenv("LB_WARP"))IDXGIFactory4_EnumWarpAdapter(f,&IID_IDXGIAdapter1,(void**)&a);else IDXGIFactory4_EnumAdapters1(f,0,&a);ID3D12Device*d0=0;CK(D3D12CreateDevice((IUnknown*)a,D3D_FEATURE_LEVEL_12_0,&IID_ID3D12Device,(void**)&d0));CK(ID3D12Device_QueryInterface(d0,&IID_ID3D12Device5,(void**)&dev));
 D3D12_FEATURE_DATA_D3D12_OPTIONS5 o;memset(&o,0,sizeof o);ID3D12Device5_CheckFeatureSupport(dev,D3D12_FEATURE_D3D12_OPTIONS5,&o,sizeof o);if(o.RaytracingTier<11){sprintf(err,"no inline ray tracing (tier %d)",o.RaytracingTier);return -1;}
 D3D12_COMMAND_QUEUE_DESC q={D3D12_COMMAND_LIST_TYPE_COMPUTE,0,0,0};CK(ID3D12Device5_CreateCommandQueue(dev,&q,&IID_ID3D12CommandQueue,(void**)&cq));CK(ID3D12Device5_CreateCommandAllocator(dev,2,&IID_ID3D12CommandAllocator,(void**)&ca));CK(ID3D12Device5_CreateCommandList(dev,0,2,ca,0,&IID_ID3D12GraphicsCommandList4,(void**)&cl));CK(ID3D12Device5_CreateFence(dev,0,0,&IID_ID3D12Fence,(void**)&fe));ev=CreateEventA(0,0,0,0);
 D3D12_ROOT_PARAMETER p[2+NU];memset(p,0,sizeof p);p[0].ParameterType=1;p[0].Constants.Num32BitValues=32;p[1].ParameterType=3;for(int i=0;i<NU;i++){p[2+i].ParameterType=4;p[2+i].Descriptor.ShaderRegister=i;}
 D3D12_ROOT_SIGNATURE_DESC d={2+NU,p,0,0,0};ID3DBlob*b=0,*e=0;CK(D3D12SerializeRootSignature(&d,1,&b,&e));CK(ID3D12Device5_CreateRootSignature(dev,0,ID3D10Blob_GetBufferPointer(b),ID3D10Blob_GetBufferSize(b),&IID_ID3D12RootSignature,(void**)&rs));return 0;}
X u64 lb_free_mem(void){IDXGIFactory4*f=0;CreateDXGIFactory1(&IID_IDXGIFactory4,(void**)&f);IDXGIAdapter1*a=0;IDXGIFactory4_EnumAdapters1(f,0,&a);IDXGIAdapter3*a3=0;DXGI_QUERY_VIDEO_MEMORY_INFO v={0};IDXGIAdapter1_QueryInterface(a,&IID_IDXGIAdapter3,(void**)&a3);IDXGIAdapter3_QueryVideoMemoryInfo(a3,0,0,&v);return v.Budget>v.CurrentUsage?v.Budget-v.CurrentUsage:0;}
X int lb_buf(u64 n){u32 i;for(i=1;i<nb;i++)if(!B[i])break;if(i==nb){if(nb>=NB)return -1;nb++;}B[i]=mk(n,1,4,D3D12_RESOURCE_STATE_COMMON);BS[i]=n;return B[i]?(int)i:-1;}
X void lb_drop(int i){if(i>0&&B[i]){ID3D12Resource_Release(B[i]);B[i]=0;}}
X int lb_write(int i,u64 off,const void*p,u64 n){u64 cap=64u<<20;if(n<cap)cap=n;ID3D12Resource*u=mk(cap,2,0,D3D12_RESOURCE_STATE_GENERIC_READ);if(!u)return -1;u8*m;CK(ID3D12Resource_Map(u,0,0,(void**)&m));for(u64 d=0;d<n;d+=cap){u64 k=n-d<cap?n-d:cap;memcpy(m,(u8*)p+d,k);ID3D12GraphicsCommandList4_CopyBufferRegion(cl,B[i],off+d,u,0,k);if(run())return -1;}ID3D12Resource_Release(u);return 0;}
X int lb_read(int i,u64 off,void*p,u64 n){u64 cap=64u<<20;if(n<cap)cap=n;ID3D12Resource*u=mk(cap,3,0,D3D12_RESOURCE_STATE_COPY_DEST);if(!u)return -1;u8*m;CK(ID3D12Resource_Map(u,0,0,(void**)&m));for(u64 d=0;d<n;d+=cap){u64 k=n-d<cap?n-d:cap;ID3D12GraphicsCommandList4_CopyBufferRegion(cl,u,0,B[i],off+d,k);if(run())return -1;memcpy((u8*)p+d,m,k);}ID3D12Resource_Release(u);return 0;}
X int lb_shader(const void*b,u64 n){D3D12_COMPUTE_PIPELINE_STATE_DESC g;memset(&g,0,sizeof g);g.pRootSignature=rs;g.CS.pShaderBytecode=b;g.CS.BytecodeLength=n;if(np>=256)return -1;CK(ID3D12Device5_CreateComputePipelineState(dev,&g,&IID_ID3D12PipelineState,(void**)&P[np]));return np++;}
X void lb_scene_drop(int i){if(i<=0||i>=64||!SC[i].tl)return;ID3D12Resource_Release(SC[i].tl);for(u32 k=0;k<SC[i].n;k++)if(SC[i].bl[k])ID3D12Resource_Release(SC[i].bl[k]);free(SC[i].bl);memset(&SC[i],0,sizeof SC[i]);}
// one range of triangles -> its own structure, built and made compact in jobs of its own: all of a big map in one job takes so long that Windows resets the card
static ID3D12Resource*blas(int vb,const u32*r,u64*total){
 D3D12_RAYTRACING_GEOMETRY_DESC g;memset(&g,0,sizeof g);g.Flags=r[2]?1:2;g.Triangles.VertexFormat=DXGI_FORMAT_R32G32B32_FLOAT;g.Triangles.VertexCount=3*r[1];g.Triangles.VertexBuffer.StartAddress=ID3D12Resource_GetGPUVirtualAddress(B[vb])+36ull*r[0];g.Triangles.VertexBuffer.StrideInBytes=12;
 D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS in;memset(&in,0,sizeof in);in.Type=1;in.Flags=4|2;in.NumDescs=1;in.pGeometryDescs=&g;D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO pi;ID3D12Device5_GetRaytracingAccelerationStructurePrebuildInfo(dev,&in,&pi);
 ID3D12Resource*bl=mk(pi.ResultDataMaxSizeInBytes,1,4,D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE),*sc=mk(pi.ScratchDataSizeInBytes,1,4,D3D12_RESOURCE_STATE_COMMON),*cs=mk(256,1,4,D3D12_RESOURCE_STATE_COMMON),*cr=mk(256,3,0,D3D12_RESOURCE_STATE_COPY_DEST),*b2=0;int ok=0;u64 csz=0;
 if(bl&&sc&&cs&&cr){
  D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC d;memset(&d,0,sizeof d);d.Inputs=in;d.DestAccelerationStructureData=ID3D12Resource_GetGPUVirtualAddress(bl);d.ScratchAccelerationStructureData=ID3D12Resource_GetGPUVirtualAddress(sc);
  D3D12_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO_DESC pd={ID3D12Resource_GetGPUVirtualAddress(cs),0};D3D12_RESOURCE_BARRIER rb;memset(&rb,0,sizeof rb);rb.Transition.pResource=cs;rb.Transition.Subresource=~0u;rb.Transition.StateBefore=0;rb.Transition.StateAfter=8;ID3D12GraphicsCommandList4_ResourceBarrier(cl,1,&rb);
  ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(cl,&d,1,&pd);rb.Transition.StateBefore=8;rb.Transition.StateAfter=0x800;ID3D12GraphicsCommandList4_ResourceBarrier(cl,1,&rb);ID3D12GraphicsCommandList4_CopyBufferRegion(cl,cr,0,cs,0,8);
  u64*q=0;if(!run()&&SUCCEEDED(ID3D12Resource_Map(cr,0,0,(void**)&q))){ok=1;csz=*q;ID3D12Resource_Unmap(cr,0,0);
   if(csz&&csz<pi.ResultDataMaxSizeInBytes&&(b2=mk(csz,1,4,D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE))){ID3D12GraphicsCommandList4_CopyRaytracingAccelerationStructure(cl,ID3D12Resource_GetGPUVirtualAddress(b2),ID3D12Resource_GetGPUVirtualAddress(bl),D3D12_RAYTRACING_ACCELERATION_STRUCTURE_COPY_MODE_COMPACT);if(run())ok=0;ID3D12Resource_Release(bl);bl=b2;}else csz=pi.ResultDataMaxSizeInBytes;}}
 if(sc)ID3D12Resource_Release(sc);if(cs)ID3D12Resource_Release(cs);if(cr)ID3D12Resource_Release(cr);if(!ok&&bl){ID3D12Resource_Release(bl);bl=0;}*total+=csz;return bl;}
// triangles: float3 corners in buffer vb (36 bytes each).  ng ranges {first,count,opaque}, range i = instance id i.  -> number of the scene (every scene stays until lb_scene_drop)
X int lb_accel(int vb,const u32*rg,u32 ng,u32*mb){
 int s;for(s=1;s<64;s++)if(!SC[s].tl)break;if(s==64){sprintf(err,"too many scenes");return -1;}SCN n={0,calloc(ng,sizeof(void*)),ng};u64 total=0;ID3D12Resource*iu=mk(64ull*ng,2,0,D3D12_RESOURCE_STATE_GENERIC_READ),*sc=0;D3D12_RAYTRACING_INSTANCE_DESC*id=0;int ok=iu&&SUCCEEDED(ID3D12Resource_Map(iu,0,0,(void**)&id));
 for(u32 i=0;ok&&i<ng;i++){if(!(n.bl[i]=blas(vb,rg+3*i,&total))){ok=0;break;}D3D12_RAYTRACING_INSTANCE_DESC*q=id+i;memset(q,0,sizeof*q);q->Transform[0][0]=q->Transform[1][1]=q->Transform[2][2]=1;q->InstanceID=i;q->InstanceMask=255;q->Flags=1;q->AccelerationStructure=ID3D12Resource_GetGPUVirtualAddress(n.bl[i]);}
 if(ok){D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS in;memset(&in,0,sizeof in);in.Flags=4;in.NumDescs=ng;in.InstanceDescs=ID3D12Resource_GetGPUVirtualAddress(iu);D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO pi;ID3D12Device5_GetRaytracingAccelerationStructurePrebuildInfo(dev,&in,&pi);n.tl=mk(pi.ResultDataMaxSizeInBytes,1,4,D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE);sc=mk(pi.ScratchDataSizeInBytes,1,4,D3D12_RESOURCE_STATE_COMMON);ok=n.tl&&sc;
  if(ok){D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC d;memset(&d,0,sizeof d);d.Inputs=in;d.DestAccelerationStructureData=ID3D12Resource_GetGPUVirtualAddress(n.tl);d.ScratchAccelerationStructureData=ID3D12Resource_GetGPUVirtualAddress(sc);ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(cl,&d,0,0);ok=!run();}}
 if(sc)ID3D12Resource_Release(sc);if(iu)ID3D12Resource_Release(iu);if(!ok){for(u32 i=0;i<ng;i++)if(n.bl[i])ID3D12Resource_Release(n.bl[i]);free(n.bl);if(n.tl)ID3D12Resource_Release(n.tl);return -1;}SC[s]=n;*mb=(u32)(total>>20);return s;}
X int lb_run(int scene,int p,const int*u,u32 nu,const u32*c,u32 nc,u32 x,u32 y,u32 z){ID3D12GraphicsCommandList4_SetComputeRootSignature(cl,rs);ID3D12GraphicsCommandList4_SetPipelineState(cl,P[p]);if(nc)ID3D12GraphicsCommandList4_SetComputeRoot32BitConstants(cl,0,nc,c,0);if(scene>0&&SC[scene].tl)ID3D12GraphicsCommandList4_SetComputeRootShaderResourceView(cl,1,ID3D12Resource_GetGPUVirtualAddress(SC[scene].tl));
 for(u32 i=0;i<nu;i++)if(u[i]>0)ID3D12GraphicsCommandList4_SetComputeRootUnorderedAccessView(cl,2+i,ID3D12Resource_GetGPUVirtualAddress(B[u[i]]));ID3D12GraphicsCommandList4_Dispatch(cl,x,y,z);return run();}
