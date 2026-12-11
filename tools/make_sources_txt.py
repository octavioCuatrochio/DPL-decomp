#!/usr/bin/env python3
"""Turn `stdump files SLES_535.56` output into a SOURCES.txt for uncc.

One line per translation unit, in symbol-table order (uncc pairs them up
sequentially by file name). Absolute build-machine paths become relative:
  Z:/Projects/X/...                     -> Projects/X/...
  /usr/local/sce/... and Z:/SDK/.../sce -> sce/...
  bare names (graphdev.c, ../eecdvd.c)  -> sce/unknown/<name>
Spaces are replaced with '_' because uncc splits on whitespace.
"""
import re, sys

for line in sys.stdin:
    line = line.rstrip("\n")
    if not re.match(r"^[0-9a-fA-F]{8} ", line):
        continue
    p = line[9:].replace("\\", "/")
    m = re.search(r"(?i)^[a-z]:/projects/(.*)$", p)
    if m:
        out = "Projects/" + m.group(1)
    elif "/usr/local/sce/" in p:
        out = "sce/" + p.split("/usr/local/sce/", 1)[1]
    elif re.match(r"(?i)^[a-z]:/", p):
        out = "other/" + p[3:]
    else:
        out = "sce/unknown/" + p.lstrip("./")
    print(out.replace(" ", "_"))
