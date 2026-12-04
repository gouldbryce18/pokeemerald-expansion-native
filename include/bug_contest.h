#ifndef GUARD_BUG_CONTEST_H
#define GUARD_BUG_CONTEST_H

// Pokémon Universe: National Park's Bug-Catching Contest (Johto), after smithk200's Gen 2 port.
// The Pokémon the player leaves with the attendant are kept in Johto's save (gJohtoSave), not in
// the saved party, so saving during the contest or whiting out loses none of them.

struct ScriptContext;

void BugContestHoldParty(struct ScriptContext *ctx); // the remove5mons script command
void EnterBugContestMode(void);
void ExitBugContestMode(void);
void BugContest_OnWhiteOut(void);
bool8 TransferBugContestMon(void);
bool8 JudgeBugContestMon(void);
bool8 RemoveSafariBalls(void);
bool8 ShowBugContestChosenMon(void);
bool8 ValidateBugContestSelectedMon(void);

#endif // GUARD_BUG_CONTEST_H
