/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   EBO.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:18:22 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 14:37:27 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdexcept>
#include "EBO.hpp"

EBO::EBO()
{
    glGenBuffers(1, &_id);
    if (_id == 0) throw std::runtime_error("EBO : glGenBuffers failed");
}

EBO::~EBO()
{
    if (_id != 0)
    {
        glDeleteBuffers(1, &_id);
    }
}

EBO::EBO(EBO&& other) noexcept : _id(other._id)
{
    other._id = 0;
}

EBO& EBO::operator=(EBO&& other) noexcept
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

void EBO::bind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _id);
}

void EBO::unbind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void EBO::upload(const void* data, std::size_t sizeBytes, GLenum usage)
{
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeBytes), data, usage);
}

GLuint EBO::getId() const
{
    return _id;
}
