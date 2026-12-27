#!/usr/bin/env python3
"""What source in src/ may not contain. Run on the changed files: source_check.py FILE...

  inline assembly (__asm, _emit, naked), raw bytes placed in code, goto     a match has to be C or C++
      Except: `__asm { xchg LOCAL, eax }`, once, in the two files of BARRIER. That is the memory barrier of the
      original (MemoryBarrier() is inline assembly itself); no C gives it. Decided 2026-12-24.
      And: the one function of HAND_WRITTEN, whole, as a naked function with a single __asm block and no _emit in it. The
      original of it is assembly: it moves esp to another stack. Decided 2026-12-25; docs/acceptance.md says why.
  data or code placed in a section by hand
      Except: one-word variables in the files of BORDERS, which mark where a table or c2's own memory begins and ends.
  #pragma comment, #import, #using                                          they make the tools load or write files
      Except: #pragma comment(linker, "/alternatename:NAME=NAME"), a second name for a function and nothing else.
  #include of anything but src/ and the compiler's own headers

Each file is read twice: as written, and as the compiler sees it after macros and includes (cl /E), so that a word put
together by a macro, or hidden in a header, is found as well.

  source_check.py --only-comments REF FILE...     exit 0 when the files differ from REF in comments and spacing alone
"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "lib"))
import build, markers
from target import ROOT

WORDS = [(re.compile(r"\b(__?asm|__?emit)\b|\b__declspec\s*\(\s*naked\s*\)|\bnaked\b"), "inline assembly"),
         (re.compile(r"\bgoto\b"), "goto"),
         (re.compile(r"(#\s*pragma|__pragma\s*\()\s*(code_seg|const_seg|data_seg|bss_seg|section|alloc_text)\b|\b__declspec\s*\(\s*(allocate|code_seg)\b"),
          "placing data or code in a section by hand")]
DIRECTIVES = re.compile(r"^\s*#\s*(import|using)\b|^\s*#\s*pragma\s+comment\b|__pragma\s*\(\s*comment\b", re.M)
INCLUDE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.M)

BARRIER = {"src/unicode/console.cpp", "src/unicode/stderrconsole.cpp"}      # IsStdoutConsole, IsStderrConsole
EXCHANGE = re.compile(r"\b__asm\s*\{\s*xchg\s+[A-Za-z_]\w*\s*,\s*eax\s*\}")

# A whole function in assembly, which only this one may be. After a stack overflow it sets esp to memory it has just
# allocated and calls the exception filter there. C++ cannot set esp, and x86 has no intrinsic for it, so no C++ can match.
# NAKED takes out exactly this: one naked function of that name whose body is one __asm block without _emit (raw bytes) or
# another __asm. Whatever else is in the file is checked as everywhere. Don't add a function because it is hard: only when
# its original does something that C++ has no way to say (docs/acceptance.md, "One function in assembly").
HAND_WRITTEN = {"src/util_watson/stack_filter_b271.cpp": "StackExtendingFilter"}      # file: its one function in assembly
NAKED = r"\b__declspec\s*\(\s*naked\s*\)[\w\s]*\b%s\s*\([^{};]*\)\s*\{\s*__asm\s*\{((?:(?!\b(?:__?emit|__?asm)\b)[^{}])*)\}\s*\}"


# Where the table of start-up functions and c2's own data begin and end. In the original these are variables of dll.obj, each in
# a section of its own whose name the linker sorts to the right place, as the C runtime does for its tables. C++ has no
# other way to say it. Only data: a section with `execute` stays forbidden, and so does everything else in these files.
BORDERS = {"src/dll/borders.cpp"}
SECTION = re.compile(r'#\s*pragma\s+section\s*\(\s*""\s*,\s*read\s*(,\s*write\s*)?\)|\b__declspec\s*\(\s*allocate\s*\(\s*""\s*\)\s*\)')

# A second name for something. The names are letters, digits, _ ? @ and $, so no other option of the linker fits in.
ALIAS = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+comment[ \t]*\([ \t]*linker[ \t]*,[ \t]*"/alternatename:[\w?@$]+=[\w?@$]+"[ \t]*\)[ \t]*$', re.M | re.A)


def allowed(path, code):
    """code without the one barrier, the one function in assembly or the borders of sections that path may have."""
    path = os.path.normpath(path).replace("\\", "/")
    if path in BORDERS:
        return SECTION.sub("", code)
    if path in HAND_WRITTEN:
        return re.sub(NAKED % HAND_WRITTEN[path], lambda m: "\n" * m.group(0).count("\n"), code, count=1)
    if path not in BARRIER:
        return code
    return EXCHANGE.sub(lambda m: "\n" * m.group(0).count("\n"), code, count=1)


def strip(text):
    """Without comments and literals; line numbers stay right."""
    keep = lambda m: "\n" * m.group(0).count("\n") if m.group(0)[0] == "/" else '""'
    text = re.sub(r"\\\r?\n", " ", text)
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', keep, text, flags=re.S)


def check(path):
    out = []
    raw = open(os.path.join(ROOT, path), encoding="utf-8", errors="replace").read()
    for m in INCLUDE.finditer(raw):
        p = m.group(1).replace("\\", "/")
        if p.startswith("/") or ":" in p or ".." in p.split("/"):
            out.append("%s: #include of %s" % (path, p))
    code = allowed(path, strip(ALIAS.sub("", raw)))
    for rx, what in WORDS + [(DIRECTIVES, "a directive that makes the tools load or write files")]:
        for m in rx.finditer(code):
            out.append("%s:%d: %s: %s" % (path, code.count("\n", 0, m.start()) + 1, what, m.group(0).strip()))
    if out or not path.endswith((".cpp", ".c")):
        return out
    here = None
    part = {}
    for l in build.preprocess(path).split("\n"):
        m = re.match(r'#line \d+ "((?:[^"\\]|\\.)*)"', l)
        if m:
            here = m.group(1).replace("\\\\", "/").replace("\\", "/").lower()
            if not (here.startswith("src/") or "/src/" in here or "work/vc11/include/" in here):
                out.append("%s: includes %s" % (path, here))
        elif here and "vc11/include" not in here:
            part.setdefault(here, []).append(l)
    for f, ls in part.items():
        code = strip(ALIAS.sub("", "\n".join(ls)))
        if f.endswith(path.lower()):
            code = allowed(path, code)
        for rx, what in WORDS + [(DIRECTIVES, "a directive that makes the tools load or write files")]:
            for m in rx.finditer(code):
                out.append("%s: %s after macros, in %s: %s" % (path, what, f, m.group(0).strip()))
    return out


def only_comments(ref, paths):
    for p in paths:
        old = subprocess.run(["git", "-C", ROOT, "show", "%s:%s" % (ref, p)], capture_output=True)
        if old.returncode or not os.path.exists(os.path.join(ROOT, p)):
            return False
        text = open(os.path.join(ROOT, p), encoding="utf-8", errors="replace").read()
        was = old.stdout.decode("utf-8", "replace")
        marks = lambda t: sorted((va, state) for va, state, _n in markers.parse(t)[0])
        if strip(was).split() != strip(text).split() or build.settings(was) != build.settings(text) or marks(was) != marks(text):
            return False
    return bool(paths)


def main():
    if sys.argv[1:2] == ["--only-comments"]:
        return 0 if only_comments(sys.argv[2], sys.argv[3:]) else 1
    if not sys.argv[1:]:
        sys.exit("name the files to check: nothing was checked")

    def one(p):
        try:
            return check(p)
        except build.BuildError as e:
            return ["%s does not compile:\n%s" % (p, e)]
    with ThreadPoolExecutor(4) as ex:
        bad = [b for bs in ex.map(one, [p for p in sys.argv[1:] if os.path.exists(os.path.join(ROOT, p))]) for b in bs]
    print("\n".join(sorted(set(bad))) or "sources are fine")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
