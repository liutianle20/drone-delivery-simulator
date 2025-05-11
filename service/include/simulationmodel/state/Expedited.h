#ifndef EXPEDITED_H
#define EXPEDITED_H

#include "PriorityShipping.h"

/**
 * @class Expedited
 * @brief The Expedited shipping state for a package.
 */
class Expedited : public PriorityShipping {
 public:
  /**
   * @brief Constructor that assigns a package to the Expedited shipping state.
   * @param p The package to be assigned.
   */
  Expedited(Package* p) : PriorityShipping(p) {}
  /**
   * @brief Gets the shipping level of the package.
   * @return 3: Expedited.
   */
  int getLevel() override {
    return 3;  // Expedited shipping level
  }
};
#endif