"""Run the release gate against good, stale, incomplete and mixed builds."""
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

root = Path(__file__).resolve().parents[1]
flow = (root / '.github/workflows/build.yml').read_text()
main = (root / 'Tweak.m').read_text()
version = re.findall(r'WCDGlass117 (\d+\.\d+\.\d+) diagnostic', main)
assert version == ['0.5.342'] and set(re.findall(r'0\.5\.\d+', flow)) == set(version)
assert 'github.run_id' in flow and 'github.run_attempt' in flow
assert ' -verify_arch arm64' in flow and 'git rev-parse HEAD' in flow

required = ['WCDGlass117 0.5.342 diagnostic', 'homeNative637 single=',
            'profileNative262 left=', 'profileSplit268 current=', 'room279 mounted=',
            'location274 direct=', 'location275 taps=', 'location277 shared=', 'location278 roots=',
            'edge285 swipe=', 'swipe286 probes=', 'swipe287 writes=', 'swipe288 returns=',
            'title288 mounted=', 'title289 direct=', 'swipe289 fixed=', 'title290 bar=', 'swipe290 accepted=',
            'devicePress286 clipped=', 'fold285 button=', 'snow291 enabled=', 'snow292 extra=', 'snow293 hits=', 'snow294 swaps=', 'snow295 direct=', 'snow296 emoji=', 'weather297 mode=', 'rain298 bursts=', 'publish299 pairs=', 'contact299 cards=', 'font299 starts=', 'publish300 windows=', 'publish301 parked=', 'service301 rows=', 'service302 clipped=', 'leave302 opens=', 'title303 routed=', 'contact303 detached=', 'title304 empty=', 'title305 buttons=', 'title306 lift=', 'multi307 hooks=', 'multi308 reverted=', 'multi309 five=', 'multiForward310 taps=', 'multiForward311 center=', 'multiForward312 down=', 'history313 fields=', 'snow313 pages=', 'historyBase314 writes=', 'inputIcon315 early=', 'snow316 attached=', 'banner317 hooks=', 'toast318 hooks=', 'toast319 frame=', 'snack319 hooks=', 'toast320 plates=', 'snack322 adding=', 'bubble322 clear=', 'base323 outer=', 'base324 hot=', 'return325 saved=', 'cold326 attempted=', 'snow327 early=', 'snow328 dock=', 'home330 swipes=', 'voice331 info=', 'right331 search=', 'looks331 lines=', 'coldAvatar332 enabled=', 'voip333 hooks=', 'search333 full=', 'fts334 feature=', 'voip335 confirmed=', 'search336 directory=', 'amount336 pads=', 'search337 settings=', 'amount338 live=', 'sticker339 field=', 'sticker340 capsule=', 'sticker341 hidden=', 'moments342 tags=']
forbidden = ['WCD.location275.firstFrame', 'provisional275', 'direct276', 'glyphLink275',
             'UIUpdateLink', 'setRequiresContinuousUpdates:', 'beforeCATransactionCommit',
             'profileGlyph269', 'profile-pending-272', 'profileGlyph279 paired=',
             'nav279 homeEarly=', 'home280 primed=', 'home281 armed=', 'home282 trips=',
             'home283 staged=', 'profile283 boundary=', 'finderStrip283', 'WCOperateFloatView', 'nativeMenu341']
sources = [root / 'Tweak.m', *root.glob('*.inc'), *root.glob('*.h')]
for path in sources:
    text = path.read_text()
    for token in forbidden:
        assert token not in text, (path.name, token)

gate = flow[flow.index('          grep -F'):flow.index('          rm dist/strings.txt')]
with TemporaryDirectory() as td:
    dest = Path(td) / 'dist/strings.txt'
    dest.parent.mkdir()

    def check(markers, should_pass=False):
        dest.write_text('\n'.join(markers) + '\n')
        result = subprocess.run(['bash', '-euo', 'pipefail', '-c', gate], cwd=td, capture_output=True)
        assert (result.returncode == 0) == should_pass, (markers, result.stderr)

    check(required, True)
    for marker in required:
        check([m for m in required if m != marker])
    for token in forbidden + [required[0], 'WCDGlass117 0.5.341 diagnostic']:
        check(required + [token])
    for old in ('339', '340', '341', '3420'):
        check([required[0].replace('342', old)] + required[1:])
print('PASS native button and room markers, exact internal version and rejected stale builds')
