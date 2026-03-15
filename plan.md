# FLIP 3D Fluid Simulator - Project Plan

## Project Overview
- **Goal**: Create a real-time 3D fluid simulator using FLIP (Fluid-Implicit Particle) method
- **Language**: C++ with OpenGL for rendering
- **Current State**: 2D SPH fluid simulator exists

## Technical Approach

### Physics: FLIP (Fluid-Implicit Particle)
- Hybrid Lagrangian-Eulerian approach
- Particles carry mass and velocity, advect through space
- Grid stores velocity field and pressure
- Solve pressure on grid, transfer to particles
- Combines PIC (stable) and FLIP (accurate) for velocity update

### Rendering: 3D Visualization
- OpenGL 3.3+ with shaders
- Particle rendering using point sprites or instanced rendering
- Camera controls: orbit, pan, zoom

### Performance Optimization
- Spatial hashing for neighbor search
- Multi-threading
- Adaptive timestep

---

## Implementation Phases

### Phase 1: Core 3D Infrastructure
- [ ] Convert `glm::vec2` → `glm::vec3` in particles.hpp, physics.hpp, spatial.hpp
- [ ] Update spatial hash to 3D grid in spatial.hpp
- [ ] Add 3D camera with orbit controls
- [ ] Update rendering shaders for 3D point sprites

### Phase 2: FLIP Physics Engine
- [ ] Create grid-based velocity/pressure storage (velocity field, pressure field)
- [ ] Implement 3D grid with MAC (Marker-and-Cell) staggered grid layout
- [ ] **Particle-to-Grid (P2G)**: Transfer particle velocities to grid
  - Use trilinear interpolation for velocity transfer
  - Accumulate mass and momentum contributions
- [ ] **Grid operations**: Apply gravity, viscosity on grid
- [ ] **Pressure projection**: Solve Poisson equation for pressure using Jacobi iteration
  - Enforce incompressibility (divergence-free velocity field)
  - Compute pressure gradients
- [ ] **Grid-to-Particle (G2P)**: Transfer velocities back to particles
- [ ] **FLIP ratio**: Blend PIC (stable) + FLIP (accurate) velocities (typical ratio: 0.95-0.99 FLIP)
- [ ] Update particle positions via velocity advection (semi-Lagrangian)

### Phase 3: 3D Boundary Conditions
- [ ] 3D box container boundaries (6 walls)
- [ ] Solid wall pressure enforcement (pressure = 0 on free surfaces)
- [ ] Boundary velocity conditions (no-slip or free-slip)

### Phase 4: Simulation Features
- [ ] Density calculation from particles
- [ ] Surface tension (optional, for droplet behavior)
- [ ] Multiple fluid types support

### Phase 5: Optimization
- [ ] 3D spatial hashing for neighbor queries
- [ ] Multi-threading / SIMD for grid operations
- [ ] Adaptive timestep based on CFL condition

---

## File Structure
```
src/
├── particles.hpp/cpp      # 3D particle system (glm::vec3)
├── physics.hpp/cpp        # FLIP physics engine
├── kernels.hpp/cpp        # 3D interpolation kernels (trilinear)
├── spatial.hpp/cpp        # 3D spatial hash
├── grid.hpp/cpp           # 3D MAC grid for velocity/pressure
├── renderer.hpp/cpp       # 3D OpenGL renderer
├── camera.hpp/cpp         # 3D camera with orbit controls
└── main.cpp
```

---

## Key Design Decisions

### FLIP Algorithm
1. **Particle to Grid**: Interpolate particle velocities to staggered grid
2. **Add External Forces**: Apply gravity on grid
3. **Viscosity**: Apply viscosity on grid (optional)
4. **Pressure Solve**: 
   - Compute velocity divergence
   - Solve Poisson: ∇²p = ∇·w (where w = velocity after external forces)
   - Iterative solver (Jacobi or conjugate gradient)
5. **Subtract Pressure Gradient**: Make velocity divergence-free
6. **Grid to Particle**: Interpolate grid velocity back to particles
   - FLIP: v* = vₙ + (v₊ - v₊,ₙ) where v₊ = grid velocity, v₊,ₙ = old grid velocity
   - PIC: v* = v₊
   - Blend: vₙ₊₁ = α·FLIP + (1-α)·PIC
7. **Advect Particles**: Move particles by velocity

### Grid Layout (MAC Staggered Grid)
- Velocity components stored on cell faces
- Pressure stored at cell centers
- Better pressure gradient computation

### 3D Interpolation (Trilinear)
- Used for both P2G and G2P
- Weights based on particle position relative to grid cell

---

## Dependencies
- C++17
- OpenGL 3.3+
- GLFW (windowing)
- GLM (math library)
- CMake

---

## Success Criteria
1. Fluid simulation runs at interactive framerates (>30 FPS)
2. Particles exhibit realistic fluid behavior (splashing, pooling)
3. 3D visualization provides clear depth perception
4. User can interact with simulation (camera)
5. Code is modular and extensible
