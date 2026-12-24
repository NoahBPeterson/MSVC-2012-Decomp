#!/usr/bin/env python3
"""Build the progress page from the markers in src/ and the history in git.

  python3 tools/site/build.py --out _site [--pulls PULLS.json]

PULLS.json is `gh pr list --state merged --json number,author,mergeCommit,headRefOid`; each merged pull request's
author is credited with the functions it added, from main before it to its merge commit (landed: also "Rebase and
merge"). A pull request that was merged as part of another one counts for its own author, not for the one that carried
it. The page holds counts and Microsoft's public function names, no code.
"""
import argparse, collections, csv, html, io, json, os, re, subprocess, sys, tarfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "lib"))
import markers, target
from target import ROOT

CSS = """
:root{color-scheme:light;--page:#f3f3f3;--card:#fff;--ink:#1b1b1b;--soft:#616161;--line:#e5e5e5;--rest:#e6e6e6;--edge:#8a8886;--exact:#0067b8;--forced:#107c10;--layout:#8764b8;--band:#0067b8;--onband:#fff;--shadow:0 1.6px 3.6px rgba(0,0,0,.13),0 .3px .9px rgba(0,0,0,.11)}
@media(prefers-color-scheme:dark){:root{color-scheme:dark;--page:#1a1a1a;--card:#202020;--ink:#f3f3f3;--soft:#a6a6a6;--line:#333;--rest:#2e2e2e;--edge:#7a7a7a;--exact:#479ef5;--forced:#54b054;--layout:#a083d6;--band:#0e2a47;--onband:#fff;--shadow:0 1.6px 3.6px rgba(0,0,0,.4)}}
*{box-sizing:border-box}body{margin:0;background:var(--page);color:var(--ink);font:15px/1.5 "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif}
.stripe{display:flex;height:4px}.stripe i{flex:1}.stripe i:nth-child(1){background:#00a4ef}.stripe i:nth-child(2){background:#f25022}.stripe i:nth-child(3){background:#ffb900}.stripe i:nth-child(4){background:#7fba00}
header{background:var(--band);color:var(--onband)}header .in{max-width:1040px;margin:0 auto;padding:28px 20px 24px}
header h1{font:600 28px/1.25 "Segoe UI Variable Display","Segoe UI",system-ui,sans-serif;margin:0 0 6px;letter-spacing:-.01em}
header p{margin:0;max-width:72ch}header .links{margin-top:14px}header .links a{color:var(--onband)}
main{max-width:1040px;margin:0 auto;padding:24px 20px 64px}h2{font:600 20px/1.3 "Segoe UI Variable Display","Segoe UI",system-ui,sans-serif;margin:36px 0 10px}
p{max-width:72ch;margin:8px 0}.soft{color:var(--soft)}
.card{background:var(--card);border:1px solid var(--line);border-radius:8px;padding:16px 20px;overflow-x:auto;box-shadow:var(--shadow)}
.tiles{display:grid;grid-template-columns:repeat(auto-fit,minmax(210px,1fr));gap:12px;margin:0 0 8px}.tiles .card{border-top:3px solid var(--exact)}
.tiles b{display:block;font:600 32px/1.2 "Segoe UI Variable Display","Segoe UI",system-ui,sans-serif;margin-bottom:4px}
table{border-collapse:collapse;width:100%}th,td{padding:7px 12px 7px 0;text-align:left;border-bottom:1px solid var(--line)}th{color:var(--soft);font-weight:600;font-size:14px}
tr:hover td{background:color-mix(in srgb,var(--exact) 6%,transparent)}
td.n,th.n{text-align:right;font-variant-numeric:tabular-nums}td.bar{width:34%;min-width:140px}
.track{display:flex;gap:2px;height:12px;background:var(--rest);border:1px solid var(--edge);border-radius:2px;overflow:hidden}.track i{display:block;height:100%;min-width:2px}
.e{background:var(--exact)}.f{background:var(--forced)}.l{background:var(--layout)}.key{display:flex;gap:18px;flex-wrap:wrap;font-size:14px;color:var(--soft);margin:2px 0 12px}.key span[style]::before{content:"";display:inline-block;width:12px;height:12px;border-radius:2px;margin-right:6px;vertical-align:-1px;background:var(--c);box-shadow:inset 0 0 0 1px var(--edge)}
svg text{fill:var(--soft);font-size:13px}a{color:var(--exact);text-decoration-thickness:1px;text-underline-offset:2px}.links{font-size:15px}
details summary{cursor:pointer;margin:8px 0;font-weight:600}a:focus-visible,summary:focus-visible{outline:2px solid currentColor;outline-offset:2px;border-radius:2px}
.sr{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0);white-space:nowrap}
.chart{position:relative}.chart rect{cursor:crosshair;outline:none}.chart rect:focus-visible{stroke:var(--exact);stroke-width:2}
.tip{position:absolute;pointer-events:none;background:var(--card);color:var(--ink);border:1px solid var(--edge);border-radius:6px;box-shadow:var(--shadow);padding:8px 10px;font-size:13px;line-height:1.5;white-space:nowrap;z-index:1}.tip b{display:block;margin-bottom:2px}
footer{max-width:1040px;margin:0 auto;padding:0 20px 40px;color:var(--soft);font-size:13px}
"""
SITE = "https://noahbpeterson.github.io/MSVC-2012-Decomp/"      # where Pages serves it: the share card needs absolute URLs
DONE = ("exact", "forced")     # what counts (docs/acceptance.md)
KEY = ('<div class="key"><span style="--c:var(--exact)">byte-exact</span><span style="--c:var(--forced)">byte-exact with the '
       'profile\'s choices forced</span><span style="--c:var(--layout)">exact but for block placement: not proven, not counted</span><span style="--c:var(--rest)">not yet</span><span>bars are by bytes</span></div>')


