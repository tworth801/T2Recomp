// Replays the Y-Unit blitter list at native output resolution with sub-pixel positions.
#include "Common.hlsli"
struct Sprite { float2 pos, size; uint gfx; int rowbytes; uint pal, cmd; int hd; float2 uvSize, uvStart; };
ByteAddressBuffer        g_gfx     : register(t0);   // 6bpp graphics ROM, one byte per pixel
StructuredBuffer<Sprite> g_sprites : register(t1);
StructuredBuffer<uint>   g_palette : register(t2);   // xRGB1555 per entry
ByteAddressBuffer        g_layer   : register(t3);   // 512x256 uint16: pen | 0x4000 below | 0x8000 above
Texture2D                g_hd[]    : register(t0, space1);
SamplerState g_linear : register(s0);

struct VSOut { float4 pos : SV_Position; float2 uv : TEXCOORD0; nointerpolation uint id : SPRITE; };

float3 Pen(uint i) { uint c = g_palette[i & 0xfff]; return float3((c >> 10) & 31, (c >> 5) & 31, c & 31) / 31.0; }
uint PenOf(uint raw) { return ((raw & 0xc000) >> 8) | (raw & 0x0f3f); }

[RootSignature(ROOTSIG)]
VSOut VSSprite(uint v : SV_VertexID, uint id : SV_InstanceID)
{
	Sprite s = g_sprites[id];
	float2 c = float2(v & 1, v >> 1);
	float2 q = c * s.size, p = s.pos + q;
	VSOut o;
	o.pos = float4(p.x * g_proj.x + g_proj.y, p.y * g_proj.z + g_proj.w, 0, 1);
	o.uv = float2((s.cmd & 0x10) ? s.size.x - q.x : q.x, q.y);
	o.id = id;
	return o;
}

// One texel, premultiplied alpha, following the blitter's zero/non-zero rules.
float4 Texel(Sprite s, int2 t)
{
	// Clamp instead of fading out: large objects are assembled from abutting blits and must not show seams.
	t = clamp(t, 0, int2(s.size) - 1);
	uint op = s.cmd & 15, col = (s.cmd >> 16) & 255, p = 1;
	if (op < 12) { uint a = (s.gfx + uint(t.y * s.rowbytes + t.x)) & 0x7fffff; p = (g_gfx.Load(a & ~3u) >> ((a & 3) * 8)) & 63; }
	uint pen;
	if (op >= 12)      pen = s.pal | col;
	else if (p == 0) { if (op & 4) pen = s.pal | col; else if (op & 1) pen = s.pal; else return 0; }
	else             { if (op & 8) pen = s.pal | col; else if (op & 2) pen = s.pal | p; else return 0; }
	return float4(Pen(PenOf(pen)), 1);
}
float4 Filtered(Sprite s, float2 uv)
{
	if (g_filter == 0) return Texel(s, int2(floor(uv)));
	float2 px = max(fwidth(uv), 1e-4), t = uv - 0.5; int2 b = int2(floor(t)); float2 f = t - b;
	if (g_filter == 1) {                                   // crisp pixels with one-output-pixel smooth edges
		f = saturate((f - 0.5) / min(px, 1.0) + 0.5);
		return lerp(lerp(Texel(s, b), Texel(s, b + int2(1, 0)), f.x), lerp(Texel(s, b + int2(0, 1)), Texel(s, b + 1), f.x), f.y);
	}
	// Bicubic (Mitchell-like, B=0.2 C=0.4): smooths digitised-photo dither without ringing.
	float2 w0, w1, w2, w3, f2 = f * f, f3 = f2 * f; const float B = 0.2, C = 0.4;
	w0 = (-(B + 6 * C) * f3 + (3 * B + 12 * C) * f2 - (3 * B + 6 * C) * f + B) / 6;
	w1 = ((12 - 9 * B - 6 * C) * f3 + (-18 + 12 * B + 6 * C) * f2 + (6 - 2 * B)) / 6;
	w3 = ((B + 6 * C) * f3 - 6 * C * f2) / 6; w2 = 1 - w0 - w1 - w3;
	float wx[4] = { w0.x, w1.x, w2.x, w3.x }, wy[4] = { w0.y, w1.y, w2.y, w3.y }; float4 sum = 0;
	[unroll] for (int y = 0; y < 4; y++) [unroll] for (int x = 0; x < 4; x++) sum += Texel(s, b + int2(x - 1, y - 1)) * wx[x] * wy[y];
	sum.a = saturate(sum.a); sum.rgb = clamp(sum.rgb, 0, sum.a);
	// tighten the alpha edge so silhouettes stay crisp at 4K
	float a = smoothstep(0.25, 0.75, sum.a); return sum.a > 0 ? float4(sum.rgb / sum.a * a, a) : 0;
}
[RootSignature(ROOTSIG)]
float4 PSSprite(VSOut i) : SV_Target
{
	Sprite s = g_sprites[i.id];
	// Replacement picture. Upside down (negative row length) it is read from the starting row back to the top.
	// Rows the picture does not have show the original.
	float2 uv = (float2(i.uv.x, s.rowbytes < 0 ? 1 - i.uv.y : i.uv.y) + s.uvStart) / s.uvSize, dx = ddx(uv), dy = ddy(uv); float4 c;
	if (s.hd >= 0 && all(uv >= 0) && all(uv <= 1))
	{
		c = g_hd[NonUniformResourceIndex(s.hd)].SampleGrad(g_linear, uv, dx, dy);
		if (s.cmd & 8) c.rgb = Pen(PenOf(s.pal | ((s.cmd >> 16) & 255)));   // drawn in one colour, like the flash of a hit
		c.rgb *= c.a;
	}
	else c = Filtered(s, i.uv);
	if (c.a <= 0) discard;
	// Pictures that stop at the old 4:3 edge fade out on that side (bits 8/9). uv is mirrored for flipped blits.
	if (s.cmd & 0x300) { float x = (s.cmd & 0x10) ? s.size.x - i.uv.x : i.uv.x; if (s.cmd & 0x100) c *= smoothstep(0, 28, s.size.x - x); if (s.cmd & 0x200) c *= smoothstep(0, 28, x); }
	return c;
}

