"""Readability passes over a translated function body (deterministic; mirrored in autoport-rs/src/tidy.rs).

  tidy_casts    drop doubled / no-op casts and needless Cls:: qualification of non-virtual calls
  tidy_vectors  4 (or 3) lane-by-lane float statements -> one AP_SET4 / AP_COPY4 / AP_ADD4 ... statement
  tidy_names    Ghidra temporaries (fVar7) assigned once -> a name from what they hold (direction_x)
  tidy_loops    fixed_list node + K -> &((fixed_node_T *)node)->value;  if (c) do {..} while (c) -> for

Every pass only rewrites what it can prove equivalent; if the result does not compile, autoport falls back to
the untidied body (so a pass can cost readability, never a function)."""
import re

KEYWORDS = {
    "alignas", "alignof", "and", "asm", "auto", "bool", "break", "case", "catch", "char", "class", "const",
    "continue", "default", "delete", "do", "double", "else", "enum", "explicit", "extern", "false", "float", "for",
    "friend", "goto", "if", "inline", "int", "long", "mutable", "namespace", "new", "not", "nullptr", "operator",
    "or", "private", "protected", "public", "register", "return", "short", "signed", "sizeof", "static", "struct",
    "switch", "template", "this", "throw", "true", "try", "typedef", "typename", "union", "unsigned", "using",
    "virtual", "void", "volatile", "while", "xor", "index", "result", "value", "next", "prev",
}
RE_TEMP = re.compile(r"\b[A-Za-z]{1,4}Var\d+\b")
RE_TYPE = r"[A-Za-z_]\w*(?: \*+)?"
RE_DBLCAST = re.compile(r"\((" + RE_TYPE + r")\)\(\((" + RE_TYPE + r")\)")


def _paren_end(s, i):
    d = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            d += 1
        elif s[j] == ")":
            d -= 1
            if d == 0:
                return j
    return -1


# ---------------------------------------------------------------------------------------------- casts
def tidy_casts(s, cls, ptr_types, nonvirtual):
    """ptr_types: {var: 'T *'} of parameters/locals; nonvirtual(cls, meth) -> True if Cls::meth may lose Cls::."""
    while True:                                              # (T *)((T *)x) -> ((T *)x)
        m = next((m for m in RE_DBLCAST.finditer(s) if m.group(1) == m.group(2)), None)
        if not m:
            break
        s = s[:m.start()] + "((" + m.group(2) + ")" + s[m.end():]
    if cls:                                                  # ((Cls *)(this)) -> this
        s = s.replace(f"(({cls} *)(this))", "this")
    for v, t in sorted(ptr_types.items()):                  # ((T *)(v)) -> v  when v is declared T *
        s = s.replace(f"(({t})({v}))", v)
    # x->Cls::meth( -> x->meth(: only when meth is not virtual in Cls (or a base) and x's static type is
    # provably Cls (this in a Cls method, a variable declared Cls *, or a ((Cls *)(...)) cast)
    out, pos = [], 0
    for m in re.finditer(r"->(\w+)::(\w+)\(", s):
        c, meth, before = m.group(1), m.group(2), s[:m.start()]
        static_ok = (cls == c and re.search(r"(?<![\w.>])this$", before)) or \
            re.search(r"\(\(" + re.escape(c) + r" \*\)\((?:[^()]|\([^()]*\))*\)\)$", before) or \
            any(t == c + " *" and re.search(r"(?<![\w.>])" + re.escape(v) + "$", before) for v, t in ptr_types.items())
        if static_ok and nonvirtual(c, meth):
            out.append(s[pos:m.start()] + "->" + meth + "(")
            pos = m.end()
    out.append(s[pos:])
    return "".join(out)


# ---------------------------------------------------------------------------------------------- vectors
RE_LANE_LINE = re.compile(r"^(\s*)AP_F4\((.+?)\)\[([0-3])\] = (.+);$")
RE_LANE_REF = re.compile(r"AP_F4\(")
RE_NUM = re.compile(r"-?(?:\d+\.\d*(?:e[-+]?\d+)?f|\d+)")


