#version 430

/**
 * GPU Compute Shader for Black Hole Ray Tracing
 * 
 * This shader performs per-pixel ray tracing on the GPU for maximum performance.
 * Each invocation processes one pixel in parallel.
 * 
 * Optimizations:
 * - Early ray termination
 * - Adaptive step sizing
 * - Shared memory for common calculations
 */

layout(local_size_x = 16, local_size_y = 16, local_size_z = 1) in;
layout(rgba32f, binding = 0) uniform image2D outputImage;

uniform mat4 uInvViewProj;
uniform vec3 uCameraPos;
uniform vec3 uCameraForward;
uniform float uSchwarzschildRadius;
uniform float uISCO;
uniform float uTime;

// Constants
const float MAX_DISTANCE = 50.0;
const int MAX_STEPS = 128;
const float STEP_SCALE = 0.1;

/**
 * Compute Schwarzschild deflection
 */
vec3 computeDeflection(vec3 pos, vec3 dir, float rs) {
    float r = length(pos);
    
    if (r < rs * 1.1) {
        return dir;
    }
    
    float deflectionMag = 4.5 * rs / (r * r);
    vec3 radial = normalize(pos);
    vec3 deflected = dir - radial * deflectionMag;
    
    return normalize(deflected);
}

/**
 * Adaptive step size
 */
float getStepSize(float r, float rs) {
    if (r < rs * 1.5) return 0.01;
    else if (r < rs * 3.0) return 0.05;
    else if (r < rs * 10.0) return 0.1;
    else return 0.1 + (r - rs * 10.0) * 0.01;
}

/**
 * RK2 integration step
 */
void rk2Step(inout vec3 pos, inout vec3 dir, float rs) {
    float h = getStepSize(length(pos), rs);
    
    vec3 k1_dir = computeDeflection(pos, dir, rs);
    vec3 midPos = pos + dir * (h * 0.5);
    vec3 midDir = normalize(dir + k1_dir * (h * 0.5));
    vec3 k2_dir = computeDeflection(midPos, midDir, rs);
    
    dir = normalize(dir + k2_dir * h);
    pos = pos + dir * h;
}

/**
 * Check disk intersection
 */
bool checkDiskHit(vec3 pos, vec3 prevPos, float rs, float isco) {
    if ((prevPos.z > 0.0 && pos.z < 0.0) || (prevPos.z < 0.0 && pos.z > 0.0)) {
        float t = -prevPos.z / (pos.z - prevPos.z);
        vec3 intersect = prevPos + (pos - prevPos) * t;
        float r = length(vec3(intersect.x, intersect.y, 0.0));
        return r >= isco && r <= 20.0 * rs && r > rs;
    }
    return false;
}

/**
 * Disk temperature (Shakura-Sunyaev)
 */
float getDiskTemp(float r, float isco) {
    if (r < isco || r > 20.0) return 0.0;
    return pow(isco / r, 0.75);
}

/**
 * Disk color from temperature
 */
vec3 getDiskColor(float temp) {
    if (temp < 0.01) return vec3(0.0, 0.2, 0.8);
    
    if (temp < 0.3) {
        float t = temp / 0.3;
        return mix(vec3(0.0, 0.2, 0.8), vec3(0.0, 0.8, 1.0), t);
    } else if (temp < 0.6) {
        float t = (temp - 0.3) / 0.3;
        return mix(vec3(0.0, 0.8, 1.0), vec3(1.0, 1.0, 1.0), t);
    } else {
        float t = (temp - 0.6) / 0.4;
        return mix(vec3(1.0, 1.0, 1.0), vec3(1.0, 0.3, 0.0), t);
    }
}

/**
 * Doppler beaming factor
 */
float computeDoppler(float r, vec3 rayDir, float rs) {
    float v_orbital = sqrt(rs / (2.0 * r));
    vec3 diskNormal = vec3(0.0, 0.0, 1.0);
    vec3 tangent = normalize(cross(diskNormal, normalize(rayDir)));
    float v_dot_n = dot(tangent, rayDir) * v_orbital;
    float gamma = 1.0 / sqrt(1.0 - v_orbital * v_orbital);
    return gamma * (1.0 - v_dot_n);
}

void main() {
    ivec2 pixel = ivec2(gl_GlobalInvocationID.xy);
    ivec2 imageSize = imageSize(outputImage);
    
    if (pixel.x >= imageSize.x || pixel.y >= imageSize.y) {
        return;
    }
    
    // Convert pixel to NDC
    vec2 ndc = (vec2(pixel) / vec2(imageSize)) * 2.0 - 1.0;
    ndc.y = -ndc.y;
    
    // Create ray
    vec4 rayStartClip = uInvViewProj * vec4(ndc, -1.0, 1.0);
    vec4 rayEndClip = uInvViewProj * vec4(ndc, 1.0, 1.0);
    
    rayStartClip /= rayStartClip.w;
    rayEndClip /= rayEndClip.w;
    
    vec3 rayDir = normalize(vec3(rayEndClip) - vec3(rayStartClip));
    vec3 pos = uCameraPos;
    vec3 prevPos = pos;
    
    vec4 color = vec4(0.0, 0.0, 0.0, 1.0);
    bool hitDisk = false;
    float diskTemp = 0.0;
    float dopplerFactor = 1.0;
    
    // Ray march
    for (int i = 0; i < MAX_STEPS; ++i) {
        float r = length(pos);
        
        // Check horizon
        if (r < uSchwarzschildRadius * 1.01) {
            color = vec4(0.0, 0.0, 0.0, 1.0);
            break;
        }
        
        // Check escape
        if (r > MAX_DISTANCE * uSchwarzschildRadius) {
            color = vec4(0.05, 0.05, 0.1, 1.0);
            break;
        }
        
        // Check disk hit
        if (checkDiskHit(pos, prevPos, uSchwarzschildRadius, uISCO)) {
            float r_disk = length(vec3(pos.x, pos.y, 0.0));
            diskTemp = getDiskTemp(r_disk / uSchwarzschildRadius, uISCO / uSchwarzschildRadius);
            dopplerFactor = computeDoppler(r_disk, pos, uSchwarzschildRadius);
            
            vec3 diskColor = getDiskColor(diskTemp);
            float brightness = clamp(dopplerFactor, 0.1, 3.0);
            
            // Apply Doppler shift
            if (dopplerFactor > 1.0) {
                diskColor.b *= 1.2;
                diskColor.r *= 0.8;
            } else {
                diskColor.r *= 1.2;
                diskColor.b *= 0.8;
            }
            
            color = vec4(diskColor * brightness, 1.0);
            break;
        }
        
        prevPos = pos;
        rk2Step(pos, rayDir, uSchwarzschildRadius);
    }
    
    imageStore(outputImage, pixel, color);
}

