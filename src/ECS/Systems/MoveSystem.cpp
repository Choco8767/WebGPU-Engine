#include "MoveSystem.hpp"

#include "ECS/Components/TransformComponent.hpp"
#include "ECS/Components/VelocityComponent.hpp"

void RegisterMoveSystem(flecs::world &world)
{
    world.system<TransformComponent, const VelocityComponent>("Move")
        .each([](flecs::entity entity, TransformComponent &transform, const VelocityComponent &velocity) {
            float deltaTime = entity.world().delta_time();

            transform.position += velocity.value * deltaTime;
        });
}
