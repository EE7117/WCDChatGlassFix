// Exercise the same suspend/resume state and decisions as the UIKit adapter.
#include "../WCDPublishLifecycle301.h"
#include "../WCDPublishRules300.h"
#include <assert.h>
#include <stdio.h>

static void returns(bool secret) {
    WCDPublishLife301 state={0};
    WCDPublishRow300 rows[]={
        {WCDCamera300|WCDDetail300,0,0,440,72,true},
        {WCDLibrary300,0,72,440,56,true},
        {WCDCancel300,0,136,440,95,true}
    };
    unsigned header=secret?WCDPrivate300:0;
    double offset=secret?44:0;
    for(int k=0;k<3;k++)rows[k].y+=offset;
    for(int i=0;i<100;i++){
        assert(!publishQueue301(&state,true));
        assert(publishPark301(&state,true,false,false)); // application
        unsigned epoch=state.epoch;
        assert(publishPark301(&state,true,false,false)); // scene
        assert(publishPark301(&state,true,false,false)); // background
        assert(state.epoch==epoch);
        assert(publishQueue301(&state,true));
        assert(!publishQueue301(&state,true)); // two activation notifications
        if(i%2){
            // Switch away while the first return is still enqueued.
            assert(publishPark301(&state,true,false,false));
            assert(publishQueue301(&state,true));
            assert(!publishWake301(&state,epoch,true));
            assert(state.queued);
            epoch=state.epoch;
        }
        assert(publishWake301(&state,epoch,true));
        assert(!publishWake301(&state,epoch,true));
        bool valid=wcdPublishRoute300(rows,3,440,231+offset,34,true,secret,header)==WCDSystem300;
        assert(valid);
        bool attached=linkAttached219(1,1,1,1,0,0,0);
        assert(attached);
        assert(publishDecision301(1,0,0,1,1,valid,0,attached,0,1)==LinkKeep218);
        assert(publishDecision301(1,0,0,1,1,valid,0,0,1,1)==LinkShow218);
        assert(publishDecision301(1,0,0,1,1,0,1,0,1,1)==LinkKeep218);
        publishInvalidate301(&state);
        assert(!publishQueue301(&state,true));
    }
    assert(!publishPark301(&state,false,false,false));
    assert(!publishPark301(&state,true,true,false));
    assert(!publishPark301(&state,true,false,true));
    assert(publishPark301(&state,true,false,false));
    assert(publishQueue301(&state,true));
    assert(!publishWake301(&state,state.epoch,false)); // other scene became active
    assert(state.parked&&publishQueue301(&state,true));
    unsigned pending=state.epoch;
    publishInvalidate301(&state); // scene disconnect
    assert(!publishWake301(&state,pending,true));
}
int main(void) {
    returns(false);returns(true);
    // Suspending the new chooser must not change the shared policy for
    // an outside dismissal of the existing link menu.
    assert(linkCancelDecision220(1,0,1,0,0)==LinkCancelWait220);
    assert(linkCancelDecision220(1,1,1,0,0)==LinkCancelOriginal220);
    assert(!linkAttached219(1,1,1,1,0,1,0));
    assert(!linkAttached219(1,1,1,1,1,0,0));
    assert(!linkAttached219(1,1,1,1,0,0,1));
    // Changed page/commands, a dismissal, or ambiguous UIKit ownership.
    assert(publishDecision301(1,0,0,1,0,1,0,1,0,1)==LinkWait218);
    assert(publishDecision301(1,0,0,1,0,1,0,1,0,0)==LinkRelease218);
    assert(publishDecision301(1,0,0,1,1,0,0,0,1,0)==LinkRelease218);
    assert(publishDecision301(1,0,0,1,1,1,0,1,1,0)==LinkRelease218);
    assert(publishDecision301(1,0,0,1,1,1,0,0,0,1)==LinkWait218);
    assert(publishDecision301(1,0,0,0,1,1,0,0,1,1)==LinkWait218);
    assert(publishDecision301(0,0,0,1,1,1,0,0,1,1)==LinkLeave218);
    assert(publishDecision301(1,1,0,1,1,1,0,0,1,1)==LinkLeave218);
    assert(publishDecision301(1,0,1,1,1,1,0,0,1,1)==LinkLeave218);
    puts("PASS publish301 normal/private lifecycle, interrupted returns and stale actions");
    return 0;
}
