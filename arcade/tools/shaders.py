#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Compila port/shaders para el port: SPIR-V (con glslc) para Vulkan, y el texto HLSL para Direct3D 12, que
Windows compila al abrir el juego, y el de OpenGL.   Uso: shaders.py > port/src/shaders.h"""
import struct, subprocess
from pathlib import Path

D = Path(__file__).resolve().parent.parent / "port/shaders"
body = (D / "show.src").read_text()
VERT = """#version 450
layout(location = 0) out vec2 p;
void main() { p = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2); gl_Position = vec4(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0, 0.0, 1.0); }
"""
FRAG = """#version 450
layout(location = 0) in vec2 p;
layout(location = 0) out vec4 o;
layout(set = 2, binding = 0) uniform sampler2D t;
layout(set = 3, binding = 0) uniform U { vec4 size; vec4 what; };
#define TEX(q) texture(t, q).rgb
#define TEXA(q) texture(t, q)
""" + body + "void main() { o = what.x > 5.5 ? TEXA(p) : vec4(picture(p), 1.0); }\n"
HLSL = """#define vec2 float2
#define vec3 float3
#define vec4 float4
#define mix lerp
#define fract frac
#define mod fmod
cbuffer U : register(b0, space3) { float4 size; float4 what; };
Texture2D<float4> t : register(t0, space2);
SamplerState s : register(s0, space2);
#define TEX(q) t.SampleLevel(s, q, 0).rgb
#define TEXA(q) t.SampleLevel(s, q, 0)
struct V { float2 p : TEXCOORD0; float4 at : SV_Position; };
V vs(uint i : SV_VertexID) { V v; v.p = float2((i << 1) & 2, i & 2); v.at = float4(v.p.x * 2.0 - 1.0, 1.0 - v.p.y * 2.0, 0.0, 1.0); return v; }
""" + body + "float4 ps(V v) : SV_Target0 { if (what.x > 5.5) return TEXA(v.p); return float4(picture(v.p), 1.0); }\n"

game = (D / "game.src").read_text()
# x and y in dots of the screen, z as 1/w (more is nearer): the depth is z / (1 + z), and w puts the texture in perspective
PLACE = "float w = at.z > 0.0 ? 1.0 / at.z : 1.0; vec4 place = vec4(at.x / 320.0 - 1.0, 1.0 - at.y / 240.0, at.z / (1.0 + abs(at.z)), 1.0) * w;"
GVERT = """#version 450
layout(location = 0) in vec3 at;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec4 col;
layout(location = 3) in vec4 off;
layout(location = 4) in uint flags;
layout(location = 5) in vec4 edges;
layout(location = 0) out vec2 o_uv;
layout(location = 1) noperspective out vec4 o_col;
layout(location = 2) noperspective out vec4 o_off;
layout(location = 3) flat out uint o_flags;
layout(location = 4) flat out vec4 o_edges;
void main() { """ + PLACE + """ gl_Position = place; o_uv = uv; o_col = col.zyxw; o_off = off.zyxw; o_flags = flags; o_edges = edges; }
"""
GFRAG = """#version 450
layout(location = 0) in vec2 i_uv;
layout(location = 1) noperspective in vec4 i_col;
layout(location = 2) noperspective in vec4 i_off;
layout(location = 3) flat in uint i_flags;
layout(location = 4) flat in vec4 i_edges;
layout(location = 0) out vec4 o;
layout(set = 2, binding = 0) uniform sampler2D t;
layout(set = 2, binding = 1) uniform sampler2D colours;
#define FETCH(p) texelFetch(t, p, 0)
#define PAL(n) texelFetch(colours, ivec2(n, 0), 0)
#define SIZE textureSize(t, 0)
""" + game + "void main() { o = game(i_uv, i_col, i_off, i_flags, i_edges); }\n"
GHLSL = """#define vec2 float2
#define vec3 float3
#define vec4 float4
#define ivec2 int2
#define mix lerp
Texture2D<float4> t : register(t0, space2);
SamplerState s0 : register(s0, space2);
Texture2D<float4> colours : register(t1, space2);
SamplerState s1 : register(s1, space2);
int2 size_of() { uint w, h; t.GetDimensions(w, h); return int2(w, h); }
#define FETCH(p) t.Load(int3(p, 0))
#define PAL(n) colours.Load(int3(n, 0, 0))
#define SIZE size_of()
struct I { float3 at : TEXCOORD0; float2 uv : TEXCOORD1; float4 col : TEXCOORD2; float4 off : TEXCOORD3; uint flags : TEXCOORD4; float4 edges : TEXCOORD5; };
struct V { float2 uv : TEXCOORD0; noperspective float4 col : TEXCOORD1; noperspective float4 off : TEXCOORD2;
           nointerpolation uint flags : TEXCOORD3; nointerpolation float4 edges : TEXCOORD4; float4 at : SV_Position; };