def git(*a, raw=False):
    r = subprocess.run(["git", "-C", ROOT, *a], capture_output=True, env=dict(os.environ, TZ="UTC"))
    return r.stdout if raw else r.stdout.decode("utf-8", "replace")


def states(commit, cache={}):
    """{va: state} of src/ at a commit."""
    tree = git("rev-parse", "-q", "--verify", commit + ":src").strip()
    if not tree:
        return {}
    if tree not in cache:
        out = {}
        with tarfile.open(fileobj=io.BytesIO(git("archive", commit, "src", raw=True))) as t:
            for m in t:
                if m.isfile() and m.name.endswith(markers.SOURCES):
                    for va, s, _n in markers.parse(t.extractfile(m).read().decode("utf-8", "replace"))[0]:
                        out[va] = s
        cache[tree] = out
    return cache[tree]


def track(e, p, l, total):
    """One bar, each part as wide as the bytes of the functions in it (e, p, l and total are byte counts)."""
    if not total:
        return ""
    part = lambda n, c: '<i class="%s" style="width:%.3f%%"></i>' % (c, 100 * n / total) if n else ""
    say = "bytes: %s byte-exact, %s with the profile&#39;s choices forced, %s unproven, of %s" % (
        f"{e:,}", f"{p:,}", f"{l:,}", f"{total:,}")
    return '<div class="track" role="img" aria-label="%s" title="%s">%s%s%s</div>' % (
        say, say, part(e, "e"), part(p, "f"), part(l, "l"))


def table(rows, first):
    out = '<table><tr><th>%s</th><th class="n">functions</th><th class="n">exact</th><th class="n">forced</th><th class="n">layout, unproven</th><th><span class="sr">bytes by state</span></th><th class="n">bytes done</th></tr>' % first
    for name, fs, done in rows:
        e, p, l = (sum(1 for f in fs if done.get(f.va) == s) for s in ("exact", "forced", "layout"))
        b, t = sum(f.total for f in fs if done.get(f.va) in DONE), sum(f.total for f in fs)
        eb, pb, lb = (sum(f.total for f in fs if done.get(f.va) == s) for s in ("exact", "forced", "layout"))
        out += '<tr><td>%s</td><td class="n">%d</td><td class="n">%d</td><td class="n">%d</td><td class="n">%d</td><td class="bar">%s</td><td class="n">%.2f%%</td></tr>' % (
            html.escape(name), len(fs), e, p, l, track(eb, pb, lb, t), 100 * b / t if t else 0)
    return out + "</table>"


