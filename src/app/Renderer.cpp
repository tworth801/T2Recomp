#include "Renderer.hpp"
#include "lang.hpp"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl/client.h>
#include <SDL3/SDL_log.h>
#include "imgui.h"
#include "imgui_impl_dx12.h"
#include "shader_blobs.inc"
#ifdef __MINGW32__                       // SAL annotations missing from mingw-w64
#ifndef _Maybenull_
#define _Maybenull_
#endif
#ifndef _In_bytecount_
#define _In_bytecount_(x)
#endif
#ifndef _Outptr_opt_result_z_
#define _Outptr_opt_result_z_
#endif
#ifndef _COM_Outptr_opt_result_maybenull_
#define _COM_Outptr_opt_result_maybenull_
#endif
#ifndef _Out_writes_
#define _Out_writes_(x)
#endif
#endif
#include "dxcapi.h"
#include <cmath>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <stdexcept>
#include <vector>
using Microsoft::WRL::ComPtr; namespace fs=std::filesystem;
namespace t2 {
// What the driver was doing when it stopped (DRED). mingw-w64 does not declare these, so here is the part that is needed.
struct DredNode { const char* listA; const wchar_t* listW; const char* queueA; const wchar_t* queueW; ID3D12GraphicsCommandList* list; ID3D12CommandQueue* queue; UINT32 count; const UINT32* last; const int* ops; const DredNode* next; };
struct DredFault { UINT64 va; const void *existing,*freed; };
struct IDred : IUnknown { virtual HRESULT STDMETHODCALLTYPE GetAutoBreadcrumbsOutput(const DredNode**)=0; virtual HRESULT STDMETHODCALLTYPE GetPageFaultAllocationOutput(DredFault*)=0; };
static const GUID IidDred{0x98931d33,0x5ae8,0x4791,{0xaa,0x3c,0x1a,0x73,0xa2,0x93,0x4e,0x71}};
static void Hr(HRESULT h,const char* what){ if(FAILED(h)){ char b[160]; snprintf(b,160,tr("%s failed (0x%08lx)","%s mislukt (0x%08lx)"),what,(unsigned long)h); throw std::runtime_error(b);} }

ViewRect ComputeView(int W,int H,const GraphicsConfig& g){
	const double gw=404+2*ExtraColumns(g.aspect),gh=255,asp=gw*PixelAspect/gh; double h=H,w=h*asp; if(w>W){w=W;h=w/asp;}
	if(g.integerScaling){ const double k=std::floor(h/gh); if(k>=1){h=k*gh;w=h*asp;} }
	w=std::floor(w+0.5);h=std::floor(h+0.5); return {float(std::floor((W-w)/2)),float(std::floor((H-h)/2)),float(w),float(h)};
}
// Must match cbuffer Frame in Common.hlsli
struct alignas(256) RenderConstants { float proj[4],view[4],output[2],scene[2],game[2]; uint32_t filter,flags; float time,deband,saturation,contrast,gamma,bloom,hdrBoost,paperWhite,peakNits,scanlines,mask,curvature,mirror,flashGain,crossSize,margin,cross0[4],cross1[4]; };

static constexpr int Frames=2, Buffers=3; static constexpr UINT SrvUi=8, SrvUiCount=64, SrvHd=128, SrvHdMax=4096, MaxSprites=8192;
static constexpr DXGI_FORMAT SceneFmt=DXGI_FORMAT_R16G16B16A16_FLOAT, UiFmt=DXGI_FORMAT_R8G8B8A8_UNORM;

struct Renderer::Impl {
	HWND hwnd{}; int w=0,h=0; fs::path base,data; ComPtr<IDXGIFactory5> fac; ComPtr<ID3D12Device> dev; ComPtr<ID3D12CommandQueue> q; ComPtr<IDXGISwapChain3> sc; HANDLE wait{}; bool tearing=false; std::string adapter; std::vector<std::string> cards;
	ComPtr<ID3D12DescriptorHeap> rtv,srv; UINT rtvSz=0,srvSz=0; ComPtr<ID3D12Resource> back[Buffers],scene,ui,bezel,rom,glow; int sceneW=0,sceneH=0; ComPtr<ID3D12CommandAllocator> alloc[Frames]; ComPtr<ID3D12GraphicsCommandList> cl; ComPtr<ID3D12Fence> fence; UINT64 fv=0,fr[Frames]{}; HANDLE ev{}; int cur=0;
	ComPtr<ID3D12Resource> up[Frames]; uint8_t* map[Frames]{}; // constants | sprites | palette | layer
	static constexpr size_t OSpr=1024, OPal=OSpr+MaxSprites*sizeof(SpriteInstance), OLay=(OPal+4096*4+255)&~size_t(255), UpSize=OLay+512*256*2;
	ComPtr<ID3D12RootSignature> rs; ComPtr<ID3D12PipelineState> pSpr,pBelow,pAbove,pGlow,pPost[3]; HdrMode hdr=HdrMode::Off; bool hdrOk=false; std::vector<char> uiUsed=std::vector<char>(SrvUiCount);
	struct Hd{HdImage image;fs::path p;int slot=-1;bool failed=false;}; std::map<int,std::vector<Hd>> hd; int hdCount=0; /* by row length */ std::vector<ComPtr<ID3D12Resource>> hdRes; RenderInput last{};

