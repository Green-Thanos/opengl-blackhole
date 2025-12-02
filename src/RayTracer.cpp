#include "RayTracer.h"
#include <algorithm>
#include <cmath>

RayTracer::RayTracer(const BlackHole& blackHole, int maxSteps)
    : blackHole(blackHole), maxSteps(maxSteps) {
}

RayTracer::RayHit RayTracer::traceRay(
    const glm::vec3& origin, 
    const glm::vec3& direction
) const {
    RayHit hit;
    hit.result = RayResult::MAX_STEPS;
    hit.position = origin;
    hit.distance = 0.0f;
    hit.diskTemperature = 0.0f;
    hit.redshift = 0.0f;
    
    glm::vec3 pos = origin;
    glm::vec3 dir = glm::normalize(direction);
    glm::vec3 prevPos = pos;
    
    for (int step = 0; step < maxSteps; ++step) {
        float r = glm::length(pos);
        
        // Early termination: ray fell into event horizon
        if (blackHole.isInsideHorizon(pos)) {
            hit.result = RayResult::FELL_INTO_HORIZON;
            hit.position = pos;
            hit.redshift = 1.0f;  // Infinite redshift
            return hit;
        }
        
        // Early termination: ray escaped (too far away)
        if (r > 50.0f * blackHole.getSchwarzschildRadius()) {
            hit.result = RayResult::ESCAPED;
            hit.position = pos;
            return hit;
        }
        
        // Check for disk intersection (thin disk approximation)
        if (checkDiskIntersection(pos, prevPos)) {
            float r_disk = glm::length(glm::vec3(pos.x, pos.y, 0.0f));
            hit.result = RayResult::HIT_DISK;
            hit.position = pos;
            hit.diskTemperature = blackHole.getDiskTemperature(r_disk);
            hit.redshift = blackHole.getRedshift(r_disk);
            return hit;
        }
        
        // Get adaptive step size
        float stepSize = blackHole.getAdaptiveStepSize(r);
        
        // RK2 integration step
        auto [newPos, newDir] = rk2Step(pos, dir, stepSize);
        
        prevPos = pos;
        pos = newPos;
        dir = newDir;
        hit.distance += stepSize;
    }
    
    // Reached maximum steps
    hit.position = pos;
    hit.redshift = blackHole.getRedshift(glm::length(pos));
    return hit;
}

std::pair<glm::vec3, glm::vec3> RayTracer::rk2Step(
    const glm::vec3& pos,
    const glm::vec3& dir,
    float stepSize
) const {
    // RK2 (Midpoint method) for geodesic integration
    // Reference: Press et al. (2007), Section 17.1
    
    // k1: evaluate at current position
    glm::vec3 k1_dir = blackHole.computeDeflection(pos, dir);
    
    // k2: evaluate at midpoint
    glm::vec3 midPos = pos + dir * (stepSize * 0.5f);
    glm::vec3 midDir = dir + k1_dir * (stepSize * 0.5f);
    glm::vec3 k2_dir = blackHole.computeDeflection(midPos, midDir);
    
    // Update: use k2 for final step
    glm::vec3 newDir = glm::normalize(dir + k2_dir * stepSize);
    glm::vec3 newPos = pos + newDir * stepSize;
    
    return {newPos, newDir};
}

bool RayTracer::checkDiskIntersection(
    const glm::vec3& pos,
    const glm::vec3& prevPos
) const {
    // Thin disk approximation: disk lies in z = 0 plane
    // Check if ray crossed the z = 0 plane
    
    float z_prev = prevPos.z;
    float z_curr = pos.z;
    
    // Check if ray crossed z = 0 plane
    if ((z_prev > 0.0f && z_curr < 0.0f) || (z_prev < 0.0f && z_curr > 0.0f)) {
        // Interpolate intersection point
        float t = -z_prev / (z_curr - z_prev);
        glm::vec3 intersect = prevPos + (pos - prevPos) * t;
        
        // Check if intersection is within disk boundaries
        float r = glm::length(glm::vec3(intersect.x, intersect.y, 0.0f));
        float innerR = blackHole.getISCO();
        float outerR = 20.0f * blackHole.getSchwarzschildRadius();  // Approximate outer radius
        
        // Also check if not inside event horizon
        if (r >= innerR && r <= outerR && r > blackHole.getSchwarzschildRadius()) {
            return true;
        }
    }
    
    return false;
}