def _lane_template(e, k):
    """e with every AP_F4(X)[k] -> AP_F4(X)[@]; None if e indexes another lane or uses lane-dependent bits."""
    out, pos = [], 0
    for m in RE_LANE_REF.finditer(e):
        if m.start() < pos:
            continue
        end = _paren_end(e, m.end() - 1)
        if end < 0 or e[end + 1:end + 4] != f"[{k}]":
            return None
        out.append(e[pos:end + 1] + "[@]")
        pos = end + 4
    out.append(e[pos:])
    t = "".join(out)
    return None if re.search(r"\[[0-3]\]", t.replace("[@]", "")) and "AP_F4" in t else t


def _top_comma(e):
    d = 0
    for ch in e:
        d += ch in "([{"
        d -= ch in ")]}"
        if ch == "," and d == 0:
            return True
    return False


def _vec_stmt(ind, dst, n, exprs, ordered):
    """One statement for lanes 0..n-1 of dst = exprs[k], or None. ordered: the source stored lanes 0,1,2,3
    in that order (AP_SET stores in that order too, so any expressions are fine then)."""
    ts = [_lane_template(e, k) for k, e in enumerate(exprs)]
    if None in ts or len(set(ts)) != 1:
        return None
    t = ts[0]
    a = r"AP_F4\(((?:[^()]|\((?:[^()]|\([^()]*\))*\))+)\)\[@\]"
    for rx, fmt in ((rf"^{a}$", "AP_COPY{n}({d}, {0})"),
                    (rf"^-{a}$", "AP_NEG{n}({d}, {0})"),
                    (rf"^{a} \+ {a}$", "AP_ADD{n}({d}, {0}, {1})"),
                    (rf"^{a} - {a}$", "AP_SUB{n}({d}, {0}, {1})"),
                    (rf"^{a} \* {a}$", "AP_MUL{n}({d}, {0}, {1})"),
                    (rf"^{a} \* ([\w.]+)$", "AP_SCALE{n}({d}, {0}, {1})"),
                    (rf"^([\w.]+) \* {a}$", "AP_SCALE{n}({d}, {1}, {0})")):
        m = re.match(rx, t)
        if m and "," not in "".join(m.groups()) and "@" not in "".join(m.groups()):
            return ind + fmt.format(*m.groups(), n=n, d=dst) + ";"
    return None


def _set_stmt(ind, dst, n, exprs, ordered):
    if any(_top_comma(e) for e in exprs):
        return None
    if not ordered and any(dst in e for e in exprs):
        return None
    return f"{ind}AP_SET{n}({dst}, {', '.join(exprs)});"


def tidy_vectors(s):
    lines = s.split("\n")
    out, i = [], 0
    while i < len(lines):
        m = RE_LANE_LINE.match(lines[i])
        if not m:
            out.append(lines[i])
            i += 1
            continue
        ind, dst = m.group(1), m.group(2)
        lanes, order, j = {}, [], i
        while j < len(lines) and len(lanes) < 4:
            mm = RE_LANE_LINE.match(lines[j])
            if not mm or mm.group(1) != ind or mm.group(2) != dst or int(mm.group(3)) in lanes:
                break
            lanes[int(mm.group(3))] = mm.group(4)
            order.append(int(mm.group(3)))
            j += 1
        stmt = None
        for n in (4, 3):
            if set(lanes) == set(range(n)) and not _top_comma(dst):
                ex = [lanes[k] for k in range(n)]
                stmt = _vec_stmt(ind, dst, n, ex, order == sorted(order)) or \
                    _set_stmt(ind, dst, n, ex, order == sorted(order))
                break
        if stmt:
            out.append(stmt)
            i = j
        else:
            out.append(lines[i])
            i += 1
    return "\n".join(out)


# ---------------------------------------------------------------------------------------------- names
LANE = "xyzw"
SKIP_PARTS = {"m_Vector", "m_Quaternion", "m_Matrix", "col", "v", "m_pPointer", "this"}


def _base(p):
    """'returnTangentDirectionUnit__p->m_Vector' -> 'returnTangentDirectionUnit'."""
    for w in reversed(re.findall(r"[A-Za-z_]\w*", p)):
        if w in SKIP_PARTS or w in ("AP_F4",):
            continue
        w = re.sub(r"__p$", "", w)
        w = re.sub(r"^m_", "", w)
        return w
    return None


