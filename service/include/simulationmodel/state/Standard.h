#ifndef STANDARD_H
#define STANDARD_H

#include "PriorityShipping.h"

/**
 * @class Standard
 * @brief The Standard shipping state for a package.
 */
class Standard : public PriorityShipping {
 public:
  /**
   * @brief Constructor that assigns a package to the Standard shipping state.
   * @param p The package to be assigned.
   */
  Standard(Package* p) : PriorityShipping(p) {}
  /**
   * @brief Gets the shipping level of the package.
   * @return 2: Standard.
   */
  int getLevel() override {
    return 2;  // Standard shipping level
  }
};
#endif