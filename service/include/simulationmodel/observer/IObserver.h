#ifndef IOBSERVER_H_
#define IOBSERVER_H_

#include <string>
/**
 * @interface IObserver
 * @brief Interface for observing entities
 */
class IObserver {
 public:
   /**
   * @brief Receives notifications with a sender entity.
   * @param msg The notification message
   */
  virtual void notify(const std::string &message) const = 0;
};

#endif  // IOBSERVER_H_
