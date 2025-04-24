#ifndef EXPEDITED_H
#define EXPEDITED_H

#include "PriorityShipping.h"

class Expedited : public PriorityShipping {
public:
  Expedited(Package* p) : PriorityShipping(p) {}
  int getLevel() override {
    return 3; // Expedited shipping level
  }
};
#endif