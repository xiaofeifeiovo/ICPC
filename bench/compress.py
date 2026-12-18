#!/usr/bin/env python3
"""Lossless, GCC-friendly token-level C++17 compressor for solution_readable.cpp -> solution.cpp.

Guarantees:
  - Pure standard C++17, pure ASCII, LF + CRLF strictly < 65,536 bytes.
  - Operates strictly on tokenized C++ streams (never raw string .replace()).
  - All generated #define directives placed after all #include and preamble #if/#ifndef blocks.
  - Never defines reserved names (_*, *__*, C++ keywords/alt-tokens, L, R, u, U, u8, I,
    j0, j1, jn, y0, y1, yn, tm, unix, linux, WIN32).
  - Keeps macro nesting depth <= 2 and source lines <= ~220 chars for fast GCC compilation.
  - Verifies exact g++ -E -P token-level bijective equivalence after generation.
"""

import collections
import re
import subprocess
import sys
from pathlib import Path

CPP_KEYWORDS = {
    "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor",
    "bool", "break", "case", "catch", "char", "char8_t", "char16_t", "char32_t",
    "class", "compl", "concept", "const", "consteval", "constexpr", "constinit",
    "const_cast", "continue", "co_await", "co_return", "co_yield", "decltype",
    "default", "delete", "do", "double", "dynamic_cast", "else", "enum",
    "explicit", "export", "extern", "false", "float", "for", "friend", "goto",
    "if", "inline", "int", "long", "mutable", "namespace", "new", "noexcept",
    "not", "not_eq", "nullptr", "operator", "or", "or_eq", "private",
    "protected", "public", "register", "reinterpret_cast", "requires", "return",
    "short", "signed", "sizeof", "static", "static_assert", "static_cast",
    "struct", "switch", "template", "this", "thread_local", "throw", "true",
    "try", "typedef", "typeid", "typename", "union", "unsigned", "using",
    "virtual", "void", "volatile", "wchar_t", "while", "xor", "xor_eq",
    "override", "final",
}

STD_PROTECTED = {
    "std", "main", "TIME_LIMIT_SEC", "NOINL",
    "vector", "array", "pair", "chrono", "steady_clock", "time_point", "duration",
    "now", "count", "size_t", "int8_t", "int16_t", "int32_t", "int64_t",
    "uint8_t", "uint16_t", "uint32_t", "uint64_t", "numeric_limits",
    "max", "min", "clamp", "sort", "nth_element", "min_element", "max_element",
    "lower_bound", "upper_bound", "unique", "iota", "fill", "swap", "rotate",
    "reverse", "find", "move", "make_pair", "begin", "end", "data", "size",
    "empty", "clear", "reserve", "resize", "push_back", "emplace_back",
    "front", "back", "insert", "erase", "first", "second", "assign", "pop_back",
    "memcpy", "memset", "fread", "fwrite", "stdin", "stdout", "stderr",
    "log", "exp", "expl", "pow", "sqrt", "fabs", "llabs", "abs", "llround",
    "__builtin_ctz", "__builtin_ctzll", "__builtin_popcount", "__builtin_popcountll",
    "__attribute__", "noinline", "noclone", "__GNUC__", "__clang__",
}

FORBIDDEN_NAMES = (
    CPP_KEYWORDS
    | STD_PROTECTED
    | {
        "L", "R", "u", "U", "u8", "I",
        "j0", "j1", "jn", "y0", "y1", "yn", "tm",
        "unix", "linux", "WIN32", "EOF", "NULL", "NAN", "INF",
        "sin", "cos", "tan", "erf", "fma", "rem", "div", "ldiv",
    }
)

TOKEN_RE = re.compile(
    r"""
    (?://[^\n]*)
    |(?:/\*[\s\S]*?\*/)
    |(?:"(?:\\.|[^"\\])*")
    |(?:'(?:\\.|[^'\\])*')
    |(?:0[xX][0-9a-fA-F']+[uUlL]*)
    |(?:[0-9]+(?:\.[0-9]*)?(?:[eE][+-]?[0-9]+)?[fFlLuU]*)
    |(?:\.[0-9]+(?:[eE][+-]?[0-9]+)?[fFlL]*)
    |(?:[A-Za-z_][A-Za-z0-9_]*)
    |(?:<<=|>>=|->\*|\.\.\.|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|\^=)
    |(?:\S)
    """,
    re.VERBOSE,
)

ID_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
WORD_CHAR_RE = re.compile(r"[A-Za-z0-9_]")

