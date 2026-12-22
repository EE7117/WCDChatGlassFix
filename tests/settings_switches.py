"""Run the plug-in's switch hierarchy, role filters and colour indexing without UIKit."""
import re
import subprocess
import tempfile
from pathlib import Path

source = (Path(__file__).resolve().parents[1] / "Tweak.m").read_text()


def function(signature):
    start = source.index("static " + signature)
    return source[start:source.index("\n}", start) + 2]


def enum(name):
    start = source.index("typedef NS_ENUM(NSUInteger," + name + "){")
    return "typedef enum " + source[source.index("{", start):source.index("};", start)] + "} " + name + ";"


catalog = source.split("dispatch_once(&once,^{catalog=@[", 1)[1].split("];", 1)[0]
keys = re.findall(r'@\[@"([a-z_]+)",', catalog)
assert len(set(keys)) == len(keys) == 103
assert keys == re.findall(r"G_(\w+)", enum("WCGOption176"))[:-1]
assert "wallet_identity" not in keys and "身份信息" not in catalog
assert "G_wallet_identity" not in source
assert keys[keys.index("wallet") + 1:keys.index("actions")] == [
    "wallet_service", "wallet_wallet", "wallet_payment", "wallet_paynote",
    "wallet_notice", "wallet_picker", "wallet_red",
]
assert 'removeObjectForKey:@"wallet_identity"' in function("void load176(")
assert "walletOption177(" in function("BOOL walletList641(")
route = function("BOOL pageOn176(UIViewController *page){")
assert route.index("walletOption177(") < route.index("if(!customRoutes176)")
assert "option!=G_count&&On176(option)" in route
assert "if(!customRoutes176)return pageOn176(page);" in function("BOOL topPage176(UIViewController *page){")
routes=source[source.index("static NSString *const prefKey176"):]+(Path(__file__).resolve().parents[1]/"WCDPublish299.inc").read_text()
for key in keys:
    assert re.search(r"\bG_" + key + r"\b", routes), key
assert '@"light.in",@"light.out",@"dark.in",@"dark.out"' in function("NSString *colorKey176")
for signature in ("void messageGlassSync608(UITableViewCell *cell){", "inline BOOL bubble176(",
                  "inline UIColor *chosenTint176(", "BOOL chatPlainReady656("):
    body = function(signature)
    assert not any(t in body for t in ("NSUserDefaults", "raw176(", "load176(", "prefs176["))
assert "messageClearCell608(cell)" in function("void messageGlassSync608(UITableViewCell *cell){")
assert "table.window&&On176(G_bubble)" in function("void messageRunsSync610(UITableView *table){")
assert "if(pending176)return;" in function("void requestRefresh176(UIViewController *page){")
assert "globalReset544(state)" in function("void flush176(void){")

# The waiting view and the rich-text panel do not supply an outgoing
# colour. The wave must establish the row tint before either feature gate.
selection = function("NSArray<WCGMessageCandidate608 *> *messageSelect608(")
assert "if(voice&&transcript)return @[voice,transcript];" in selection
sync = function("void messageGlassSync608(UITableViewCell *cell){")
assert sync.index("voiceRow&&lead?voiceTint678(") < sync.index("if(!bubble176(role,") < sync.index("UIColor *tint=voiceTint;")
assert sync.index("replyTint=replyTint680(") < sync.index("if(!bubble176(role,")
assert "kind==WCGMessageText608&&!lead.quote?lead.color:nil" in sync
assert "replyTint&&(role==WCGMessageQuote608||role==WCGMessageText608)" in sync
assert "candidates.lastObject.quote&&On176(G_bubble_quote)" in sync
ready = function("BOOL messageVoiceReady623(UITableViewCell *cell,UIView *row){")
assert ready.index("!On176(G_bubble_transcript)") < ready.index("voicePanel636(")
assert "voiceTintMatches678(surface.tint,text.tint)" in ready
assert "messageApplyTint608(material,voiceTint678(NO,traits))" in function("UIView *voiceCover331(")
assert "voiceCover331(tile.bounds.size,tile.traitCollection)" in source
assert "voiceCover331(layer.frame.size,host.traitCollection)" in source
assert "messageGlassTint608(voiceSentColor624(),WCGMessageVoice610,NO)" in function("UIColor *voiceDefaultSent678(")
assert "colorWithAlphaComponent:.32" in function("UIColor *messageGlassTint608(")

