#!/usr/bin/env python3
"""mkmsg.py: message source YT.MST -> YTMSG.H (numbers) and YTMSGT.C (texts).

usage: mkmsg.py msg/YT.MST include/YTMSG.H src/YTMSGT.C [section.MSG]

The fourth file is the same list as a section for the message file of a BBS
module: YT0001, YT0002 ... in the order of YT.MST, code page 437, CR LF.
"""
import re
import sys

HBANNER = """/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    %-9s - %-59s *
 *                Made from msg/YT.MST by tools/mkmsg.py.                    *
 *                                                                           *
 *    Original author: Alan D. Davenport (QuickBASIC, 1989-1994)             *
 *    C version:       Rick Hadsall, December 2026                           *
 *                                                                           *
 * Copyright (C) 2026 Elwynor Technologies.  All Rights Reserved.            *
 *                                                                           *
 * This program is free software: you can redistribute it and/or modify      *
 * it under the terms of the GNU Affero General Public License as published  *
 * by the Free Software Foundation, either version 3 of the License, or      *
 * (at your option) any later version.                                       *
 *                                                                           *
 * This program is distributed in the hope that it will be useful,           *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of            *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the              *
 * GNU Affero General Public License for more details.                       *
 *                                                                           *
 * You should have received a copy of the GNU Affero General Public License  *
 * along with this program. If not, see <https://www.gnu.org/licenses/>.     *
 *                                                                           *
 ****************************************************************************/
"""

CBANNER = """/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    %-9s - %-59s *
 *                Made from msg/YT.MST by tools/mkmsg.py.                    *
 *                                                                           *
 *    Original author: Alan D. Davenport (QuickBASIC, 1989-1994)             *
 *    C version:       Rick Hadsall, December 2026                           *
 *                                                                           *
 * Copyright (C) 2026 Elwynor Technologies.  All Rights Reserved.            *
 *                                                                           *
 * This program is free software: you can redistribute it and/or modify      *
 * it under the terms of the GNU Affero General Public License as published  *
 * by the Free Software Foundation, either version 3 of the License, or      *
 * (at your option) any later version.                                       *
 *                                                                           *
 * This program is distributed in the hope that it will be useful,           *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of            *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the              *
 * GNU Affero General Public License for more details.                       *
 *                                                                           *
 * You should have received a copy of the GNU Affero General Public License  *
 * along with this program. If not, see <https://www.gnu.org/licenses/>.     *
 *                                                                           *
 ****************************************************************************/
"""


def load(path):
    """list of (id, text as bytes values)"""
    out = []
    data = open(path, "rb").read().decode("latin-1").replace("\r", "")
    for num, line in enumerate(data.split("\n"), 1):
        if not line or line.startswith(";"):
            continue
        m = re.match(r"(Y\d{4}) \{(.*)\}$", line)
        if not m:
            sys.exit("%s:%d: not a message" % (path, num))
        text = re.sub(r"\\([0-7]{3}|.)",
                      lambda x: chr(int(x.group(1), 8))
                      if len(x.group(1)) == 3 else x.group(1), m.group(2))
        if m.group(1) != "Y%04d" % (len(out) + 1):
            sys.exit("%s:%d: %s out of order" % (path, num, m.group(1)))
        out.append((m.group(1), text))
    return out


def literal(text):
    """C string literal, long ones on several lines"""
    parts = []
    cur = ""
    for c in text:
        n = ord(c)
        if c in '"\\':
            e = "\\" + c
        elif c == "?":
            e = "?" if not cur.endswith("?") else "\\?"
        elif n < 32 or n > 126:
            e = "\\%03o" % n
        else:
            e = c
        if len(cur) + len(e) > 68:
            parts.append(cur)
            cur = ""
        cur += e
    parts.append(cur)
    return "\n".join('     "%s"' % p for p in parts)


def comment(text):
    """text for a comment, plain characters only"""
    t = "".join(c if 32 <= ord(c) < 127 else "." for c in text)
    return t.replace("*/", "* /").replace("/*", "/ *")[:35].ljust(35)


def section(path, msgs):
    """the texts as they stand in a .MSG file"""
    with open(path, "wb") as f:
        for ident, text in msgs:
            if re.search(r"[{}~\r\n]", text):
                sys.exit("%s: a character that a .MSG file cannot hold" % ident)
            f.write(("YT%s {%s} T Yankee Trader text %d\r\n"
                     % (ident[1:], text, int(ident[1:]))).encode("latin-1"))


def main():
    src, hdr, code = sys.argv[1:4]
    msgs = load(src)
    with open(hdr, "w", newline="\n") as f:
        f.write(HBANNER % ("YTMSG.H", "Numbers of the messages."))
        f.write("\n#ifndef YTMSG_H\n#define YTMSG_H\n\n")
        for ident, text in msgs:
            f.write(("#define %s %d" % (ident, int(ident[1:]))).ljust(39)
                    + "/* " + comment(text) + "*/\n")
        f.write("\n#define YTMSGS %d\n\n" % (len(msgs) + 1))
        f.write("extern const CHAR *const yt_msgs[YTMSGS];\n\n")
        f.write("#endif".ljust(39) + "/* YTMSG_H".ljust(38) + "*/\n")
    with open(code, "w", newline="\n") as f:
        f.write(CBANNER % ("YTMSGT.C", "Texts of the messages."))
        f.write('\n#include "YTTYPES.H"\n#include "YTMSG.H"\n\n')
        f.write("const CHAR *const yt_msgs[YTMSGS] = {\n     \"\",\n")
        f.write(",\n".join(literal(t) for _, t in msgs))
        f.write("\n};\n")
    if len(sys.argv) > 4:
        section(sys.argv[4], msgs)


main()
