/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VBO.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 17:21:09 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 14:21:39 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdexcept>
#include "VBO.hpp"

VBO::VBO()
{
    glGenBuffers(1, &_id);
    if (_id == 0) throw std::runtime_error("VBO : glGenBuffers failed");
}

VBO::~VBO()
{
    if (_id != 0)
    {
        glDeleteBuffers(1, &_id);
    }
}

VBO::VBO(VBO&& other) noexcept : _id(other._id)
{
    other._id = 0;
}

VBO& VBO::operator=(VBO&& other) noexcept
{
    if (this != &other)
    {
        if (_id != 0)
        {
            glDeleteBuffers(1, &_id);
        }
        _id = other._id;
        other._id = 0;
    }
    return *this;
}

void VBO::bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, _id);
}

void VBO::unbind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VBO::upload(const void* data, std::size_t sizeBytes, GLenum usage)
{
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeBytes), data, usage);
}

GLuint VBO::getId() const
{
    return _id;
}
