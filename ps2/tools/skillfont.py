#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""port/src/skill_font.h: which letter each sign of the game's skill list is, and the outlines of those letters.

Use: skillfont.py NotoSansJP-Bold.ttf > port/src/skill_font.h      (it needs fontTools)
"""
import sys
from fontTools.pens.basePen import decomposeQuadraticSegment
from fontTools.pens.recordingPen import DecomposingRecordingPen
from fontTools.ttLib import TTFont

# DATA/SKILL.DAT's signs, in its order. What is not here is an arrow, a button or a part of a heading, that skills.c draws
SIGNS = {}
for first, letters in {
    1: "、．・：！゛",
    8: "ー",
    11: "～",
    12: "（",
    13: "）",
    16: "×",
    23: "☆♣◆♠♡♥",
    37: "⇔",
    38: "♪",
    39: "0123456789ABCDEGHIJKMNOPQRSTUWXYbcik",
    75: "あぃいぅうぇえぉおかがきぎくぐけげこごさしすせただちっつづてでとどなにねのはばぱびぴふぶぷへべほぼまみめもゃやゅゆょらりるれろをん",
    140: "ァアィイゥウェエォオカガキギクグケゲコゴサザシジスズセゼソタダチッツヅテデトドナニヌネノハバパヒビピフブプヘベペホボポマミムメモャヤュユョラリルレロワンヴ",
    258: "Ⅰ",
    259: "Ⅱ",
    260: "葵暗闇以移維一壱引陰右羽雲影詠越延怨援炎燕猿遠奥応押王牡下化加可架火花華霞峨牙解",
    300: "回改開外確角顎割滑葛鎌刈巻喚完換環眼器寄気起鬼技義脚逆弓急球居虚距叫強斤琴禁謹近九駆駒空屑袈型軽撃激月拳研幻孤己虎五伍吾後護光功勾向孔攻構溝紅荒降高剛合豪轟骨魂左裟最砕際在罪作桜殺錆三参山斬暫使刺四始",
    400: "死試字持時式七疾実射捨斜車蛇邪灼手殊狩首受呪周拾蹴十縦重出術瞬初諸女除傷勝小掌昇焼衝上乗常心振真神芯身進震刃塵陣靭垂推水錘髄数瀬凄成星生製醒切折絶仙千扇潜旋穿箭閃前双掃槍相走足続多打対腿大叩丹単弾断段",
    500: "知地稚中柱張挑蝶超鳥直墜追通掴椿爪鶴低定底鉄天纏転伝刀投桃当頭動道特毒独突奈薙南二弐日入忍念之能巴把覇波派破馬背剥爆八発髪罰半反版盤秘避飛尾肘必姫百氷豹瓶不付斧浮負武舞風伏払閉壁変片返弁歩崩放方砲蜂鳳",
    600: "僕没本翻魔又未夢無命鳴滅毛猛目門夜優用陽翼羅来雷落乱利裏離立流竜龍両力燐輪零霊烈裂蓮連六腕凰刹剄勁呀吼咆咬嵋從截撥朧棍氣焉煌砌絲翔螂蟷豺轢釟錵霹靂靠頷鼬",
}.items():
    for i, c in enumerate(letters): SIGNS[first + i] = c
MORE = "áéíóúüñÁÉÍÓÚÜÑ¡¿èôãç"
HEADS = "投げ技特殊必殺超リーダー"         # those of the headings are signs apart

f = TTFont(sys.argv[1])
k = 1000 / f["head"].unitsPerEm
glyphs, names = f.getGlyphSet(), f.getBestCmap()
print("/* Made by tools/skillfont.py from Noto Sans JP (copyright 2014-2021 Adobe, with Reserved Font Name 'Source'). This file is under the SIL Open Font\n"
      " * License, Version 1.1: https://openfontlicense.org. The rest of the program is not. Each letter as in words.h, in the order of their numbers. */")
print("static const unsigned short skill_sign[676] = {")
line = [str(ord(SIGNS[n])) if n in SIGNS else "0" for n in range(676)]
for i in range(0, 676, 26): print("    " + ", ".join(line[i:i + 26]) + ",")
print("};\nenum { SKILL_CAP = %d };" % round(f["OS/2"].sCapHeight * k))
print("static const struct { unsigned short letter; const char *line; } skill_letter[] = {")
for c in sorted(set(SIGNS.values()) | set(MORE) | set(HEADS) | {chr(i) for i in range(32, 127)}):
    g = names[ord(c)]
    pen = DecomposingRecordingPen(glyphs)
    glyphs[g].draw(pen)
    at = lambda p: "%d %d" % (round(p[0] * k), round(p[1] * k))
    out, first, here = [str(round(glyphs[g].width * k))], None, None
    for op, p in pen.value:
        if op == "moveTo": first = here = p[0]; out.append("M" + at(p[0]))
        elif op == "lineTo": here = p[0]; out.append("L" + at(p[0]))
        elif op == "qCurveTo":
            if p[-1] is None: raise SystemExit("%s: an outline without a corner" % g)
            for a, b in decomposeQuadraticSegment(p): out.append("Q" + at(a) + " " + at(b)); here = b
        elif op == "closePath" and here != first: out.append("L" + at(first))
    print("    { %d, \"%s\" }," % (ord(c), " ".join(out)))
print("};")
