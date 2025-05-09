#include "SkyReaperFactory.h"

IEntity* SkyReaperFactory::createEntity(const JsonObject& entity) {
  std::string type = entity["type"];
  if (type.compare("skyreaper") == 0) {
    std::cout << "Sky Reaper Created" << std::endl;
    return new SkyReaper(entity);
  }
  return nullptr;
}