def _name_for(r):
    m = re.fullmatch(r"AP_F4\((.+)\)\[([0-3])\]", r) or re.fullmatch(r"\(?(.+?)\)?\.v\[([0-3])\]", r)
    if m:
        b = _base(m.group(1))
        return b and f"{b}_{LANE[int(m.group(2))]}"
    m = re.fullmatch(r"[\w.>()\-\[\]&* ]*?(?:->|\.)(\w+)", r)
    if m and "(" not in r:
        return re.sub(r"^m_", "", m.group(1))
    m = re.fullmatch(r".*?(?:->|\.|^)(?:\w+::)?(\w+)\((?:[^()]|\([^()]*\))*\)", r)
    if m:
        n = m.group(1)
        n = re.sub(r"^(Get|get)(?=[A-Z])", "", n)
        return n[:1].lower() + n[1:]
    return None


RE_IDENT_TOK = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
_NULLT = r"\((?:struct )?[A-Za-z_][\w:]* \*+\)0x0\b"
RE_NULL_CMP = re.compile(r"(==|!=) " + _NULLT)
RE_NULL_SET = re.compile(r" = " + _NULLT + r";")
RE_NULL_RET = re.compile(r"\breturn " + _NULLT + r";")


RE_SINGLETON = re.compile(r"\b_7hamster_g_aSingletons\[(0x[0-9a-f]+|\d+)\]")


def tidy_singletons(s, names):
    """hamster::g_aSingletons[0xa8] -> g_aSingletons[ESingletonType_LifeSystem]."""
    def sub(m):
        v = m.group(1)
        n = names.get(int(v[2:], 16) if v.startswith("0x") else int(v))
        return f"_7hamster_g_aSingletons[{n}]" if n else m.group(0)
    return RE_SINGLETON.sub(sub, s) if names else s


def tidy_nulls(s):
    """(T *)0x0 compared, assigned or returned is nullptr."""
    s = RE_NULL_CMP.sub(r"\1 nullptr", s)
    s = RE_NULL_SET.sub(" = nullptr;", s)
    return RE_NULL_RET.sub("return nullptr;", s)


def tidy_stabs(s, names, taken):
    """Original names for Ghidra temporaries ({ghidra: stabs}, tools/stabs_names.py). Renames the identifier token and
    the translator's aliases of it (uVar3__s4 -> name__s4), never a member (.x, ->x, ::x). A name already used in the
    body, a keyword or a global/function/type is not used."""
    used = set(RE_IDENT_TOK.findall(s))
    ren = {}
    for t in sorted(names, key=lambda x: (len(x), x)):
        n = names[t]
        if t not in used or n in used or n in KEYWORDS or taken(n) or n in ren.values():
            continue
        ren[t] = n
    if not ren:
        return s

    def sub(m):
        w, i = m.group(0), m.start()
        if i > 0 and s[i - 1] in ".>:":
            return w
        if w in ren:
            return ren[w]
        k = w.find("__")
        if k > 0 and w[:k] in ren:
            return ren[w[:k]] + w[k:]
        return w
    return RE_IDENT_TOK.sub(sub, s)


def tidy_names(s, taken):
    """taken(name) -> True if name is a known global/function/type (must not be shadowed)."""
    used = set(re.findall(r"\b[A-Za-z_]\w*\b", s))
    for t in sorted(set(RE_TEMP.findall(s)), key=lambda x: (len(x), x)):
        assigns = re.findall(r"^\s*" + t + r" = (.+);$", s, re.M)
        if len(assigns) != 1 or len(re.findall(r"\b" + t + r" = ", s)) != 1:   # one assignment, nowhere else
            continue
        if re.search(r"(?:^|[^&])&" + t + r"\b", s):                       # address taken
            continue
        if re.search(r"\b" + t + r" (?:[-+*/|&^]|<<|>>)= ", s) or re.search(r"\b" + t + r"(\+\+|--)|(\+\+|--)" + t + r"\b", s):
            continue
        n = _name_for(assigns[0].strip())
        if not n or not re.fullmatch(r"[A-Za-z_]\w{0,40}", n) or RE_TEMP.fullmatch(n):
            continue
        cand, k = n, 2
        while cand in used or cand in KEYWORDS or taken(cand):
            cand, k = f"{n}{k}", k + 1
            if k > 9:
                cand = None
                break
        if not cand:
            continue
        s = re.sub(r"(?<![.>:\w])" + t + r"\b", cand, s)
        used.add(cand)
    return s