	D3D12_CPU_DESCRIPTOR_HANDLE Rtv(int i){auto x=rtv->GetCPUDescriptorHandleForHeapStart();x.ptr+=SIZE_T(i)*rtvSz;return x;}
	D3D12_CPU_DESCRIPTOR_HANDLE SrvC(UINT i){auto x=srv->GetCPUDescriptorHandleForHeapStart();x.ptr+=SIZE_T(i)*srvSz;return x;}
	D3D12_GPU_DESCRIPTOR_HANDLE SrvG(UINT i){auto x=srv->GetGPUDescriptorHandleForHeapStart();x.ptr+=UINT64(i)*srvSz;return x;}
	static DXGI_FORMAT Fmt(HdrMode m){return m==HdrMode::ScRgb?DXGI_FORMAT_R16G16B16A16_FLOAT:m==HdrMode::Hdr10?DXGI_FORMAT_R10G10B10A2_UNORM:DXGI_FORMAT_R8G8B8A8_UNORM;}
	// Everything that helps to find out why a driver gave up goes into the log.
	fs::path Marker()const{return data/"logs"/"graphics-crash.txt";}
	[[noreturn]] void Lost(HRESULT hr,const char* where){
		const HRESULT why=dev->GetDeviceRemovedReason(); auto name=[](HRESULT h){switch(h){case DXGI_ERROR_DEVICE_HUNG:return "DEVICE_HUNG";case DXGI_ERROR_DEVICE_REMOVED:return "DEVICE_REMOVED";case DXGI_ERROR_DEVICE_RESET:return "DEVICE_RESET";case DXGI_ERROR_DRIVER_INTERNAL_ERROR:return "DRIVER_INTERNAL_ERROR";case DXGI_ERROR_INVALID_CALL:return "INVALID_CALL";case E_OUTOFMEMORY:return "OUT_OF_MEMORY";default:return "other";}};
		SDL_Log("graphics card lost in %s: 0x%08lx %s, reason 0x%08lx %s, after %llu frames, window %dx%d, scene %dx%d, hdr %d",where,(unsigned long)hr,name(hr),(unsigned long)why,name(why),(unsigned long long)fv,w,h,sceneW,sceneH,int(hdr));
		ComPtr<IDred> dred; if(SUCCEEDED(dev->QueryInterface(IidDred,reinterpret_cast<void**>(dred.GetAddressOf())))){ const DredNode* n=nullptr; DredFault pf{};
			if(SUCCEEDED(dred->GetAutoBreadcrumbsOutput(&n)))for(;n;n=n->next)if(n->last&&*n->last<n->count){ const UINT at=*n->last; std::string s; for(UINT i=at>4?at-4:0;i<std::min<UINT>(n->count,at+5);i++)s+=(i==at?" [":" ")+std::to_string(n->ops[i])+(i==at?"]":""); SDL_Log("  stopped at step %u of %u:%s",at,n->count,s.c_str()); }
			if(SUCCEEDED(dred->GetPageFaultAllocationOutput(&pf))&&pf.va)SDL_Log("  page fault at 0x%llx",(unsigned long long)pf.va); }
		std::ofstream(Marker())<<"The graphics card stopped responding. The next start writes more details to the log.\n";
		char b[32]; snprintf(b,32," (0x%08lx)",(unsigned long)why); throw std::runtime_error(std::string(tr("The graphics card stopped responding (driver reset). Please start the game again.","De videokaart is weggevallen (driver-reset). Start het spel opnieuw."))+b);
	}
	void WaitFence(UINT64 v){ if(fence->GetCompletedValue()<v){fence->SetEventOnCompletion(v,ev);WaitForSingleObject(ev,INFINITE);} }
	void Flush(){ if(!q)return; q->Signal(fence.Get(),++fv); WaitFence(fv); }
	ComPtr<ID3D12Resource> Buffer(size_t n,D3D12_HEAP_TYPE t,D3D12_RESOURCE_STATES s){ D3D12_HEAP_PROPERTIES hp{};hp.Type=t; D3D12_RESOURCE_DESC r{};r.Dimension=D3D12_RESOURCE_DIMENSION_BUFFER;r.Width=n;r.Height=1;r.DepthOrArraySize=1;r.MipLevels=1;r.SampleDesc.Count=1;r.Layout=D3D12_TEXTURE_LAYOUT_ROW_MAJOR; ComPtr<ID3D12Resource> o;Hr(dev->CreateCommittedResource(&hp,D3D12_HEAP_FLAG_NONE,&r,s,nullptr,IID_PPV_ARGS(&o)),"Buffer");return o; }
	ComPtr<ID3D12Resource> Target(int W,int H,DXGI_FORMAT f){ D3D12_HEAP_PROPERTIES hp{};hp.Type=D3D12_HEAP_TYPE_DEFAULT; D3D12_RESOURCE_DESC r{};r.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;r.Width=UINT64(W);r.Height=UINT(H);r.DepthOrArraySize=1;r.MipLevels=1;r.Format=f;r.SampleDesc.Count=1;r.Flags=D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET; D3D12_CLEAR_VALUE cv{};cv.Format=f; ComPtr<ID3D12Resource> o;Hr(dev->CreateCommittedResource(&hp,D3D12_HEAP_FLAG_NONE,&r,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,&cv,IID_PPV_ARGS(&o)),"Render target");return o; }
	void Barrier(ID3D12Resource* r,D3D12_RESOURCE_STATES a,D3D12_RESOURCE_STATES b){ if(a==b)return; D3D12_RESOURCE_BARRIER x{};x.Type=D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;x.Transition.pResource=r;x.Transition.Subresource=D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;x.Transition.StateBefore=a;x.Transition.StateAfter=b;cl->ResourceBarrier(1,&x); }
	template<class F> void Immediate(F&& f){ Flush(); Hr(alloc[cur]->Reset(),"Allocator"); Hr(cl->Reset(alloc[cur].Get(),nullptr),"Command list"); f(); Hr(cl->Close(),"Command list"); ID3D12CommandList* l[]={cl.Get()}; q->ExecuteCommandLists(1,l); Flush(); }

	void MakeSwapchain(){
		for(auto&b:back)b.Reset(); const UINT flags=DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT|(tearing?UINT(DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING):0u);
		if(!sc){ DXGI_SWAP_CHAIN_DESC1 s{};s.Width=UINT(w);s.Height=UINT(h);s.Format=Fmt(hdr);s.SampleDesc.Count=1;s.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;s.BufferCount=Buffers;s.SwapEffect=DXGI_SWAP_EFFECT_FLIP_DISCARD;s.Scaling=DXGI_SCALING_STRETCH;s.Flags=flags;
			ComPtr<IDXGISwapChain1> a; Hr(fac->CreateSwapChainForHwnd(q.Get(),hwnd,&s,nullptr,nullptr,&a),"Swapchain"); Hr(a.As(&sc),"Swapchain3"); fac->MakeWindowAssociation(hwnd,DXGI_MWA_NO_ALT_ENTER); sc->SetMaximumFrameLatency(1); wait=sc->GetFrameLatencyWaitableObject(); }
		else Hr(sc->ResizeBuffers(Buffers,UINT(w),UINT(h),Fmt(hdr),flags),"ResizeBuffers");
		const auto cs=hdr==HdrMode::ScRgb?DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P709:hdr==HdrMode::Hdr10?DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020:DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709; sc->SetColorSpace1(cs);
		// HDR on the screen this window is on. On many laptops that screen belongs to another card than the one that draws, so ask them all.
		hdrOk=false; const HMONITOR mon=MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST); ComPtr<IDXGIAdapter1> a; for(UINT i=0;SUCCEEDED(fac->EnumAdapters1(i,a.ReleaseAndGetAddressOf()));i++){ ComPtr<IDXGIOutput> o; for(UINT k=0;SUCCEEDED(a->EnumOutputs(k,o.ReleaseAndGetAddressOf()));k++){ ComPtr<IDXGIOutput6> o6; DXGI_OUTPUT_DESC1 od{}; if(SUCCEEDED(o.As(&o6))&&SUCCEEDED(o6->GetDesc1(&od))&&od.Monitor==mon)hdrOk=od.ColorSpace==DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020; } }
		for(int i=0;i<Buffers;i++){Hr(sc->GetBuffer(UINT(i),IID_PPV_ARGS(&back[i])),"Backbuffer");dev->CreateRenderTargetView(back[i].Get(),nullptr,Rtv(i));}
		ui=Target(w,h,UiFmt); dev->CreateRenderTargetView(ui.Get(),nullptr,Rtv(Buffers+1)); dev->CreateShaderResourceView(ui.Get(),nullptr,SrvC(1));
	}
	void EnsureScene(int W,int H){ W=std::clamp(W,16,8192);H=std::clamp(H,16,8192); if(scene&&W==sceneW&&H==sceneH)return; Flush(); scene=Target(W,H,SceneFmt);sceneW=W;sceneH=H; dev->CreateRenderTargetView(scene.Get(),nullptr,Rtv(Buffers)); dev->CreateShaderResourceView(scene.Get(),nullptr,SrvC(0)); }

