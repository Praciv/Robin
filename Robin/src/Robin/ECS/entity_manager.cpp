#include "rbpch.h"
#include "entity_manager.h"
#include "Robin/ECS/types.h"

namespace Robin 
{
	entity_manager::entity_manager()
		: m_next_entity_id(1)
	{
		m_available_entities.reserve(MAX_ENTITIES);
		m_signatures.reserve(MAX_ENTITIES);

		for (entity_id entity = 1; entity < MAX_ENTITIES; ++entity)
		{
			m_available_entities.push_back(entity);
		}
	}


	entity_manager::~entity_manager()
	{
		m_available_entities.clear();
		m_signatures.clear();
		m_next_entity_id = 0;
	}

	entity entity_manager::create_entity()
	{
		RB_CORE_ASSERT(!m_available_entities.empty(), "No more entities available!");	

		entity_id id = m_available_entities.back();
		m_available_entities.pop_back();

		return entity(id);
	}

	void entity_manager::destroy_entity(entity entity)
	{
		RB_CORE_ASSERT(entity.get_id() < MAX_ENTITIES, "Entity ID out of range!");

		m_signatures[entity.get_id()].reset(); 

		m_available_entities.push_back(entity.get_id());
	}

	void Robin::entity_manager::set_signature(entity entity, const signature & sig)
	{
		RB_CORE_ASSERT(entity.get_id() < MAX_ENTITIES, "Entity Id out of range!");

		m_signatures[entity.get_id()] = sig;
	}

	signature Robin::entity_manager::get_signature(entity entity) const
	{
		RB_CORE_ASSERT(entity.get_id() < MAX_ENTITIES, "Entity Id out of range!");

		return m_signatures[entity.get_id()];
	}
}
