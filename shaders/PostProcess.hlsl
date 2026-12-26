// PostProcess.hlsl (SM 6.0) - modular master shader. Every stage is switched by g_flags at run time.
// Order: geometry (curvature) -> scene -> de-band -> flash guard -> bloom -> grading -> CRT ->
//        bezel/mirror -> native-resolution crosshair -> UI -> output transform (sRGB, scRGB or HDR10).
#include "Common.hlsli"
Texture2D<float4> g_scene : register(t4);
Texture2D<float4> g_ui    : register(t5);
Texture2D<float4> g_bezel : register(t6);
Texture2D<float4> g_glow  : register(t7);   // low-resolution highlights written by PSGlow
SamplerState g_linear : register(s0);
SamplerState g_point  : register(s1);
struct VSOut { float4 pos : SV_Position; float2 px : TEXCOORD0; };

[RootSignature(ROOTSIG)]
VSOut VSMain(uint v : SV_VertexID)
{
	float2 c = float2((v << 1) & 2, v & 2); VSOut o; o.pos = float4(c * float2(2, -2) + float2(-1, 1), 0, 1); o.px = c * g_output; return o;
}
float  Luma(float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }
float3 ToLinear(float3 c) { return select(c <= 0.04045, c / 12.92, pow(max(c + 0.055, 0) / 1.055, 2.4)); }
float3 ToSrgb(float3 c)   { c = saturate(c); return select(c <= 0.0031308, c * 12.92, 1.055 * pow(c, 1 / 2.4) - 0.055); }
float  Hash(float2 p) { float3 q = frac(float3(p.xyx) * 0.1031); q += dot(q, q.yzx + 33.33); return frac((q.x + q.y) * q.z); }

// The board outputs 5 bits per channel; smooth areas therefore step by 1/31. Average only neighbours
// that are within about one such step, so real edges stay untouched, then dither the result.
float3 Deband(float3 c, float2 uv, float2 px)
{
	const float step5 = 1.0 / 31.0; float ang = Hash(px + frac(g_time) * 61) * 6.2831853; float2 dir = float2(cos(ang), sin(ang)); float2 gp = 1.0 / g_gameSize;
	float3 sum = c; float n = 1;
	[unroll] for (int i = 1; i <= 3; i++) {
		float2 o = dir * gp * (i * 3.0); float2 r = float2(-o.y, o.x);
		float3 a = g_scene.SampleLevel(g_linear, uv + o, 0).rgb, b = g_scene.SampleLevel(g_linear, uv - o, 0).rgb, d = g_scene.SampleLevel(g_linear, uv + r, 0).rgb, e = g_scene.SampleLevel(g_linear, uv - r, 0).rgb;
		float3 lim = step5 * 1.35;
		float wa = all(abs(a - c) < lim), wb = all(abs(b - c) < lim), wd = all(abs(d - c) < lim), we = all(abs(e - c) < lim);
		sum += a * wa + b * wb + d * wd + e * we; n += wa + wb + wd + we;
	}
	float3 res = lerp(c, sum / n, g_deband); return res + (Hash(px * 1.7 + frac(g_time) * 13) - 0.5) / 255.0 * g_deband;
}
float3 Bright(float2 uv) { float3 c = ToLinear(g_scene.SampleLevel(g_linear, uv, 0).rgb); return c * smoothstep(0.30, 0.95, max(c.r, max(c.g, c.b))); }
float3 Bloom(float2 uv)
{
	float2 t = 0.75 / float2(228, 128);
	return (g_glow.SampleLevel(g_linear, uv + t, 0).rgb + g_glow.SampleLevel(g_linear, uv - t, 0).rgb + g_glow.SampleLevel(g_linear, uv + float2(t.x, -t.y), 0).rgb + g_glow.SampleLevel(g_linear, uv + float2(-t.x, t.y), 0).rgb) * 0.25;
}
float2 Curve(float2 uv) { float2 p = uv * 2 - 1; p *= 1 + g_curvature * 0.35 * (p.yx * p.yx); return p * 0.5 + 0.5; }
float SdBox(float2 p, float2 b) { float2 d = abs(p) - b; return length(max(d, 0)) + min(max(d.x, d.y), 0); }

float4 Crosshair(float2 px, float4 cr, float3 color)
{
	uint kind = (g_flags >> F_CROSS_SHIFT) & 3; if (kind == 0 || cr.z < 0.5) return 0;
	float u = g_view.w / 254.0 * g_crossSize; float2 p = (px - (g_view.xy + cr.xy * g_view.zw)) / u; float d; // d in game pixels
	float dot_ = length(p) - 1.1;
	if (kind == 2) d = length(p) - 2.4;
	else if (kind == 3) d = min(abs(length(p) - 9.0) - 0.7, dot_);
	else { float2 q = abs(p); d = min(min(SdBox(q - float2(8.5, 0), float2(4, 0.7)), SdBox(q - float2(0, 8.5), float2(0.7, 4))), min(abs(length(p) - 8.5) - 0.55, dot_)); }
	float aa = 0.75 / u, a = 1 - smoothstep(-aa, aa, d), rim = 1 - smoothstep(-aa, aa, d - 0.8);
	return float4(color * a, max(a, rim * 0.75));               // premultiplied, dark rim for contrast
}
float3 PQ(float3 nits) { float3 y = pow(saturate(nits / 10000), 0.1593017578125); return pow((0.8359375 + 18.8515625 * y) / (1 + 18.6875 * y), 78.84375); }