	using Blob=std::vector<uint8_t>;
	void MakePipelines(const std::map<std::string,Blob>& s){
		auto bc=[&](const char*n){auto&b=s.at(n);return D3D12_SHADER_BYTECODE{b.data(),b.size()};}; ComPtr<ID3D12RootSignature> r; Hr(dev->CreateRootSignature(0,s.at("VSSprite").data(),s.at("VSSprite").size(),IID_PPV_ARGS(&r)),"Root signature");
		auto mk=[&](const char*vs,const char*ps,DXGI_FORMAT f,bool blend,D3D12_PRIMITIVE_TOPOLOGY_TYPE t){ D3D12_GRAPHICS_PIPELINE_STATE_DESC p{};p.pRootSignature=r.Get();p.VS=bc(vs);p.PS=bc(ps);p.SampleMask=~0u;p.PrimitiveTopologyType=t;p.NumRenderTargets=1;p.RTVFormats[0]=f;p.SampleDesc.Count=1;
			p.RasterizerState.FillMode=D3D12_FILL_MODE_SOLID;p.RasterizerState.CullMode=D3D12_CULL_MODE_NONE;p.RasterizerState.DepthClipEnable=TRUE; auto&b=p.BlendState.RenderTarget[0];b.RenderTargetWriteMask=15;b.BlendEnable=blend;b.SrcBlend=b.SrcBlendAlpha=D3D12_BLEND_ONE;b.DestBlend=b.DestBlendAlpha=D3D12_BLEND_INV_SRC_ALPHA;b.BlendOp=b.BlendOpAlpha=D3D12_BLEND_OP_ADD;b.LogicOp=D3D12_LOGIC_OP_NOOP;
			ComPtr<ID3D12PipelineState> o;Hr(dev->CreateGraphicsPipelineState(&p,IID_PPV_ARGS(&o)),ps);return o;};
		const auto T=D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE; auto a=mk("VSSprite","PSSprite",SceneFmt,true,T),b=mk("VSLayer","PSLayerBelow",SceneFmt,true,T),c=mk("VSLayer","PSLayerAbove",SceneFmt,true,T); ComPtr<ID3D12PipelineState> pp[3]; for(int i=0;i<3;i++)pp[i]=mk("VSMain","PSMain",Fmt(HdrMode(i)),false,T); auto gl=mk("VSMain","PSGlow",SceneFmt,false,T);
		if(q)Flush(); rs=r;pSpr=a;pBelow=b;pAbove=c;pGlow=gl;for(int i=0;i<3;i++)pPost[i]=pp[i];
	}
	std::map<std::string,Blob> Embedded(){ std::map<std::string,Blob> m; for(auto&e:kShaderBlobs)m[e.name]=Blob(e.data,e.data+e.size); return m; }

