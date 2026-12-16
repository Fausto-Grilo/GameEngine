#ifndef SHADER_H
#define SHADER_H
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>


class Shader
{
public:
    // the program ID
    unsigned int ID = 0;
    // constructor reads and builds the shader
    Shader(const char* vertexPath, const char* fragmentPath);
    bool isValid() const { return ID != 0; }
    // use/activate the shader
    void use();
    // utility uniform functions
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    void setMat4(const std::string &name, const glm::mat4 &mat) const;
    // get uniform location
    int getUniformLocation(const std::string &name) const;


    unsigned int getID() const { return ID; }

private:
    mutable std::unordered_map<std::string, int> uniformLocationCache;
};
#endif