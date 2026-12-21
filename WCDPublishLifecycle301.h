#pragma once
#include <stdbool.h>
#include "WCDLinkPolicy218.h"

// A temporary loss of foreground ownership is not a dismissal. Reuse the
// existing chooser policy for keeping a presentation versus presenting again.
typedef struct {
    unsigned epoch;
    bool parked,queued;
} WCDPublishLife301;

static inline bool publishPark301(WCDPublishLife301 *state,bool owned,bool selected,bool sent){
    if(!owned||selected||sent)return false;
    if(!state->parked||state->queued)state->epoch++;
    state->queued=false;
    state->parked=true;
    return true;
}
static inline bool publishQueue301(WCDPublishLife301 *state,bool owned){
    if(!owned||!state->parked||state->queued)return false;
    state->queued=true;
    return true;
}
static inline bool publishWake301(WCDPublishLife301 *state,unsigned epoch,bool active){
    if(!state->parked||!state->queued||state->epoch!=epoch)return false;
    state->queued=false;
    return active;
}
static inline void publishInvalidate301(WCDPublishLife301 *state){
    state->epoch++;state->parked=false;state->queued=false;
}
static inline int publishDecision301(bool owned,bool selected,bool sent,bool active,
                                    bool sameSource,bool matchingCommands,bool inPlace,
                                    bool attached,bool detached,bool retry){
    return linkDecision218(owned,selected,sent,active,
        sameSource&&matchingCommands&&!inPlace,
        sameSource&&(inPlace||attached),!inPlace&&detached,retry);
}
