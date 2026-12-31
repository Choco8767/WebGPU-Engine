#include "BoundingSystem.hpp"

#include "ECS/Components/BoundaryComponent.hpp"
#include "ECS/Components/TransformComponent.hpp"

void RegisterBoundingSystem(flecs::world &world)
{
    world.system<TransformComponent, const BoundaryComponent>("Bounding")
        .each([](flecs::entity, TransformComponent &transform, const BoundaryComponent &boundary) {
            float limit = boundary.limit;

            if (transform.position.x > limit)
                transform.position.x = -limit;
            else if (transform.position.x < -limit)
                transform.position.x = limit;

            if (transform.position.y > limit)
                transform.position.y = -limit;
            else if (transform.position.y < -limit)
                transform.position.y = limit;

            if (transform.position.z > limit)
                transform.position.z = -limit;
            else if (transform.position.z < -limit)
                transform.position.z = limit;
        });
}