	// ---- DDS (BC1/BC3/BC7, RGBA8/BGRA8), enough for sprite replacements and bezels
	bool LoadDds(const fs::path& p,UINT slot,ComPtr<ID3D12Resource>& out){
		std::ifstream f(p,std::ios::binary); std::vector<uint8_t> d{std::istreambuf_iterator<char>(f),{}}; if(d.size()<128||memcmp(d.data(),"DDS ",4))return false; auto u=[&](size_t o){uint32_t v;memcpy(&v,&d[o],4);return v;};
		const UINT H=u(12),W=u(16);UINT mips=std::max(1u,u(28)); size_t off=128; DXGI_FORMAT fm=DXGI_FORMAT_UNKNOWN; const uint32_t cc=u(84);
		if(cc==0x30315844&&d.size()>=148){fm=DXGI_FORMAT(u(128));off=148;} else if(cc==0x31545844)fm=DXGI_FORMAT_BC1_UNORM; else if(cc==0x35545844)fm=DXGI_FORMAT_BC3_UNORM; else if(u(88)==32)fm=u(92)==0xff?DXGI_FORMAT_R8G8B8A8_UNORM:DXGI_FORMAT_B8G8R8A8_UNORM;
		if(fm==DXGI_FORMAT_BC7_UNORM_SRGB)fm=DXGI_FORMAT_BC7_UNORM; if(fm==DXGI_FORMAT_BC3_UNORM_SRGB)fm=DXGI_FORMAT_BC3_UNORM; if(fm==DXGI_FORMAT_BC1_UNORM_SRGB)fm=DXGI_FORMAT_BC1_UNORM; if(fm==DXGI_FORMAT_R8G8B8A8_UNORM_SRGB)fm=DXGI_FORMAT_R8G8B8A8_UNORM;
		const bool bc=fm==DXGI_FORMAT_BC1_UNORM||fm==DXGI_FORMAT_BC3_UNORM||fm==DXGI_FORMAT_BC7_UNORM, raw=fm==DXGI_FORMAT_R8G8B8A8_UNORM||fm==DXGI_FORMAT_B8G8R8A8_UNORM; if((!bc&&!raw)||!W||!H||W>16384||H>16384||(bc&&((W|H)&3)))return false; const UINT unit=fm==DXGI_FORMAT_BC1_UNORM?8:16;
		UINT maxm=1;for(UINT s=std::max(W,H);s>1;s>>=1)maxm++; mips=std::min(mips,maxm); { size_t need=off;UINT n=0;for(;n<mips;n++){UINT mw=std::max(1u,W>>n),mh=std::max(1u,H>>n);need+=bc?size_t((mw+3)/4)*((mh+3)/4)*unit:size_t(mw)*mh*4;if(need>d.size())break;}mips=n;} if(!mips)return false;
		D3D12_HEAP_PROPERTIES hp{};hp.Type=D3D12_HEAP_TYPE_DEFAULT;D3D12_RESOURCE_DESC r{};r.Dimension=D3D12_RESOURCE_DIMENSION_TEXTURE2D;r.Width=W;r.Height=H;r.DepthOrArraySize=1;r.MipLevels=UINT16(mips);r.Format=fm;r.SampleDesc.Count=1; if(FAILED(dev->CreateCommittedResource(&hp,D3D12_HEAP_FLAG_NONE,&r,D3D12_RESOURCE_STATE_COPY_DEST,nullptr,IID_PPV_ARGS(&out))))return false;
		std::vector<D3D12_PLACED_SUBRESOURCE_FOOTPRINT> fp(mips);std::vector<UINT> rows(mips);std::vector<UINT64> rb(mips);UINT64 tot=0;dev->GetCopyableFootprints(&r,0,mips,0,fp.data(),rows.data(),rb.data(),&tot); auto ub=Buffer(size_t(tot),D3D12_HEAP_TYPE_UPLOAD,D3D12_RESOURCE_STATE_GENERIC_READ);uint8_t* m=nullptr;ub->Map(0,nullptr,reinterpret_cast<void**>(&m)); size_t s=off;
		for(UINT i=0;i<mips;i++)for(UINT y=0;y<rows[i];y++){memcpy(m+fp[i].Offset+size_t(y)*fp[i].Footprint.RowPitch,&d[s],size_t(rb[i]));s+=size_t(rb[i]);} ub->Unmap(0,nullptr);
		Immediate([&]{for(UINT i=0;i<mips;i++){D3D12_TEXTURE_COPY_LOCATION a{},b{};a.pResource=out.Get();a.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;a.SubresourceIndex=i;b.pResource=ub.Get();b.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;b.PlacedFootprint=fp[i];cl->CopyTextureRegion(&a,0,0,0,&b,nullptr);} Barrier(out.Get(),D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);});
		dev->CreateShaderResourceView(out.Get(),nullptr,SrvC(slot)); return true;
	}
	// ---- choosing a card: everything that can show that one is not suitable. Throws; Drop() then cleans up for the next.
	void Start(IDXGIAdapter1* a){
		if(FAILED(D3D12CreateDevice(a,D3D_FEATURE_LEVEL_11_0,IID_PPV_ARGS(&dev))))throw std::runtime_error(tr("no DirectX 12 support","ondersteunt DirectX 12 niet"));
		D3D12_FEATURE_DATA_SHADER_MODEL sm{D3D_SHADER_MODEL_6_0}; if(FAILED(dev->CheckFeatureSupport(D3D12_FEATURE_SHADER_MODEL,&sm,sizeof sm))||sm.HighestShaderModel<D3D_SHADER_MODEL_6_0)throw std::runtime_error(tr("The graphics card or driver does not support Shader Model 6.0","De videokaart of driver ondersteunt Shader Model 6.0 niet"));
		D3D12_COMMAND_QUEUE_DESC qd{};qd.Type=D3D12_COMMAND_LIST_TYPE_DIRECT;Hr(dev->CreateCommandQueue(&qd,IID_PPV_ARGS(&q)),"Command queue"); Hr(dev->CreateFence(0,D3D12_FENCE_FLAG_NONE,IID_PPV_ARGS(&fence)),"Fence");fv=0;if(!ev)ev=CreateEventW(nullptr,FALSE,FALSE,nullptr);
		D3D12_DESCRIPTOR_HEAP_DESC hd{};hd.Type=D3D12_DESCRIPTOR_HEAP_TYPE_RTV;hd.NumDescriptors=Buffers+3;Hr(dev->CreateDescriptorHeap(&hd,IID_PPV_ARGS(&rtv)),"RTV heap"); hd.Type=D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;hd.NumDescriptors=SrvHd+SrvHdMax;hd.Flags=D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;Hr(dev->CreateDescriptorHeap(&hd,IID_PPV_ARGS(&srv)),"SRV heap");
		rtvSz=dev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);srvSz=dev->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
		{D3D12_SHADER_RESOURCE_VIEW_DESC n{};n.Format=UiFmt;n.ViewDimension=D3D12_SRV_DIMENSION_TEXTURE2D;n.Shader4ComponentMapping=D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;n.Texture2D.MipLevels=1;for(UINT i=0;i<SrvHd+SrvHdMax;i++)dev->CreateShaderResourceView(nullptr,&n,SrvC(i));}
		for(int i=0;i<Frames;i++){Hr(dev->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT,IID_PPV_ARGS(&alloc[i])),"Allocator");up[i]=Buffer(UpSize,D3D12_HEAP_TYPE_UPLOAD,D3D12_RESOURCE_STATE_GENERIC_READ);Hr(up[i]->Map(0,nullptr,reinterpret_cast<void**>(&map[i])),"Buffer");}
		Hr(dev->CreateCommandList(0,D3D12_COMMAND_LIST_TYPE_DIRECT,alloc[0].Get(),nullptr,IID_PPV_ARGS(&cl)),"Command list");cl->Close(); MakePipelines(Embedded()); MakeSwapchain();
	}
	void Drop(){
		if(wait){CloseHandle(wait);wait=nullptr;} for(auto&b:back)b.Reset(); ui.Reset();scene.Reset();glow.Reset(); sc.Reset(); for(int i=0;i<Frames;i++){up[i].Reset();map[i]=nullptr;alloc[i].Reset();fr[i]=0;}
		cl.Reset();rs.Reset();pSpr.Reset();pBelow.Reset();pAbove.Reset();pGlow.Reset();for(auto&p:pPost)p.Reset(); rtv.Reset();srv.Reset();fence.Reset();q.Reset();dev.Reset();
	}
};

Renderer::Renderer(void* wnd,int w,int h,std::span<const uint8_t> romData,fs::path base,fs::path data,const std::string& card):d(std::make_unique<Impl>()){
	auto&x=*d;x.hwnd=static_cast<HWND>(wnd);x.w=std::max(w,16);x.h=std::max(h,16);x.base=std::move(base);x.data=std::move(data);
#ifndef NDEBUG
	{ComPtr<ID3D12Debug> g;if(SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&g))))g->EnableDebugLayer();}
