#ifndef ENTITY_MANAGER
#define ENTITY_MANAGER

#include "entities.hpp"
#include <map>
#include <memory>
#include <string>
#include <vector>

typedef std::vector<std::shared_ptr<Entity>> EntityVec;

class EntityManager {

	EntityVec						 m_entities;
	std::map<std::string, EntityVec> m_entityMap;
	EntityVec						 m_toAdd;

  public:
	void					update();
	std::shared_ptr<Entity> addEntity(const std::string& tag);
	EntityVec&				getEntities();
	EntityVec&				getEntities(const std::string& tag);
};

#endif
