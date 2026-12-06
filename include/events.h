/* EVENT (Header) - Ethan Jones - CaptileDX
 * DESCRIPTION:
 *
 * DEPENDENCIES:
*/

/*======== GUARDS ===========================================================*/
//These are generated on file creation.  Don't change them.
#ifndef EVENT_H
#define EVENT_H
/*===========================================================================*/


/*======== HEADERS ==========================================================*/
#include "eventpp/eventqueue.h"
/*===========================================================================*/


enum Events {
    FISH,
    EXPLODED,
};

struct EventArgs {
    virtual ~EventArgs() = default;
};

struct EventFishTost : public EventArgs {
    int fishMode;
    explicit EventFishTost(int mode) : fishMode(mode) {}
};

struct EventExplode : public EventArgs {
    int explode;
    explicit EventExplode(int mode) : explode(mode) {}
};

using EQ = eventpp::EventQueue<Events, void(std::shared_ptr<const EventArgs>)>;
extern EQ eventQueue;

struct EventSubscription {
    Events type;
    EQ::Handle handle;
};



/*======== OTHER FUNCTION PROTOTYPES ========================================*/

/*===========================================================================*/

#endif
