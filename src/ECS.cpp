#include "ECS.h"
#include <spdlog/spdlog.h>

int Entity::GetId() const {
    return id;
}

void System::AddEntity(Entity e) {
    entities.push_back(e);
}

void System::RemoveEntity(Entity e) {
    entities.erase(
        std::remove_if(entities.begin(), entities.end(), [&e](Entity other){
            return e == other;
        }), 
        entities.end());
}

std::vector<Entity> System::GetEntities() const {
    return entities;
}

const Signature& System::GetComponentSig() const {
    return componentSig;
}

Entity Registry::CreateEntity() {
    int entityId;
    entityId = numEntities++;

    Entity entity(entityId);
    entitiesToBeAdded.insert(entity);

    spdlog::info("Entity created with id = " + std::to_string(entityId));

    return entity;
}

void Registry::Update() {}
