/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Texture.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 03:27:49 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 03:27:53 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "Texture.hpp"

Texture::Texture(const std::string& imagePath)
{
    int width;
    int height;
    int nbrChannels;

    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(imagePath.c_str(), &width, &height, &nbrChannels, 0);
    if (data == nullptr)
    {
        throw std::runtime_error("Failed to load texture " + imagePath);
    }

    GLenum format = GL_RGB;
    if (nbrChannels == 1)
        format = GL_RED;
    else if (nbrChannels == 3)
        format = GL_RGB;
    else if (nbrChannels == 4)
        format = GL_RGBA;
    else
    {
        stbi_image_free(data);
        throw std::runtime_error("Unsupported channel count in texture: " + imagePath);
    }

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);

    stbi_image_free(data);
    _id = texture;
}

Texture::~Texture()
{
    glDeleteTextures(1, &_id);
}

Texture::Texture(Texture&& other) noexcept : _id(other._id)
{
    other._id = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept
{
    if (this != &other)
    {
        if (_id != 0)
        {
            glDeleteTextures(1, &_id);
        }
        _id = other._id;
        other._id = 0;
    }
    return *this;
}

void Texture::bind(unsigned int unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, _id);
}

GLuint Texture::getId()  const noexcept
{
    return _id;
}
