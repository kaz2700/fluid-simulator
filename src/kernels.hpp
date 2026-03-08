#ifndef KERNELS_HPP
#define KERNELS_HPP

#include <glm/glm.hpp>

namespace sph {

// Smoothing kernel functions for SPH
class Kernels {
public:
    // Smoothing length (interaction radius)
    static constexpr float DEFAULT_H = 0.1f;
    
    // Poly6 kernel for density calculation
    // W_poly6(r, h) = 315/(64*π*h⁹) * (h² - r²)³ for r ≤ h
    static float W_poly6(float r, float h);
    
    // Spiky kernel gradient for pressure forces
    // ∇W_spiky(r, h) = -45/(π*h⁶) * (h - r)² * (r/|r|) for r ≤ h
    static glm::vec2 gradW_spiky(const glm::vec2& r_vec, float h);
    
    // Optimized version with pre-computed distance (avoids redundant sqrt)
    static glm::vec2 gradW_spiky(const glm::vec2& r_vec, float r, float h);
    
// Viscosity kernel Laplacian
    // ∇²W_viscosity(r, h) = 45/(π*h⁶) * (h - r) for r ≤ h
    static float laplacianW_viscosity(float r, float h);
    
    // Surface tension kernel
    // W_surface(r, h) = 32/(π*h⁴) * (h - r)¹ for r ≤ h
    static float W_surface(float r, float h);
    
    // Surface tension force (curvature-based)
    // F_surface = -σκ∇ρ
    static glm::vec2 surfaceTensionForce(const glm::vec2& r_vec, float r, float h, float rho, float sigma);
};

} // namespace sph

#endif // KERNELS_HPP
