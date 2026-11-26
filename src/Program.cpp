/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Program.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:14:42 by svogrig           #+#    #+#             */
/*   Updated: 2026/11/26 15:57:42 by svogrig          ###   ########.fr       */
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
        throw std::runtime_error("glCreateProgram failed");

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
        throw std::runtime_error("Program link failed\n" + log + "\n");
    }
}

Program::~Program()
{
    glDeleteProgram(_id);
}

void Program::use() const
{
    glUseProgram(_id);
}

GLuint Program::getId() const
{
    return _id;
}