# ---------------------------------------------------------------------------------------------- loops
def tidy_loops(s, fixed_nodes, node_vars):
    """fixed_nodes: {element port type: (fixed_node port type, PS2 offset of value)};
    node_vars: names declared 'fixed_list_node_pointers *'."""
    def node_elem(m):
        t, v, k = m.group(1), m.group(2), int(m.group(3))
        fn = fixed_nodes.get(t)
        if fn and v in node_vars and fn[1] == 8 * k:
            return f"(&(({fn[0]} *)({v}))->value)"
        return m.group(0)
    s = re.sub(r"\((\w+) \*\)\((\w+) \+ (\d+)\)", node_elem, s)
    lines = s.split("\n")
    changed = True
    while changed:
        changed = False
        for i in range(len(lines) - 4):
            m = re.match(r"^(\s*)if \((.+)\) \{$", lines[i])
            if not m or lines[i + 1] != m.group(1) + "  do {":
                continue
            ind, cond = m.group(1), m.group(2)
            j = i + 2                                       # the do's closing line
            while j < len(lines) and not lines[j].startswith(ind + "  }"):
                j += 1
            if j + 1 >= len(lines) or lines[j] != f"{ind}  }} while ({cond});" or lines[j + 1] != ind + "}":
                continue
            body = lines[i + 2:j]
            if not body or any(re.search(r"\bcontinue\b", l) for l in body):
                continue
            step = re.match(r"^" + ind + r"    (\w+) = (.+);$", body[-1])
            if not step or not re.search(r"\b" + step.group(1) + r"\b", cond):
                continue
            init = ""
            if i > 0:
                pm = re.match(r"^" + ind + step.group(1) + r" = (.+);$", lines[i - 1])
                if pm:
                    init = f"{step.group(1)} = {pm.group(1)}"
            new = [f"{ind}for ({init}; {cond}; {step.group(1)} = {step.group(2)}) {{"] + \
                [l[2:] if l.startswith(ind + "  ") else l for l in body[:-1]] + [ind + "}"]
            start = i - 1 if init else i
            lines[start:j + 2] = new
            changed = True
            break
    return "\n".join(lines)


def tidy_refs(s):
    """'auto *x__p = &x;' (Ghidra's pointer view of a reference parameter): x__p->f -> x.f, *x__p -> x,
    other uses -> &x; the alias line goes. Skipped if the alias is ever reassigned."""
    for m in list(re.finditer(r"^\tauto \*(\w+)__p = &\1;\n", s, re.M)):
        n = m.group(1)
        a = n + "__p"
        rest = s.replace(m.group(0), "", 1)
        if re.search(r"(?<![\w.>*])" + a + r"\s*(?:[-+*/|&^]?=(?!=)|\+\+|--)", rest) or \
                re.search(r"(\+\+|--)\s*" + a + r"\b", rest):
            continue
        rest = re.sub(r"(?<![\w.>])" + a + r"->", n + ".", rest)
        rest = re.sub(r"(?<![\w.>])" + a + r"\[0\]", n, rest)
        rest = re.sub(r"\(\*" + a + r"\)|\*\(" + a + r"\)|(?<![\w)\]])\*" + a + r"\b", n, rest)
        rest = re.sub(r"(?<![\w.>])" + a + r"\b", "(&" + n + ")", rest)
        s = rest
    return s


def tidy(s, cls, ptr_types, nonvirtual, taken, fixed_nodes, node_vars, stabs=None, singletons=None):
    s = tidy_casts(s, cls, ptr_types, nonvirtual)
    s = tidy_loops(s, fixed_nodes, node_vars)
    def node_call(m):                                   # (((&X->value)))->m -> X->value.m
        return m.group(2) + "." if len(m.group(1)) == len(m.group(3)) else m.group(0)
    s = re.sub(r"(\(+)&(\(\(\w+ \*\)\(\w+\)\)->value)(\)+)->", node_call, s)
    s = tidy_refs(s)
    s = tidy_vectors(s)
    s = tidy_nulls(s)
    s = tidy_singletons(s, singletons or {})
    s = tidy_stabs(s, stabs or {}, taken)
    s = tidy_names(s, taken)
    return s
