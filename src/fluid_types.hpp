#ifndef FLUID_TYPES_HPP
#define FLUID_TYPES_HPP

#include <glm/glm.hpp>
#include <string>

enum class FluidType : int {
    WATER = 0,
    OIL = 1,
    HONEY = 2,
    CUSTOM = 3
};

struct FluidProperties {
    std::string name;
    float restDensity;
    float stiffness;
    float viscosity;
    float surfaceTension;
    glm::vec3 color;
    
    static FluidProperties getWater() {
        return {"Water", 1000.0f, 50.0f, 0.1f, 0.1f, glm::vec3(0.0f, 0.4f, 0.9f)};
    }
    
    static FluidProperties getOil() {
        return {"Oil", 800.0f, 30.0f, 0.05f, 0.05f, glm::vec3(0.6f, 0.4f, 0.1f)};
    }
    
    static FluidProperties getHoney() {
        return {"Honey", 1400.0f, 100.0f, 1.0f, 0.2f, glm::vec3(0.8f, 0.6f, 0.2f)};
    }
    
    static FluidProperties fromType(FluidType type) {
        switch (type) {
            case FluidType::WATER: return getWater();
            case FluidType::OIL: return getOil();
            case FluidType::HONEY: return getHoney();
            default: return getWater();
        }
    }
};

#endif // FLUID_TYPES_HPP
