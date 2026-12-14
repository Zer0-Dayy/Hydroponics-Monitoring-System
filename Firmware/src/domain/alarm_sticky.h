// Safety protects each call with its portMUX. Send to the queue between stickyBegin() and stickyEnd().
// Collect after draining the queue. An in-flight slot stays intact until the send result is known.
#pragma once
#include <stdbool.h>
#include <stdint.h>

#include "domain/alarm.h"

typedef struct StickySlot {
  bool tripSinceDrain;  // a TRIP was submitted since Safety last collected
  bool lost;            // a detail record of this rule was dropped
  uint8_t inFlight;     // submits between stickyBegin() and stickyEnd()
  RuleDecision last;    // last decision submitted (TRIP or CLEAR)
  AlarmEvent trip;      // worst TRIP since the last collect
  AlarmEvent clear;     // the last CLEAR
} StickySlot;

void stickyBegin(StickySlot* slot, const AlarmRule* rule, const AlarmEvent* e);
void stickyEnd(StickySlot* slot, bool queued);

// After the queue was drained: for each slot (not in flight) whose detail
// record was dropped, append the TRIP if none came through the queue
// (sawTrip[rule]) and, if the rule's last decision was CLEAR, that CLEAR
// too. Writes at most 2 * count events at out[0..]; returns how many.
uint8_t stickyCollect(StickySlot* slots, uint8_t count, const bool* sawTrip, AlarmEvent* out);