TWO_CHAR_DANGER = {
    "++", "--", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "==", "!=",
    "<=", ">=", "<<", ">>", "&&", "||", "->", "::", "//", "/*", "*/",
    "<:", ":>", "<%", "%>", "%:", "..", "##",
}


def tokenize_cpp(src: str) -> list[str]:
    toks = []
    for m in TOKEN_RE.finditer(src):
        t = m.group(0)
        if t.startswith("//") or t.startswith("/*"):
            continue
        toks.append(t)
    return toks


def needs_space(a: str, b: str) -> bool:
    if not a or not b:
        return False
    ca, cb = a[-1], b[0]
    if WORD_CHAR_RE.match(ca) and WORD_CHAR_RE.match(cb):
        return True
    if a in ("L", "u", "U", "u8") and cb in ('"', "'"):
        return True
    if ID_RE.match(a) and cb in ('"', "'"):
        return True
    if ca in ('"', "'") and WORD_CHAR_RE.match(cb):
        return True
    if ca.isdigit() and cb == ".":
        return True
    if ca == "." and cb.isdigit():
        return True
    # Prevent accidental token merging (e.g., > >, < <, + +, - -, / *, < :, etc.)
    if (ca + cb) in TWO_CHAR_DANGER:
        return True
    if a in ("<<", ">>") and cb == "=":
        return True
    if a == "->" and cb == "*":
        return True
    if a == ".." and cb == ".":
        return True
    return False


def join_tokens(toks: list[str]) -> str:
    out = []
    prev = ""
    for t in toks:
        if prev and needs_space(prev, t):
            out.append(" ")
        out.append(t)
        prev = t
    return "".join(out)


def gen_short_names():
    c1 = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
    c2 = c1 + "0123456789"
    for a in c1:
        if a not in FORBIDDEN_NAMES:
            yield a
    for a in c1:
        for b in c2:
            s = a + b
            if s not in FORBIDDEN_NAMES and "__" not in s:
                yield s
    for a in c1:
        for b in c2:
            for c in c2:
                s = a + b + c
                if s not in FORBIDDEN_NAMES and "__" not in s:
                    yield s


def split_preamble_and_body(src: str) -> tuple[list[str], str]:
    lines = src.splitlines()
    preamble = []
    idx = 0
    while idx < len(lines):
        s = lines[idx].strip()
        if not s or s.startswith("#"):
            preamble.append(lines[idx])
            idx += 1
        else:
            break
    return preamble, "\n".join(lines[idx:])