// CPU-drawn pixels (text, status panels, film clips) that the blitter list does not contain.
struct FSOut { float4 pos : SV_Position; float2 game : TEXCOORD0; };
[RootSignature(ROOTSIG)]
FSOut VSLayer(uint v : SV_VertexID)
{
	float2 c = float2((v << 1) & 2, v & 2); FSOut o; o.pos = float4(c * float2(2, -2) + float2(-1, 1), 0, 1);
	o.game = float2((o.pos.x - g_proj.y) / g_proj.x, (o.pos.y - g_proj.w) / g_proj.z); return o;
}
float4 LayerTexel(int2 t, uint bit)
{
	// Score panels move to the edges of a wide picture: player 1 left (high x), credits stay centred, player 2 right.
	if ((g_flags & F_HUDEDGE) && t.y < 23) { int m = int(g_margin); if (t.x >= 214 + m) t.x -= m; else if (t.x < 192 - m) t.x += m; else if (t.x < 192 || t.x >= 214) return 0; }
	if (any(t < 0) || t.x >= (g_margin > 0 ? 400 : 404) || t.y >= 255) return 0;      // the last 4 columns are the black tube border
	uint a = uint(t.y * 512 + t.x) * 2, v = (g_layer.Load(a & ~3u) >> ((a & 2) * 8)) & 0xffff;
	if (g_margin > 0 && t.y == 0 && !any(Pen(v & 0xfff))) return 0;                      // black tube border above the picture
	return (v & bit) ? float4(Pen(v & 0xfff), 1) : 0;
}
float4 Layer(float2 g, uint bit)
{
	if (g_filter == 0) return LayerTexel(int2(floor(g)), bit);
	float2 px = max(fwidth(g), 1e-4), t = g - 0.5; int2 b = int2(floor(t)); float2 f = saturate((t - b - 0.5) / min(px * (g_filter == 2 ? 2.5 : 1.0), 1.0) + 0.5);
	return lerp(lerp(LayerTexel(b, bit), LayerTexel(b + int2(1, 0), bit), f.x), lerp(LayerTexel(b + int2(0, 1), bit), LayerTexel(b + 1, bit), f.x), f.y);
}
[RootSignature(ROOTSIG)] float4 PSLayerBelow(FSOut i) : SV_Target { return Layer(i.game, 0x4000); }
[RootSignature(ROOTSIG)] float4 PSLayerAbove(FSOut i) : SV_Target { return Layer(i.game, 0x8000); }