// Separate small pass: wide Gaussian over the highlights, 81 taps on a 228x128 target.
[RootSignature(ROOTSIG)]
float4 PSGlow(VSOut i) : SV_Target
{
	float2 uv = i.pos.xy / float2(228, 128), st = 2.1 / g_gameSize; float3 s = 0; float w = 0;
	[loop] for (int y = -4; y <= 4; y++) [loop] for (int x = -4; x <= 4; x++) { float k = exp(-(x * x + y * y) / 9.0); s += Bright(uv + float2(x, y) * st) * k; w += k; }
	return float4(s / w, 1);
}

[RootSignature(ROOTSIG)]
float4 PSMain(VSOut i) : SV_Target
{
	float2 px = i.pos.xy, uv = (px - g_view.xy) / g_view.zw; bool crt = g_flags & F_CRT; float2 suv = crt ? Curve(uv) : uv;
	bool inside = all(suv >= 0) && all(suv <= 1); float3 lin = 0, hi = 0;
	if (inside) {
		float3 c = g_scene.SampleLevel(g_linear, suv, 0).rgb;
		if (g_flags & F_DEBAND) c = Deband(c, suv, px);
		if (g_flags & F_GRADE) { c = pow(max(c, 0), 1 / g_gamma); c = (c - 0.5) * g_contrast + 0.5; c = max(lerp(Luma(c).xxx, c, g_saturation), 0); }
		lin = ToLinear(c) * g_flashGain;
		if (g_flags & F_BLOOM) lin += Bloom(suv) * g_bloom * g_flashGain;
		// Muzzle flash that replaces full-screen strobing.
		float2 a = float2(g_view.z / g_view.w, 1);
		[unroll] for (int k = 0; k < 2; k++) { float4 cr = k ? g_cross1 : g_cross0; if (cr.w > 0) { float r = length((uv - cr.xy) * a); lin += float3(1.0, 0.72, 0.32) * cr.w * (0.9 * exp(-r * r * 900) + 0.18 * exp(-r * r * 90)); } }
		if (crt) {
			float line_ = suv.y * g_gameSize.y, beam = lerp(2.2, 1.15, saturate(Luma(lin))), d = abs(frac(line_) - 0.5) * 2; float s = exp(-pow(d, 2) * beam * 1.6);
			float vis = saturate(g_view.w / g_gameSize.y / 2.0 - 0.5);            // fade out when there are too few pixels per line
			lin *= lerp(1, s * 1.55, g_scanlines * vis);
			uint m = uint(px.x) % 3; float3 trio = float3(m == 0, m == 1, m == 2); lin *= lerp(1, trio * 1.7 + 0.42, g_mask);
			float2 v = suv * (1 - suv); lin *= pow(saturate(v.x * v.y * 24), 0.18);
		}
		if (g_mirror > 0) {                                                       // half-silvered cabinet mirror: soft second reflection and tint
			float3 ghost = ToLinear(g_scene.SampleLevel(g_linear, suv + float2(2.2, 1.2) / g_gameSize, 0).rgb); lin = lerp(lin, lin * float3(0.93, 0.98, 1.0) * 0.92 + ghost * 0.12, g_mirror);
		}
		// Highlight expansion for HDR: bright and saturated light sources (plasma, explosions, T-800 eyes).
		float mx = max(lin.r, max(lin.g, lin.b)), mn = min(lin.r, min(lin.g, lin.b)), sat = mx > 0 ? (mx - mn) / mx : 0;
		hi = lin * (smoothstep(0.45, 1.0, mx) * lerp(0.55, 1.0, sat));
	} else if (g_flags & F_BEZEL) {
		if (g_flags & F_BEZELTEX) { float4 b = g_bezel.SampleLevel(g_linear, px / g_output, 0); lin = ToLinear(b.rgb); }
		else {                                                                     // procedural moulded frame, lit by the picture
			float2 half_ = g_view.zw * 0.5, p = px - g_view.xy - half_; float d = SdBox(p, half_) / g_output.y; float rim = exp(-d * 90), body = 0.018 * exp(-d * 2.2);
			float3 glow = ToLinear(g_scene.SampleLevel(g_linear, saturate(uv), 5).rgb); lin = body * float3(0.8, 0.9, 1.1) + rim * 0.03 + glow * rim * 0.10 + (Hash(px) - 0.5) * 0.0015;
		}
	}
	float4 x0 = Crosshair(px, g_cross0, float3(0.10, 0.45, 1.0)), x1 = Crosshair(px, g_cross1, float3(1.0, 0.10, 0.06));
	float4 ui = g_ui.Load(int3(px, 0)); float3 uiLin = ui.a > 0 ? ToLinear(ui.rgb / ui.a) * ui.a : 0; float hide = (1 - x0.a) * (1 - x1.a) * (1 - ui.a);

	if (g_flags & (F_SCRGB | F_HDR10)) {
		float3 nits = lin * g_paperWhite + hi * (g_peakNits - g_paperWhite) * g_hdrBoost; nits = min(nits, g_peakNits);
		nits = nits * hide + ((x0.rgb * (1 - x1.a) + x1.rgb) * (1 - ui.a) * 1.6 + uiLin) * g_paperWhite;
		if (g_flags & F_SCRGB) return float4(nits / 80.0, 1);
		const float3x3 to2020 = { 0.6274, 0.3293, 0.0433, 0.0691, 0.9195, 0.0114, 0.0164, 0.0880, 0.8956 }; return float4(PQ(mul(to2020, nits)), 1);
	}
	float3 o = lin * hide + (x0.rgb * (1 - x1.a) + x1.rgb) * (1 - ui.a) + uiLin; return float4(ToSrgb(o), 1);
}
