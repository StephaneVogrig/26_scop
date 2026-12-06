/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   VAO.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 23:36:55 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/06 01:22:05 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VAO_HPP
# define VAO_HPP

# include "loaderGL.hpp"

// A Vertex Array Object (VAO) stores vertex attribute layout and buffer bindings on the GPU.

class VAO
{
    public:
        VAO();
        ~VAO();
        VAO(const VAO&) = delete;
        VAO& operator=(const VAO&) = delete;
        VAO(VAO&& other) noexcept;
        VAO& operator=(VAO&& other) noexcept;

        void bind() const;
        void unbind() const;
        void addAttribute(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, std::size_t offset = 0);
        GLuint getId() const;

    private:
        GLuint _id = 0;
};

#endif
