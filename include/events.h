/* EVENT (Header) - Ethan Jones - CaptileDX
 * DESCRIPTION:
 *
 * DEPENDENCIES:
 */

/*======== GUARDS ===========================================================*/
// These are generated on file creation.  Don't change them.
#ifndef EVENT_H
#define EVENT_H
/*===========================================================================*/

/*======== HEADERS ==========================================================*/
#include "eventpp/eventqueue.h"
/*===========================================================================*/

enum Events {
    FISH,
    EXPLODED,
    RESULTS,
    CLICK,
    SCORE,
    CAPBOMB,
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

struct EventClick : public EventArgs {
    int column;
    int row;
    explicit EventClick(int column, int row) : column(column), row(row) {};
};

struct EventScore : public EventArgs {
    enum Size {
        SMALL,   /// less than 100 pts.
        MEDIUM,  /// 100 - 9,999 pts.
        BIG,     /// 10,000 - 99,999 pts.
        HUGE,    /// 100,000 pts. or more
    };
    Size size;  //!< The size of the score
    int score;  //!< The new score

    explicit EventScore(int score) : score(score) {
        if (score < 100)
            size = SMALL;
        else if (score < 10000)
            size = MEDIUM;
        else if (score < 100000)
            size = BIG;
        else
            size = HUGE;
    };
};

struct EventBomb : public EventArgs {
    int scorePenalty;
    double timePenalty;
    explicit EventBomb(int scorePenalty, double timePenalty) :
        scorePenalty(scorePenalty), timePenalty(timePenalty) {};
};

struct EventResults : public EventArgs{
    explicit EventResults() {};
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
