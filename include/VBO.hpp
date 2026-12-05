/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VBO.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 17:21:30 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/05 23:14:09 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VBO_HPP
# define VBO_HPP

# include <cstddef>
# include "loaderGL.hpp"
# include <vector>

// A Vertex Buffer Object (VBO) stores vertex data on the GPU.

class VBO
{
    public:
        VBO();
        ~VBO();
        VBO(const VBO& vbo) = delete;
        VBO& operator=(const VBO&) = delete;
        VBO(VBO&& other) noexcept;
        VBO& operator=(VBO&& other) noexcept;

        void bind() const;
        void unbind() const;
        void upload(const void* data, std::size_t sizeBytes, GLenum usage = GL_STATIC_DRAW) const;
        GLuint getId() const;

        template <typename T>
        void upload(const std::vector<T>& data, GLenum usage = GL_STATIC_DRAW) const
        {
            upload(data.data(), data.size() * sizeof(T), usage);
        }

    private:
        GLuint _id = 0;
};

#endif
