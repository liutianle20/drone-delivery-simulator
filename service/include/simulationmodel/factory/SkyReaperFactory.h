#ifndef Sky_Reaper_FACTORY_H_
#define Sky_Reaper_FACTORY_H_

#include <vector>

#include "SkyReaper.h"
#include "IEntityFactory.h"

/**
 *@brief SkyReaper Factory to produce SkyReaper class.
 **/
class SkyReaperFactory : public IEntityFactory {
 public:
  /**
   * @brief Destructor for SkyReaperFactory class.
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