#endif
	{ std::error_code ec; if(fs::exists(x.Marker(),ec)){ fs::remove(x.Marker(),ec); ComPtr<ID3D12DeviceRemovedExtendedDataSettings> s; const bool ok=SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&s))); if(ok){s->SetAutoBreadcrumbsEnablement(D3D12_DRED_ENABLEMENT_FORCED_ON);s->SetPageFaultEnablement(D3D12_DRED_ENABLEMENT_FORCED_ON);} SDL_Log("the last run lost the graphics card; extra tracking %s",ok?"on":"not available"); } }   // costs a little speed, so only after trouble
	Hr(CreateDXGIFactory2(0,IID_PPV_ARGS(&x.fac)),"DXGI factory"); BOOL t=FALSE; if(SUCCEEDED(x.fac->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING,&t,sizeof t)))x.tearing=t;
	// Every card in the computer, the fastest first; the one the player chose goes before all others and Windows' own software drawing comes last.
	// A card only counts when everything works up to and including the window. Otherwise the next one gets its turn.
	struct Card{ComPtr<IDXGIAdapter1> a;std::string name;bool soft;}; std::vector<Card> list; ComPtr<IDXGIFactory6> f6; x.fac.As(&f6);
	for(UINT i=0;i<16;i++){ ComPtr<IDXGIAdapter1> a; if(FAILED(f6?f6->EnumAdapterByGpuPreference(i,DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,IID_PPV_ARGS(&a)):x.fac->EnumAdapters1(i,&a)))break;
		DXGI_ADAPTER_DESC1 ad{}; a->GetDesc1(&ad); char n[256]{}; WideCharToMultiByte(CP_UTF8,0,ad.Description,-1,n,255,nullptr,nullptr); const bool soft=ad.Flags&DXGI_ADAPTER_FLAG_SOFTWARE; LARGE_INTEGER dv{}; a->CheckInterfaceSupport(__uuidof(IDXGIDevice),&dv); ComPtr<IDXGIOutput> o; const bool screen=SUCCEEDED(a->EnumOutputs(0,&o));
		SDL_Log("graphics card %u: %s, id %04x:%04x, driver %d.%d.%d.%d, memory %llu MB own + %llu MB shared, screen %s%s",i+1,n,ad.VendorId,ad.DeviceId,int(HIWORD(dv.HighPart)),int(LOWORD(dv.HighPart)),int(HIWORD(dv.LowPart)),int(LOWORD(dv.LowPart)),(unsigned long long)(ad.DedicatedVideoMemory>>20),(unsigned long long)(ad.SharedSystemMemory>>20),screen?"yes":"no",soft?", software":"");
		if(!soft&&std::ranges::find(x.cards,std::string(n))==x.cards.end())x.cards.push_back(n); list.push_back({a,n,soft}); }
	std::ranges::stable_sort(list,{},[&](const Card& c){return c.soft?2:!card.empty()&&c.name==card?0:1;});
	std::string why; bool ready=false;
	for(auto& c:list){ try{ x.Start(c.a.Get()); x.adapter=c.name; ready=true; SDL_Log("using: %s",c.name.c_str()); break; } catch(const std::exception& e){ SDL_Log("not usable: %s: %s",c.name.c_str(),e.what()); if(why.empty()||!c.soft)why+=(why.empty()?"":"\n")+c.name+": "+e.what(); x.Drop(); } }
	if(!ready)throw std::runtime_error(why.empty()?tr("No DirectX 12 graphics card found","Geen DirectX 12-videokaart gevonden"):why);
	x.glow=x.Target(228,128,SceneFmt);x.dev->CreateRenderTargetView(x.glow.Get(),nullptr,x.Rtv(Buffers+2));x.dev->CreateShaderResourceView(x.glow.Get(),nullptr,x.SrvC(3));
	{auto ub=x.Buffer(romData.size(),D3D12_HEAP_TYPE_UPLOAD,D3D12_RESOURCE_STATE_GENERIC_READ);void*m=nullptr;ub->Map(0,nullptr,&m);memcpy(m,romData.data(),romData.size());ub->Unmap(0,nullptr);x.rom=x.Buffer(romData.size(),D3D12_HEAP_TYPE_DEFAULT,D3D12_RESOURCE_STATE_COMMON);x.Immediate([&]{x.Barrier(x.rom.Get(),D3D12_RESOURCE_STATE_COMMON,D3D12_RESOURCE_STATE_COPY_DEST);x.cl->CopyBufferRegion(x.rom.Get(),0,ub.Get(),0,romData.size());x.Barrier(x.rom.Get(),D3D12_RESOURCE_STATE_COPY_DEST,D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);});}
	std::error_code ec; for(const auto& f:{x.data/"bezel.dds",x.base/"bezel.dds"})if(fs::exists(f,ec)){x.LoadDds(f,2,x.bezel);break;}
	for(const auto& dir:{x.base/"hd",x.data/"hd"})for(auto&e:fs::directory_iterator(dir,ec)){unsigned g=0;int sw=0,sh=0;if(e.path().extension()==".dds"&&sscanf(e.path().stem().string().c_str(),"%x_%dx%d",&g,&sw,&sh)==3&&sw>0&&sw<=512&&sh>0&&sh<=512){ auto& v=x.hd[sw]; const HdImage im{g,sw,sh}; const auto i=std::ranges::find(v,im,&Impl::Hd::image); if(i==v.end()){v.push_back({im,e.path()});x.hdCount++;}else i->p=e.path(); }}
	ImGui_ImplDX12_InitInfo ii{};ii.Device=x.dev.Get();ii.CommandQueue=x.q.Get();ii.NumFramesInFlight=Frames;ii.RTVFormat=UiFmt;ii.DSVFormat=DXGI_FORMAT_UNKNOWN;ii.SrvDescriptorHeap=x.srv.Get();ii.UserData=&x;
	ii.SrvDescriptorAllocFn=[](ImGui_ImplDX12_InitInfo*i,D3D12_CPU_DESCRIPTOR_HANDLE*c,D3D12_GPU_DESCRIPTOR_HANDLE*g){auto&y=*static_cast<Impl*>(i->UserData);for(UINT k=0;k<SrvUiCount;k++)if(!y.uiUsed[k]){y.uiUsed[k]=1;*c=y.SrvC(SrvUi+k);*g=y.SrvG(SrvUi+k);return;}IM_ASSERT(false);};
	ii.SrvDescriptorFreeFn=[](ImGui_ImplDX12_InitInfo*i,D3D12_CPU_DESCRIPTOR_HANDLE c,D3D12_GPU_DESCRIPTOR_HANDLE){auto&y=*static_cast<Impl*>(i->UserData);y.uiUsed[(c.ptr-y.SrvC(SrvUi).ptr)/y.srvSz]=0;};
	ImGui_ImplDX12_Init(&ii);
}
Renderer::~Renderer(){ d->Flush(); ImGui_ImplDX12_Shutdown(); if(d->wait)CloseHandle(d->wait); CloseHandle(d->ev); }
void Renderer::Resize(int w,int h){ if(w<16||h<16||(w==d->w&&h==d->h))return; d->Flush(); d->w=w;d->h=h; d->MakeSwapchain(); }
void Renderer::BeginUi(){ ImGui_ImplDX12_NewFrame(); }
bool Renderer::HdrAvailable()const{return d->hdrOk;} bool Renderer::TearingAvailable()const{return d->tearing;} int Renderer::HdCount()const{return d->hdCount;} const std::string& Renderer::AdapterName()const{return d->adapter;} const std::vector<std::string>& Renderer::Cards()const{return d->cards;}
// Files are named after the whole image: start address, row length, height. HdSprites.hpp finds the image of a blit
// that is cropped or upside down. A picture of only a part of the image works too; the rest then stays original.
void Renderer::ResolveHd(SpriteInstance& s){
	if((s.cmd&15)>=12)return; const auto v=d->hd.find(std::abs(s.rowbytes)); if(v==d->hd.end())return;   // 12 and up: a plain rectangle
	for(;;){ Impl::Hd* e=nullptr; HdPart part{};                          // the picture with the most of this blit, then the tallest: no switching while it slides off the screen
		for(auto& q:v->second)if(!q.failed)if(const auto p=FindPart(q.image,s.gfx,int(s.w),int(s.h),s.rowbytes);p&&(!e||p->rows>part.rows||(p->rows==part.rows&&q.image.height>e->image.height))){e=&q;part=*p;}
		if(!e)return;
		if(e->slot<0){ ComPtr<ID3D12Resource> r; const int slot=int(d->hdRes.size()); if(d->hdRes.size()>=SrvHdMax||!d->LoadDds(e->p,SrvHd+UINT(slot),r)){e->failed=true;SDL_Log("HD sprite not usable: %s",e->p.filename().string().c_str());continue;} d->hdRes.push_back(r); e->slot=slot; }
		s.hd=e->slot; s.uvw=float(e->image.rowbytes); s.uvh=float(e->image.height); s.uvx=float(part.col); s.uvy=float(part.row); return; }
}

