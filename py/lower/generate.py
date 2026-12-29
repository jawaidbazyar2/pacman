#!/usr/bin/env python3
"""Build the mixed harness, without changing any of the reference C.

The manifest is a topological ordering. One entry enables exactly one more
routine. All code for a stage executes against the same Board. --audit also
invokes its C definition on the incoming state with all hooks disabled.
"""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
BASE = ROOT / "idiom"
BUILD = ROOT / "build/lower"
MANIFEST = ROOT / "lower/entries.txt"
HOST = {"main", "board", "ram", "bus", "corpus", "input", "video", "audio"}
SELF = ["st_add", "st_bcd", "st_store16", "st_load16"]
FUNC = re.compile(r"^(\w[\w *]+?)\b(\w+)\(([^;{}]*)\)\s*\{([^\n]*(?=\}$)|.*?(?=^\}))\}", re.M | re.S)
ARGS = re.compile(r"^(.*?)\b(\w+)$")


def key(unit, name):
    return unit + "_chase" if name == "chase" else name


def sources():
    defs = {}
    for path in sorted(BASE.glob("*.c")) + [BASE / "game.h"]:
        unit = path.stem
        if unit in HOST:
            continue
        code = path.read_text()
        for m in FUNC.finditer(code):
            ret, name, args, body = m.groups()
            k = key(unit, name)
            assert k not in defs, k
            body = re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S)
            deps = {key(unit, fn) for fn in re.findall(r"\b(\w+)\s*\(", body)}
            if name == "timers_run":
                deps.update(re.findall(r"\[TT_\w+\]\s*=\s*(\w+)", code))
            defs[k] = unit, deps
    return defs


def ordered():
    defs = sources()
    accepted = {}
    for i, line in enumerate(MANIFEST.read_text().splitlines(), 1):
        parts = line.split("#", 1)[0].split()
        if not parts:
            continue
        unit, name, *alias = parts
        k = key(unit, name)
        if k not in defs or unit != defs[k][0] or len(alias) > 1 or k in accepted:
            raise SystemExit(f"{MANIFEST}:{i}: invalid/duplicate function {k}")
        missing = defs[k][1].intersection(defs) - accepted.keys()
        if missing:
            raise SystemExit(f"{MANIFEST}:{i}: {k} needs {sorted(missing)} first")
        accepted[k] = alias[0] if alias else k
    if "game_tick" in accepted and len(accepted) != len(defs):
        raise SystemExit(f"unlowered functions: {sorted(defs.keys() - accepted.keys())}")
    return accepted


def packed(typ, x):
    if typ == "Coord":
        return f"lower_pack({x})"
    if "*" in typ:
        return f"lower_address({x})"
    if typ == "uint16_t":
        return f"(uint16_t)({x})"
    return f"(uint8_t)({x})"