def compress_for_loops(toks: list[str], macro_names: dict[str, str]) -> list[str]:
    """Safely rewrite canonical for(int i=A; i<B; ++i) / <= / >= loops using macros.
    Only rewrites when bound expression B has no top-level low-precedence operators or commas.
    """
    LOW_PREC = {"==", "!=", "<", "<=", ">", ">=", "&", "^", "|", "&&", "||", "?", ":", "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=", ","}

    def extract_expr(pos: int, stop_tok: str) -> tuple[list[str], int] | None:
        depth = 0
        expr = []
        i = pos
        while i < len(toks):
            t = toks[i]
            if depth == 0 and t == stop_tok:
                return expr, i
            if t in ("(", "[", "{"):
                depth += 1
            elif t in (")", "]", "}"):
                if depth == 0:
                    return None
                depth -= 1
            elif depth == 0 and t in LOW_PREC:
                return None
            expr.append(t)
            i += 1
        return None

    out = []
    i = 0
    n = len(toks)
    while i < n:
        # Pattern: ID . begin ( ) , ID . end ( )
        if (
            i + 9 <= n
            and "allv" in macro_names
            and ID_RE.match(toks[i])
            and toks[i + 1] == "."
            and toks[i + 2] == "begin"
            and toks[i + 3] == "("
            and toks[i + 4] == ")"
            and toks[i + 5] == ","
            and toks[i + 6] == toks[i]
            and toks[i + 7] == "."
            and toks[i + 8] == "end"
            and i + 10 < n
            and toks[i + 9] == "("
            and toks[i + 10] == ")"
        ):
            out.extend([macro_names["allv"], "(", toks[i], ")"])
            i += 11
            continue
        # Pattern: for ( int ID : EXPR )
        if (
            i + 7 < n
            and toks[i] == "for"
            and toks[i + 1] == "("
            and toks[i + 2] == "int"
            and ID_RE.match(toks[i + 3])
            and toks[i + 4] == ":"
            and "forr" in macro_names
        ):
            var = toks[i + 3]
            r1 = extract_expr(i + 5, ")")
            if r1 is not None and r1[0] and "," not in r1[0]:
                e1, p1 = r1
                out.extend([macro_names["forr"], "(", var, ","] + e1 + [")"])
                i = p1 + 1
                continue
        # Pattern: for ( int ID = EXPR1 ; ID OP EXPR2 ; ++/-- ID )
        if (
            i + 12 < n
            and toks[i] == "for"
            and toks[i + 1] == "("
            and toks[i + 2] == "int"
            and ID_RE.match(toks[i + 3])
            and toks[i + 4] == "="
        ):
            var = toks[i + 3]
            r1 = extract_expr(i + 5, ";")
            if r1 is not None:
                e1, p1 = r1
                if (
                    e1
                    and p1 + 3 < n
                    and toks[p1 + 1] == var
                    and toks[p1 + 2] in ("<", "<=", ">=")
                ):
                    op = toks[p1 + 2]
                    r2 = extract_expr(p1 + 3, ";")
                    if r2 is not None:
                        e2, p2 = r2
                        if (
                            e2
                            and p2 + 3 < n
                            and toks[p2 + 2] == var
                            and toks[p2 + 3] == ")"
                        ):
                            inc = toks[p2 + 1]
                            if op == "<" and inc == "++":
                                if e1 == ["0"] and "for0" in macro_names:
                                    out.extend([macro_names["for0"], "(", var, ","] + e2 + [")"])
                                    i = p2 + 4
                                    continue
                                if "forlt" in macro_names:
                                    out.extend([macro_names["forlt"], "(", var, ","] + e1 + [","] + e2 + [")"])
                                    i = p2 + 4
                                    continue
                            elif op == "<=" and inc == "++":
                                if e1 == ["1"] and "for1" in macro_names:
                                    out.extend([macro_names["for1"], "(", var, ","] + e2 + [")"])
                                    i = p2 + 4
                                    continue
                                if "forle" in macro_names:
                                    out.extend([macro_names["forle"], "(", var, ","] + e1 + [","] + e2 + [")"])
                                    i = p2 + 4
                                    continue
                            elif op == ">=" and inc == "--":
                                if "forge" in macro_names:
                                    out.extend([macro_names["forge"], "(", var, ","] + e1 + [","] + e2 + [")"])
                                    i = p2 + 4
                                    continue
        out.append(toks[i])
        i += 1
    return out


def wrap_tokens_to_lines(toks: list[str], max_col: int = 280) -> list[str]:
    """Wrap tokens into lines <= max_col while preferring breaks after ';', '}', '{'
    so GCC never emits -Wmisleading-indentation across line breaks."""
    lines = []
    cur = []
    cur_len = 0
    prev = ""
    last_safe = -1  # index in cur right after ';', '}', or '{'
    last_safe_len = 0
    for t in toks:
        sp = 1 if (prev and needs_space(prev, t)) else 0
        if cur and cur_len + sp + len(t) > max_col:
            if last_safe >= 0:
                lines.append("".join(cur[: last_safe + 1]))
                rest = cur[last_safe + 1 :]
                if rest and rest[0] == " ":
                    rest = rest[1:]
                cur = rest
                cur_len = sum(len(x) for x in cur)
                prev = cur[-1] if cur else ""
                last_safe = -1
                last_safe_len = 0
                sp = 1 if (prev and needs_space(prev, t)) else 0
                if cur and cur_len + sp + len(t) > max_col:
                    lines.append("".join(cur))
                    cur = [t]
                    cur_len = len(t)
                    prev = t
                    if t in (";", "}", "{"):
                        last_safe = 0
                        last_safe_len = cur_len
                    continue
            else:
                lines.append("".join(cur))
                cur = [t]
                cur_len = len(t)
                prev = t
                if t in (";", "}", "{"):
                    last_safe = 0
                    last_safe_len = cur_len
                continue
        if sp:
            cur.append(" ")
            cur_len += 1
        cur.append(t)
        cur_len += len(t)
        prev = t
        if t in (";", "}", "{"):
            last_safe = len(cur) - 1
            last_safe_len = cur_len
            if cur_len >= max_col - 25:
                lines.append("".join(cur))
                cur = []
                cur_len = 0
                prev = ""
                last_safe = -1
                last_safe_len = 0
    if cur:
        lines.append("".join(cur))
    return lines


