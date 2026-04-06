# Modern Game Engine Implementation Plan

This document outlines a cumulative plan for building a modern, feature-rich game engine, tracking the progress of TinyGameEngine.

## 1. Core Architecture & Foundations
- [x] **Basic Scene Management:** Introduced a `World` class that encapsulates the camera, input handling, and the collection of renderable objects.
- [x] **Resource Management:** Implemented a `ResourceManager` (Singleton) to cache and share `Shader` and `Mesh` resources, preventing redundant GPU uploads and compilations.
- [ ] **Entity Component System (ECS):** Replace traditional object-oriented hierarchies with an ECS (like EnTT or flecs) to improve cache locality.
- [ ] **Custom Memory Allocators:** Implement Pool/Arena allocators to minimize heap fragmentation.

## 2. Rendering System & Graphics
- [x] **Shader Encapsulation:** Shaders are now managed within `Drawable` objects rather than global instances.
- [x] **Basic Lighting:** Implemented Point and Directional light logic using a polymorphic `Light` system.
- [x] **Material System:** Decoupled surface properties (colors, shininess) from geometry using a dedicated `Material` class.
- [x] **Texture Support:** Load and manage 2D textures (Diffuse, Specular, Normal maps), integrated with model loading.
- [x] **Physically Based Rendering (PBR):** Implemented a metallic-roughness pipeline with GGX Distribution and accurate energy conservation.
- [x] **Image-Based Lighting (IBL):** Full support for environment cubemaps, irradiance maps, and pre-filtered specular maps for realistic ambient illumination.
- [x] **Shadow Mapping:** Directional-light shadow mapping with 3×3 PCF for smooth edges, integrated with all `Lit` and `PBR` materials.
- [x] **Soft Shadows (PCSS):** Implemented Realistic Percentage-Closer Soft Shadows with contact-hardening penumbras and Poisson disk rotation for high-fidelity shadows.
- [ ] **Cascaded Shadow Maps (CSM):** Support for large-scale outdoor shadows using depth slicing.

## 3. Post-Processing
- [x] **HDR & Tone Mapping:** Implemented HDR framebuffers and exposure-based tone mapping.
- [x] **Bloom:** Implemented ping-pong Gaussian blur for extracting and glowing bright areas.


## 3. Asset & Resource Management
- [x] **Synchronous Resource Caching:** `ResourceManager` prevents duplicate loading of the same files.
- [x] **Model Loading (OBJ/glTF/FBX):** Use Assimp to import complex 3D models, complete with textures and node hierarchies.
- [ ] **Asynchronous Loading:** Load heavy assets (textures/models) on background threads.
- [ ] **Hot Reloading:** Support real-time reloading for shaders and configuration files.

## 4. Physics & Collision
- [ ] **Collision Detection:** Implement basic AABB/Sphere collision checks.
- [ ] **Rigid Body Dynamics:** Integrate a physics engine like Jolt or PhysX.
- [ ] **Raycasting:** Support geometry queries for gameplay interactions.

## 5. Animation System
- [x] **Skeletal Animation:** Support parsing and rendering animations with bone hierarchies and dual-quaternion skinning.
- [ ] **Animation Graphs/State Machines:** Blend trees, 1D/2D blending, and transition states.
- [ ] **Inverse Kinematics (IK):** Real-time procedural IK adjustments for feet placement and procedural interaction.

## 6. Scripting & Gameplay
- [x] **Object Update Logic:** Added `update(float dt)` to the `Drawable` interface, allowing objects (like spinning cubes) to handle their own behavior.
- [ ] **Event System:** Implement a decoupled messaging system for engine/game communication.
- [ ] **Scripting Integration:** Bind Lua or Python for high-level gameplay logic.

## 7. Development Tools & Editor
- [x] **Dear ImGui Integration:** Add an in-game HUD for debugging and property inspection.
- [x] **Scene Outliner:** A UI to view and modify the `World` hierarchy at runtime.
- [x] **Gizmos:** Visual handles for moving/rotating objects in the viewport.

## 8. Platform & Build System
- [x] **Modular CMake:** Sources are organized into `src/` and `include/` with a clean build pass.
- [ ] **Cross-Platform Validation:** Ensure seamless builds on Windows/Linux alongside macOS.

---

### Next Steps for TinyGameEngine:

1. **ECS Transition:** Migrate the current scene hierarchy to an Entity Component System (ECS) for better performance and scalability.
2. **Cascaded Shadow Maps (CSM):** Implement CSM to handle large orthographic frustums for directional lighting.
