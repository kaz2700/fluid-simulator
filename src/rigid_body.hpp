#ifndef RIGID_BODY_HPP
#define RIGID_BODY_HPP

#include <glm/glm.hpp>
#include <vector>

struct RigidBody {
    glm::vec2 position;
    glm::vec2 velocity;
    float angle;
    float angularVelocity;
    glm::vec2 size;  // For box: width, height; for circle: radius, 0
    float mass;
    float density;
    bool isStatic;
    
    // Constructor for box
    RigidBody(glm::vec2 pos, glm::vec2 boxSize, float bodyDensity, bool staticBody = false)
        : position(pos), velocity(0.0f), angle(0.0f), angularVelocity(0.0f),
          size(boxSize), mass(0.0f), density(bodyDensity), isStatic(staticBody) {
        if (!isStatic) {
            mass = boxSize.x * boxSize.y * density;
        }
    }
    
    // Constructor for circle
    static RigidBody createCircle(glm::vec2 pos, float radius, float bodyDensity, bool staticBody = false) {
        RigidBody rb(pos, glm::vec2(radius, 0.0f), bodyDensity, staticBody);
        if (!staticBody) {
            rb.mass = 3.14159f * radius * radius * bodyDensity;
        }
        return rb;
    }
    
    bool isCircle() const {
        return size.y == 0.0f;
    }
    
    float getBoundingRadius() const {
        if (isCircle()) {
            return size.x;
        } else {
            return glm::length(size) * 0.5f;
        }
    }
};

class RigidBodySystem {
public:
    std::vector<RigidBody> bodies;
    
    void addBox(glm::vec2 position, glm::vec2 size, float density, bool isStatic = false) {
        bodies.emplace_back(position, size, density, isStatic);
    }
    
    void addCircle(glm::vec2 position, float radius, float density, bool isStatic = false) {
        bodies.emplace_back(RigidBody::createCircle(position, radius, density, isStatic));
    }
    
    void clear() {
        bodies.clear();
    }
    
    size_t size() const {
        return bodies.size();
    }
};

#endif // RIGID_BODY_HPP