void Renderer::Render(const RenderInput& in){
	auto&x=*d; if(const HRESULT r=x.dev->GetDeviceRemovedReason();FAILED(r))x.Lost(r,"the previous frame"); const auto&g=*in.gfx; if(g.hdr!=x.hdr){x.Flush();x.hdr=g.hdr;x.MakeSwapchain();}
	const bool sprites=g.NeedsSpritePath(); const ViewRect v=ComputeView(x.w,x.h,g); const float rs=sprites?g.renderScale:1.f; x.EnsureScene(int(v.w*rs+0.5f),int(v.h*rs+0.5f));
	if(x.wait)WaitForSingleObjectEx(x.wait,100,TRUE); x.WaitFence(x.fr[x.cur]); uint8_t* m=x.map[x.cur]; const auto base=x.up[x.cur]->GetGPUVirtualAddress();
	const int margin=ExtraColumns(g.aspect); const Projection p=MakeProjection(margin); RenderConstants c{}; const float gw=float(404+2*margin);
	c.proj[0]=p.sx;c.proj[1]=p.ox;c.proj[2]=p.sy;c.proj[3]=p.oy; c.view[0]=v.x;c.view[1]=v.y;c.view[2]=v.w;c.view[3]=v.h;c.output[0]=float(x.w);c.output[1]=float(x.h);c.scene[0]=float(x.sceneW);c.scene[1]=float(x.sceneH);c.game[0]=gw;c.game[1]=255;c.filter=uint32_t(g.filter);
	c.flags=(g.deband?1u:0)|(g.grading?2u:0)|(g.bloom?4u:0)|(g.crt?8u:0)|(g.hdr==HdrMode::ScRgb?16u:0)|(g.hdr==HdrMode::Hdr10?32u:0)|(g.bezel?64u:0)|(x.bezel?128u:0); const uint32_t kind=g.crosshair==Crosshair::Cross?1:g.crosshair==Crosshair::Dot?2:g.crosshair==Crosshair::Circle?3:0;c.flags|=kind<<8|(in.hudEdges?1024u:0);
	c.time=std::fmod(in.time,64.f);c.deband=g.debandStrength;c.saturation=g.saturation;c.contrast=g.contrast;c.gamma=g.gamma;c.bloom=g.bloomStrength;c.hdrBoost=g.hdrBoost;c.paperWhite=g.paperWhite;c.peakNits=g.peakNits;c.scanlines=g.scanlines;c.mask=g.mask;c.curvature=g.curvature;c.mirror=g.mirrorGlass;c.flashGain=in.flashGain;c.crossSize=g.crosshairSize;c.margin=float(margin);
	for(int k=0;k<2;k++){float*o=k?c.cross1:c.cross0;const auto&s=in.cross[size_t(k)];o[0]=(float(margin)+4+s.x*400)/gw;o[1]=(s.y*254)/255;o[2]=s.visible;o[3]=s.muzzle;} memcpy(m,&c,sizeof c);
	const UINT n=sprites?UINT(std::min<size_t>(in.sprites.size(),MaxSprites)):0; memcpy(m+Impl::OSpr,in.sprites.data(),n*sizeof(SpriteInstance));
	if(in.frame){auto*pal=reinterpret_cast<uint32_t*>(m+Impl::OPal);for(int i=0;i<4096;i++)pal[i]=in.frame->pal[size_t(i)];auto*l=reinterpret_cast<uint16_t*>(m+Impl::OLay);if(sprites)memcpy(l,in.frame->layer.data(),512*256*2);else for(size_t i=0;i<512*256;i++)l[i]=uint16_t(in.frame->pix[i]|Frame::LayerBelow);}
	Hr(x.alloc[x.cur]->Reset(),"Allocator");Hr(x.cl->Reset(x.alloc[x.cur].Get(),nullptr),"Command list"); ID3D12DescriptorHeap* hp[]={x.srv.Get()};x.cl->SetDescriptorHeaps(1,hp);
	auto bind=[&]{x.cl->SetGraphicsRootSignature(x.rs.Get());x.cl->SetGraphicsRootConstantBufferView(0,base);x.cl->SetGraphicsRootShaderResourceView(1,x.rom->GetGPUVirtualAddress());x.cl->SetGraphicsRootShaderResourceView(2,base+Impl::OSpr);x.cl->SetGraphicsRootShaderResourceView(3,base+Impl::OPal);x.cl->SetGraphicsRootShaderResourceView(4,base+Impl::OLay);x.cl->SetGraphicsRootDescriptorTable(5,x.SrvG(0));x.cl->SetGraphicsRootDescriptorTable(6,x.SrvG(SrvHd));}; bind();
	auto target=[&](int rt,int W,int H,bool clear){D3D12_VIEWPORT vp{0,0,float(W),float(H),0,1};D3D12_RECT sc{0,0,W,H};auto r=x.Rtv(rt);x.cl->OMSetRenderTargets(1,&r,FALSE,nullptr);x.cl->RSSetViewports(1,&vp);x.cl->RSSetScissorRects(1,&sc);const float z[4]{};if(clear)x.cl->ClearRenderTargetView(r,z,0,nullptr);};
	const auto SR=D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,RT=D3D12_RESOURCE_STATE_RENDER_TARGET;
	x.Barrier(x.scene.Get(),SR,RT); target(Buffers,x.sceneW,x.sceneH,true); if(margin&&in.backdrop){const float bg[4]{float(in.backdrop>>10&31)/31,float(in.backdrop>>5&31)/31,float(in.backdrop&31)/31,1};x.cl->ClearRenderTargetView(x.Rtv(Buffers),bg,0,nullptr);}
	if(in.frame){ x.cl->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);x.cl->SetPipelineState(x.pBelow.Get());x.cl->DrawInstanced(3,1,0,0); if(n){x.cl->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);x.cl->SetPipelineState(x.pSpr.Get());x.cl->DrawInstanced(4,n,0,0);} if(sprites){x.cl->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);x.cl->SetPipelineState(x.pAbove.Get());x.cl->DrawInstanced(3,1,0,0);} }
	x.Barrier(x.scene.Get(),RT,SR);
	// Setting the table of pictures promises the driver that they no longer change, so set it again now that the scene is done.
	if(g.bloom){bind();x.Barrier(x.glow.Get(),SR,RT);target(Buffers+2,228,128,false);x.cl->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);x.cl->SetPipelineState(x.pGlow.Get());x.cl->DrawInstanced(3,1,0,0);x.Barrier(x.glow.Get(),RT,SR);}
	x.Barrier(x.ui.Get(),SR,RT); target(Buffers+1,x.w,x.h,true); if(auto*dd=ImGui::GetDrawData())ImGui_ImplDX12_RenderDrawData(dd,x.cl.Get()); x.Barrier(x.ui.Get(),RT,SR);
	const UINT bi=x.sc->GetCurrentBackBufferIndex(); x.Barrier(x.back[bi].Get(),D3D12_RESOURCE_STATE_PRESENT,RT); target(int(bi),x.w,x.h,false); bind(); x.cl->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);x.cl->SetPipelineState(x.pPost[int(x.hdr)].Get());x.cl->DrawInstanced(3,1,0,0); x.Barrier(x.back[bi].Get(),RT,D3D12_RESOURCE_STATE_PRESENT);
	Hr(x.cl->Close(),"Command list");ID3D12CommandList* l[]={x.cl.Get()};x.q->ExecuteCommandLists(1,l);
	const HRESULT hr=x.sc->Present(g.vsync?1:0,(!g.vsync&&x.tearing)?DXGI_PRESENT_ALLOW_TEARING:0); if(FAILED(hr)&&FAILED(x.dev->GetDeviceRemovedReason()))x.Lost(hr,"Present");
	x.q->Signal(x.fence.Get(),++x.fv);x.fr[x.cur]=x.fv;x.cur=(x.cur+1)%Frames;
}

