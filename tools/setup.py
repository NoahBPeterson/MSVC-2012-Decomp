#!/usr/bin/env python3
"""Fetch the Visual C++ 2012 Update 5 compiler and the c2.dll this project decompiles, from Microsoft's own download.

  python3 tools/setup.py            download about 100 MB, unpack, check every file's SHA-256, prepare wine (on Windows: check cl.exe runs)
  python3 tools/setup.py --check    only check what is already there
  python3 tools/setup.py --no-wine  skip the wine prefix

The disc image is 2.4 GB, but only a few packages on it are needed: this reads the image's directory over HTTP and
downloads just those files. Nothing is installed and no installer runs; msiextract (package "msitools") gives each
file its name. Everything goes to work/, which git ignores:

  work/vc11/bin, work/vc11/include   the x86 compiler, cl 17.00.61030, and its headers
  work/vc11/lib                      the static x86 C and C++ runtime (only c2force needs it)
  work/target/c2.dll                 the program being decompiled (VC/bin/x86_amd64/c2.dll)

An image you already have can be given with --iso FILE.
"""
import argparse, hashlib, os, re, shutil, struct, subprocess, sys, tempfile, time, urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.path.join(ROOT, "work")
SUMS = os.path.join(ROOT, "data", "toolchain.sha256")
URL = "https://download.microsoft.com/download/1/7/A/17A8493D-BB25-4811-8242-CCCB74EF982E/VS2012.5.iso"
PACKAGES = ["packages/vc_compilercore86", "packages/vc_compilercore86res/enu", "packages/vc_librarycore86"]
VS = "Program Files/Microsoft Visual Studio 11.0/"
BIN = ["cl.exe", "c1.dll", "c1xx.dll", "c2.dll", "link.exe", "cvtres.exe", "dumpbin.exe", "undname.exe"]
SECTOR = 2048


