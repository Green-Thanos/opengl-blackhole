#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

/**
 * Camera - Handles camera position, orientation, and view matrix
 * 
 * Provides first-person camera controls for navigating around the black hole
 */
class Camera {
public:
    Camera(
        const glm::vec3& position = glm::vec3(0.0f, 0.0f, 20.0f),
        const glm::vec3& target = glm::vec3(0.0f, 0.0f, 0.0f),
        const glm::vec3& up = glm::vec3(0.0f, 1.0f, 0.0f)
    );
    
    /**
     * Get view matrix
     */
    glm::mat4 getViewMatrix() const;
    
    /**
     * Get projection matrix
     */
    glm::mat4 getProjectionMatrix(float aspectRatio) const;
    
    /**
     * Get camera position
     */
    glm::vec3 getPosition() const { return position; }
    
    /**
     * Get camera forward direction
     */
    glm::vec3 getForward() const { return forward; }
    
    /**
     * Process keyboard input
     */
    void processKeyboard(int key, float deltaTime);
    
    /**
     * Process mouse movement
     */
    void processMouseMovement(float xoffset, float yoffset);
    
    /**
     * Process mouse scroll
     */
    void processMouseScroll(float yoffset);
    
    /**
     * Update camera vectors
     */
    void update();
    
    /**
     * Set camera position
     */
    void setPosition(const glm::vec3& pos) { position = pos; }
    
    /**
     * Set camera target
     */
    void setTarget(const glm::vec3& tgt) { target = tgt; update(); }

private:
    glm::vec3 position;
    glm::vec3 target;
    glm::vec3 up;
    glm::vec3 forward;
    glm::vec3 right;
    
    // Camera settings
    float fov;
    float nearPlane;
    float farPlane;
    
    // Mouse controls
    float yaw;
    float pitch;
    float sensitivity;
    
    // Movement
    float movementSpeed;
};


