"""Host predicates for a direct home return. Optional inputs: two 0.5.200 snapshots, either order."""
from pathlib import Path
import re
import subprocess
import sys
import tempfile


def require(ok, reason):
    if not ok:
        raise SystemExit(reason)


def snapshot(path):
    # Never print input data or interpolate it into the C translation unit.
    try:
        with open(path, "rb") as stream:
            raw = stream.read(4 * 1024 * 1024 + 1)
        lines = raw.decode("utf-8").splitlines()
    except (OSError, UnicodeError):
        raise SystemExit("Unreadable diagnostic") from None
    require(len(raw) <= 4 * 1024 * 1024 and len(lines) >= 3 and b"\0" not in raw,
            "Invalid diagnostic size or encoding")
    require(lines[0] == "WCDGlass117 0.5.200 diagnostic"
            and sum(s.startswith("WCDGlass117 ") for s in lines) == 1, "Expected one 0.5.200 diagnostic")
    pages = re.findall(r" chatClass=(\S+)", lines[1])
    require(lines[1].startswith("OS=") and len(pages) == 1, "Ambiguous diagnostic page")
    header = lines[:lines.index("TOP TREE")] if "TOP TREE" in lines else []
    require(header, "Missing diagnostic tree")

    def fields(tag, **expected):
        matches = [s for s in header if s.startswith(tag + " ")]
        require(len(matches) == 1, "Missing or repeated diagnostic counter")
        tokens = matches[0].split()[1:]
        for key, value in expected.items():
            require([s for s in tokens if s.startswith(key + "=")] == [f"{key}={value}"],
                    "Diagnostic does not match the baseline failure")

    fields("categoryReturn199", starts=0, completed=0, cancelled=0, declined=0, active=0)
    fields("glassHandoffs568", searchReturns=0)
    fields("homeContinuity569", searchFrames=1, returnFrames=0)
    if pages[0] == "WCWebSearchViewControllerNewH5":
        fields("categorySearch198", source="NewMainTabBarViewController",
               active=1, back=1, field=1, submitClip=1)
        return "category"
    require(pages[0] == "NewMainFrameViewController", "Unexpected diagnostic page")
    fields("homeSessions561", sections=3, cards=3)
    fields("homeRows562", managed=10, painted=0)
    fields("homeSheet673", behind=1)
    return "home"


def extract(source, name):
    # Helpers use unindented closing braces. A nested guard may have its own block.
    match = list(re.finditer(r"^static BOOL " + re.escape(name) + r"\([^;{]*\)\s*\{", source, re.M))
    require(len(match) == 1, "Missing or ambiguous predicate " + name)
    start = match[0].start()
    block = source[start:source.index("\n}", start)+2]
    require(block.count("{") == block.count("}"), "Incomplete predicate " + name)
    return block


suite = r"""
#define CHECK(x) do { if(!(x))return 1; } while(0)
typedef int BOOL;
#define YES 1
#define NO 0
"""
cases = r"""
int main(void) {
    // Independent truth tables. Direct binding supplies the third route input.
    for(unsigned bits=0;bits<32;bits++){
        BOOL a=!!(bits&1), b=!!(bits&2), c=!!(bits&4), d=!!(bits&8), e=!!(bits&16);
        BOOL direct=categoryDirect201(a,b,c,d,e);
        CHECK(direct==(bits==31));
        CHECK(categoryRoute199(a,b,c,d,e)==(bits==31));
        for(unsigned route=0;route<16;route++){
            BOOL accepted=categoryRoute199(!!(route&1),!!(route&2),direct,!!(route&4),!!(route&8));
            CHECK(accepted==(bits==31 && route==15));
        }
    }
    // The four known categories share this contract after recognition.
    // A .200 snapshot proves category chrome and a tab presenter, not the
    // selection, stack position, live window or actual transition target.
    enum { Moments, Official, Service, MiniProgram };
    for(int kind=Moments;kind<=MiniProgram;kind++){
        int pages[4], replacement, home, otherTab, window, newWindow;
        int *page=&pages[kind];
        BOOL direct=categoryDirect201(YES,YES,YES,YES,YES);
        CHECK(!categoryRoute199(YES,YES,NO,YES,YES)); // no surviving FTS binding
        CHECK(categoryRoute199(YES,YES,direct,YES,YES));
        CHECK(!categoryRoute199(NO,YES,direct,YES,YES)); // returns only to FTS
        CHECK(!categoryRoute199(YES,page==&replacement,direct,YES,YES));
        CHECK(!categoryDirect201(YES,YES,YES,&home==&otherTab,YES));
        CHECK(!categoryDirect201(YES,YES,YES,YES,&window==&newWindow));
        CHECK(!categoryDirect201(NO,YES,YES,YES,YES)); // generic H5
        CHECK(!categoryDirect201(YES,NO,YES,YES,YES)); // nested page
        CHECK(!categoryDirect201(YES,YES,NO,YES,YES)); // timeline or directory presenter
    }
    return 0;
}
"""


def main(paths):
    require(len(paths) in (0, 2), "Supply both baseline diagnostics or neither")
    if paths:
        require({snapshot(p) for p in paths} == {"home", "category"}, "Expected both pages")
        print("0.5.200 pair: category active, tab source, zero starts, three home cards at export.")
    source = (Path(__file__).resolve().parents[1] / "Tweak.m").read_text(encoding="utf-8")
    recognition = extract(source, "homeCategorySearch198")
    for title in ("朋友圈", "公众号", "服务号", "小程序"):
        require(f'@"搜索{title}"' in recognition, "Missing native category hint")
    code = suite + extract(source, "categoryDirect201") + "\n" + extract(source, "categoryRoute199") + cases
    with tempfile.TemporaryDirectory() as tmp:
        binary = Path(tmp) / "direct"
        subprocess.run(["cc", "-std=c11", "-x", "c", "-", "-o", binary], input=code, text=True, check=True)
        subprocess.run([binary], check=True)
    print("PASS 64 predicate inputs and 512 composed inputs. Route assumptions only, no UIKit.")


if __name__ == "__main__":
    main(sys.argv[1:])
