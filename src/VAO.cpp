/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VAO.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:36:58 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/06 01:21:30 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdexcept>
#include "VAO.hpp"

VAO::VAO()
{
    glGenVertexArrays(1, &_id);
    if (_id == 0) throw std::runtime_error("glGenVertexArrays failed");
}

VAO::~VAO()
{
    if (_id != 0)
    {
        glDeleteVertexArrays(1, &_id);
    }
}

VAO::VAO(VAO&& other) noexcept : _id(other._id)
{
    other._id = 0;
}

VAO& VAO::operator=(VAO&& other) noexcept
{
    if (this != &other)
    {
        if (_id != 0)
        {
            glDeleteVertexArrays(1, &_id);
        }
        _id = other._id;
        other._id = 0;
    }
    return *this;
}

void VAO::bind() const
{
    glBindVertexArray(_id);
}

void VAO::unbind() const
{
    glBindVertexArray(0);
}

void VAO::addAttribute(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, std::size_t offset)
{
    glVertexAttribPointer(index, size, type, normalized, stride, reinterpret_cast<const void*>(offset));
    glEnableVertexAttribArray(index);
}

GLuint VAO::getId() const
{
    return _id;
}
