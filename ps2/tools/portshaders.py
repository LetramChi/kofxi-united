#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""The port's shaders, from port/shaders: SPIR-V for Vulkan (with glslangValidator), and the text for OpenGL and Direct3D 12, which are
compiled when the game starts.   portshaders.py > port/src/shaders.h"""
import re, struct, subprocess, tempfile
from pathlib import Path

D = Path(__file__).resolve().parent.parent / "port/shaders"
src = lambda n: re.sub(r"/\*.*?\*/", "", (D / n).read_text(), flags=re.S)
show, game = src("show.src"), src("game.src")
CLAMP = "clamp(q, 0.5 / size.xy, 1.0 - 0.5 / size.xy)"
HL = "".join("#define %s %s\n" % p for p in (("vec2", "float2"), ("vec3", "float3"), ("vec4", "float4"), ("ivec2", "int2"), ("ivec4", "int4"),
                                               ("mix", "lerp"), ("fract", "frac"), ("mod", "fmod")))

SHOW_VERT = """#version 450
layout(location = 0) out vec2 p;
void main() { p = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2); gl_Position = vec4(p.x * 2.0 - 1.0, 1.0 - p.y * 2.0, 0.0, 1.0); }
"""
SHOW_FRAG = """#version 450
layout(location = 0) in vec2 p;
layout(location = 0) out vec4 o;
layout(set = 2, binding = 0) uniform sampler2D t;
layout(set = 3, binding = 0) uniform U { vec4 size; vec4 what; vec4 part; };
vec3 TEX(vec2 q) { return clamp(texture(t, part.xy + %s * part.zw).rgb, 0.0, 1.0); }
""" % CLAMP + show + "void main() { o = what.x > 5.5 ? texture(t, p) : vec4(picture(p), 1.0); }\n"
SHOW_HLSL = HL + """cbuffer U : register(b0, space3) { float4 size; float4 what; float4 part; };
Texture2D<float4> t : register(t0, space2);
SamplerState s : register(s0, space2);
float3 TEX(float2 q) { return clamp(t.SampleLevel(s, part.xy + %s * part.zw, 0).rgb, 0.0, 1.0); }
struct V { float2 p : TEXCOORD0; float4 at : SV_Position; };
V vs(uint i : SV_VertexID) { V v; v.p = float2((i << 1) & 2, i & 2); v.at = float4(v.p.x * 2.0 - 1.0, 1.0 - v.p.y * 2.0, 0.0, 1.0); return v; }
""" % CLAMP + show + "float4 ps(V v) : SV_Target0 { if (what.x > 5.5) return t.SampleLevel(s, v.p, 0); return float4(picture(v.p), 1.0); }\n"
SHOW_GL_VERT = """#version 120
varying vec2 at;
void main() { gl_Position = gl_Vertex; at = vec2(gl_Vertex.x, -gl_Vertex.y) * 0.5 + 0.5; }
"""
SHOW_GL_FRAG = """#version 120
uniform sampler2D t;
uniform vec4 size, what, part;
varying vec2 at;
vec3 TEX(vec2 q) { return clamp(texture2D(t, part.xy + %s * part.zw).rgb, 0.0, 1.0); }
""" % CLAMP + show + "void main() { gl_FragColor = vec4(picture(at), 1.0); }\n"

# deep: how far each dot is moved, and whether OpenGL's depth goes from 0 to 1 as everybody else's
GAME_VERT = """#version 450
layout(location = 0) in vec3 place;
layout(location = 1) in vec2 look;
layout(location = 2) in uvec4 colour;
layout(set = 1, binding = 0) uniform U { vec4 deep; };
layout(location = 0) out vec2 uv;
layout(location = 1) out vec4 c;
void main() { uv = look; c = vec4(colour); gl_Position = vec4((place.x + deep.x) / 320.0 - 1.0, 1.0 - (place.y + deep.x) / 240.0, place.z, 1.0); }
"""
GAME_FRAG = """#version 450
layout(location = 0) in vec2 uv;
layout(location = 1) in vec4 c;
layout(location = 0) out vec4 o;
layout(set = 2, binding = 0) uniform sampler2D tex;
layout(set = 3, binding = 0) uniform U { ivec4 how; ivec4 test; };
#define FETCH(p) texelFetch(tex, p, 0)
#define SIZE textureSize(tex, 0)
#define SLOPE(v) (dFdx(v) + dFdy(v))
""" + game + "void main() { o = game(uv, c); }\n"
GAME_HLSL = HL + """cbuffer A : register(b0, space1) { float4 deep; };
cbuffer B : register(b0, space3) { int4 how; int4 test; };
Texture2D<float4> tex : register(t0, space2);
SamplerState s0 : register(s0, space2);
int2 size_of() { uint w, h; tex.GetDimensions(w, h); return int2(w, h); }
#define FETCH(p) tex.Load(int3(p, 0))
#define SIZE size_of()
#define SLOPE(v) (ddx(v) + ddy(v))
struct I { float3 place : TEXCOORD0; float2 look : TEXCOORD1; uint4 colour : TEXCOORD2; };
struct V { float2 uv : TEXCOORD0; float4 c : TEXCOORD1; float4 at : SV_Position; };
V vs(I i) { V v; v.uv = i.look; v.c = float4(i.colour); v.at = float4((i.place.x + deep.x) / 320.0 - 1.0, 1.0 - (i.place.y + deep.x) / 240.0, i.place.z, 1.0); return v; }
""" + game + "float4 ps(V v) : SV_Target0 { return game(v.uv, v.c); }\n"
GAME_GL_VERT = """#version 130
in vec3 place; in vec2 look; in vec4 colour; uniform vec2 deep; out vec2 uv; out vec4 c;
void main() { uv = look; c = colour; gl_Position = vec4((place.x + deep.y) / 320.0 - 1.0, (place.y + deep.y) / 240.0 - 1.0, deep.x > 0.5 ? place.z : place.z * 2.0 - 1.0, 1.0); }
"""
GAME_GL_FRAG = """#version 130
uniform sampler2D tex; uniform ivec4 how; uniform ivec2 test; in vec2 uv; in vec4 c; out vec4 o;
#define FETCH(p) texelFetch(tex, p, 0)
#define SIZE textureSize(tex, 0)
#define SLOPE(v) (dFdx(v) + dFdy(v))
""" + game + "void main() { o = game(uv, c); }\n"


def spirv(text, stage):
    with tempfile.TemporaryDirectory() as d:
        a, b = Path(d) / ("a." + stage), Path(d) / "b"
        a.write_text(text)
        r = subprocess.run(["glslangValidator", "-V", "-g0", "-o", b, a], stdout=subprocess.PIPE, text=True)
        if r.returncode: raise SystemExit(r.stdout)
        subprocess.run(["spirv-opt", "-O", "--strip-debug", b, "-o", b], check=True)
        w = b.read_bytes()
    return struct.unpack("<%dI" % (len(w) // 4), w)


print("/* shaders.h - made by tools/portshaders.py from port/shaders */")
for name, text, stage in (("show_vert", SHOW_VERT, "vert"), ("show_frag", SHOW_FRAG, "frag"), ("game_vert", GAME_VERT, "vert"), ("game_frag", GAME_FRAG, "frag")):
    w = spirv(text, stage)
    print("static const unsigned int %s[%d] = {" % (name, len(w)))
    for i in range(0, len(w), 12): print("    " + " ".join("0x%08x," % x for x in w[i:i + 12]))
    print("};")
for name, text in (("show_hlsl", SHOW_HLSL), ("game_hlsl", GAME_HLSL), ("show_gl_vert", SHOW_GL_VERT), ("show_gl_frag", SHOW_GL_FRAG),
                   ("game_gl_vert", GAME_GL_VERT), ("game_gl_frag", GAME_GL_FRAG)):
    print("static const char %s[] =" % name)
    for l in text.splitlines():
        if l.strip(): print('    "%s\\n"' % l.strip().replace("\\", "\\\\").replace('"', '\\"'))
    print("    ;")
