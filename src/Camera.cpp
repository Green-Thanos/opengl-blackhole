#include "Camera.h"
#include <algorithm>
#include <cmath>

Camera::Camera(const glm::vec3& pos, const glm::vec3& tgt, const glm::vec3& upVec)
    : position(pos), target(tgt), up(upVec),
      fov(45.0f), nearPlane(0.1f), farPlane(1000.0f),
      yaw(-90.0f), pitch(0.0f), sensitivity(0.1f),
      movementSpeed(2.0f) {
    update();
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(position, position + forward, up);
}

glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const {
    return glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

void Camera::processKeyboard(int key, float deltaTime) {
    float velocity = movementSpeed * deltaTime;
    
    // WASD movement
    if (key == 'W' || key == 'w') {
        position += forward * velocity;
    }
    if (key == 'S' || key == 's') {
        position -= forward * velocity;
    }
    if (key == 'A' || key == 'a') {
        position -= right * velocity;
    }
    if (key == 'D' || key == 'd') {
        position += right * velocity;
    }
    if (key == 'Q' || key == 'q') {
        position -= up * velocity;
    }
    if (key == 'E' || key == 'e') {
        position += up * velocity;
    }
}

void Camera::processMouseMovement(float xoffset, float yoffset) {
    xoffset *= sensitivity;
    yoffset *= sensitivity;
    
    yaw += xoffset;
    pitch += yoffset;
    
    // Constrain pitch
    pitch = std::clamp(pitch, -89.0f, 89.0f);
    
    update();
}

void Camera::processMouseScroll(float yoffset) {
    fov -= yoffset;
    fov = std::clamp(fov, 1.0f, 120.0f);
}

void Camera::update() {
    // Calculate forward vector from yaw and pitch
    glm::vec3 newForward;
    newForward.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    newForward.y = std::sin(glm::radians(pitch));
    newForward.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    forward = glm::normalize(newForward);
    
    // Calculate right and up vectors
    right = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
    up = glm::normalize(glm::cross(right, forward));
}


