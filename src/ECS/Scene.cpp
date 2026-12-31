#include "Scene.hpp"

#include "Components/BoundaryComponent.hpp"
#include "Components/RenderInstanceComponent.hpp"
#include "Components/TransformComponent.hpp"
#include "Components/VelocityComponent.hpp"

#include "Core/Random.hpp"

void SpawnEntities(flecs::world &world, int count)
{
    for (int i = 0; i < count; ++i) {
        flecs::entity e = world.entity();

        e.set<TransformComponent>({ .position = randomVec3(-40.0f, 40.0f) });
        e.set<VelocityComponent>({ randomVec3(-8.0f, 8.0f) });
        e.add<RenderInstanceComponent>();
        e.add<BoundaryComponent>();
    }
}
