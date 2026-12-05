#pragma once
#include <vector>

#include "types.h"

namespace Robin
{
	class entity_manager
	{
	private:
		std::vector<entity_id> m_available_entities;
		std::vector<signature> m_signatures;
		entity_id m_next_entity_id = 0;

	public:
		entity_manager();
		~entity_manager();

		entity create_entity();
		void destroy_entity(entity entity);
		void set_signature(entity entity, const signature& sig);
		signature get_signature(entity entity) const;
	};
}

