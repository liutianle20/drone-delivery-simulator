#ifndef PRIORITYSHIPPING_H
#define PRIORITYSHIPPING_H

class Package;

/**
 * @class PriorityShipping
 * @brief The abstract class of a priority shipping state for a package.
 *
 * A PriorityShipping object has a package as its context.
 */
class PriorityShipping {
 public:
  /**
   * @brief Constructor that assigns a package to the priority shipping state.
   * @param p The package to be assigned.
   */
  PriorityShipping(Package* p) : package(p) {}
  /**
   * @brief Virtual method to get the shipping level according to the derived
   * class.
   * @return The shipping level of the package. 1: Standard, 2: Express, 3:
   * Priority.
   */
  virtual int getLevel() = 0;
  /**
   * @brief The method to set the context of the shipping state.
   * @param p The package to be assigned.
   */
  void set_context(Package* p) { package = p; }

 protected:
  Package* package;
};

#endif