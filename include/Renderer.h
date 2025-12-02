#pragma once

#include "BlackHole.h"
#include "Camera.h"
#include "Shader.h"
#include <glm/glm.hpp>
#include <vector>

/**
 * Renderer - Handles OpenGL rendering of the black hole scene
 *
 * CPU-only mode: visualizes a sparse bundle of light rays as line segments.
 * This avoids per-pixel ray tracing and is much cheaper: O(N_rays · steps)
 * instead of O(width · height · steps).
 */
class Renderer {
public:
    Renderer(int width, int height);
    ~Renderer();
    
    /**
     * Initialize renderer (create framebuffer, shaders, etc.)
     */
    bool initialize();
    
    /**
     * Render the black hole scene
     */
    void render(const BlackHole& blackHole, const Camera& camera);
    
    /**
     * Resize viewport
     */
    void resize(int width, int height);
    
    /**
     * Get current resolution
     */
    glm::ivec2 getResolution() const { return resolution; }

private:
    int width, height;
    glm::ivec2 resolution;

    // OpenGL objects
    unsigned int raysVAO, raysVBO;
    Shader lineShader;

    // CPU-side ray vertices (world-space positions, drawn as line list)
    std::vector<glm::vec3> rayVertices;

    /**
     * Create vertex buffers for ray lines
     */
    void createRayBuffers();

    /**
     * Generate a sparse set of rays and integrate their paths as line segments.
     * Each path is integrated using the same RK2 + adaptive step physics,
     * but for far fewer rays than per-pixel tracing.
     */
    void generateRays(const BlackHole& blackHole, const Camera& camera);
};


