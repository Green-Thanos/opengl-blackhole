#pragma once

#include <string>
#include <glm/glm.hpp>

/**
 * Shader - Manages OpenGL shader program compilation and usage
 */
class Shader {
public:
    Shader();
    ~Shader();
    
    /**
     * Load and compile shader from files
     * @param vertexPath Path to vertex shader
     * @param fragmentPath Path to fragment shader
     * @return true if successful
     */
    bool loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);
    
    /**
     * Load and compile compute shader from file
     * @param computePath Path to compute shader
     * @return true if successful
     */
    bool loadComputeShader(const std::string& computePath);
    
    /**
     * Use this shader program
     */
    void use() const;
    
    /**
     * Set uniform values
     */
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setVec4(const std::string& name, const glm::vec4& value) const;
    void setMat4(const std::string& name, const glm::mat4& value) const;
    
    /**
     * Get shader program ID
     */
    unsigned int getID() const { return ID; }

private:
    unsigned int ID;
    
    /**
     * Read shader source from file
     */
    std::string readFile(const std::string& filepath) const;
    
    /**
     * Compile shader
     */
    unsigned int compileShader(unsigned int type, const std::string& source) const;
    
    /**
     * Link shader program
     * Note: non-const because it assigns to the internal program ID.
     */
    bool linkProgram(unsigned int vertex, unsigned int fragment);
    
    /**
     * Check for compilation/linking errors
     */
    void checkCompileErrors(unsigned int shader, const std::string& type) const;
};


