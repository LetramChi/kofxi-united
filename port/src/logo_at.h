/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* The pieces of the logo that are not empty: a number to know each one by, its place, and of which version: 0 the arcade's, 1 the console's */
static const struct { unsigned long long key; unsigned char at, of; } logo_at[] = {
    { 0x8fa27c3d4c67f12cull, 3, 0 }, { 0xea49a5c106aba04bull, 4, 0 }, { 0xac7f9230afeaf3c2ull, 5, 0 }, { 0x0e7d4dcf793feca2ull, 6, 0 },
    { 0x3b1677c1d86141b5ull, 7, 0 }, { 0xeb69382ad2fdb4c0ull, 8, 0 }, { 0xa73dda4958e20d7cull, 11, 0 }, { 0x93116b69d809d265ull, 12, 0 },
    { 0xfb37c83615725169ull, 13, 0 }, { 0x880f9757759b38e3ull, 14, 0 }, { 0x92b28b2c31ed3ba3ull, 15, 0 }, { 0x9cd3fc6a4deb0ecdull, 16, 0 },
    { 0xa3c02c0f6e4f56ecull, 17, 0 }, { 0x2bbef58932f840feull, 18, 0 }, { 0xfd951a280e882afbull, 19, 0 }, { 0xba3db7d018d4dc72ull, 20, 0 },
    { 0x69415bffb5948898ull, 21, 0 }, { 0x0c5d0a780ab848d0ull, 22, 0 }, { 0xf23355dfc9ac4981ull, 23, 0 }, { 0xe1c7c0219285d90eull, 24, 0 },
    { 0x1cb3ff6b67ff2507ull, 25, 0 }, { 0xbae7b94550fa5ae5ull, 26, 0 }, { 0x63940e3d44b6dc85ull, 27, 0 }, { 0x2759487dc5bfdf0dull, 28, 0 },
    { 0x47a90913d6f41de5ull, 31, 0 }, { 0xc3d8d978a7fc6ccaull, 32, 0 }, { 0x60167d2271a75a36ull, 33, 0 }, { 0x12f8b9990790d919ull, 3, 1 },
    { 0xfe1cb79336aac9c4ull, 4, 1 }, { 0x4538a3c7759a1850ull, 5, 1 }, { 0x5126bf0345938399ull, 6, 1 }, { 0x0e663ec8d06141b5ull, 7, 1 },
    { 0xf79288d59ad64833ull, 8, 1 }, { 0xc3edeed3c55efd39ull, 11, 1 }, { 0x5add21342c03b326ull, 12, 1 }, { 0xa91cbd541b0b7841ull, 13, 1 },
    { 0x880f9757759b38e3ull, 14, 1 }, { 0x92b28b2c31ed3ba3ull, 15, 1 }, { 0x9cd3fc6a4deb0ecdull, 16, 1 }, { 0xf78ee12ed9306f37ull, 17, 1 },
    { 0xf21ec0bd8d9e1fa2ull, 18, 1 }, { 0x799d54a3e80aadb1ull, 19, 1 }, { 0x45749d0f95b981e9ull, 20, 1 }, { 0x32bcc651bcb30c81ull, 21, 1 },
    { 0xf76b73b282d6f9f0ull, 22, 1 }, { 0xc455edf593859104ull, 23, 1 }, { 0x7add29b2d17962cfull, 24, 1 }, { 0x4cfb89064164d0ffull, 25, 1 },
    { 0xa248c10b522937cbull, 26, 1 }, { 0xa4c4a8f47c26c819ull, 27, 1 }, { 0xb46e055caa9d6151ull, 28, 1 }, { 0x38a00defb8477ab0ull, 31, 1 },
    { 0x05c74dcb975aa0fcull, 32, 1 }, { 0xd40a77e1aa87c8e3ull, 33, 1 },
};
