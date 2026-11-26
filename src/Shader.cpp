/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Shader.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 12:40:52 by svogrig           #+#    #+#             */
/*   Updated: 2026/11/26 15:57:33 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include "Shader.hpp"

static std::string readFile(const std::string& filePath)
{
    std::ifstream shaderFile(filePath);
    if (!shaderFile.is_open())
    {
        throw std::runtime_error("Failed to open " + filePath);
    }
    std::ostringstream buffer;
    buffer << shaderFile.rdbuf();
    return buffer.str();
}

static std::string getShaderLog(GLuint id)
{
    GLint len = 0;
    glGetShaderiv(id, GL_INFO_LOG_LENGTH, &len);
    if (len <= 1)
        return "";
    std::string log(len, '\0');
    GLsizei written = 0;
    glGetShaderInfoLog(id, len, &written, &log[0]);
    log.resize(written);
    return log;
}

Shader::Shader(GLenum shaderType, const std::string& filePath)
{
    std::string shaderSource = readFile(filePath);

    _id = glCreateShader(shaderType);
    if (_id == 0)
    {
        throw std::runtime_error("glCreateShader failed for " + filePath);
    }

    const char* src = shaderSource.c_str();
    glShaderSource(_id, 1, &src, nullptr);
    glCompileShader(_id);
    GLint  ok = GL_FALSE;
    glGetShaderiv(_id, GL_COMPILE_STATUS, &ok);
    if(!ok)
    {
        std::string log = getShaderLog(_id);
        glDeleteShader(_id);
        throw std::runtime_error(filePath + " : compilation failed !\n" + log + "\n");
    }
}

Shader::~Shader()
{
    glDeleteShader(_id);
}

GLuint Shader::getId() const
{
    return _id;
}