class Image:
    """Random access to the disc image, over HTTP ranges or from a local file."""
    def __init__(self, path=None):
        self.f = open(path, "rb") if path else None

    def read(self, off, n):
        if self.f:
            self.f.seek(off)
            data = self.f.read(n)
        else:
            data = b""
            for attempt in range(5):
                try:
                    q = urllib.request.Request(URL, headers={"Range": "bytes=%d-%d" % (off + len(data), off + n - 1)})
                    with urllib.request.urlopen(q, timeout=60) as r:
                        if r.status != 206:
                            sys.exit("the server ignored the range request (status %d)" % r.status)
                        while len(data) < n:
                            b = r.read(1 << 20)
                            if not b:
                                break
                            data += b
                    if len(data) == n:
                        break
                except OSError as e:
                    print("  retrying after: %s" % e, flush=True)
                time.sleep(3 * (attempt + 1))
        if len(data) != n:
            sys.exit("could not read %d bytes at %d of the image" % (n, off))
        return data

    def root(self):
        """The root directory's (sector, length), from the Joliet descriptor if there is one (long names)."""
        best = None
        for s in range(16, 32):
            d = self.read(s * SECTOR, SECTOR)
            if d[1:6] != b"CD001" or d[0] == 255:
                break
            joliet = d[0] == 2 and d[88:91] in (b"%/@", b"%/C", b"%/E")
            if d[0] == 1 and best is None or joliet:
                best = struct.unpack_from("<I", d, 158)[0], struct.unpack_from("<I", d, 166)[0], joliet
        if best is None:
            sys.exit("not an ISO 9660 image")
        return best

    def listdir(self, where):
        sector, size, joliet = where
        d, i, out = self.read(sector * SECTOR, size), 0, {}
        while i < len(d):
            n = d[i]
            if n == 0:                          # a record never crosses a sector: the rest of this one is empty
                i = (i // SECTOR + 1) * SECTOR
                continue
            sec, ln = struct.unpack_from("<I", d, i + 2)[0], struct.unpack_from("<I", d, i + 10)[0]
            flags, raw = d[i + 25], d[i + 33:i + 33 + d[i + 32]]
            if raw not in (b"\0", b"\1"):
                name = raw.decode("utf-16-be" if joliet else "latin1").split(";")[0].rstrip(".")
                out.setdefault(name.lower(), []).append((sec, ln, bool(flags & 2)))
            i += n
        return out

    def find(self, path):
        where = self.root()
        for part in path.split("/"):
            hit = self.listdir(where).get(part.lower())
            if not hit:
                sys.exit("%s is not on the image" % path)
            where = hit[0][0], hit[0][1], where[2]
        return where


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


def check():
    """Every file named in data/toolchain.sha256 must be there with that hash; nothing else may be in the folders the
    compiler reads. Returns the list of problems."""
    bad, want = [], {}
    for l in open(SUMS):
        h, p = l.rstrip("\n").split("  ", 1)
        want[p] = h
        f = os.path.join(WORK, p)
        if not os.path.isfile(f):
            bad.append("missing " + p)
        elif sha256(f) != h:
            bad.append("wrong contents " + p)
    for top in ("vc11", "target"):
        for d, _s, fs in os.walk(os.path.join(WORK, top)):
            for f in fs:
                p = os.path.relpath(os.path.join(d, f), WORK).replace(os.sep, "/")
                if p not in want:
                    bad.append("unexpected " + p)
    return bad


def vs_root(x):
    """The unpacked Visual Studio folder: msiextract writes Program Files/Microsoft Visual Studio 11.0, an
    administrative install (msiexec /a) may name the Program Files level otherwise."""
    p = os.path.join(x, *VS.split("/"))
    if os.path.isdir(p):
        return p
    for d, sub, _f in os.walk(x):
        if os.path.basename(d).lower() == "microsoft visual studio 11.0" and \
                os.path.isfile(os.path.join(d, "VC", "bin", "cl.exe")):
            return d
    sys.exit("the unpacked installers have no Microsoft Visual Studio 11.0 folder with VC/bin/cl.exe in %s" % x)


def fetch(img, tmp, packages):
    """Download these packages and unpack them. Returns the folder they are in, tmp/x."""
    for pkg in packages:
        d = os.path.join(tmp, *pkg.split("/"))         # msiexec opens no path with a forward slash in it
        os.makedirs(d)
        entries = img.listdir(img.find(pkg))
        for name, parts in sorted(entries.items()):
            if any(p[2] for p in parts):
                continue
            print("  %s/%s (%.1f MB)" % (pkg, name, sum(p[1] for p in parts) / 1e6), flush=True)
            with open(os.path.join(d, name), "wb") as f:
                for sec, ln, _dir in parts:
                    f.write(img.read(sec * SECTOR, ln))
        msi = [f for f in os.listdir(d) if f.endswith(".msi")]
        # the installer names its cabinets with other capitals than the disc does
        blob = open(os.path.join(d, msi[0]), "rb").read()
        for f in os.listdir(d):
            for m in re.finditer(re.escape(f.encode()), blob, re.I):
                real = m.group(0).decode()
                if real != f and not os.path.exists(os.path.join(d, real)):    # (never on Windows: names ignore case)
                    os.symlink(f, os.path.join(d, real))
        if os.name == "nt":       # Windows' own installer, an administrative install: unpacks, installs nothing
            subprocess.run(["msiexec", "/a", os.path.join(d, msi[0]), "/qn", "TARGETDIR=" + os.path.join(tmp, "x")],
                           cwd=d, check=True, timeout=600, stdout=subprocess.DEVNULL)
        else:
            subprocess.run(["msiextract", "-C", os.path.join(tmp, "x"), msi[0]], cwd=d, check=True, timeout=600,
                           stdout=subprocess.DEVNULL)
    return os.path.join(tmp, "x")


def unpack(img, tmp):
    vs = vs_root(fetch(img, tmp, PACKAGES))
    out = os.path.join(tmp, "out")
    os.makedirs(os.path.join(out, "vc11", "bin", "1033"))
    os.makedirs(os.path.join(out, "target"))
    cp = lambda a, b: shutil.copyfile(os.path.join(vs, *a.split("/")), os.path.join(out, *b.split("/")))
    for f in BIN:
        cp("VC/bin/" + f, "vc11/bin/" + f)
    cp("VC/bin/1033/clui.dll", "vc11/bin/1033/clui.dll")
    for f in ("msvcr110.dll", "msvcp110.dll"):
        cp("VC/redist/x86/Microsoft.VC110.CRT/" + f, "vc11/bin/" + f)
    for f in ("mspdb110.dll", "mspdbcore.dll", "mspdbsrv.exe", "msobj110.dll"):
        cp("Common7/IDE/" + f, "vc11/bin/" + f)
    shutil.copytree(os.path.join(vs, "VC", "include"), os.path.join(out, "vc11", "include"))
    lib = os.path.join(vs, "VC", "lib")        # the x86 C runtime (c2force links its tracing DLL with it)
    os.makedirs(os.path.join(out, "vc11", "lib"))
    for f in ("libcmt.lib", "libcpmt.lib", "oldnames.lib"):
        shutil.copyfile(os.path.join(lib, f), os.path.join(out, "vc11", "lib", f))
    cp("VC/bin/x86_amd64/c2.dll", "target/c2.dll")
    for top in ("vc11", "target"):
        shutil.rmtree(os.path.join(WORK, top), ignore_errors=True)
        shutil.move(os.path.join(out, top), os.path.join(WORK, top))


def wine():
    prefix = os.path.join(WORK, "wineprefix")
    env = dict(os.environ, WINEPREFIX=prefix, WINEDEBUG="-all", WINEDLLOVERRIDES="mscoree,mshtml=")
    if not os.path.isdir(os.path.join(prefix, "drive_c")):
        print("preparing the wine prefix", flush=True)
        subprocess.run(["wine", "wineboot", "-i"], env=env, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                       stderr=subprocess.DEVNULL, timeout=300, check=True)
    r = subprocess.run(["wine", os.path.join(WORK, "vc11", "bin", "cl.exe")], env=env, stdin=subprocess.DEVNULL,
                       capture_output=True, timeout=180)
    text = (r.stdout + r.stderr).decode("latin1")
    if "17.00.61030" not in text:
        sys.exit("cl.exe does not run under wine:\n" + text[-800:])
    print("cl 17.00.61030 runs under wine")


def native():
    r = subprocess.run([os.path.join(WORK, "vc11", "bin", "cl.exe")], stdin=subprocess.DEVNULL, capture_output=True,
                       timeout=180)
    text = (r.stdout + r.stderr).decode("latin1")
    if "17.00.61030" not in text:
        sys.exit("cl.exe does not run:\n" + text[-800:])
    print("cl 17.00.61030 runs (natively)")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--iso", help="use this copy of VS2012.5.iso instead of downloading")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--no-wine", action="store_true")
    ap.add_argument("--write-sums", action="store_true", help=argparse.SUPPRESS)      # maintainers, once
    a = ap.parse_args()
    os.makedirs(WORK, exist_ok=True)
    if a.write_sums or check():
        if a.check:
            sys.exit("\n".join(check()[:20]))
        if os.name != "nt" and not shutil.which("msiextract"):
            sys.exit("msiextract is missing: install msitools (apt install msitools, brew install msitools)")
        with tempfile.TemporaryDirectory(dir=WORK) as t:
            unpack(Image(a.iso), t)
    if a.write_sums:
        rows = []
        for top in ("vc11", "target"):
            for d, _s, fs in os.walk(os.path.join(WORK, top)):
                rows += [os.path.relpath(os.path.join(d, f), WORK).replace(os.sep, "/") for f in fs]
        with open(SUMS, "w") as f:
            f.write("".join("%s  %s\n" % (sha256(os.path.join(WORK, p)), p) for p in sorted(rows)))
    bad = check()
    if bad:
        sys.exit("the unpacked files are not the expected ones:\n  " + "\n  ".join(bad[:20]))
    print("toolchain and c2.dll OK: %d files match data/toolchain.sha256" % sum(1 for _ in open(SUMS)))
    if os.name == "nt":
        native()
    elif not a.no_wine:
        wine()


if __name__ == "__main__":
    main()
