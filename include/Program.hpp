/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Program.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:08:18 by svogrig           #+#    #+#             */
/*   Updated: 2026/11/26 16:04:01 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PROGRAM_HPP
# define PROGRAM_HPP

# include <string>
# include "loaderGL.hpp"

class Program
{
    public:
        Program(const std::string& vertPath, const std::string& fragPath);
        ~Program();
        Program(const Program&) = delete;
        Program& operator=(const Program&) = delete;
        Program(Program&&) = delete;
        Program& operator=(Program&&) = delete;

        void use() const;
        GLuint getId() const;

    private:
        GLuint  _id = 0;
};

#endif