CHART_JS = """<script>
document.querySelectorAll(".chart").forEach(function (c) {
  var svg = c.querySelector("svg"), tip = c.querySelector(".tip"), cross = c.querySelector(".cross");
  function show(r) {
    var vb = svg.viewBox.baseVal, k = svg.getBoundingClientRect().width / vb.width, x = +r.dataset.x;
    cross.setAttribute("x1", x); cross.setAttribute("x2", x); cross.setAttribute("visibility", "visible");
    tip.innerHTML = r.dataset.tip; tip.hidden = false;
    var left = x * k + 12;
    if (left + tip.offsetWidth > c.clientWidth) left = x * k - tip.offsetWidth - 12;
    tip.style.left = Math.max(0, left) + "px"; tip.style.top = "8px";
  }
  function hide() { tip.hidden = true; cross.setAttribute("visibility", "hidden"); }
  c.querySelectorAll("rect[data-tip]").forEach(function (r) {
    r.addEventListener("mouseenter", function () { show(r); });
    r.addEventListener("focus", function () { show(r); });
    r.addEventListener("blur", hide);
  });
  svg.addEventListener("mouseleave", hide);
});
</script>"""


def chart(points, n_all, bytes_all):
    """Shares done over time, out of 100%: of the functions (byte-exact or forced), of the bytes byte-exact, and of the
    bytes byte-exact or forced; each line ends in its own label, and every day has a tooltip (points are (day, done,
    layout, exact, bytes done, bytes exact); n_all and bytes_all count what the chart counts)."""
    if len(points) < 2:
        return '<p class="soft">The chart starts with the second day of work.</p>'
    W, H, L, R, T, B = 900, 260, 44, 215, 12, 24
    x = lambda i: L + (W - L - R) * i / (len(points) - 1)
    y = lambda v: T + (H - T - B) * (1 - v / 100)
    s = '<svg viewBox="0 0 %d %d" width="100%%" role="img" aria-label="Share of the functions and bytes done over time">' % (W, H)
    for v in (0, 25, 50, 75, 100):
        s += '<line x1="%d" x2="%d" y1="%.1f" y2="%.1f" stroke="var(--line)"/><text x="%d" y="%.1f" text-anchor="end">%d%%</text>' % (L, W - R, y(v), y(v), L - 6, y(v) + 4, v)
    lines = (("of functions", "var(--layout)", lambda p: 100 * p[1] / n_all),
             ("of bytes, exact or forced", "var(--forced)", lambda p: 100 * p[4] / bytes_all),
             ("of bytes, exact", "var(--exact)", lambda p: 100 * p[5] / bytes_all))
    # end labels, top to bottom in the order of their lines' last points, at least a text line apart
    gap, ys = 15, sorted(((y(f(points[-1])) + 4, k) for k, (_n, _c, f) in enumerate(lines)))
    at = {}
    for y0, k in ys:
        at[k] = max(y0, max(at.values()) + gap) if at else max(y0, T + 4)
    over = max(at.values()) - (H - B + 4)
    if over > 0:
        at = {k: v - over for k, v in at.items()}
    for k, (name, color, f) in enumerate(lines):
        s += '<polyline fill="none" stroke="%s" stroke-width="2" points="%s"/>' % (color, " ".join("%.1f,%.1f" % (x(i), y(f(p))) for i, p in enumerate(points)))
        s += '<text x="%.1f" y="%.1f" style="fill:%s">%.1f%% %s</text>' % (W - R + 8, at[k], color, f(points[-1]), name)
    w = (W - L - R) / (len(points) - 1)
    s += '<line class="cross" x1="0" x2="0" y1="%d" y2="%d" stroke="var(--soft)" stroke-dasharray="3 3" visibility="hidden"/>' % (T, H - B)
    for i, (d, e, l, ex, b, bx) in enumerate(points):
        tip = ("<b>%s</b>%.2f%% of the bytes done (%.2f%% byte-exact)<br>%.1f%% of the functions byte-exact (%s)<br>"
               "%.1f%% byte-exact or forced (%s)<br>%s more exact but for block placement" % (
                   d, 100 * b / bytes_all, 100 * bx / bytes_all, 100 * ex / n_all, f"{ex:,}", 100 * e / n_all, f"{e:,}", f"{l:,}"))
        x0, x1 = max(x(i) - w / 2, L), min(x(i) + w / 2, W - R)       # each day's strip, inside the plot
        s += '<rect x="%.1f" y="%d" width="%.1f" height="%d" fill="transparent" tabindex="0" data-x="%.1f" data-tip="%s" aria-label="%s"></rect>' % (
            x0, T, x1 - x0, H - T - B, x(i), html.escape(tip), html.escape(re.sub(r"<[^>]+>", " ", tip)))
    # dates under the axis: about every 80 pixels, always the first and the last day
    n = len(points) - 1
    step = max(1, round(n / max(1, (W - L - R) // 80)))
    ticks = sorted(set(range(0, n + 1, step)) | {n})
    if len(ticks) > 2 and ticks[-1] - ticks[-2] < step / 2:
        ticks.pop(-2)                                        # too close to the last day's label
    for i in ticks:
        a = "start" if i == 0 else "end" if i == n else "middle"
        s += '<line x1="%.1f" x2="%.1f" y1="%d" y2="%d" stroke="var(--line)"/>' % (x(i), x(i), H - B, H - B + 4)
        s += '<text x="%.1f" y="%d" text-anchor="%s">%s</text>' % (x(i), H - 6, a, points[i][0][5:] if i not in (0, n) else points[i][0])
    return '<div class="chart">' + s + '</svg><div class="tip" role="status" hidden></div></div>' + CHART_JS


CARD = """<!doctype html><html><meta charset="utf-8"><style>
html,body{margin:0;width:1200px;height:630px;overflow:hidden}
body{background:#0067b8;color:#fff;font-family:"Segoe UI","Inter","Noto Sans","Liberation Sans","DejaVu Sans",system-ui,sans-serif;position:relative}
.stripe{display:flex;height:14px}.stripe i{flex:1}.stripe i:nth-child(1){background:#00a4ef}.stripe i:nth-child(2){background:#f25022}.stripe i:nth-child(3){background:#ffb900}.stripe i:nth-child(4){background:#7fba00}
.in{padding:64px 80px 0}.kick{font-size:26px;font-weight:600;letter-spacing:.08em;text-transform:uppercase;opacity:.85}
h1{font-size:66px;line-height:1.1;margin:12px 0 44px;font-weight:700;letter-spacing:-.02em;white-space:nowrap}
.big{font-size:104px;font-weight:700;line-height:1;letter-spacing:-.02em}.big small{font-size:44px;font-weight:600;opacity:.9;letter-spacing:0}
.sub{font-size:30px;line-height:1.35;margin-top:16px;opacity:.95}
.lab{position:absolute;left:80px;right:80px;bottom:122px;font-size:24px;font-weight:600;display:flex;justify-content:space-between}
.bar{position:absolute;left:80px;right:80px;bottom:84px;display:flex;height:26px;background:rgba(255,255,255,.22);border-radius:4px;overflow:hidden}
.bar i{display:block;height:100%%}
.foot{position:absolute;left:80px;right:80px;bottom:30px;font-size:22px;opacity:.9;display:flex;justify-content:space-between}
</style><div class="stripe"><i></i><i></i><i></i><i></i></div>
<div class="in"><div class="kick">MSVC-2012-Decomp</div><h1>Visual C++ 2012 back end</h1>
<div class="big">%(done)s <small>of %(total)s functions</small></div>
<div class="sub">rebuilt as C++ that compiles to the same bytes<br>%(pct).1f%% of the functions &middot; %(bpct).2f%% of the code</div></div>
<div class="lab"><span>The code that decides what compiled code looks like, by bytes</span><span>%(cpct).2f%%</span></div><div class="bar"><i style="width:%(we).3f%%;background:#fff"></i><i style="width:%(wp).3f%%;background:#9fd89f"></i><i style="width:%(wl).3f%%;background:#c8b6ea"></i></div>
<div class="foot"><span>A community project, not affiliated with Microsoft</span><span>%(day)s</span></div></html>"""


def chrome():
    """A Chrome or Chromium to render the share card with: $CHROME, else the usual names and places."""
    import shutil
    for c in (os.environ.get("CHROME"), "google-chrome", "google-chrome-stable", "chromium", "chromium-browser",
              "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"):
        if c and (shutil.which(c) or os.path.isfile(c)):
            return shutil.which(c) or c
    return None


def card(out, e, p, l, total, bytes_done, bytes_all, day, bar):
    """card.png, the 1200x630 picture link previews show, drawn with today's numbers. bar is (exact, forced, layout, all)
    bytes of the functions in the page's first two tables (data/first.csv and data/priority.csv, each once), which the bar shows.
    Without a Chrome to draw it, the fixed card.png beside this script is copied instead. True if drawn."""
    import shutil, tempfile
    dst = os.path.join(out, "card.png")
    c = chrome()
    if c:
        with tempfile.TemporaryDirectory() as tmp:
            src = os.path.join(tmp, "card.html")
            with open(src, "w", encoding="utf-8") as f:
                f.write(CARD % dict(done=f"{e + p:,}", total=f"{total:,}", pct=100 * (e + p) / total, bpct=100 * bytes_done / bytes_all,
                                    we=100 * bar[0] / bar[3], wp=100 * bar[1] / bar[3], wl=100 * bar[2] / bar[3], cpct=100 * (bar[0] + bar[1]) / bar[3], day=html.escape(day)))
            r = subprocess.run([c, "--headless=new", "--no-sandbox", "--disable-gpu", "--hide-scrollbars", "--force-device-scale-factor=1",
                                "--window-size=1200,630", "--user-data-dir=" + os.path.join(tmp, "profile"), "--screenshot=" + dst,
                                "file://" + src], capture_output=True, timeout=120)
            if r.returncode == 0 and os.path.isfile(dst) and os.path.getsize(dst) > 1000:
                return True
    shutil.copyfile(os.path.join(os.path.dirname(os.path.abspath(__file__)), "card.png"), dst)
    return False


def repo_url():
    """The repository's web address: GITHUB_REPOSITORY in Actions, else the origin remote."""
    if os.environ.get("GITHUB_REPOSITORY"):
        return "https://github.com/" + os.environ["GITHUB_REPOSITORY"]
    u = git("remote", "get-url", "origin").strip()
    m = re.match(r"(?:git@github\.com:|https://github\.com/)(.+?)(?:\.git)?$", u)
    return "https://github.com/" + m.group(1) if m else "https://github.com/NoahBPeterson/MSVC-2012-Decomp"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default="_site")
    ap.add_argument("--pulls")
    a = ap.parse_args()
    global REPO
    REPO = repo_url()
    marks, problems = markers.read()
    if problems:
        sys.exit("\n".join(problems))
    done = {va: m[0] for va, m in marks.items() if m[0] != "open"}
    every = [f for f in target.functions() if f.names and ":" not in f.object]
    own, lib = [f for f in every if not f.library], [f for f in every if f.library]
    by_obj = collections.defaultdict(list)
    for f in own:
        by_obj[f.object].append(f)
    with open(os.path.join(ROOT, "data", "priority.csv"), newline="") as f:
        groups = [(r["group"], [g for o in r["objects"].split() for g in by_obj.get(o + ".obj", [])], done) for r in csv.DictReader(f)]
    va_of = {f.va: f for f in own}
    with open(os.path.join(ROOT, "data", "first.csv"), newline="") as f:
        lead = collections.OrderedDict()
        for r in csv.DictReader(f):
            lead.setdefault(r["group"], []).append(va_of[int(r["va"], 16)])
    lead = [(g, fs, done) for g, fs in lead.items()]
    days = {}
    # the day in UTC: %cs is each commit's own time zone, and a merge made on GitHub (+0000) late in the evening of
    # America's day falls on the next date, before a later local commit that still has the earlier one
    for l in git("log", "--first-parent", "--format=%H %cd", "--date=format-local:%Y-%m-%d", "HEAD").splitlines():
        c, d = l.split()
        days.setdefault(d, c)                                # newest first: the day's last commit
    points, size_all = [], {f.va: f.total for f in every}
    for d in sorted(days):
        # only functions the total counts: main also has matches of functions without a public name
        st = {va: v for va, v in states(days[d]).items() if va in size_all}
        s = collections.Counter(st.values())
        points.append((d, s["exact"] + s["forced"], s["layout"], s["exact"], sum(size_all[va] for va, v in st.items() if v in DONE),
                       sum(size_all[va] for va, v in st.items() if v == "exact")))
    def base_of(c, merges):
        """main before the pull request merged as c. A merge commit: its first parent. "Rebase and merge" leaves no
        merge commit (c is the last rebased commit): walk back over the commits with c's author, stopping at another
        pull request's merge commit or a merge, so the whole pull request is counted, not only its last commit.
        A squash merge is one commit, so the walk stops at once."""
        if len(parents[c]) > 1:
            return parents[c][0]
        who = git("log", "-1", "--format=%ae", c).strip()
        k = 1
        for line in git("log", "--first-parent", "--format=%H %P|%ae", c + "~1").splitlines():
            ids, email = line.rsplit("|", 1)
            ids = ids.split()
            if email != who or ids[0] in merges or len(ids) > 2:
                break
            k += 1
        return "%s~%d" % (c, k)

    pulls = json.load(open(a.pulls)) if a.pulls else []
    merges = {(p.get("mergeCommit") or {}).get("oid", "") for p in pulls}
    parents = {c: ps for c, *ps in (l.split() for l in git("rev-list", "--parents", "HEAD").splitlines())}
    on_main = set(git("rev-list", "--first-parent", "HEAD").split())
    joined = collections.defaultdict(list)                   # commit: the merge commits that brought it in
    for c, ps in parents.items():
        for q in ps if len(ps) > 1 else ():
            joined[q].append(c)

    def landed(p):
        """(merge commit, what was there before it) of a pull request, or None. Its last commit is looked up first: that
        also finds a pull request merged inside another one, on either side of the merge, and one whose merge commit
        GitHub remembers from before main was rewritten. Squashed and rebased ones have only the commit GitHub names."""
        head, c = p.get("headRefOid"), (p.get("mergeCommit") or {}).get("oid")
        if head in joined:
            c = next((m for m in joined[head] if m in on_main), joined[head][-1])
            return c, next(q for q in parents[c] if q != head)
        return (c, base_of(c, merges)) if c in parents else None

    credit, credit_bytes = collections.Counter(), collections.Counter()
    size = {f.va: f.total for f in every}
    added = []                                               # (author, merge commit, what was before it, functions)
    for p in pulls:
        at = landed(p)
        if at:
            now, was = states(at[0]), states(at[1])
            new = {va for va, s in now.items() if s in DONE and was.get(va) not in DONE}
            # "123, rebased: what it does (@author)": somebody else's work, squashed by a maintainer
            again = re.match(r"\d+, rebased: .*\(@([\w-]+)\)", git("log", "-1", "--format=%s", at[0]))
            who = again.group(1) if again else (p.get("author") or {}).get("login") or "unknown"
            added.append((who, *at, new))
    for who, c, base, new in added:
        # what came in with a pull request merged inside this one is its own author's
        inside = set(git("rev-list", c, "^" + base).split()) - {c} if new else ()
        new = new.difference(*(theirs for _who, m, _base, theirs in added if m in inside))
        credit[who] += len(new)
        credit_bytes[who] += sum(size.get(va, 0) for va in new)
    e, p, l = (sum(1 for f in own if done.get(f.va) == s) for s in ("exact", "forced", "layout"))
    total, bytes_all = len(own), sum(f.total for f in own)
    bytes_done = sum(f.total for f in own if done.get(f.va) in DONE)
    le = sum(1 for f in lib if done.get(f.va) in DONE)
    kinds = [("never run while profiled", [f for f in own if not f.trained], done),
             ("run, in one piece", [f for f in own if f.trained and not f.cold], done),
             ("run, rare blocks moved away", [f for f in own if f.cold], done)]
    title = "Visual C++ 2012 back end: decompilation progress"
    say = "%s of %s functions of c2.dll 17.00.61030 rebuilt as C++ that compiles to the same bytes (%.2f%% of the code). Help wanted." % (
        f"{e + p:,}", f"{total:,}", 100 * bytes_done / bytes_all)
    meta = "".join('<meta property="%s" content="%s">' % (k, html.escape(v)) for k, v in (
        ("og:type", "website"), ("og:site_name", "MSVC-2012-Decomp"), ("og:title", title), ("og:description", say),
        ("og:url", SITE), ("og:image", SITE + "card.png?n=%d" % (e + p)), ("og:image:width", "1200"), ("og:image:height", "630"),
        ("og:image:alt", "Visual C++ 2012 back end: a community decompilation of c2.dll")))
    meta += '<meta name="twitter:card" content="summary_large_image"><meta name="description" content="%s">' % html.escape(say)
    page = ['<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">'
            "<title>%s</title>%s<style>%s</style>" % (title, meta, CSS) +
            '<div class="stripe" aria-hidden="true"><i></i><i></i><i></i><i></i></div><header><div class="in">'
            "<h1>Visual C++ 2012 back end</h1><p>c2.dll 17.00.61030, the part of the compiler that turns a "
            "program into x64 code, rebuilt function by function from source that compiles to the same machine code.</p>"
            '<p class="links"><a href="{r}">Source on GitHub</a> · <a href="{r}#start">How to help</a> · '
            '<a href="{r}/blob/main/AGENTS.md">Guide for contributors</a> · <a href="{r}/pulls">Work in progress</a> · '
            '<a href="https://github.com/NoahBPeterson/c2scope">c2force (forcing the compiler)</a></p></div></header><main>'.format(r=html.escape(REPO)),
            '<div class="tiles"><div class="card"><b>%d</b>of %s functions done: %d byte-exact, %d with the profile\'s choices forced</div><div class="card"><b>%d</b>more wait for proof of their block placement</div>'
            '<div class="card"><b>%.2f%%</b>of %s bytes</div><div class="card"><b>%d</b>of %s library templates, counted apart</div></div>'
            % (e + p, f"{total:,}", e, p, l, 100 * bytes_done / bytes_all, f"{bytes_all:,}", le, f"{len(lib):,}"),
            "<h2>Over time</h2><div class=\"card\">%s<p class=\"soft\">Library templates are included here, functions without a public name are not.</p></div>" % chart(points, len(every), sum(size_all.values())),
            "<h2>First: register coloring and the other decisions</h2><div class=\"card\">%s%s</div>" % (KEY, table(lead, "group")),
            "<h2>The code that decides what compiled code looks like</h2><div class=\"card\">%s%s</div>" % (KEY, table(groups, "group")),
            "<h2>By what the profile did</h2><p class=\"soft\">The original was built with a recorded profile that we do not have. "
            "Functions it never ran can match byte for byte; for the others the profile placed the blocks, and such a function counts once it is byte-exact with the profile's choices (block order, registers and the like) forced inside the compiler.</p>"
            "<div class=\"card\">%s%s</div>" % (KEY, table(kinds, "kind"))]
    if credit:
        page.append("<h2>Contributors</h2><div class=\"card\"><table><tr><th>name</th><th class=\"n\">functions</th>"
                    "<th class=\"n\">bytes</th></tr>%s</table></div>" % "".join(
            "<tr><td>%s</td><td class=\"n\">%d</td><td class=\"n\">{:,}</td></tr>".format(credit_bytes[n]) % (html.escape(n), k)
            for n, k in sorted(credit.items(), key=lambda kv: (-credit_bytes[kv[0]], -kv[1])) if k))
    rows = sorted(((o, fs, done) for o, fs in by_obj.items()), key=lambda r: (-sum(1 for f in r[1] if done.get(f.va) in DONE), -len(r[1])))
    page.append("<h2>Object files</h2><details><summary>All %d</summary><div class=\"card\">%s</div></details></main><footer>A community project. Not affiliated with or endorsed by Microsoft; Visual C++ is a trademark of Microsoft Corporation. No Microsoft code or binaries are published here.</footer></html>" % (len(rows), table(rows, "object file")))
    os.makedirs(a.out, exist_ok=True)
    with open(os.path.join(a.out, "index.html"), "w", encoding="utf-8") as f:
        f.write("\n".join(page))
    deciding = list({f.va: f for _g, fs, _d in lead + groups for f in fs}.values())     # both tables, each function once
    bar = tuple(sum(f.total for f in deciding if done.get(f.va) == s) for s in ("exact", "forced", "layout")) + (sum(f.total for f in deciding) or 1,)
    drawn = card(a.out, e, p, l, total, bytes_done, bytes_all, points[-1][0] if points else "", bar)
    with open(os.path.join(a.out, "progress.json"), "w") as f:
        json.dump({"functions": total, "exact": e, "forced": p, "layout": l, "bytes": bytes_all, "bytes_done": bytes_done,
                   "library_functions": len(lib), "library_done": le}, f, indent=1)
    print("%s/index.html: %d of %d functions, %d of %d library templates" % (a.out, e + p, total, le, len(lib)))
    print("card.png: " + ("drawn with today's numbers" if drawn else "the fixed one (no Chrome found)"))


if __name__ == "__main__":
    main()