bool Renderer::ReloadShaders(std::string& log){
	static const GUID ClsUtils{0x6245d6af,0x66e0,0x48fd,{0x80,0xb4,0x4d,0x27,0x17,0x96,0x74,0x8c}},ClsComp{0x73e22d93,0xe6ce,0x47f3,{0xb5,0xbf,0xf0,0x66,0x4f,0x39,0xc1,0xb0}};
	static const GUID IUtils{0x4605c4cb,0x2019,0x492a,{0xad,0xa4,0x65,0xf2,0x0b,0xb7,0xd6,0x7f}},IComp3{0x228b4687,0x5a6a,0x4730,{0x90,0x0c,0x97,0x02,0xb2,0x20,0x3f,0x54}},IRes{0x58346cda,0xdde7,0x4497,{0x94,0x61,0x6f,0x87,0xaf,0x5e,0x06,0x59}},IBlobU8{0x3da636c9,0xba71,0x4024,{0xa3,0x01,0x30,0xcb,0xf1,0x25,0x30,0x5b}},IBlob{0x8ba5fb08,0x5195,0x40e2,{0xac,0x58,0x0d,0x98,0x9c,0x3a,0x01,0x02}};
	static HMODULE dll=LoadLibraryW((d->base/"dxcompiler.dll").c_str()); if(!dll)dll=LoadLibraryW(L"dxcompiler.dll"); if(!dll){log=tr("dxcompiler.dll not found: the built-in shaders stay active.","dxcompiler.dll niet gevonden: de ingebouwde shaders blijven actief.");return false;}
	auto create=reinterpret_cast<DxcCreateInstanceProc>(reinterpret_cast<void*>(GetProcAddress(dll,"DxcCreateInstance"))); if(!create){log="dxcompiler.dll is ongeldig";return false;}
	ComPtr<IDxcUtils> u;ComPtr<IDxcCompiler3> cc;ComPtr<IDxcIncludeHandler> ih; if(FAILED(create(ClsUtils,IUtils,reinterpret_cast<void**>(u.GetAddressOf())))||FAILED(create(ClsComp,IComp3,reinterpret_cast<void**>(cc.GetAddressOf())))){log=tr("DXC does not start","DXC start niet");return false;} u->CreateDefaultIncludeHandler(&ih);
	std::map<std::string,Impl::Blob> out; const fs::path dir=d->base/"shaders";
	for(auto&e:kShaderBlobs){ ComPtr<IDxcBlobEncoding> src; const auto file=dir/e.file; if(FAILED(u->LoadFile(file.c_str(),nullptr,&src))){log=tr("Cannot read: ","Kan niet lezen: ")+file.string();return false;} DxcBuffer b{src->GetBufferPointer(),src->GetBufferSize(),0}; const std::wstring en(e.name,e.name+strlen(e.name)),inc=dir.wstring(); LPCWSTR args[]={L"-E",en.c_str(),L"-T",e.name[0]=='V'?L"vs_6_0":L"ps_6_0",L"-HV",L"2021",L"-O3",L"-I",inc.c_str()};
		ComPtr<IDxcResult> r; if(FAILED(cc->Compile(&b,args,UINT32(std::size(args)),ih.Get(),IRes,reinterpret_cast<void**>(r.GetAddressOf())))){log=tr("Compilation failed","Compilatie mislukt");return false;} ComPtr<IDxcBlobUtf8> er;r->GetOutput(DXC_OUT_ERRORS,IBlobU8,reinterpret_cast<void**>(er.GetAddressOf()),nullptr);HRESULT st=E_FAIL;r->GetStatus(&st);if(er&&er->GetStringLength())log+=er->GetStringPointer(); if(FAILED(st))return false;
		ComPtr<::IDxcBlob> o;r->GetOutput(DXC_OUT_OBJECT,IBlob,reinterpret_cast<void**>(o.GetAddressOf()),nullptr);auto*pp=static_cast<const uint8_t*>(o->GetBufferPointer());out[e.name]=Impl::Blob(pp,pp+o->GetBufferSize()); }
	try{d->MakePipelines(out);}catch(const std::exception&ex){log+=ex.what();return false;} log+=tr("Shaders reloaded.","Shaders opnieuw geladen."); return true;
}
int Renderer::ExportSprites(const Frame& f,std::span<const HdImage> images){
	const auto dir=d->data/"hd_export"; std::error_code ec;fs::create_directories(dir,ec); std::set<HdImage> done;int n=0; ComPtr<ID3D12Resource> rb=d->Buffer(0x801000,D3D12_HEAP_TYPE_READBACK,D3D12_RESOURCE_STATE_COPY_DEST); const auto S=D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE|D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
	d->Immediate([&]{d->Barrier(d->rom.Get(),S,D3D12_RESOURCE_STATE_COPY_SOURCE);d->cl->CopyBufferRegion(rb.Get(),0,d->rom.Get(),0,0x800000);d->Barrier(d->rom.Get(),D3D12_RESOURCE_STATE_COPY_SOURCE,S);}); uint8_t* rom=nullptr;rb->Map(0,nullptr,reinterpret_cast<void**>(&rom));
	for(auto&b:f.blits){ if(b.cmd&12)continue; const auto im=WholeImage(images,b); if(!im||!done.insert(*im).second)continue; const int W=im->rowbytes,H=im->height; char nm[64];snprintf(nm,64,"%06x_%dx%d.dds",im->gfx,W,H); if(fs::exists(dir/nm,ec))continue; std::vector<uint32_t> h(32);h[0]=0x20534444;h[1]=124;h[2]=0x100f;h[3]=uint32_t(H);h[4]=uint32_t(W);h[5]=uint32_t(W)*4;h[7]=1;h[19]=32;h[20]=0x41;h[22]=32;h[23]=0xff;h[24]=0xff00;h[25]=0xff0000;h[26]=0xff000000;h[27]=0x1000;
		std::vector<uint32_t> px(size_t(W)*size_t(H));for(int y=0;y<H;y++)for(int i=0;i<W;i++){uint8_t p=rom[(im->gfx+uint32_t(y*W+i))&0x7fffff];if(!p&&!(b.cmd&1))continue;uint16_t raw=uint16_t(b.pal|p),q=f.pal[((raw&0xc000)>>8)|(raw&0xf3f)];auto e=[](uint32_t v){return v<<3|v>>2;};px[size_t(y)*size_t(W)+size_t(i)]=0xff000000|e(q&31)<<16|e(q>>5&31)<<8|e(q>>10&31);}
		std::ofstream o(dir/nm,std::ios::binary);o.write(reinterpret_cast<char*>(h.data()),128);o.write(reinterpret_cast<char*>(px.data()),std::streamsize(px.size()*4));n++; }
	rb->Unmap(0,nullptr);return n;
}
bool Renderer::Screenshot(const fs::path& bmp){
	auto&x=*d; if(x.hdr!=HdrMode::Off)return false; const UINT bi=(x.sc->GetCurrentBackBufferIndex()+Buffers-1)%Buffers; auto rd=x.back[bi]->GetDesc();D3D12_PLACED_SUBRESOURCE_FOOTPRINT fp{};UINT64 tot=0;x.dev->GetCopyableFootprints(&rd,0,1,0,&fp,nullptr,nullptr,&tot);auto rb=x.Buffer(size_t(tot),D3D12_HEAP_TYPE_READBACK,D3D12_RESOURCE_STATE_COPY_DEST);
	x.Immediate([&]{x.Barrier(x.back[bi].Get(),D3D12_RESOURCE_STATE_PRESENT,D3D12_RESOURCE_STATE_COPY_SOURCE);D3D12_TEXTURE_COPY_LOCATION a{},b{};a.pResource=rb.Get();a.Type=D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;a.PlacedFootprint=fp;b.pResource=x.back[bi].Get();b.Type=D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;x.cl->CopyTextureRegion(&a,0,0,0,&b,nullptr);x.Barrier(x.back[bi].Get(),D3D12_RESOURCE_STATE_COPY_SOURCE,D3D12_RESOURCE_STATE_PRESENT);});
	uint8_t*m=nullptr;rb->Map(0,nullptr,reinterpret_cast<void**>(&m));const uint32_t W=uint32_t(x.w),H=uint32_t(x.h),row=(W*3+3)&~3u;std::vector<uint8_t> o(54+row*H);auto p32=[&](size_t a,uint32_t v){memcpy(&o[a],&v,4);};o[0]='B';o[1]='M';p32(2,uint32_t(o.size()));p32(10,54);p32(14,40);p32(18,W);p32(22,H);o[26]=1;o[28]=24;
	for(uint32_t y=0;y<H;y++)for(uint32_t i=0;i<W;i++){const uint8_t*s=m+size_t(y)*fp.Footprint.RowPitch+i*4;uint8_t*t=&o[54+(H-1-y)*row+i*3];t[0]=s[2];t[1]=s[1];t[2]=s[0];} rb->Unmap(0,nullptr);std::ofstream f(bmp,std::ios::binary);f.write(reinterpret_cast<char*>(o.data()),std::streamsize(o.size()));return bool(f);
}
}