# Substitute only the preference store, trait object and colour slots with plain data.
switches = function("void recompute176(").split("for(NSUInteger i=0;i<4;i++)", 1)[0] + "}"
chooser = function("inline UIColor *chosenTint176(").replace("traits.userInterfaceStyle", "traits->userInterfaceStyle")
wallet = function("WCGOption176 walletOption177(").replace("NSString *title", "const char *title")
wallet = re.sub(r'\[title isEqualToString:@"([^"]+)"\]', r'(title && !strcmp(title,"\1"))', wallet)
tables = source[source.index("static const unsigned char parent176"):source.index("static const uint32_t icons176")]
readers = source[source.index("static inline BOOL On176"):source.index("static BOOL pageOn176(")]
program = "\n".join([
    r"""
#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
typedef unsigned long NSUInteger;
typedef bool BOOL;
#define YES true
#define NO false
typedef int UIColor;
typedef struct { int userInterfaceStyle; } UITraitCollection;
enum {UIUserInterfaceStyleLight=1, UIUserInterfaceStyleDark=2};
static UIColor palette[4]={1,2,3,4}, *glassTint176[4];
static UIColor sent=5,received=6;
static UIColor *voiceDefaultSent678(void){return &sent;}
static UIColor *messageIncomingColor614(BOOL solid){assert(!solid);return &received;}
""",
    enum("WCGOption176"), enum("WCGMessagePlateKind608"), tables,
    """static BOOL stored[G_count],disabled176[G_count],customRoutes176;
static BOOL raw176(NSUInteger i){return stored[i];}""",
    readers, switches, chooser, wallet, function("inline BOOL bubble176("),
    function("inline UIColor *voiceTint678("),
    """static UIColor *messageGlassTint608(UIColor *tone, WCGMessagePlateKind608 role, BOOL incoming){
        assert(role==WCGMessageText608 && !incoming);return tone;
    }""",
    function("inline UIColor *replyTint680("),
    function("inline BOOL voiceTintMatches678(").replace("[wave isEqual:panel]", "*wave==*panel"),
    function("BOOL editable176("), function("NSUInteger groupEnd176("),
    function("BOOL messageConversationalBubble614("),
    r"""
static void check(void){
    BOOL before[G_count];
    memcpy(before,stored,sizeof stored);
    recompute176();
    assert(!memcmp(before,stored,sizeof stored));
    assert(On176(G_master)==stored[G_master] && editable176(G_master));
    for(unsigned g=0;g<10;g++){
        unsigned start=groups176[g],end=groups176[g+1];
        assert(groupEnd176(start)==end && !parent176[start]);
        BOOL active=stored[0]&&stored[start];
        assert(On176(start)==active && editable176(start)==stored[0]);
        for(unsigned i=start+1;i<end;i++){
            assert(parent176[i]==start);
            BOOL allowed=active;
            if(i==G_global_sides||i==G_global_title) allowed=allowed&&stored[G_global_top];
            assert(editable176(i)==allowed);
            assert(On176(i)==(allowed&&stored[i]));
        }
    }
    assert(title176()==On176(G_global_title) && sides176()==On176(G_global_sides));
    assert(bubble176(WCGMessageContact299,YES,NO)==On176(G_bubble_card));
    assert(bubble176(WCGMessageContact299,NO,NO)==On176(G_bubble_card));
    assert(bubble176(WCGMessageAudio184,YES,NO)==On176(G_bubble_audio));
    assert(bubble176(WCGMessageAudio184,NO,NO)==On176(G_bubble_audio));
    assert(bubble176(WCGMessageText608,YES,NO)==On176(G_bubble_incoming));
    assert(bubble176(WCGMessageText608,NO,NO)==On176(G_bubble_outgoing));
    assert(bubble176(WCGMessageText608,YES,YES)==On176(G_bubble_translate));
    assert(bubble176(WCGMessageQuote608,NO,NO)==On176(G_bubble_quote));
    assert(bubble176(WCGMessageVoice610,YES,NO)==On176(G_bubble_voice));
    assert(bubble176(WCGMessageTranscript608,NO,NO)==On176(G_bubble_transcript));
    assert(!messageConversationalBubble614(WCGMessageRedPacket609));
    assert(!messageConversationalBubble614(WCGMessageTransfer609));
}
int main(void){
    const char *native[]={NULL,"","身份信息","身份資訊","身分資訊","identity information","identity info","pay"};
    for(unsigned i=0;i<sizeof native/sizeof *native;i++)assert(walletOption177(native[i])==G_count);
    const char *walletTitles[]={"钱包","錢包","wallet"};
    for(unsigned i=0;i<sizeof walletTitles/sizeof *walletTitles;i++)assert(walletOption177(walletTitles[i])==G_wallet_wallet);
    const char *payTitles[]={"支付设置","支付設置","支付設定","payment settings","pay settings"};
    for(unsigned i=0;i<sizeof payTitles/sizeof *payTitles;i++)assert(walletOption177(payTitles[i])==G_wallet_payment);
    memset(stored,1,sizeof stored);
    check();
    assert(!customRoutes176);
    for(unsigned k=0;k<G_count;k++){
        stored[k]=NO; check();
        stored[0]=NO; check();
        stored[0]=YES; check();
        stored[k]=YES; check();
    }
    UITraitCollection light={1},dark={2};
    for(unsigned mask=0;mask<16;mask++){
        for(unsigned j=0;j<4;j++) glassTint176[j]=(mask&(1u<<j))?palette+j:NULL;
        assert(chosenTint176(YES,&light)==glassTint176[0]);
        assert(chosenTint176(NO,&light)==glassTint176[1]);
        assert(chosenTint176(YES,&dark)==glassTint176[2]);
        assert(chosenTint176(NO,&dark)==glassTint176[3]);
        for(unsigned slot=0;slot<4;slot++){
            BOOL incoming=slot%2==0;
            UITraitCollection *traits=slot<2?&light:&dark;
            UIColor *expected=(mask&(1u<<slot))?palette+slot:(incoming?&received:&sent);
            UIColor *wave=voiceTint678(incoming,traits);
            assert(wave==expected);
            UIColor source=7;
            assert(replyTint680(incoming,traits,NULL)==expected);
            assert(replyTint680(incoming,traits,&source)==((incoming||glassTint176[slot])?expected:&source));
            UIColor rebuilt=*expected;
            assert(voiceTintMatches678(wave,voiceTint678(incoming,traits)));
            assert(voiceTintMatches678(wave,&rebuilt));
            assert(!voiceTintMatches678(wave,NULL));
            assert(!voiceTintMatches678(wave,voiceTint678(!incoming,traits)));
        }
    }
    uint32_t seed=176;
    for(unsigned n=0;n<100000;n++){
        seed=seed*1664525u+1013904223u;
        unsigned i=seed%G_count;
        stored[i]=!stored[i]; check();
    }
    puts("PASS 10 groups, 92 options, 100000 switch-state changes, 16 colour combinations, 64 voice tint, 128 reply tint cases");
    return 0;
}
"""
])
with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp) / "switches"
    subprocess.run(["cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-x", "c", "-",
                    "-o", str(path)], input=program, text=True, check=True)
    subprocess.run([str(path)], check=True)