V vs(I i) { float3 at = i.at; """ + PLACE + """ V v; v.at = place; v.uv = i.uv; v.col = i.col.zyxw; v.off = i.off.zyxw; v.flags = i.flags; v.edges = i.edges; return v; }
""" + game + "float4 ps(V v) : SV_Target0 { return game(v.uv, v.col, v.off, v.flags, v.edges); }\n"

GLVERT = """#version 120
attribute vec4 at;
attribute vec2 uv;
attribute vec4 col, off, how, edge;
varying vec3 v_uv;
varying vec4 v_col, v_off, v_how, v_edges;
void main()
{
    gl_Position = vec4(at.x / 320.0 - 1.0, at.y / 240.0 - 1.0, at.z * 2.0 - 1.0, 1.0);
    v_uv = vec3(uv * at.w, at.w); v_col = col.zyxw; v_off = off.zyxw; v_how = how; v_edges = edge;
}
"""
GLFRAG = """#version 120
uniform sampler2D t, colours;
uniform vec2 size;
varying vec3 v_uv;
varying vec4 v_col, v_off, v_how, v_edges;
#define edges v_edges
#define uv v_uv
#define col v_col
#define off v_off
#define how v_how
""" + (D / "game_gl.src").read_text()
GLSHOWVERT = """#version 120
attribute vec4 at;
varying vec2 p;
void main() { p = at.xy; gl_Position = vec4(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0, 0.0, 1.0); }
"""
GLSHOW = """#version 120
uniform sampler2D t;
uniform vec4 size, what;
varying vec2 p;
#define TEX(q) texture2D(t, q).rgb
""" + body + "void main() { gl_FragColor = what.x > 5.5 ? texture2D(t, p) : vec4(picture(p), 1.0); }\n"


def spirv(text, stage):
    r = subprocess.run(["glslc", "-O", "-fshader-stage=" + stage, "-o", "-", "-"], input=text.encode(), stdout=subprocess.PIPE, check=True)
    return struct.unpack("<%dI" % (len(r.stdout) // 4), r.stdout)


print("/* shaders.h - made by tools/shaders.py from port/shaders */")
for name, text, stage in (("show_vert", VERT, "vertex"), ("show_frag", FRAG, "fragment"),
                          ("game_vert", GVERT, "vertex"), ("game_frag", GFRAG, "fragment")):
    w = spirv(text, stage)
    print("static const unsigned int %s[%d] = {" % (name, len(w)))
    for i in range(0, len(w), 12):
        print("    " + " ".join("0x%08x," % x for x in w[i:i + 12]))
    print("};")
for name, text in ("show_hlsl", HLSL), ("game_hlsl", GHLSL), ("game_gl_vert", GLVERT), ("game_gl_frag", GLFRAG), \
                  ("show_gl_vert", GLSHOWVERT), ("show_gl_frag", GLSHOW):
    print("static const char %s[] =" % name)
    for l in text.splitlines():
        print('    "%s\\n"' % l.replace("\\", "\\\\").replace('"', '\\"'))
    print("    ;")
