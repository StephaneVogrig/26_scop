/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   EBO.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:14:25 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 14:40:20 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EBO_HPP
# define EBO_HPP

# include <cstddef>
# include <vector>
# include "loaderGL.hpp"

class EBO
{
    public:
        EBO();
        ~EBO();
        EBO(const EBO&) = delete;
        EBO& operator=(const EBO&) = delete;
        EBO(EBO&& other) noexcept;
        EBO& operator=(EBO&& other) noexcept;

        void bind() const;
        void unbind() const;
        void upload(const void* data, std::size_t sizeBytes, GLenum usage = GL_STATIC_DRAW);
        GLuint getId() const;

        template <typename T>
        void upload(const std::vector<T>& data, GLenum usage = GL_STATIC_DRAW)
        {
            upload(data.data(), data.size() * sizeof(T), usage);
        }

    private:
        GLuint _id = 0;
};

#endif