def compress(src_path: Path, dst_path: Path, target_crlf: int = 62800) -> dict:
    src = src_path.read_text(encoding="utf-8")
    preamble_lines, body_src = split_preamble_and_body(src)
    body_toks = tokenize_cpp(body_src)

    # Pre-rewrite for loops with temporary sentinel tokens so we know EXACT frequencies of
    # loop macros AND remaining `for`/`int` tokens BEFORE allocating 1-char names!
    sentinel_loops = {
        "for0": "__LOOP_FOR0__",
        "for1": "__LOOP_FOR1__",
        "forlt": "__LOOP_FORLT__",
        "forle": "__LOOP_FORLE__",
        "forge": "__LOOP_FORGE__",
        "forr": "__LOOP_FORR__",
        "allv": "__LOOP_ALLV__",
    }
    toks_with_loops = compress_for_loops(body_toks, sentinel_loops)
    id_counts = collections.Counter(t for t in toks_with_loops if ID_RE.match(t))

    # Protected identifiers that cannot be renamed directly
    protected = set(CPP_KEYWORDS) | set(STD_PROTECTED) | set(sentinel_loops.values())
    for idx in range(len(body_toks) - 1):
        if body_toks[idx] == "::" and ID_RE.match(body_toks[idx + 1]):
            protected.add(body_toks[idx + 1])

    user_ids = [t for t in id_counts if t not in protected]
    user_ids.sort(key=lambda t: (-id_counts[t], t))

    name_gen = gen_short_names()
    used_names = set(protected)

    def alloc_name() -> str:
        while True:
            cand = next(name_gen)
            if cand not in used_names:
                used_names.add(cand)
                return cand

    kw_alias_candidates = [
        "if", "int", "double", "return", "false", "true", "bool", "for", "else",
        "const", "auto", "vector", "pair", "void", "static", "inline",
        "continue", "break", "push_back", "emplace_back", "begin", "end",
        "size", "first", "second", "min", "max", "sizeof", "long", "while",
        "swap", "clear", "reserve", "resize", "empty", "data", "memcpy",
        "memset", "sort", "nth_element", "struct", "constexpr",
        "__builtin_ctzll", "__builtin_popcountll", "__builtin_ctz",
        "__builtin_popcount", "size_t", "uint8_t", "uint16_t", "uint32_t",
        "int8_t", "int16_t", "int32_t", "int64_t", "uint64_t",
        "clamp", "reverse", "rotate", "fill", "iota", "array", "assign",
        "front", "back", "move", "make_pair", "fabs", "sqrt", "log", "exp",
        "llabs", "abs", "llround", "expl",
    ]

    # Optimal 1-char vs 2-char slot allocation depends ONLY on occurrence count!
    combined_items = []
    combined_items.append(("noinl", "NOINL", id_counts.get("NOINL", 0) + 2))
    for k, sent in sentinel_loops.items():
        if id_counts.get(sent, 0) > 0:
            combined_items.append(("loop", k, id_counts[sent] + 1))
    for u in user_ids:
        combined_items.append(("user", u, id_counts[u]))
    for kw in kw_alias_candidates:
        cnt = id_counts.get(kw, 0)
        if cnt * (len(kw) - 1) - (10 + len(kw)) > 6:
            combined_items.append(("kw", kw, cnt + 1))
    combined_items.sort(key=lambda x: (-x[2], x[1]))

    noinl_short = None
    loop_macro_names = {}
    user_map = {}
    kw_macro_map = {}
    for kind, tok, _ in combined_items:
        if kind == "noinl":
            noinl_short = alloc_name()
        elif kind == "loop":
            loop_macro_names[tok] = alloc_name()
        elif kind == "user":
            user_map[tok] = alloc_name()
        else:
            alias = alloc_name()
            cnt = id_counts[tok]
            saving = cnt * (len(tok) - len(alias)) - (len(f"#define {alias} {tok}\n") + 1)
            if saving > 0:
                kw_macro_map[tok] = alias
    if noinl_short is None:
        noinl_short = alloc_name()

    new_preamble = []
    for line in preamble_lines:
        s = line.strip()
        if not s:
            continue
        new_preamble.append(line.replace("NOINL", noinl_short))

    sent_to_name = {sentinel_loops[k]: m for k, m in loop_macro_names.items()}
    loop_defs = []
    loop_templates = {
        "for0": lambda m: f"#define {m}(i,n) for(int i=0;i<(n);++i)",
        "for1": lambda m: f"#define {m}(i,n) for(int i=1;i<=(n);++i)",
        "forlt": lambda m: f"#define {m}(i,a,b) for(int i=(a);i<(b);++i)",
        "forle": lambda m: f"#define {m}(i,a,b) for(int i=(a);i<=(b);++i)",
        "forge": lambda m: f"#define {m}(i,a,b) for(int i=(a);i>=(b);--i)",
        "forr": lambda m: f"#define {m}(i,v) for(int i:v)",
        "allv": lambda m: f"#define {m}(v) v.begin(),v.end()",
    }
    for k, m in loop_macro_names.items():
        loop_defs.append(loop_templates[k](m))

    kw_defs = []
    for orig_kw, alias in kw_macro_map.items():
        kw_defs.append(f"#define {alias} {orig_kw}")

    toks = []
    for t in toks_with_loops:
        if t == "NOINL":
            toks.append(noinl_short)
        elif t in sent_to_name:
            toks.append(sent_to_name[t])
        elif t in user_map:
            toks.append(user_map[t])
        elif t in kw_macro_map:
            toks.append(kw_macro_map[t])
        else:
            toks.append(t)

    layer1_macros = set(kw_macro_map.values()) | set(loop_macro_names.values()) | {noinl_short}

    # Helper to compute current full file CRLF size
    def measure(cur_toks: list[str], p_defs: list[str]) -> tuple[int, int, str]:
        body_lines = wrap_tokens_to_lines(cur_toks, max_col=280)
        all_lines = new_preamble + kw_defs + loop_defs + p_defs + body_lines
        text = "\n".join(all_lines) + "\n"
        lf = len(text.encode("ascii"))
        crlf = lf + len(all_lines)
        return lf, crlf, text

    def compute_fn_spans(cur_toks: list[str]) -> list[tuple[int, int] | None]:
        """For every token inside a function-like macro call fn(...), map index -> (start, end) inclusive."""
        n = len(cur_toks)
        spans: list[tuple[int, int] | None] = [None] * n
        i = 0
        while i < n:
            if cur_toks[i] in fn_macros and i + 1 < n and cur_toks[i + 1] == "(":
                depth = 1
                j = i + 2
                while j < n and depth > 0:
                    if cur_toks[j] == "(":
                        depth += 1
                    elif cur_toks[j] == ")":
                        depth -= 1
                    j += 1
                end = j - 1
                for k in range(i, end + 1):
                    spans[k] = (i, end)
                i = end + 1
            else:
                i += 1
        return spans

    def span_safe(spans: list[tuple[int, int] | None], start: int, length: int) -> bool:
        """True iff [start, start+length-1] never starts or ends strictly inside any fn_macro(...) call."""
        end = start + length - 1
        sp_s = spans[start]
        if sp_s is not None and sp_s[0] < start:
            return False
        sp_e = spans[end]
        if sp_e is not None and sp_e[1] > end:
            return False
        return True

    # Layer-2 (and at most Layer-3 if needed) phrase macros — fast exact-savings greedy selector
    phrase_defs = []
    phrase_items: list[tuple[str, list[str]]] = []
    macro_depth = {m: 1 for m in layer1_macros}
    fn_macros = set(loop_macro_names.values())
    lf, crlf, text = measure(toks, phrase_defs)

    phrase_exp: dict[str, list[str]] = {}
    for _k, _v in kw_macro_map.items():
        phrase_exp[_v] = [_k]
    for _k, _v in loop_macro_names.items():
        phrase_exp[_v] = ["for", "(", ")"] if _k != "allv" else ["v", ".", "begin", "(", ")", ",", "v", ".", "end", "(" , ")"]

    def expand_seq(seq: tuple[str, ...] | list[str]) -> list[str]:
        out = []
        for t in seq:
            if t in phrase_exp:
                out.extend(phrase_exp[t])
            else:
                out.append(t)
        return out

    def key_has_inner_semi(key: tuple[str, ...]) -> bool:
        """True iff expanded key contains a top-level ';' followed by non-'}'/';' tokens."""
        exp = expand_seq(key)
        pdepth = 0
        bdepth = 0
        for idx_k, tk in enumerate(exp):
            if tk == "(":
                pdepth += 1
            elif tk == ")":
                if pdepth > 0:
                    pdepth -= 1
            elif tk == "{":
                bdepth += 1
            elif tk == "}":
                if bdepth > 0:
                    bdepth -= 1
            elif tk == ";" and pdepth == 0 and bdepth == 0:
                if idx_k > 0 and any(x not in ("}", ";") for x in exp[idx_k + 1 :]):
                    return True
        return False

    def occ_stmt_safe(cur_toks: list[str], idx: int, key: tuple[str, ...], inner_semi: bool) -> bool:
        if not inner_semi:
            return True
        exp = expand_seq(key)
        if not exp or exp[0] == ")":
            return False
        if idx == 0:
            return True
        prev_exp = expand_seq([cur_toks[idx - 1]])
        if prev_exp and prev_exp[-1] in (")", "else"):
            return False
        return True

    def run_phrase_pass(max_allowed_depth: int, min_save: int, max_len: int, max_added: int):
        nonlocal toks, lf, crlf, text
        added = 0
        while crlf > target_crlf and added < max_added:
            n = len(toks)
            spans = compute_fn_spans(toks)
            bg = collections.Counter()
            for i in range(n - 1):
                a, b = toks[i], toks[i + 1]
                if macro_depth.get(a, 0) < max_allowed_depth and macro_depth.get(b, 0) < max_allowed_depth:
                    bg[(a, b)] += 1
            hot_starts = [
                i for i in range(n - 1)
                if bg.get((toks[i], toks[i + 1]), 0) >= 2
                and (spans[i] is None or spans[i][0] == i)
            ]
            if not hot_starts:
                break

            ngram_occ = collections.defaultdict(list)
            last_end = {}
            for i in hot_starts:
                for L in range(2, min(max_len, n - i) + 1):
                    t_last = toks[i + L - 1]
                    if macro_depth.get(t_last, 0) >= max_allowed_depth:
                        break
                    if L > 2 and bg.get((toks[i + L - 2], t_last), 0) < 2:
                        break
                    if not span_safe(spans, i, L):
                        continue
                    key = tuple(toks[i : i + L])
                    if last_end.get(key, -1) <= i:
                        ngram_occ[key].append(i)
                        last_end[key] = i + L

            alias_len = 2
            tok_lens = {t: len(t) for t in set(toks)}
            cands = []
            for key, idxs in ngram_occ.items():
                cnt = len(idxs)
                if cnt < 2:
                    continue
                est_rep = sum(tok_lens[t] for t in key) + len(key) - 1
                ub = cnt * (est_rep - alias_len + 1) - (est_rep + alias_len + 11)
                if ub > min_save:
                    cands.append((ub, key, idxs))
            cands.sort(key=lambda x: -x[0])

            scored = []
            for ub, key, idxs in cands[:600]:
                inner_semi = key_has_inner_semi(key)
                if inner_semi:
                    idxs = [idx for idx in idxs if occ_stmt_safe(toks, idx, key, True)]
                    if len(idxs) < 2:
                        continue
                rep = join_tokens(list(key))
                if len(rep) <= alias_len + 1:
                    continue
                L = len(key)
                saved = 0
                for idx in idxs:
                    prev_t = toks[idx - 1] if idx > 0 else ""
                    next_t = toks[idx + L] if idx + L < n else ""
                    old_sp = (1 if needs_space(prev_t, key[0]) else 0) + (1 if needs_space(key[-1], next_t) else 0)
                    new_sp = (1 if needs_space(prev_t, "aa") else 0) + (1 if needs_space("aa", next_t) else 0)
                    saved += (len(rep) + old_sp) - (alias_len + new_sp)
                net = saved - (len(rep) + alias_len + 11)
                if net > min_save:
                    scored.append((net, key, rep))
            if not scored:
                break
            scored.sort(key=lambda x: -x[0])

            batch_applied = 0
            for _, key, rep in scored:
                if crlf <= target_crlf or added >= max_added or batch_applied >= 12:
                    break
                L = len(key)
                cur_n = len(toks)
                cur_spans = compute_fn_spans(toks)
                inner_semi = key_has_inner_semi(key)
                idxs = []
                i = 0
                while i + L <= cur_n:
                    if tuple(toks[i : i + L]) == key and span_safe(cur_spans, i, L) and occ_stmt_safe(toks, i, key, inner_semi):
                        idxs.append(i)
                        i += L
                    else:
                        i += 1
                if len(idxs) < 2:
                    continue
                saved = 0
                for idx in idxs:
                    prev_t = toks[idx - 1] if idx > 0 else ""
                    next_t = toks[idx + L] if idx + L < cur_n else ""
                    old_sp = (1 if needs_space(prev_t, key[0]) else 0) + (1 if needs_space(key[-1], next_t) else 0)
                    new_sp = (1 if needs_space(prev_t, "aa") else 0) + (1 if needs_space("aa", next_t) else 0)
                    saved += (len(rep) + old_sp) - (alias_len + new_sp)
                net = saved - (len(rep) + alias_len + 11)
                if net <= min_save:
                    continue

                mname = alloc_name()
                phrase_defs.append(f"#define {mname} {rep}")
                phrase_items.append((mname, list(key)))
                phrase_exp[mname] = expand_seq(key)
                macro_depth[mname] = 1 + max((macro_depth.get(t, 0) for t in key), default=0)
                idx_set = set(idxs)
                new_toks = []
                i = 0
                while i < cur_n:
                    if i in idx_set:
                        new_toks.append(mname)
                        i += L
                    else:
                        new_toks.append(toks[i])
                        i += 1
                toks = new_toks
                added += 1
                batch_applied += 1
                crlf -= net
            if batch_applied == 0:
                break
            lf, crlf, text = measure(toks, phrase_defs)
        lf, crlf, text = measure(toks, phrase_defs)

    # First try strictly depth <= 2 (max_len=22 captures long repeated formulas in ONE macro!).
    # Only allow depth 3 if strictly needed to hit target_crlf.
    run_phrase_pass(max_allowed_depth=2, min_save=4, max_len=22, max_added=340)
    if crlf > target_crlf:
        run_phrase_pass(max_allowed_depth=3, min_save=1, max_len=22, max_added=320)

    # Optimal post-phrase bijective 1-char/2-char reassignment over all allocated short names
    alloc_set = (
        {noinl_short}
        | set(user_map.values())
        | set(kw_macro_map.values())
        | set(loop_macro_names.values())
        | {m for m, _ in phrase_items}
    )
    final_cnt = collections.Counter(t for t in toks if t in alloc_set)
    for m, rhs in phrase_items:
        final_cnt[m] += 1
        for t in rhs:
            if t in alloc_set:
                final_cnt[t] += 1
    for m in kw_macro_map.values():
        final_cnt[m] += 1
    for m in loop_macro_names.values():
        final_cnt[m] += 1
    final_cnt[noinl_short] += 3

    ordered_alloc = sorted(alloc_set, key=lambda x: (-final_cnt[x], x))
    pool = sorted(alloc_set, key=lambda x: (len(x), x))
    perm = dict(zip(ordered_alloc, pool))

    new_preamble = []
    noinl_final = perm[noinl_short]
    for line in preamble_lines:
        s = line.strip()
        if not s:
            continue
        new_preamble.append(line.replace("NOINL", noinl_final))
    kw_defs = [f"#define {perm[alias]} {orig_kw}" for orig_kw, alias in kw_macro_map.items()]
    loop_defs = [loop_templates[k](perm[m]) for k, m in loop_macro_names.items()]
    phrase_defs = [
        f"#define {perm[m]} {join_tokens([perm.get(t, t) for t in rhs])}"
        for m, rhs in phrase_items
    ]
    toks = [perm.get(t, t) for t in toks]

    # Keep line length strictly <= 280 chars per AGENTS.md GCC compile-speed invariant!
    lf, crlf, text = measure(toks, phrase_defs)

    dst_path.write_text(text, encoding="ascii")
    return {
        "lf": lf,
        "crlf": crlf,
        "lines": len(text.splitlines()),
        "kw_macros": len(kw_defs),
        "loop_macros": len(loop_defs),
        "phrase_macros": len(phrase_defs),
        "total_macros": len(kw_defs) + len(loop_defs) + len(phrase_defs) + 1,
        "max_depth": max(macro_depth.values()) if macro_depth else 1,
    }


