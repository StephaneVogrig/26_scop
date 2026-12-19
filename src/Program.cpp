/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Program.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:14:42 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 13:44:08 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdexcept>
#include "Program.hpp"
#include "Shader.hpp"

static std::string getProgramLog(GLuint id)
{
    GLint len = 0;
    glGetProgramiv(id, GL_INFO_LOG_LENGTH, &len);
    if (len <= 1)
        return "";
    std::string log(len, '\0');
    GLsizei written = 0;
    glGetProgramInfoLog(id, len, &written, &log[0]);
    log.resize(written);
    return log;
}

Program::Program(const std::string& vertPath, const std::string& fragPath)
{
    Shader vertexShader(GL_VERTEX_SHADER, vertPath);
    Shader fragmentShader(GL_FRAGMENT_SHADER, fragPath);

    _id = glCreateProgram();
    if (_id == 0)
    {
        throw std::runtime_error("glCreateProgram failed");
    }

    glAttachShader(_id, vertexShader.getId());
    glAttachShader(_id, fragmentShader.getId());
    glLinkProgram(_id);
    glDetachShader(_id, vertexShader.getId());
    glDetachShader(_id, fragmentShader.getId());

    GLint ok = GL_FALSE;
    glGetProgramiv(_id, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        std::string log = getProgramLog(_id);
        glDeleteProgram(_id);
        _id = 0;
        throw std::runtime_error("Program link failed\n" + log);
    }
}

Program::~Program()
{
    glDeleteProgram(_id);
}

Program::Program(Program&& other) noexcept : _id(other._id)
{
    other._id = 0;
}

Program& Program::operator=(Program&& other) noexcept
{
    if (this != &other)
    {
        if (_id != 0)
        {
            glDeleteProgram(_id);
        }
        _id = other._id;
        other._id = 0;
    }
    return *this;
}

void Program::use() const
{
    if (_id != 0)
        glUseProgram(_id);
}

GLuint Program::getId() const
{
    return _id;
}

GLint Program::getUniformLocation(const std::string &name) const
{
    return glGetUniformLocation(_id, name.c_str());
}

void Program::setUniform(GLint loc, int value) const
{
    if (loc != -1)
        glUniform1i(loc, value);
}

void Program::setUniform(GLint loc, float value) const
{
    if (loc != -1)
        glUniform1f(loc, value);
}

void Program::setUniform(GLint loc, const mgl::vec3& value) const
{
    if (loc != -1)
        glUniform3fv(loc, 1, mgl::value_ptr(value));
}

void Program::setUniform(GLint loc, const mgl::vec4& value) const
{
    if (loc != -1)
        glUniform4fv(loc, 1, mgl::value_ptr(value));
}

/**
* mgl librairy is column-major so we use GL_FALSE
*/
void Program::setUniform(GLint loc, const mgl::mat4& value) const
{
    if (loc != -1)
        glUniformMatrix4fv(loc, 1, GL_FALSE, mgl::value_ptr(value));
}
