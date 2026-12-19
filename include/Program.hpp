/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Program.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:08:18 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 13:35:14 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PROGRAM_HPP
# define PROGRAM_HPP

# include <string>
# include "loaderGL.hpp"
# include "mgl/vec3.hpp"
# include "mgl/vec4.hpp"
# include "mgl/mat4.hpp"

class Program
{
    public:
        Program(const std::string& vertPath, const std::string& fragPath);
        ~Program();
        Program(const Program&) = delete;
        Program& operator=(const Program&) = delete;
        Program(Program&&) noexcept;
        Program& operator=(Program&&) noexcept;

        void use() const;
        GLuint getId() const;

        GLint getUniformLocation(const std::string &name) const;

        /**
        * Uniform setters.
        *
        * PRECONDITION: this program must be the currently bound program
        * (call use() beforehand). Otherwise glUniform* targets whichever program
        * is current, or raises GL_INVALID_OPERATION if none is bound.
        *
        * Not required for getUniformLocation(), which targets _id explicitly.
        */
        void setUniform(GLint loc, int value) const;
        void setUniform(GLint loc, float value) const;
        void setUniform(GLint loc, const mgl::vec3& value) const;
        void setUniform(GLint loc, const mgl::vec4& value) const;
        void setUniform(GLint loc, const mgl::mat4& value) const;

        template <typename T>
        void setUniform(const std::string &name, const T& value) const
        {
            setUniform(getUniformLocation(name), value);
        }

    private:
        GLuint  _id = 0;

};

#endif
