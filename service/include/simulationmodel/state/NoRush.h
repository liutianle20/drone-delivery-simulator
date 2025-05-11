#ifndef NORUSH_H
#define NORUSH_H

#include "PriorityShipping.h"

/**
 * @class NoRush
 * @brief The NoRush shipping state for a package.
 */
class NoRush : public PriorityShipping {
 public:
  /**
   * @brief Constructor that assigns a package to the NoRush shipping state.
   * @param p The package to be assigned.
   */
  NoRush(Package* p) : PriorityShipping(p) {}
  /**
   * @brief Gets the shipping level of the package.
   * @return 1: No Rush.
   */
  int getLevel() override {
    return 1;  // No rush shipping level
  }
};

#endif