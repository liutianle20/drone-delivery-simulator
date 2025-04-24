#ifndef PRIORITYSHIPPING_H
#define PRIORITYSHIPPING_H

#include "Package.h"

class Package;

class PriorityShipping {
 public:
  PriorityShipping(Package* p) : package(p) {}
  virtual int getLevel() = 0;
  void set_context(Package* p) { package = p; }

 protected:
  Package* package;
};

#endif