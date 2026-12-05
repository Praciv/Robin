#pragma once
#include <cstdint>
#include <bitset>
	
namespace Robin
{
	class entity;

	using entity_id = std::uint32_t;
	using component_type_id = uint32_t;
	using signature = std::bitset<32>; 

	const entity_id MAX_ENTITIES = 5000;

	class entity
	{
	private:
		entity_id m_id;
	public:
		entity() : m_id(0) {}
		entity(entity_id id = 0) : m_id(id) {}

		entity_id get_id() const { return m_id; }

		bool operator==(const entity& other) const { return m_id == other.m_id; }
		bool operator!=(const entity& other) const { return !(*this == other); }
	};
}
