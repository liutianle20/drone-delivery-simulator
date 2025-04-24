#ifndef STANDARD_H
#define STANDARD_H

#include "PriorityShipping.h"

class Standard : public PriorityShipping {
public:
  Standard(Package* p) : PriorityShipping(p) {}
  int getLevel() override {
    return 2; // Standard shipping level
  }
};
#endif