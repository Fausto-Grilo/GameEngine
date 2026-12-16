#include "Renderer/Shader.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

    
Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
    // 1. retrieve the vertex/fragment source code from filePath
    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;
    // ensure ifstream objects can throw exceptions:
    vShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
        
    try{
            // open files
            vShaderFile.open(vertexPath);
            fShaderFile.open(fragmentPath);
            std::stringstream vShaderStream, fShaderStream;
            // read file’s buffer contents into streams
            vShaderStream << vShaderFile.rdbuf();
            fShaderStream << fShaderFile.rdbuf();
            // close file handlers
            vShaderFile.close();
            fShaderFile.close();
            // convert stream into string
            vertexCode = vShaderStream.str();
            fragmentCode = fShaderStream.str();

        }catch(const std::ifstream::failure& e){
            std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << std::endl;
            glDeleteProgram(ID);
            ID = 0;
            return;
        }

        const char* vShaderCode = vertexCode.c_str();
        const char* fShaderCode = fragmentCode.c_str();

        unsigned int vertex = 0;
        unsigned int fragment = 0;
        int success;
        char infoLog[512];
        const auto cleanupFailedProgram = [&]() {
            if (vertex != 0)
                glDeleteShader(vertex);
            if (fragment != 0)
                glDeleteShader(fragment);
            glDeleteProgram(ID);
            ID = 0;
        };

        // vertex Shader
        vertex = glCreateShader(GL_VERTEX_SHADER);
        if (vertex == 0) {
            std::cerr << "ERROR::SHADER::VERTEX::CREATION_FAILED" << std::endl;
            cleanupFailedProgram();
            return;
        }
        glShaderSource(vertex, 1, &vShaderCode, NULL);
        glCompileShader(vertex);
        // print compile errors if any
        glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
        if(!success)
        {
            glGetShaderInfoLog(vertex, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" <<
            infoLog << std::endl;
            cleanupFailedProgram();
            return;
        }

        // Fragment Shader
        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        if (fragment == 0) {
            std::cerr << "ERROR::SHADER::FRAGMENT::CREATION_FAILED" << std::endl;
            cleanupFailedProgram();
            return;
        }
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);

        // print compile errors if any
        glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
        if(!success)
        {
            glGetShaderInfoLog(fragment, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" <<
            infoLog << std::endl;
            cleanupFailedProgram();
            return;
        }


        // Program Shader
        ID = glCreateProgram();
        if (ID == 0) {
            std::cerr << "ERROR::SHADER::PROGRAM::CREATION_FAILED" << std::endl;
            cleanupFailedProgram();
            return;
        }
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);
        // print linking errors if any
        glGetProgramiv(ID, GL_LINK_STATUS, &success);
        if(!success)
        {
            glGetProgramInfoLog(ID, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" <<
            infoLog << std::endl;
            cleanupFailedProgram();
            return;
        }
        // delete shaders; they’re linked into our program and no longer necessary
        glDeleteShader(vertex);
        glDeleteShader(fragment);

}


void Shader::use()
{
    if (!isValid())
        return;
    glUseProgram(ID);
}


void Shader::setBool(const std::string &name, bool value) const
{
    if (!isValid())
        return;
    glUniform1i(getUniformLocation(name), (int)value);
}
void Shader::setInt(const std::string &name, int value) const
{
    if (!isValid())
        return;
    glUniform1i(getUniformLocation(name), value);
}
void Shader::setFloat(const std::string &name, float value) const
{
    if (!isValid())
        return;
    glUniform1f(getUniformLocation(name), value);
}

void Shader::setMat4(const std::string &name, const glm::mat4 &mat) const
{
    if (!isValid())
        return;
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(mat));
}


int Shader::getUniformLocation(const std::string &name) const
{
    if (!isValid())
        return -1;

    const auto cachedLocation = uniformLocationCache.find(name);
    if (cachedLocation != uniformLocationCache.end())
        return cachedLocation->second;

    const int location = glGetUniformLocation(ID, name.c_str());
    uniformLocationCache.emplace(name, location);
    return location;
}