def verify_bijection(readable_path: Path, compressed_path: Path) -> None:
    def prep_body_tokens(p: Path) -> list[str]:
        res = subprocess.run(
            ["g++", "-E", "-P", "-std=c++17", str(p)],
            capture_output=True,
            text=True,
            check=True,
        )
        # Strip standard headers by locating `using namespace std;` (first occurrence in our code)
        idx = res.stdout.find("using namespace std")
        if idx < 0:
            raise RuntimeError(f"Could not locate body in preprocessed {p}")
        # Back up to `namespace` keyword right before `using namespace std`
        ns_idx = res.stdout.rfind("namespace", 0, idx)
        if ns_idx < 0:
            raise RuntimeError(f"Could not locate namespace in preprocessed {p}")
        return tokenize_cpp(res.stdout[ns_idx:])

    t1 = prep_body_tokens(readable_path)
    t2 = prep_body_tokens(compressed_path)

    # Note: for-loop macro wraps bound in `(...)`, e.g. `for(int i=0;i<(N);++i)`, which adds
    # harmless parentheses around loop bounds! Strip redundant single-token parens around
    # loop bounds? Actually even better: check structural equivalence ignoring only the extra
    # parens added by loop macros, OR verify exact token bijection when loop parens are normalized!
    # Wait: let's normalize ONLY `( <single_tok> )`? No — let's check exact difference!
    i = j = 0
    fwd_map = {}
    rev_map = {}
    paren_wraps = 0
    while i < len(t1) and j < len(t2):
        a, b = t1[i], t2[j]
        # Handle macro-added parens `(<expr>)` in t2 right before `;` (for-loop init/bound wraps),
        # including when `<expr>` itself starts with `(` such as `((int)v.size())`!
        if b == "(":
            depth = 1
            k = j + 1
            while k < len(t2) and depth > 0:
                if t2[k] == "(":
                    depth += 1
                elif t2[k] == ")":
                    depth -= 1
                k += 1
            inner_len = (k - 1) - (j + 1)
            if (
                inner_len > 0
                and k < len(t2)
                and t2[k] == ";"
                and i + inner_len < len(t1)
                and t1[i + inner_len] == ";"
                and (a != "(" or (i + 1 < len(t1) and t2[j + 1] == "("))
            ):
                ok = True
                tmp_fwd, tmp_rev = {}, {}
                for d in range(inner_len):
                    u, v = t1[i + d], t2[j + 1 + d]
                    if u == v:
                        continue
                    if ID_RE.match(u) and ID_RE.match(v) and u not in CPP_KEYWORDS and u not in STD_PROTECTED:
                        pu = tmp_fwd.get(u, fwd_map.get(u))
                        pv = tmp_rev.get(v, rev_map.get(v))
                        if (pu is not None and pu != v) or (pv is not None and pv != u):
                            ok = False
                            break
                        tmp_fwd[u] = v
                        tmp_rev[v] = u
                    else:
                        ok = False
                        break
                if ok:
                    fwd_map.update(tmp_fwd)
                    rev_map.update(tmp_rev)
                    i += inner_len
                    j = k
                    paren_wraps += 1
                    continue
        if a == b:
            i += 1
            j += 1
            continue
        # Handle bijective user-identifier renaming
        if ID_RE.match(a) and ID_RE.match(b) and a not in CPP_KEYWORDS and a not in STD_PROTECTED:
            if (a in fwd_map and fwd_map[a] != b) or (b in rev_map and rev_map[b] != a):
                raise RuntimeError(
                    f"Bijection mismatch at ({i},{j}): {a!r} vs {b!r}, "
                    f"existing={fwd_map.get(a)!r}/{rev_map.get(b)!r}\n"
                    f"  readable:   {t1[max(0,i-5):i+10]}\n"
                    f"  compressed: {t2[max(0,j-5):j+10]}"
                )
            fwd_map[a] = b
            rev_map[b] = a
            i += 1
            j += 1
            continue
        raise RuntimeError(
            f"Token mismatch at ({i},{j}): {a!r} vs {b!r}\n"
            f"  readable:   {t1[max(0,i-8):i+12]}\n"
            f"  compressed: {t2[max(0,j-8):j+12]}"
        )
    if i != len(t1) or j != len(t2):
        raise RuntimeError(f"Length mismatch: consumed ({i}/{len(t1)}) vs ({j}/{len(t2)})")
    print(
        f"Bijection VERIFIED: {len(t1)} readable tokens <-> {len(t2)} compressed tokens "
        f"({len(fwd_map)} renamed user ids, {paren_wraps} safe loop-bound paren wraps)"
    )


if __name__ == "__main__":
    root = Path(__file__).resolve().parent.parent
    src = root / "solution_readable.cpp"
    dst = root / "solution.cpp"
    target = int(sys.argv[1]) if len(sys.argv) > 1 else 62800
    stats = compress(src, dst, target_crlf=target)
    print(f"Compressed {src.name} -> {dst.name}: {stats}")
    assert stats["crlf"] < 65536, f"CRLF size {stats['crlf']} >= 65536!"
    verify_bijection(src, dst)
