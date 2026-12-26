// Shared between Sprites.hlsl and PostProcess.hlsl. Must match RenderConstants in Renderer.cpp.
#define ROOTSIG "RootFlags(0), CBV(b0), SRV(t0), SRV(t1), SRV(t2), SRV(t3), " \
	"DescriptorTable(SRV(t4, numDescriptors=4)), DescriptorTable(SRV(t0, space=1, numDescriptors=unbounded, flags=DESCRIPTORS_VOLATILE)), " \
	"StaticSampler(s0, filter=FILTER_MIN_MAG_MIP_LINEAR, addressU=TEXTURE_ADDRESS_CLAMP, addressV=TEXTURE_ADDRESS_CLAMP), " \
	"StaticSampler(s1, filter=FILTER_MIN_MAG_MIP_POINT, addressU=TEXTURE_ADDRESS_CLAMP, addressV=TEXTURE_ADDRESS_CLAMP)"
cbuffer Frame : register(b0) {
	float4 g_proj;        // sx, ox, sy, oy : game pixels -> clip space
	float4 g_view;        // output rectangle in pixels: x, y, w, h
	float2 g_output;      // window size in pixels
	float2 g_sceneSize;   // scene render target size
	float2 g_gameSize;    // visible game pixels
	uint   g_filter;      // 0 nearest, 1 sharp bilinear, 2 bicubic
	uint   g_flags;       // see F_*
	float  g_time, g_deband, g_saturation, g_contrast;
	float  g_gamma, g_bloom, g_hdrBoost, g_paperWhite;
	float  g_peakNits, g_scanlines, g_mask, g_curvature;
	float  g_mirror, g_flashGain, g_crossSize, g_margin;
	float4 g_cross0, g_cross1;   // xy = position 0..1 inside the view, z = visible, w = recoil/muzzle flash
};
#define F_DEBAND  1u
#define F_GRADE   2u
#define F_BLOOM   4u
#define F_CRT     8u
#define F_SCRGB   16u
#define F_HDR10   32u
#define F_BEZEL   64u
#define F_BEZELTEX 128u
#define F_HUDEDGE 1024u
#define F_CROSS_SHIFT 8   // 2 bits: 0 none, 1 cross, 2 dot, 3 circle
