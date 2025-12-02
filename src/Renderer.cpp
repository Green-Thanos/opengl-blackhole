#include "Renderer.h"
#include "RayTracer.h"
#include <glad/glad.h>
#include <iostream>

Renderer::Renderer(int w, int h)
    : width(w), height(h), resolution(w, h),
      raysVAO(0), raysVBO(0) {
}

Renderer::~Renderer() {
    if (raysVAO != 0) glDeleteVertexArrays(1, &raysVAO);
    if (raysVBO != 0) glDeleteBuffers(1, &raysVBO);
}

bool Renderer::initialize() {
    // Create buffers for ray lines
    createRayBuffers();

    // Load simple line shader
    if (!lineShader.loadFromFiles("shaders/lines.vert", "shaders/lines.frag")) {
        std::cerr << "Failed to load line shaders" << std::endl;
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    return true;
}

void Renderer::createRayBuffers() {
    glGenVertexArrays(1, &raysVAO);
    glGenBuffers(1, &raysVBO);
    glBindVertexArray(raysVAO);
    glBindBuffer(GL_ARRAY_BUFFER, raysVBO);
    glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glBindVertexArray(0);
}

void Renderer::resize(int w, int h) {
    width = w;
    height = h;
    resolution = glm::ivec2(w, h);
}

void Renderer::generateRays(const BlackHole& blackHole, const Camera& camera) {
    rayVertices.clear();
    rayVertices.reserve(16384);

    // Use RayTracer for proper integration
    RayTracer tracer(blackHole, 256);  // More steps for smoother curves

    // Camera basis
    glm::vec3 camPos = camera.getPosition();
    glm::vec3 forward = glm::normalize(camera.getForward());
    glm::vec3 worldUp(0.0f, 1.0f, 0.0f);
    glm::vec3 right = glm::normalize(glm::cross(forward, worldUp));
    glm::vec3 up = glm::normalize(glm::cross(right, forward));

    // Sample a coarse grid of directions in a cone around the forward vector
    const int grid = 16;          // 16x16 = 256 rays
    const float coneAngle = 0.6f;  // radians (~34 degrees)

    for (int j = 0; j < grid; ++j) {
        for (int i = 0; i < grid; ++i) {
            // Screen-space coordinates in [-1, 1]
            float sx = (2.0f * i / (grid - 1)) - 1.0f;
            float sy = (2.0f * j / (grid - 1)) - 1.0f;

            // Direction within a cone around forward
            glm::vec3 dir = glm::normalize(
                forward +
                sx * coneAngle * right +
                sy * coneAngle * up
            );

            // Manually trace ray to get intermediate positions
            glm::vec3 pos = camPos;
            glm::vec3 prevPos = pos;
            
            // Store first vertex of this ray
            rayVertices.push_back(pos);

            // Integrate path step by step
            const int maxSteps = 256;
            for (int step = 0; step < maxSteps; ++step) {
                float r = glm::length(pos);

                // Stop if ray fell into horizon
                if (blackHole.isInsideHorizon(pos)) {
                    rayVertices.push_back(pos);
                    break;
                }
                
                // Stop if escaped far away
                if (r > 50.0f * blackHole.getSchwarzschildRadius()) {
                    rayVertices.push_back(pos);
                    break;
                }

                // Get adaptive step size
                float stepSize = blackHole.getAdaptiveStepSize(r);
                
                // Use proper RK2 integration (same as RayTracer)
                // k1: deflection at current position
                glm::vec3 k1_dir = blackHole.computeDeflection(pos, dir);
                
                // k2: deflection at midpoint
                glm::vec3 midPos = pos + dir * (stepSize * 0.5f);
                glm::vec3 midDir = glm::normalize(dir + k1_dir * (stepSize * 0.5f));
                glm::vec3 k2_dir = blackHole.computeDeflection(midPos, midDir);
                
                // Update direction and position using k2
                dir = glm::normalize(dir + k2_dir * stepSize);
                prevPos = pos;
                pos = pos + dir * stepSize;
                
                // Store vertex for this step (every few steps to reduce vertices)
                if (step % 2 == 0) {  // Store every other step
                    rayVertices.push_back(pos);
                }
            }
            
            // Add degenerate vertex at end to break line strip between rays
            if (!rayVertices.empty()) {
                rayVertices.push_back(rayVertices.back());
            }
        }
    }
}

void Renderer::render(const BlackHole& blackHole, const Camera& camera) {
    // Generate ray paths for this frame
    generateRays(blackHole, camera);

    // Upload vertices to GPU
    glBindVertexArray(raysVAO);
    glBindBuffer(GL_ARRAY_BUFFER, raysVBO);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(rayVertices.size() * sizeof(glm::vec3)),
                 rayVertices.data(),
                 GL_DYNAMIC_DRAW);

    // Clear screen
    glViewport(0, 0, width, height);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Set up camera matrices
    glm::mat4 view = camera.getViewMatrix();
    glm::mat4 proj = camera.getProjectionMatrix(static_cast<float>(width) / height);

    // Draw lines
    lineShader.use();
    lineShader.setMat4("uView", view);
    lineShader.setMat4("uProj", proj);

    // Draw as line strips with breaks (degenerate vertices separate rays)
    glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(rayVertices.size()));

    glBindVertexArray(0);
}


