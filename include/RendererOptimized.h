#pragma once

#include "BlackHole.h"
#include "RayTracer.h"
#include "Camera.h"
#include "Shader.h"
#include <glm/glm.hpp>
#include <vector>
#include <atomic>

/**
 * RendererOptimized - High-performance ray tracing renderer with advanced effects
 * 
 * Features:
 * - GPU compute shader support (when available)
 * - Multi-threaded CPU ray tracing
 * - Doppler beaming effects
 * - Gravitational redshift
 * - Relativistic brightness effects
 * 
 * Optimizations:
 * 1. GPU compute shaders for parallel pixel processing
 * 2. Multi-threading (one thread per screen region)
 * 3. Early ray termination
 * 4. Adaptive step sizing
 * 5. Temporal reprojection (future enhancement)
 */
class RendererOptimized {
public:
    struct RayHitWithDoppler {
        RayTracer::RayHit hit;
        float dopplerFactor;      // Doppler beaming factor
        float redshift;          // Gravitational redshift
        float totalBrightness;   // Combined relativistic effect
    };
    
    RendererOptimized(int width, int height);
    ~RendererOptimized();
    
    bool initialize();
    void render(const BlackHole& blackHole, const Camera& camera);
    void resize(int width, int height);
    glm::ivec2 getResolution() const { return resolution; }

private:
    int width, height;
    glm::ivec2 resolution;
    
    // OpenGL objects
    unsigned int framebuffer, texture;
    unsigned int quadVAO, quadVBO;
    Shader computeShader;
    Shader displayShader;
    
    // CPU rendering
    std::vector<unsigned char> pixels;
    bool useGPU;
    int numThreads;
    
    bool initializeGPU();
    bool initializeCPU();
    void renderGPU(const BlackHole& blackHole, const Camera& camera);
    void renderCPU(const BlackHole& blackHole, const Camera& camera);
    
    /**
     * Trace ray with Doppler beaming effects
     * Computes relativistic Doppler shift and beaming for accretion disk
     * 
     * Reference: 
     * - Cunningham, C. T. (1975). "The effects of redshifts and focusing on 
     *   the spectrum of an accretion disk around a Kerr black hole". 
     *   Astrophysical Journal, 202, 788-802.
     */
    RayHitWithDoppler traceRayWithDoppler(
        const RayTracer& tracer,
        const glm::vec3& origin,
        const glm::vec3& direction,
        const BlackHole& blackHole
    ) const;
    
    /**
     * Compute final color with relativistic effects
     */
    glm::vec4 computeColor(const RayHitWithDoppler& hit, const BlackHole& blackHole) const;
};

