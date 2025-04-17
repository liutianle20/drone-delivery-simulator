#ifndef Sky_Reaper_FACTORY_H_
#define Sky_Reaper_FACTORY_H_

#include <vector>

#include "SkyReaper.h"
#include "IEntityFactory.h"

/**
 *@brief Helicopter Factory to produce Helicopter class.
 **/
class SkyReaperFactory : public IEntityFactory {
 public:
  /**
   * @brief Destructor for HelicopterFactory class.
   **/
  virtual ~SkyReaperFactory() {}

  /**
   * @brief Creates entity using the given JSON object, if possible.
   * @param entity - JsonObject to be used to create the new entity.
   * @return Entity that was created if it was created successfully, or a
   *nullpointer if creation failed.
   **/
  IEntity* createEntity(const JsonObject& entity);
};

#endif
