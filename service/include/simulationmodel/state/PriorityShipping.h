#ifndef PRIORITYSHIPPING_H
#define PRIORITYSHIPPING_H

#include "Package.h"

class PriorityShipping : public Shipping {
 public:
  PriorityShipping : public Shipping(/* args */);
  ~PriorityShipping : public Shipping();

 protected:
  int level;
  Package* package;
};

#endif