def hook(unit, m, descriptions, api):
    ret, name, args, _ = m.groups()
    k = key(unit, name)
    ret = ret.replace("static ", "").replace("inline ", "").strip()
    params = [ARGS.match(" ".join(p.split())).groups() for p in args.split(",")]
    passed = {}
    desc = []
    call = []
    scratch = []
    extras = []
    before, out, actual = [], [], []
    for typ, arg in params:
        typ = typ.strip()
        call.append(arg)
        if typ in ("Board *", "const Board *", "WorkRam *", "const WorkRam *"):
            continue
        if (k, arg) in {("bcd_add", "carry_out"), ("top_bit", "index"),
                        ("draw_digit", "blanks"), ("take_task", "task"),
                        ("next_slot", "cursor")}:
            t = typ.rstrip("* ")
            init = f" = *{arg}" if arg in ("cursor", "blanks") else " = {0}"
            before.append(f"{t} local_{arg}{init};")
            call[-1] = f"&local_{arg}"
            if arg == "task":
                extras.append("(ref ? lower_pack_task(local_task) : 0)")
                out.append("if (lo.a & 255u) *task = (Task){(uint8_t)lo.x, (uint8_t)(lo.x >> 8)};")
                actual.append("((lo.a & 255u) ? lo.x : 0)")
                continue
            extras.append("local_" + arg)
            reg = dict(blanks="a", cursor="y", index="x", carry_out="x")[arg]
            actual.append(f"({t})lo.{reg}")
            out.append(f"*{arg} = ({t})lo.{reg};")
            if arg not in ("cursor", "blanks"):
                continue
            typ, arg = t, "*" + arg
        if typ == "const char *":
            # Only put_text accepts host strings. Marshal into private bus RAM.
            val = f"lower_text({arg})"
        else:
            if (k, arg) == ("fill_bytes", "n"):
                typ = "uint16_t"
            val = packed(typ, arg)
        word = "*" in typ or typ in ("uint16_t", "Coord")
        reg = next((r for r in ("xy" if word else "axy") if r not in passed), None)
        if reg:
            passed[reg] = val
            desc.append(reg.upper() + "=" + arg)
        else:
            desc.append("ARG" + str(len(scratch)) + "=" + arg)
            scratch.append(f"(uint8_t)({val})")
            if word:
                scratch.append(f"(uint8_t)(({val}) >> 8)")
    if ret == "Coord":
        ret_expr = "(Coord){(uint8_t)lo.x, (uint8_t)(lo.x >> 8)}"
    elif "*" in ret:
        ret_expr = f"({ret})lower_pointer(lo.x)"
    elif ret == "uint16_t":
        ret_expr = "lo.x"
    elif ret == "bool":
        ret_expr = "(uint8_t)lo.a != 0"
    elif ret == "uint8_t":
        ret_expr = "(uint8_t)lo.a"
    elif ret != "void":
        raise SystemExit(f"unknown return type {ret}")
    descriptions[k] = ", ".join(desc)
    init = ["L65Regs lo = {" + ", ".join(passed.get(r, "0") for r in "axy") + "};"]
    init += [f"l65_poke_dp({i}, {v});" for i, v in enumerate(scratch)]
    run = [f"lower_run(LF_{k}, &lo);", *out]
    if ret != "void":
        run.append(f"{ret} result = {ret_expr};")
    done = "return" + (" result" if ret != "void" else "") + ";"
    # The separate probe executable calls these directly on disposable
    # boards, including between vblank and a partly drawn foreground task.
    if not m[1].startswith("static") and args.startswith("Board *b"):
        api.append(f"{ret} {name}({args})\n{{")
        api.extend("\t" + line for line in ["lower_bind(b);", *init, *run, done])
        api.append("}\n")
    lines = []
    if k in ("game_tick", "game_reset"):
        lines.append("lower_bind(b);")
    lines.append(f"if (lower_limit >= LF_{k}) {{")
    lines.extend("\t" + line for line in init)
    lines.append(f"\tif (lower_audit == LF_{k}) {{")
    lines.extend("\t\t" + v for v in before)
    lines.append("\t\tlower_save();")
    lines.append("\t\t" + (f"{ret} ref = " if ret != "void" else "") +
                 name + "(" + ", ".join(call) + ");")
    first = packed(ret, "ref") if ret != "void" else "0"
    lines.append(f"\t\tlower_restore({first}, {extras[0] if extras else '0'});")
    lines.append("\t}")
    lines.extend("\t" + line for line in run)
    first = packed(ret, "result") if ret != "void" else "0"
    lines += [f"\tif (lower_audit == LF_{k})",
              f"\t\tlower_check(LF_{k}, {first}, {actual[0] if actual else '0'});",
              "\t" + done, "}"]
    return "\n\t" + "\n\t".join(lines)


def generate():
    entries = ordered()
    descriptions = {}
    api = ['#include "game.h"', '#include "bridge.h"', ""]
    dest = BUILD / "c"
    dest.mkdir(parents=True, exist_ok=True)
    for path in sorted(BASE.glob("*.c")) + [BASE / "game.h"]:
        if path.stem in HOST:
            continue
        code = path.read_text()
        for m in reversed(list(FUNC.finditer(code))):
            if key(path.stem, m[2]) in entries:
                at = m.start(4)
                code = code[:at] + hook(path.stem, m, descriptions, api) + code[at:]
            elif m[2] == "game_reset":
                at = m.start(4)
                code = code[:at] + "\n\tlower_bind(b);" + code[at:]
        if path.suffix == ".h":
            code = code.replace('#include "lift.h"', '#include "lift.h"\n#include "bridge.h"')
        (dest / path.name).write_text(code)
    asm = ["* Generated JSR/RTL entries. Four bytes per routine."]
    ids = ["/* Generated by py/lower/generate.py */", "#pragma once", "enum {"]
    names = []
    for i, name in enumerate(SELF + list(entries)):
        ids.append(f"\tLF_{name} = {i},")
        names.append(f'\t"{name}",')
        asm.extend([f"\tjsr\t{entries.get(name,name)}\t; {i} {descriptions.get(name,'')}", "\trtl"])
    ids.extend([f"\tLF_FIRST = {len(SELF)}, LF_COUNT = {len(names)}", "};",
                "#ifdef LOWER_NAMES", "static const char *const names[LF_COUNT] = {",
                *names, "};", "#endif"])
    (BUILD / "test_api.c").write_text("\n".join(api) + "\n")
    (BUILD / "entries.s").write_text("\n".join(asm) + "\n")
    (BUILD / "entries.h").write_text("\n".join(ids) + "\n")


if __name__ == "__main__":
    if "--ready" in sys.argv:
        defs = sources()
        todo = defs.keys() - ordered().keys()
        for k, (unit, deps) in defs.items():
            if k in todo and not deps.intersection(todo):
                print(unit, k)
    else:
        generate()
