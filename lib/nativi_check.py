#!/usr/bin/env python3
"""Every tag the program writes on a -ma block (ma_comprimir_con, zpaq-std.cpp) has its line in the
library's NATIVI table (lib/libzpaqstd.cpp), so that d decodes it by the codec and not by its ZPAQL
program (right too, but tens of times slower). The codecs the library leaves out are named here."""
import re, sys
LEFT_OUT = {"sylz4", "sylz5"}  # Rust: plugins only, not in the library
src = open(sys.argv[1] if len(sys.argv) > 1 else "zpaq-std.cpp", encoding="utf-8", errors="replace").read()
lib = open(sys.argv[2] if len(sys.argv) > 2 else "lib/libzpaqstd.cpp", encoding="utf-8").read()
a = src.index("static void ma_comprimir_con(StringBuffer& sb, string& m, string& ma_comment, const std::string& i_ma_algorithm, int i_ma_level)\n{")
b = src.index("\n}\n", a)
body = src[a:b]
tags = set(re.findall(r'zpaqstd-ma2:([a-z0-9-]+):', body))
if '"zpaqstd-ma2:"+i_ma_algorithm' in body:  # lz5, lz5hc, lz5f
    tags |= {"lz5", "lz5hc", "lz5f"}
m = re.search(r'static const nativo NATIVI\[\]= \{(.*?)\};', lib, re.S)
nat = set(re.findall(r'\{"([a-z0-9-]+)", "[a-z0-9]+", ', m.group(1)))
missing = sorted(tags - nat - LEFT_OUT)
print("tags written by the program:", len(tags), "| in NATIVI:", len(nat), "| left out on purpose:", ", ".join(sorted(LEFT_OUT & tags)))
if missing:
    print("NOT in the library's NATIVI table (add them, or to LEFT_OUT):", ", ".join(missing))
    sys.exit(1)
print("NATIVI covers every -ma tag")
