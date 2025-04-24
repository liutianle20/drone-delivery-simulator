#ifndef NORUSH_H
#define NORUSH_H

#include "PriorityShipping.h"

class NoRush : public PriorityShipping {
public:
  NoRush(Package* p) : PriorityShipping(p) {}
  int getLevel() override {
    return 1; // No rush shipping level
  }
};

#endif